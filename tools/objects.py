#!/usr/bin/env python3
"""Object list + placement for the game code (run by the Makefile).

Inputs : asm/game_functions.tsv   (tools/split.py: name, module, start, end, symoff)
         src/<module>/<tu>.c      TU files; those with a /* link: ... */ directive are linked
                                  from C (tools/tu.py, docs/WORKFLOW.md)
         config/c_functions.txt   hand-asm slot: functions assembled from src/<module>/<fn>.s
                                  instead of asm/ (tools/cpath_roundtrip.sh)
Modes  : mk  -> build/objects.mk     GAME_OBJS / GAME_ASM_OBJS / GAME_SRC_OBJS / GAME_TU_OBJS
                                     (prerequisites: an islands TU needs its object AND the asm
                                     objects of all its functions)
         ld  -> build/game_text.ld   one output section per asm function, one per linked TU
                                     prefix or islands run (+ its string/const data at their
                                     original addresses), ASSERTs, and the symbol aliases between
                                     C and asm names; also build/game_link.rsp (the objects ld
                                     links) and build/game_link.json (what comes from C)
         verify <bin>                after the link: every function linked from C must be
                                     byte-identical to the original (names the function if not;
                                     the sha1 check stays the final judge)

An islands TU (/* link: islands */, tools/islands.py) contributes one section per run of MATCH
functions, placed at the run's original address with ASSERTs on its end and on every function
symbol; its other functions take their asm objects. A prefix-linked TU's object
(build/src/<module>/<tu>.o, compiled by `tools/tu.py cc`) replaces the asm objects of the
functions it covers. Its .text is placed at the TU's start; every covered
function must land on its original address and the section must end exactly where the next
function starts (ASSERTs). SHC names a C function `_name`: the asm side keeps calling `name`, so
the script defines `name = _name;` for each C function and `_X = X;` for every symbol the C
object imports (X from symbols.txt, aliases resolved to the primary name).
"""
import argparse, json, os, re, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tu as T  # noqa: E402
import crtlib  # noqa: E402


def read_tsv(path):
    funcs = []
    for line in open(path):
        if line.startswith('#') or not line.strip():
            continue
        n, m, s, e, off = line.split('\t')
        funcs.append((n, m, int(s, 16), int(e, 16), int(off)))
    return funcs


def read_cfuncs(path, funcs):
    names = {f[0] for f in funcs}
    out = []
    if os.path.exists(path):
        for ln, line in enumerate(open(path), 1):
            line = line.split('#')[0].strip()
            if not line:
                continue
            if line not in names:
                sys.exit('%s:%d: %s is not a game function (asm/game_functions.tsv)' % (path, ln, line))
            out.append(line)
    return set(out)


def src_of(n, m):
    """The hand-asm slot source of a function: src/<module>/<name>.s."""
    p = os.path.join('src', m, n + '.s')
    return p if os.path.exists(p) else None


def linked(funcs):
    """{function: (tu row, object path)} for every function covered by a link directive."""
    try:
        lt = T.linked_tus(T.TUs())
    except ValueError as e:
        sys.exit(str(e))
    out = {}
    for tu, path, part, _ in lt:
        obj = 'build/src/%s/%s.o' % (tu['module'], tu['tu'])
        for f in part:
            out[f] = (tu, obj, part)
    return out


def islands_map():
    """{function: tu row} for the functions of every islands TU."""
    out = {}
    for tu, path in T.islands_tus(T.TUs()):
        for f in tu['functions']:
            out[f] = tu
    return out


def load_manifest(tu):
    import islands
    obj = T.object_path(tu)
    mp = islands.manifest_path(obj)
    if not os.path.exists(mp) or os.path.getmtime(mp) < os.path.getmtime(obj):
        sys.exit('%s: manifest %s missing or older than the object (rebuild it: rm %s; make)' % (obj, mp, obj))
    return json.load(open(mp))


