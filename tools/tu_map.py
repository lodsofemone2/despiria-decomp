#!/usr/bin/env python3
"""Derive the translation-unit (source file) map of the game code: config/tu.csv + config/tu_joins.csv.

Inputs : asm/game_functions.tsv, asm/game_text.cls (both from tools/split.py), the base ROM,
         config/lib_symbols.csv (SDK object of each crt runtime function),
         config/tu.csv (only to keep the names of TUs whose start address is unchanged)
Outputs: config/tu.csv        one row per TU: name, module, start, end, size, function list,
                              the evidence for its head and its confidence
         config/tu_joins.csv  one row per pair of adjacent functions: verdict (same file /
                              file boundary), confidence, the evidence behind it, and `cut`:
                              ok when no pool load or bsr/branch goes from the left part into
                              the right part, i.e. a C file holding the TU only up to `left`
                              compiles to the original bytes (TU-prefix linking, docs/WORKFLOW.md)

Evidence (docs/compiler.md, SHC 5.1 at -optimize=0), per pair of adjacent functions F|G:
  same file, high:
    pool    an instruction loads a literal (mov.l/mov.w/mova @(disp,PC)) that lies in another
            function: SHC shares and lazily dumps pools only inside one file. Every function
            between loader and pool is in that file too.
    bsr     bsr/bra/bt/bf into another function: SHC calls a function of the same file with bsr
            (when in range), so caller, callee and everything between share a file.
    align2  G starts at 2 mod 4: an SHC object's code section is 4-aligned, so G is no file head.
    sdkobj  crt only: both functions come from the same object of the SDK runtime library.
  file boundary, high:
    pad     F ends with a 0x0000 halfword after its last instruction, pool word or (dead)
            rts/nop epilogue, and G is 4-aligned: linker
            padding between two objects (SHC never aligns a function inside a file).
    jsr     F calls G (or G calls F) through a pool word + jsr although G is within bsr range
            (< JSR_RANGE bytes): SHC would have used bsr inside one file (tested, see
            docs/WORKFLOW.md); two different files.
    sdkobj  crt only: different SDK runtime objects.
    nonshc  F or G starts with nop: not an SHC function (SHC code starts with its prologue),
            e.g. the SDK startup stub at 0x8C010000; it is an object of its own.
  file boundary, medium:
    module  first function of a module run (module split from the analysis, config/functions.csv)
    jsr-span a jsr call within bsr range between two NON-adjacent functions proves a boundary
            somewhere between them; it is placed at the last 4-aligned candidate join without
            same-file evidence (interval stabbing), so its position is a guess.
  either, high:
    match   config/tu_overrides.csv: settled by compiling (e.g. a function that only matches as
            the first function of its file starts a TU); the evidence column says how
    match   two experimental forms, both rows of config/tu_overrides.csv with the experiment:
            * head only matches as a file head (fresh register state) or after its real
              predecessor's C -> boundary / same (e.g. encounter_pick, popup_text_set_def);
            * pool placement: compiled together, F's final literal pool is deferred into G
              (SHC dumps a pending pool at a later dump point of the same file), so a pool that
              the ROM has right after F means F ends a file (e.g. sound_set_stereo | main).
  same file, low:
    default no evidence either way: the function is assumed to continue its neighbour's file.
  hint only (shown in the evidence column, no verdict):
    endpool F's last literal pool sits right after F's code (or dead epilogue), is used only by
            F, and G has an rts with more of G's code after it (a dump point SHC could defer F's
            pool to). Compiled together SHC sometimes defers such a pool into G (the second
            match form above), but on the ROM the pattern is as common inside files as at file
            ends (2026-11-15: of the 356 joins it marks, 19 have high boundary evidence and 211 high
            same-file evidence), so it only says where an experiment is worth running.

  python3 tools/tu_map.py [--quiet]
"""
import bisect, collections, csv, os, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = 0x8C010000
JSR_RANGE = 3072      # a bsr reaches +-4096 bytes; stay well inside it (SHC estimates sizes)
RANK = {'high': 3, 'medium': 2, 'low': 1}


def load():
    funcs = []
    for line in open(os.path.join(ROOT, 'asm', 'game_functions.tsv')):
        if line.startswith('#') or not line.strip():
            continue
        n, m, s, e, _ = line.rstrip('\n').split('\t')
        funcs.append((n, m, int(s, 16), int(e, 16)))
    cls = open(os.path.join(ROOT, 'asm', 'game_text.cls')).read().strip()
    rom = open(os.environ.get('BASEROM') or os.path.join(ROOT, 'baserom', '1ST_READ.BIN'), 'rb').read()
    sdkobj = {}
    p = os.path.join(ROOT, 'config', 'lib_symbols.csv')
    if os.path.exists(p):
        for r in csv.DictReader(open(p)):
            if '/' not in r['match_kind'] and r['object'] not in ('', '-'):
                sdkobj.setdefault(int(r['address'], 16), r['library'].split('|')[0] + ':' + r['object'])
    return funcs, cls, rom, sdkobj


