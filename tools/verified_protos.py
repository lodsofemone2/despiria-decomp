#!/usr/bin/env python3
"""Verified prototypes: the signature of every function that is LINKED from C (its bytes are
proven by the sha1 check) -> config/prototypes.csv, and those lines applied to
include/functions.h (tools/gen_headers.py also reads the CSV, so a regeneration keeps them).

Types the shared headers do not know (structs local to one TU file) are written as `void *`
with the local type named in the evidence column; the TU file keeps its own exact type.

  python3 tools/verified_protos.py
"""
import csv, glob, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tu as T  # noqa: E402

ROOT = T.ROOT
BASIC = {'void', 'char', 'short', 'int', 'long', 'float', 'double', 'unsigned', 'signed', 'const',
         'u8', 's8', 'u16', 's16', 'u32', 's32', 'f32', 'Uint8', 'Sint8', 'Uint16', 'Sint16', 'Uint32',
         'Sint32', 'Float', 'Bool', 'TaskFunc', 'Task', 'Vec3f'}
# SDK scalar typedefs (sg_xpt.h) -> the identical types.h names (functions.h includes no SDK header)
SDK_SCALAR = {'Uint8': 'u8', 'Sint8': 's8', 'Uint16': 'u16', 'Sint16': 's16', 'Uint32': 'u32', 'Sint32': 's32',
              'Float': 'f32'}


def header_types():
    known = set(BASIC)
    for p in [os.path.join(ROOT, 'include', h) for h in ('types.h', 'task.h', 'script.h')]:   # what functions.h includes
        t = open(p, encoding='latin-1').read()
        known |= set(re.findall(r'typedef\s+struct\s+\w*\s*\{[^}]*\}\s*(\w+)\s*;', t, re.S))
        known |= set(re.findall(r'typedef\s+struct\s+(\w+)\s+\w+\s*;', t))
        known |= set(re.findall(r'typedef\s+[\w\s\*]+?\b(\w+)\s*;', t))
    return known


def simplify(decl, known, local):
    """Type text -> (type usable in include/, note)."""
    decl = re.sub(r'\b(%s)\b' % '|'.join(SDK_SCALAR), lambda m: SDK_SCALAR[m.group(1)], decl)
    words = re.findall(r'[A-Za-z_]\w*', decl)
    bad = [w for w in words if w not in known and w != 'struct']
    if not bad:
        return ' '.join(decl.split()), None
    if '*' in decl:
        local.update(bad)
        return 'void *', None
    return None, 'value of local type %s' % ','.join(bad)


def signature(text, d, name):
    """Return type text and parameter texts of a definition (comments blanked)."""
    b = T._blank(text)[d[1]:d[2]]
    i = b.index(name + '(') if name + '(' in b else b.index(name)
    ret = b[:i].strip()
    j = b.index('(', i)
    depth, k = 0, j
    while True:
        if b[k] == '(':
            depth += 1
        elif b[k] == ')':
            depth -= 1
            if depth == 0:
                break
        k += 1
    params = [p.strip() for p in b[j + 1:k].split(',')]
    return ret, params