def islands_lines(tu, man, syms, cdefined):
    """TU-level linker script lines of an islands TU: data sections, aliases for the symbols the
    carved object imports, and a check that runs + islands partition the TU."""
    obj = T.object_path(tu)
    elf = T.Elf(obj)
    fns = tu['functions']
    covered = [f for r in man['runs'] for f in r['functions']]
    if covered != man['c_functions'] or any(man['verdicts'][f][0] != 'MATCH' for f in covered):
        sys.exit('%s: manifest runs disagree with its verdicts' % obj)
    L = ['    /* TU %s: islands, %d/%d functions from C in %d runs */' % (tu['tu'], len(covered), len(fns),
                                                                      len(man['runs']))]
    secs = {s['name'] for i, s in elf.data_sections()}
    for d in man['data']:
        if d['section'] not in secs:
            sys.exit('%s: no section %s' % (obj, d['section']))
        L.append('    %s.tu_%s 0x%08X : { %s(%s) }' % (d['section'], tu['tu'], d['addr'], obj, d['section']))
    for u in elf.undefined():
        if not u.startswith('_') or u[1:] in cdefined:
            continue
        x = u[1:]
        if x not in syms.addr:
            sys.exit('%s: undefined symbol %s (no %s in symbols.txt)' % (obj, u, x))
        L.append('    %s = %s;' % (u, syms.primary[x]))
    return L


def run_lines(tu, run, syms):
    obj = T.object_path(tu)
    sec = run['section']
    fns = tu['functions']
    last = run['functions'][-1] == fns[-1]
    endx = ('ALIGN(ADDR(%s) + SIZEOF(%s), 4)' if last else 'ADDR(%s) + SIZEOF(%s)') % (sec, sec)
    L = ['    %s 0x%08X : { %s(%s) }' % (sec, run['start'], obj, sec),
         '    ASSERT(%s == 0x%08X, "TU %s: C run %s..%s does not end at 0x%08X")' % (
             endx, run['end'], tu['tu'], run['functions'][0], run['functions'][-1], run['end'])]
    for f in run['functions']:
        L.append('    ASSERT(_%s == 0x%08X, "%s is not at its original address")' % (f, syms.addr[f], f))
        L.append('    %s = _%s;' % (f, f))
    return L


def lib_map(funcs):
    """{function: member} for the crt functions linked from sh4nlfzn.lib members
    (config/crt_lib.csv, tools/crtlib.py)."""
    out = {}
    for m, rows in crtlib.linked_members().items():
        for r in rows:
            for f in r['functions'].split():
                out[f] = m
    known = {f[0] for f in funcs}
    bad = sorted(set(out) - known)
    if bad:
        sys.exit('%s: not game functions: %s' % (crtlib.CONF, ' '.join(bad)))
    return out