def main():
    quiet = '--quiet' in sys.argv
    funcs, cls, rom, sdkobj = load()
    starts = [f[2] for f in funcs]
    idx_of = {s: i for i, s in enumerate(starts)}
    end_all = funcs[-1][3]
    u16 = lambda a: struct.unpack_from('<H', rom, a - BASE)[0]
    u32 = lambda a: struct.unpack_from('<I', rom, a - BASE)[0]
    c = lambda a: cls[(a - BASE) // 2] if BASE <= a < end_all else '?'

    def owner(a):
        if not BASE <= a < end_all:
            return None
        return bisect.bisect_right(starts, a) - 1

    nj = len(funcs) - 1                 # join j sits between funcs[j] and funcs[j+1]
    same = [collections.Counter() for _ in range(nj)]
    diff = [collections.Counter() for _ in range(nj)]
    example = [dict() for _ in range(nj)]
    spans = []                          # (i, k): some boundary between funcs[i] and funcs[k]

    forward = [0] * nj                  # links from funcs[<=j] into funcs[>j]: no C prefix cut at j

    def link(i, k, kind, ex):
        lo, hi = min(i, k), max(i, k)
        if k > i:
            for j in range(i, k):
                forward[j] += 1
        for j in range(lo, hi):
            same[j][kind if hi - lo == 1 else kind + '-span'] += 1
            example[j].setdefault(kind, ex)

    for i, (n, m, s, e) in enumerate(funcs):
        for a in range(s, e, 2):
            if c(a) != 'i':
                continue
            op = u16(a)
            top = op >> 12
            tgt = None
            if top == 0xD or op >> 8 == 0xC7:
                tgt = (a & ~3) + 4 + (op & 0xFF) * 4
            elif top == 0x9:
                tgt = a + 4 + (op & 0xFF) * 2
            if tgt is not None:
                k = owner(tgt)
                if k is not None and k != i:
                    link(i, k, 'pool', '%s>%s' % (n, funcs[k][0]))
                # call through the pool: mov.l @(pool),Rn ... jsr @Rn
                if top == 0xD and k is not None:
                    v = u32(tgt)
                    g = idx_of.get(v)
                    rn = (op >> 8) & 15
                    if g is not None and g != i:
                        for b in range(a + 2, min(e, a + 34), 2):
                            ob = u16(b)
                            if ob == (0x400B | rn << 8):
                                if abs(funcs[g][2] - b) < JSR_RANGE:
                                    spans.append((min(i, g), max(i, g), '%s>%s' % (n, funcs[g][0])))
                                break
                            if c(b) != 'i' or ob >> 12 == 0xD and (ob >> 8) & 15 == rn or ob in (0x000B,) \
                                    or ob >> 12 in (0xA, 0xB):
                                break
                continue
            if top in (0xA, 0xB):
                d = ((op & 0xFFF) ^ 0x800) - 0x800
                tgt = a + 4 + 2 * d
            elif op >> 8 in (0x89, 0x8B, 0x8D, 0x8F):
                d = ((op & 0xFF) ^ 0x80) - 0x80
                tgt = a + 4 + 2 * d
            if tgt is not None:
                k = owner(tgt)
                if k is not None and k != i:
                    link(i, k, 'bsr', '%s>%s' % (n, funcs[k][0]))

    # endpool hint: per function, the tail after its last instruction and who loads from it
    loads = collections.defaultdict(set)
    for i, (n, m, s, e) in enumerate(funcs):
        for a in range(s, e, 2):
            if c(a) == 'i':
                op = u16(a)
                if op >> 12 == 0xD or op >> 8 == 0xC7:
                    t = (a & ~3) + 4 + (op & 0xFF) * 4
                    loads[t].add(i); loads[t + 2].add(i)
                elif op >> 12 == 0x9:
                    loads[a + 4 + (op & 0xFF) * 2].add(i)

    def end_pool(i):
        n, m, s, e = funcs[i]
        a = e - 2
        while a >= s and c(a) != 'i':
            a -= 2
        tail = [x for x in range(a + 2, e, 2)]
        pw = [x for x in tail if c(x) in 'lLw']
        if not pw or any(loads[x] - {i} for x in pw):
            return False
        # nothing but pool words, 0x0000 padding and a dead epilogue in the tail
        return all(c(x) in 'lLw' or c(x) == 'u' for x in tail)

    def dump_point(i):
        n, m, s, e = funcs[i]
        for a in range(s, e - 4, 2):
            if c(a) == 'i' and u16(a) == 0x000B and any(
                    c(x) == 'i' or c(x) == 'u' and u16(x) == 0x000B for x in range(a + 4, e, 2)):
                return True
        return False
    hint = [collections.Counter() for _ in range(nj)]
    for j in range(nj):
        if end_pool(j) and dump_point(j + 1):
            hint[j]['endpool'] += 1

    for j in range(nj):
        n, m, s, e = funcs[j]
        n2, m2, s2, e2 = funcs[j + 1]
        if s2 & 2:
            same[j]['align2'] += 1
        elif c(e - 2) == 'u' and u16(e - 2) == 0 and (c(e - 4) in ('i', 'L', 'w') or
                                                       u16(e - 4) == 0x0009 and u16(e - 6) == 0x000B):
            diff[j]['pad'] += 1
        if m == m2 == 'crt' and s in sdkobj and s2 in sdkobj:
            (same if sdkobj[s] == sdkobj[s2] else diff)[j]['sdkobj'] += 1
            example[j].setdefault('sdkobj', '%s|%s' % (sdkobj[s], sdkobj[s2]))
        if m != m2:
            diff[j]['module'] += 1
        if u16(s) == 0x0009 or u16(s2) == 0x0009:
            diff[j]['nonshc'] += 1
    for i, k, ex in spans:
        if k == i + 1:
            diff[i]['jsr'] += 1
            example[i].setdefault('jsr', ex)

    # verdicts
    verdict, conf, note = [None] * nj, [None] * nj, [''] * nj
    conflicts = []
    for j in range(nj):
        hs = sum(v for k, v in same[j].items() if k != 'sdkobj' or funcs[j][1] == 'crt')
        hd_strong = diff[j]['pad'] + diff[j]['jsr'] + diff[j]['sdkobj'] + diff[j]['nonshc']
        if hs and (hd_strong or diff[j]['module']):
            conflicts.append(j)
        if hs and not hd_strong:
            verdict[j], conf[j] = 'same', 'high'
            if diff[j]['module']:
                note[j] = 'same-file evidence across a module change'
        elif hd_strong and not hs:
            verdict[j], conf[j] = 'boundary', 'high'
        elif hd_strong and hs:
            # physical same-file links (pool/bsr/align) beat a jsr guess; pad/sdkobj beat nothing
            verdict[j], conf[j] = 'same', 'low'
            note[j] = 'conflict: same-file and boundary evidence'
        elif diff[j]['module']:
            verdict[j], conf[j] = 'boundary', 'medium'
        else:
            verdict[j], conf[j] = 'same', 'low'
    # experimental evidence (config/tu_overrides.csv): joins settled by compiling, e.g. a function
    # that matches only as the first function of a file (fresh SHC register state) is a TU head
    p = os.path.join(ROOT, 'config', 'tu_overrides.csv')
    if os.path.exists(p):
        at = {f[0]: i for i, f in enumerate(funcs)}
        for r in csv.DictReader(l for l in open(p) if not l.startswith('#')):
            k = at.get(r['function'])
            if k is None or k == 0:
                sys.exit('%s: %s is not a game function after the first' % (p, r['function']))
            j = k - 1
            verdict[j], conf[j] = r['verdict'], (r.get('confidence') or 'high').strip()
            (diff if r['verdict'] == 'boundary' else same)[j]['match'] += 1
            example[j]['match'] = r['evidence'].replace(' ', '_')
    # non-adjacent jsr calls: some boundary must lie between caller and callee
    unplaced = 0
    for i, k, ex in sorted(spans, key=lambda t: (t[1], t[0])):
        if k == i + 1 or any(verdict[j] == 'boundary' for j in range(i, k)):
            continue
        cand = [j for j in range(i, k) if conf[j] == 'low' and not funcs[j + 1][2] & 2
                and not same[j]]
        if not cand:
            unplaced += 1
            continue
        j = cand[-1]
        verdict[j], conf[j] = 'boundary', 'medium'
        diff[j]['jsr-span'] += 1
        example[j].setdefault('jsr-span', ex)

    # TUs
    old = {}
    p = os.path.join(ROOT, 'config', 'tu.csv')
    if os.path.exists(p):
        for r in csv.DictReader(l for l in open(p) if not l.startswith('#')):
            old[int(r['start'], 16)] = r['tu']
    tus = []
    cur = [0]
    for j in range(nj):
        if verdict[j] == 'boundary':
            tus.append(cur); cur = []
        cur.append(j + 1)
    tus.append(cur)

    def ev(j):
        parts = ['%s:%d' % kv for kv in sorted((same[j] + diff[j] + hint[j]).items())]
        exs = ' '.join('%s=%s' % kv for kv in sorted(example[j].items()))
        return ' '.join(parts) + ((' (' + exs + ')') if exs else '')

    rows = []
    used = set()
    for t in tus:
        f0, f1 = funcs[t[0]], funcs[t[-1]]
        name = old.get(f0[2]) or f0[0]
        if name in used:
            name = '%s_%06x' % (name, f0[2] & 0xFFFFFF)
        used.add(name)
        head = t[0] - 1
        joins = [conf[j] for j in range(t[0], t[-1])]
        head_c = conf[head] if head >= 0 else 'high'
        tail_c = conf[t[-1]] if t[-1] < nj else 'high'
        tc = min([head_c, tail_c] + joins, key=lambda x: RANK[x])
        rows.append(dict(tu=name, module=f0[1], start='0x%08X' % f0[2], end='0x%08X' % f1[3],
                         size=f1[3] - f0[2], nfuncs=len(t), confidence=tc,
                         head_evidence=ev(head) if head >= 0 else 'start of game code',
                         low_joins=sum(1 for x in joins if x == 'low'),
                         functions=' '.join(funcs[i][0] for i in t)))
    cols = ['tu', 'module', 'start', 'end', 'size', 'nfuncs', 'confidence', 'low_joins', 'head_evidence', 'functions']
    with open(p, 'w', newline='') as fh:
        fh.write('# generated by tools/tu_map.py -- translation units of the game code, see its docstring\n')
        w = csv.DictWriter(fh, cols)
        w.writeheader()
        w.writerows(rows)
    with open(os.path.join(ROOT, 'config', 'tu_joins.csv'), 'w', newline='') as fh:
        fh.write('# generated by tools/tu_map.py -- one row per pair of adjacent game functions\n')
        w = csv.writer(fh)
        w.writerow(['left', 'right', 'at', 'verdict', 'confidence', 'cut', 'evidence', 'note'])
        for j in range(nj):
            w.writerow([funcs[j][0], funcs[j + 1][0], '0x%08X' % funcs[j + 1][2], verdict[j], conf[j],
                        'no' if forward[j] else 'ok', ev(j), note[j]])

    if not quiet:
        sizes = sorted(r['size'] for r in rows)
        nf = sorted(r['nfuncs'] for r in rows)
        q = lambda v, f: v[min(len(v) - 1, int(f * len(v)))]
        print('%d TUs in %d modules (%d functions, %d joins)' % (len(rows), len({r['module'] for r in rows}), len(funcs), nj))
        print('TU confidence: %s' % dict(collections.Counter(r['confidence'] for r in rows)))
        print('join verdicts: %s' % dict(collections.Counter('%s/%s' % vc for vc in zip(verdict, conf))))
        print('size bytes: min %d  p25 %d  median %d  p75 %d  p90 %d  max %d' %
              (sizes[0], q(sizes, .25), q(sizes, .5), q(sizes, .75), q(sizes, .9), sizes[-1]))
        print('functions per TU: 1:%d  2-3:%d  4-7:%d  8-15:%d  16+:%d  (max %d)' % (
            sum(1 for x in nf if x == 1), sum(1 for x in nf if 2 <= x <= 3), sum(1 for x in nf if 4 <= x <= 7),
            sum(1 for x in nf if 8 <= x <= 15), sum(1 for x in nf if x >= 16), nf[-1]))
        print('conflicting joins: %d; jsr spans without a candidate join: %d' % (len(conflicts), unplaced))
        hv = collections.Counter('%s/%s' % (verdict[j], conf[j]) for j in range(nj) if hint[j])
        print('endpool hints (no verdict): %d joins, by verdict %s' % (sum(hv.values()), dict(hv)))
        mk = collections.Counter(r['verdict'] for r in csv.DictReader(
            l for l in open(os.path.join(ROOT, 'config', 'tu_overrides.csv')) if not l.startswith('#'))) \
            if os.path.exists(os.path.join(ROOT, 'config', 'tu_overrides.csv')) else {}
        print('experiments (tu_overrides.csv): %s' % dict(mk))
        for j in conflicts[:12]:
            print('  %s | %s: %s' % (funcs[j][0], funcs[j + 1][0], ev(j)))


if __name__ == '__main__':
    main()