def main():
    tus = T.TUs()
    known = header_types()
    rows = []
    for tu, path, part, _ in T.linked_tus(tus):
        text = open(path, encoding='latin-1').read()
        defs = {d[0]: d for d in T.definitions(text)}
        for f in part:
            ret, params = signature(text, defs[f], f)
            local = set()
            r, why = simplify(re.sub(r'\b(extern|static)\b', '', ret), known, local)
            ps = []
            for p in params:
                if p in ('void', '') or p == '...':
                    ps.append(p or 'void'); continue
                pt = re.sub(r'\b\w+\s*$', '', p) if not p.endswith('*') else p   # drop the name
                pt = re.sub(r'\b\w+\s*(\[\s*\w*\s*\])$', r'*', p) if '[' in p else pt
                t, w = simplify(pt, known, local)
                why = why or w
                ps.append(t)
            if why or r is None:
                continue
            proto = '%s%s%s(%s);' % (r, '' if r.endswith('*') else ' ', f, ', '.join(ps))
            ev = 'linked from %s' % os.path.relpath(path, ROOT)
            if local:
                ev += '; local type(s) %s written as void *' % ','.join(sorted(local))
            rows.append((f, proto, ev))
    # callees: prototypes the linked C declares for game functions it calls (argument registers
    # proven by the caller's bytes); kept only when every linked file that declares one agrees
    gf = {f[0] for f in T.game_functions()}
    defined = {r[0] for r in rows}
    seen = {}
    for tu, path, part, txt in T.linked_tus(tus):
        b = T._blank(txt)
        for m in re.finditer(r'(?m)^[ \t]*((?:extern\s+)?[\w \t\*]+?)\b(\w+)\s*\(([^;{}()]*(?:\([^()]*\)[^;{}()]*)*)\)\s*;', b):
            name = m.group(2)
            if name not in gf or name in defined or not re.search(r'\b%s\s*\(' % name, b[m.end():]):
                continue
            local = set()
            r, why = simplify(re.sub(r'\bextern\b', '', m.group(1)), known, local)
            ps = []
            for q in [x.strip() for x in m.group(3).split(',')]:
                if q in ('void', '', '...'):
                    ps.append(q or 'void'); continue
                if '(' in q:
                    why = 'function pointer parameter'; break
                qt = re.sub(r'\b\w+\s*\[\s*\w*\s*\]$', '*', q) if '[' in q else \
                    (q if q.endswith('*') or len(q.split()) == 1 or q.split()[-1] in BASIC else re.sub(r'\b\w+\s*$', '', q))
                t, w = simplify(qt, known, local)
                why = why or w
                ps.append(t)
            if why or r is None:
                continue
            proto = '%s%s%s(%s);' % (r, '' if r.endswith('*') else ' ', name, ', '.join(ps))
            seen.setdefault(name, {}).setdefault(proto, []).append(os.path.relpath(path, ROOT))
    # a definition anywhere in src/ (matched or not) that disagrees makes it controversial
    elsewhere = {}
    for path in glob.glob(os.path.join(ROOT, 'src', '*', '*.c')):
        text = open(path, encoding='latin-1').read()
        for d in T.definitions(text):
            if d[0] in seen and not d[3]:
                ret, params = signature(text, d, d[0])
                local = set()
                r, _ = simplify(ret, known, local)
                ps = [simplify(re.sub(r'\b\w+\s*$', '', q) if q not in ('void', '') else 'void', known, local)[0]
                      for q in params]
                elsewhere[d[0]] = '%s%s%s(%s);' % (r, '' if (r or '').endswith('*') else ' ', d[0], ', '.join(map(str, ps)))
    crt = {f[0] for f in T.game_functions() if f[1] == 'crt'}
    for name, protos in sorted(seen.items()):
        if name in crt or (name in elsewhere and set(protos) != {elsewhere[name]}):
            continue
        if len(protos) == 1:
            (proto, files), = protos.items()
            rows.append((name, proto, 'declared and called by linked C in %s' % ' '.join(sorted(set(files)))))
    p = os.path.join(ROOT, 'config', 'prototypes.csv')
    with open(p, 'w', newline='') as fh:
        fh.write('# generated by tools/verified_protos.py -- prototypes of functions linked from C\n')
        w = csv.writer(fh)
        w.writerow(['name', 'prototype', 'evidence'])
        w.writerows(rows)
    # apply to include/functions.h
    hp = os.path.join(ROOT, 'include', 'functions.h')
    lines = open(hp).read().split('\n')
    mod = {f[0]: f[1] for f in T.game_functions()}
    want = {f: (pr, ev) for f, pr, ev in rows}
    done = set()
    for i, l in enumerate(lines):
        m = re.match(r'^[\w\s\*]+?\b(\w+)\(.*\);', l)
        if m and m.group(1) in want:
            lines[i] = want[m.group(1)][0] + ' /* verified: %s */' % want[m.group(1)][1]
            done.add(m.group(1))
    for f in sorted(set(want) - done, key=lambda x: x):
        hdr = '/* ---- %s ---- */' % mod.get(f, '?')
        line = want[f][0] + ' /* verified: %s */' % want[f][1]
        if hdr in lines:
            k = lines.index(hdr) + 1
            while k < len(lines) and lines[k].strip():
                k += 1
            lines.insert(k, line)
        else:
            k = lines.index('#endif /* DESPIRIA_FUNCTIONS_H */')
            lines[k:k] = [hdr, line, '']
    open(hp, 'w').write('\n'.join(lines))
    print('%d verified prototypes (%d replaced, %d added) -> %s, include/functions.h' %
          (len(rows), len(done), len(rows) - len(done), os.path.relpath(p, ROOT)))


if __name__ == '__main__':
    main()