def lib_lines(member, syms, fstart, libdefs, assigned):
    """Linker script lines of one library member: each section at its address from
    config/crt_lib.csv, ASSERTs on the code extent and on every global symbol, the
    symbols.txt names of the functions it covers (`_divls = __divls;`, statics:
    `crt_075c84 = ADDR(...) + off;`) and the symbols.txt names of what it imports.
    Returns (lines, verify ranges [[start, end]])."""
    obj = crtlib.object_path(member)
    elf = T.Elf(obj)
    rows = crtlib.linked_members()[member]
    L, ranges, out = ['    /* %s.lib member %s */' % (crtlib.LIBNAME, member)], [], {}
    idx = {s['name']: i for i, s in enumerate(elf.sh)}
    for i, s in enumerate(elf.sh):
        if s['flags'] & 2 and s['size'] and not any(r['section'] == s['name'] for r in rows):
            sys.exit('%s: section %s (%d bytes) has no placement in %s' % (obj, s['name'], s['size'], crtlib.CONF))
    for r in rows:
        i = idx.get(r['section'])
        if i is None or elf.sh[i]['size'] != int(r['size']):
            sys.exit('%s: no section %s of %s bytes (%s says so): rerun tools/crtlib.py scan'
                     % (obj, r['section'], r['size'], crtlib.CONF))
        a, end = int(r['address'], 16), int(r['end'], 16)
        sec = '%s.lib_%s' % (r['section'], member)
        out[i] = (sec, a)
        nobits = elf.sh[i]['type'] == 8
        L.append('    %s 0x%08X%s : { %s(%s) }' % (sec, a, ' (NOLOAD)' if nobits else '', obj, r['section']))
        if r['functions']:
            L.append('    ASSERT(ALIGN(ADDR(%s) + SIZEOF(%s), 4) == 0x%08X, "%s: %s does not end at 0x%08X")'
                     % (sec, sec, end, member, r['section'], end))
            ranges.append([a, end])
        elif not nobits:
            ranges.append([a, a + int(r['size'])])
    defs = {}
    for y in elf.syms:
        if y['bind'] == 1 and y['shndx'] in out:
            sec, a = out[y['shndx']]
            defs[y['value'] + a] = defs.get(y['value'] + a, []) + [y['name']]
            L.append('    ASSERT(%s == 0x%08X, "%s (%s) is not at its original address")'
                     % (y['name'], y['value'] + a, y['name'], member))
    for r in rows:
        if not r['functions']:
            continue
        sec, a = out[idx[r['section']]]
        for f in r['functions'].split():
            fa = syms.addr[f]
            names = defs.get(fa, [])
            if f in names:
                continue
            if names:
                L.append('    %s = %s;' % (f, names[0]))
            else:
                L.append('    %s = ADDR(%s) + 0x%X;' % (f, sec, fa - a))
            assigned.add(f)
    for u in elf.undefined():
        if u in libdefs or u in assigned:
            continue
        x = crtlib.gnames(u[len(crtlib.PREFIX):])
        if x is None or x not in syms.addr:
            sys.exit('%s: undefined symbol %s (no %s in symbols.txt)' % (obj, u, x))
        L.append('    %s = %s;' % (u, syms.primary[x]))
        assigned.add(u)
    return L, ranges


def lib_globals(members):
    """Object symbols the linked members define."""
    out = set()
    for m in members:
        elf = T.Elf(crtlib.object_path(m))
        out |= {y['name'] for y in elf.syms if y['bind'] == 1 and 0 < y['shndx'] < 0xFF00}
    return out


def verify(binary, manifest):
    """Compare every function linked from C with the original bytes."""
    rom = T.rom()
    out = open(binary, 'rb').read()
    man = json.load(open(manifest))
    syms = T.Symbols()
    bad = []
    for f, tu in man['c_functions']:
        s, e = syms.extent(f)
        a, b = s - T.BASE, e - T.BASE
        if out[a:b] != rom[a:b]:
            k = next(i for i in range(b - a) if out[a + i] != rom[a + i])
            n = sum(1 for i in range(b - a) if out[a + i] != rom[a + i])
            bad.append('%s (TU %s, linked from C as MATCH): %d bytes differ from the original, first at 0x%08X'
                       % (f, tu, n, s + k))
    nb = 0
    for m, ranges in man.get('lib_members', {}).items():
        for s, e in ranges:
            a, b = s - T.BASE, e - T.BASE
            nb += b - a
            if out[a:b] != rom[a:b]:
                k = next(i for i in range(b - a) if out[a + i] != rom[a + i])
                n = sum(1 for i in range(b - a) if out[a + i] != rom[a + i])
                bad.append('%s.lib member %s (0x%08X..0x%08X): %d bytes differ from the original, first at 0x%08X'
                           % (crtlib.LIBNAME, m, s, e, n, s + k))
    if bad:
        print('ERROR: functions linked from C / library members are not byte-identical after the link:',
              file=sys.stderr)
        for l in bad:
            print('  ' + l, file=sys.stderr)
        sys.exit(1)
    print('verify: %d functions linked from C are byte-identical (%d TUs); %d library members '
          '(%d functions, %d bytes) byte-identical' % (len(man['c_functions']), len(man['tus']),
                                                       len(man.get('lib_members', {})),
                                                       len(man.get('lib_functions', [])), nb))


def obj_of(n, m, cset, lmap, libmap=None):
    if libmap and n in libmap:
        return crtlib.object_path(libmap[n])
    if n in lmap:
        return lmap[n][1]
    return ('build/src/%s/%s.o' if n in cset else 'build/asm/%s/%s.o') % (m, n)


def symoff_from_object(objdump, obj, name):
    """(section, offset of <name> in it); checks the object holds nothing else allocated."""
    t = subprocess.run([objdump, '-t', obj], capture_output=True, text=True, check=True).stdout
    sec = off = None
    for line in t.splitlines():
        m = re.match(r'^([0-9a-f]+) (.{7}) (\S+)\s+[0-9a-f]+ (\S+)$', line)
        if m and m.group(4) == name and 'g' in m.group(2):
            sec, off = m.group(3), int(m.group(1), 16)
    if sec is None:
        sys.exit('%s: no global symbol %s' % (obj, name))
    h = subprocess.run([objdump, '-h', obj], capture_output=True, text=True, check=True).stdout
    secs = re.findall(r'^\s*\d+ (\S+)\s+([0-9a-f]+) .*\n\s+(.*)$', h, re.M)
    for s, size, flags in secs:
        if s == sec and 'CODE' not in flags:
            sys.exit('%s: %s is in %s, which is not a code section' % (obj, name, sec))
        if s != sec and int(size, 16) and 'ALLOC' in flags:
            sys.exit('%s: extra allocated section %s (only %s is linked)' % (obj, s, sec))
    return sec, off


def place_prefix_data(tu, elf, sec, syms):
    """Fallback for a linked PREFIX whose data section is too short to be unique in the game data
    (battle_02e3b4: only the 9-byte "Alua" literal, found 3 times): SHC emits a file's literals in
    source order, so the prefix's section is the start of the whole TU file's section. Compile the
    whole file, place its section of the same name, and use that address if the prefix bytes are
    its start. None when the whole file does not compile or does not place either."""
    import tempfile
    path = os.path.join('src', tu['module'], tu['tu'] + '.c')
    try:
        with tempfile.TemporaryDirectory() as wd:
            whole, _, _ = T.compile_text(open(path, encoding='latin-1').read(), wd, 'whole')
    except (OSError, T.CompileError):
        return None
    mine = elf.data(sec)
    for i, s in whole.data_sections():
        if s['name'] == sec['name'] and whole.data(s)[:len(mine)] == mine:
            return T.place_data(whole, i, s, syms)
    return None


def tu_lines(tu, obj, part, syms, cdefined):
    """Linker script lines for one linked TU object."""
    elf = T.Elf(obj)
    got = [n for o, n in elf.functions()]
    if got != part:
        sys.exit('%s: defines %s, expected %s' % (obj, got, part))
    start = tu['start']
    end = syms.extent(part[-1])[1] if part[-1] != tu['functions'][-1] else tu['end']
    sec = '.text.tu_' + tu['tu']
    # the last function of a whole TU may end 2 bytes short: the original has linker padding
    # (0x0000) up to the next 4-aligned object, which the gap fill reproduces
    endx = 'ALIGN(ADDR(%s) + SIZEOF(%s), 4)' % (sec, sec) if part[-1] == tu['functions'][-1] \
        else 'ADDR(%s) + SIZEOF(%s)' % (sec, sec)
    L = ['    %s 0x%08X : { %s(.text) }' % (sec, start, obj),
         '    ASSERT(%s == 0x%08X, "TU %s: C code does not end at 0x%08X")' % (endx, end, tu['tu'], end)]
    for f in part:
        L.append('    ASSERT(_%s == 0x%08X, "%s is not at its original address")' % (f, syms.addr[f], f))
        L.append('    %s = _%s;' % (f, f))
    for i, s in elf.data_sections():
        if s['type'] == 8:
            sys.exit('%s: %s has %d bytes of %s: define globals in asm (use extern), not in the TU file'
                     % (obj, tu['tu'], s['size'], s['name']))
        a = T.place_data(elf, i, s, syms)
        if a is None and part[-1] != tu['functions'][-1]:
            a = place_prefix_data(tu, elf, s, syms)
        if a is None:
            sys.exit('%s: the bytes of its %s section (%d) are not found exactly once in the game data'
                     % (obj, s['name'], s['size']))
        dsec = '%s.tu_%s' % (s['name'], tu['tu'])
        L.append('    %s 0x%08X : { %s(%s) }' % (dsec, a, obj, s['name']))
    for u in elf.undefined():
        if not u.startswith('_') or u[1:] in cdefined:
            continue
        x = u[1:]
        if x not in syms.addr:
            sys.exit('%s: undefined symbol %s (no %s in symbols.txt)' % (obj, u, x))
        L.append('    %s = %s;' % (u, syms.primary[x]))
    return L


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('mode', choices=('mk', 'ld', 'verify'))
    ap.add_argument('out')
    ap.add_argument('--tsv', default='asm/game_functions.tsv')
    ap.add_argument('--cfuncs', default='config/c_functions.txt')
    ap.add_argument('--objdump', default='sh-elf-objdump')
    ap.add_argument('--manifest', default='build/game_link.json')
    a = ap.parse_args()
    if a.mode == 'verify':
        return verify(a.out, a.manifest)
    funcs = read_tsv(a.tsv)
    cset = read_cfuncs(a.cfuncs, funcs)
    lmap = linked(funcs)
    imap = islands_map()
    libmap = lib_map(funcs)
    clash = sorted(f for f in libmap if f in lmap or f in imap or f in cset)
    if clash:
        sys.exit('%s: functions also linked from C / hand asm: %s' % (crtlib.CONF, ' '.join(clash)))
    L = []
    if a.mode == 'mk':
        L.append('# generated by tools/objects.py -- do not edit')
        objs = []
        for n, m, s, e, o in funcs:
            obs = [obj_of(n, m, cset, lmap, libmap)]
            if n in imap:       # islands: the TU object + every asm object (ld links what it needs)
                obs = [T.object_path(imap[n]), obj_of(n, m, cset, {})]
            for ob in obs:
                if ob not in objs:
                    objs.append(ob)
        L.append('GAME_OBJS := \\')
        L += ['\t%s \\' % ob for ob in objs]
        L.append('')
        tuobjs = sorted({v[1] for v in lmap.values()} | {T.object_path(t) for t in imap.values()})
        L.append('GAME_TU_OBJS := %s' % ' '.join(tuobjs))
        L.append('GAME_ASM_OBJS := $(filter build/asm/%,$(GAME_OBJS))')
        L.append('GAME_SRC_OBJS := $(filter-out $(GAME_TU_OBJS),$(filter build/src/%,$(GAME_OBJS)))')
        # SHC runtime members (tools/crtlib.py extract: sh4nlfzn.lib -> elfcnv), one stamp for all
        libobjs = sorted({crtlib.object_path(x) for x in libmap.values()})
        stamp = os.path.join(crtlib.OUT, 'members.stamp')
        L.append('GAME_LIB_OBJS := %s' % ' '.join(libobjs))
        if libobjs:
            L.append('$(GAME_LIB_OBJS): %s ;' % stamp)
            L.append('%s: %s tools/crtlib.py' % (stamp, crtlib.CONF))
            L.append('\t$(PY) tools/crtlib.py extract')
        for ob in tuobjs:
            L.append('%s: %s $(wildcard include/*.h) tools/tu.py tools/islands.py tools/match.py symbols.txt'
                     % (ob, ob.replace('build/', '', 1)[:-2] + '.c'))
        # objdiff (make objdiff): per TU, target = the asm objects of its functions (ld -r),
        # base = the whole TU file compiled with its stubs (when the file exists)
        tus = T.TUs()
        L.append('OBJDIFF_OBJS :=')
        for tu in tus.rows:
            mod = {f[0]: f[1] for f in funcs}
            tgt = 'build/objdiff/tu/%s.target.o' % tu['tu']
            L.append('OBJDIFF_OBJS += %s' % tgt)
            L.append('%s: %s' % (tgt, ' '.join('build/asm/%s/%s.o' % (mod[f], f) for f in tu['functions'])))
            src = 'src/%s/%s.c' % (tu['module'], tu['tu'])
            if os.path.exists(src):
                L.append('OBJDIFF_OBJS += build/objdiff/tu/%s.base.o' % tu['tu'])
                L.append('build/objdiff/tu/%s.base.o: %s $(wildcard include/*.h)' % (tu['tu'], src))
        for n, m, s, e, o in funcs:
            if n in cset and n not in lmap:
                src = src_of(n, m)
                if src is None:
                    sys.exit('%s is in %s but src/%s/%s.s does not exist' % (n, a.cfuncs, m, n))
                L.append('build/src/%s/%s.o: %s' % (m, n, src))
    else:
        syms = T.Symbols()
        cdefined = set(lmap)
        mans = {}
        for tu in {t['tu']: t for t in imap.values()}.values():
            mans[tu['tu']] = load_manifest(tu)
            cdefined |= set(mans[tu['tu']]['c_functions'])
        libdefs = lib_globals(set(libmap.values()))   # prefixed: no clash with C/asm names
        L.append('/* generated by tools/objects.py -- game code placement: asm functions + linked TUs */')
        done, used = set(), []
        cfuncs, tumode = [], {}
        fstart = {s: n for n, m, s, e, o in funcs}
        libranges, libfuncs, assigned = {}, [], set()
        for n, m, s, e, o in funcs:
            if n in libmap:
                mem = libmap[n]
                obj = crtlib.object_path(mem)
                if obj not in done:
                    done.add(obj); used.append(obj)
                    ll, libranges[mem] = lib_lines(mem, syms, fstart, libdefs, assigned)
                    L += ll
                libfuncs.append([n, mem])
                continue
            if n in lmap:
                tu, obj, part = lmap[n]
                if obj not in done:
                    done.add(obj); used.append(obj)
                    L += tu_lines(tu, obj, part, syms, cdefined)
                    tumode[tu['tu']] = 'whole' if len(part) == len(tu['functions']) else 'prefix'
                cfuncs.append([n, tu['tu']])
                continue
            if n in imap:
                tu = imap[n]
                man = mans[tu['tu']]
                obj = T.object_path(tu)
                if obj not in done:
                    done.add(obj)
                    if man['runs']:
                        used.append(obj)
                    L += islands_lines(tu, man, syms, cdefined)
                    tumode[tu['tu']] = 'whole' if len(man['c_functions']) == len(tu['functions']) else 'islands'
                run = next((r for r in man['runs'] if r['functions'][0] == n), None)
                if run:
                    L += run_lines(tu, run, syms)
                if n in man['c_functions']:
                    cfuncs.append([n, tu['tu']])
                    continue
            obj = obj_of(n, m, cset, lmap)     # islands: the asm object (or hand-asm slot)
            if obj not in used:
                used.append(obj)
            if n in cset:
                sec, o = symoff_from_object(a.objdump, obj, n)
            else:
                sec = '.text.' + n
            L.append('    .text.%s 0x%08X : { %s(%s) }' % (n, s - o, obj, sec))
            L.append('    ASSERT(ADDR(.text.%s) + SIZEOF(.text.%s) <= 0x%08X, "%s overruns its slot")' % (n, n, e, n))
    os.makedirs(os.path.dirname(a.out) or '.', exist_ok=True)
    with open(a.out, 'w') as fh:
        fh.write('\n'.join(L) + '\n')
    if a.mode == 'ld':
        d = os.path.dirname(a.out) or '.'
        with open(os.path.join(d, 'game_link.rsp'), 'w') as fh:
            fh.write('\n'.join(used) + '\n')
        with open(os.path.join(d, 'game_link.json'), 'w') as fh:
            json.dump({'tus': tumode, 'c_functions': cfuncs, 'lib_members': libranges,
                       'lib_functions': libfuncs}, fh, indent=0)


if __name__ == '__main__':
    main()
