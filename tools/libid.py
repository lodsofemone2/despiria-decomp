#!/usr/bin/env python3
"""Identify Katana SDK library code/data in deSPIRIA's 1ST_READ.BIN by signature matching.

Input : the Katana SDK directory (the one holding Lib/ and Include/), the base ROM,
        symbols.txt (function boundaries incl. split.py's extra func_ entries).
Output: config/lib_symbols.csv   address,name,size,library,object,match_kind
        build/libid_report.json  numbers + evidence used for docs/library.md
        (with --spotcheck N: disassembles N random identifications on both sides)

SDK objects are read from Lib/Mwerks/*.elf.lib and Lib/Mwerks/*.obj.elf (ELF conversions of the
Hitachi SYSROF libraries; --check-hitachi compares their code bytes against the Hitachi .lib files).
Every relocation in these objects is R_SH_DIR32, so a pattern is the section's bytes with every
relocated 32-bit word masked.

Matching, in order:
  1. whole section: a masked match of an entire SDK section (all functions incl. statics, pools)
     at section alignment anywhere in the code (code sections) or data (data sections) regions.
  2. per function: a "piece" = a global symbol up to the next global symbol of the section
     (statics and literal pools ride along), matched at a function start from symbols.txt.
  Ambiguous hits (one piece -> several addresses, or several different pieces -> one address)
  are resolved by neighbourhood: a section's pieces are contiguous, so a candidate is accepted
  when it puts the section at the same base as an already accepted piece of that section.
  3. relocation inference: every relocated word of an accepted match holds the linked address of
     its target symbol (+ addend). Section symbols place whole sections; global symbols place
     functions/data that did not match by bytes. Contradictions are counted.

match_kind:
  exact                  masked match, unique, and every relocated word that could be checked
                         against another placement agrees (and none disagree)
  masked                 masked match, unique, relocated words unchecked or some disagree
  neighbourhood-inferred match was ambiguous and was resolved by the section base of its
                         neighbours, or bytes differ but the section base places it
  reloc-inferred         address taken from a relocated word in matched code (no byte match)
"""
import argparse, bisect, collections, csv, json, os, random, re, struct, subprocess, sys, tempfile

BASE = 0x8C010000
GAME_CODE = (0x8C010000, 0x8C078468)
GAME_DATA = (0x8C078468, 0x8C0C4A00)
LIB_CODE = (0x8C0C4A00, 0x8C165BB8)
LIB_DATA = (0x8C165BB8, 0x8C1725E0)
LIB_CODE2 = (0x8C1725E0, 0x8C17A5E4)
CODE_RANGES = [GAME_CODE, LIB_CODE, LIB_CODE2]
DATA_RANGES = [GAME_DATA, LIB_DATA]
KEEP_MARK = '<!-- hand-written below this line: kept by tools/libid.py --doc -->'
MIN_UNIQUE = 8          # pieces shorter than this are only accepted through neighbourhood
MAX_HITS = 4000
CROSS = os.path.expanduser('~/.local/opt/sh-elf/bin/sh-elf-')


# ---------------------------------------------------------------- ELF / ar
def parse_ar(blob):
    assert blob[:8] == b'!<arch>\n'
    pos, longnames, out = 8, b'', []
    while pos + 60 <= len(blob):
        hdr = blob[pos:pos + 60]
        name = hdr[:16].decode('latin1').rstrip()
        size = int(hdr[48:58])
        data = blob[pos + 60:pos + 60 + size]
        pos += 60 + size + (size & 1)
        if name == '//':
            longnames = data
            continue
        if name in ('/', '/SYM64/'):
            continue
        if name.startswith('/') and name[1:].isdigit():
            off = int(name[1:])
            name = longnames[off:longnames.index(b'\n', off)].decode('latin1')
        out.append((name.rstrip('/'), data))
    return out


def parse_elf(data):
    if data[:4] != b'\x7fELF':
        return None
    shoff, = struct.unpack_from('<I', data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', data, 0x2E)
    shdrs = [struct.unpack_from('<10I', data, shoff + i * shentsize) for i in range(shnum)]
    strtab = lambda off, s: data[s[4] + off:data.index(b'\0', s[4] + off)].decode('latin1')
    names = [strtab(h[0], shdrs[shstrndx]) for h in shdrs]
    secs, syms, rel = {}, [], collections.defaultdict(list)
    for i, h in enumerate(shdrs):
        name, typ, flags, addr, off, size, link, info, align, entsize = h
        if typ == 1 and (flags & 2) and size:          # PROGBITS, ALLOC
            secs[i] = dict(name=names[i], data=data[off:off + size], size=size, exec=bool(flags & 4),
                           align=max(align, 1), nobits=False)
        elif typ == 8 and (flags & 2) and size:        # NOBITS
            secs[i] = dict(name=names[i], data=None, size=size, exec=False, align=max(align, 1), nobits=True)
        elif typ == 2:
            st = shdrs[link]
            for k in range(size // 16):
                n, val, sz, inf, oth, ndx = struct.unpack_from('<IIIBBH', data, off + 16 * k)
                syms.append(dict(name=strtab(n, st), value=val, size=sz, bind=inf >> 4, type=inf & 15, shndx=ndx))
        elif typ == 4:
            for k in range(size // 12):
                ro, ri, add = struct.unpack_from('<IIi', data, off + 12 * k)
                rel[info].append((ro, ri >> 8, ri & 0xff, add))
    for i, s in secs.items():
        s['relocs'] = sorted(rel.get(i, []))
    return dict(secs=secs, syms=syms)


def load_sdk(sdk):
    mw = os.path.join(sdk, 'Lib', 'Mwerks')
    objs = []
    for fn in sorted(os.listdir(mw)):
        p = os.path.join(mw, fn)
        if fn.endswith('.elf.lib'):
            lib = fn[:-8].lower()
            members = parse_ar(open(p, 'rb').read())
        elif fn.endswith('.obj.elf'):
            lib = 'obj'
            members = [(fn[:-4], open(p, 'rb').read())]
        else:
            continue
        for name, data in members:
            e = parse_elf(data)
            if e is None:
                continue
            e['lib'], e['obj'] = lib, re.sub(r'\.o$', '', name)
            objs.append(e)
    return objs


# ---------------------------------------------------------------- patterns
def mask_of(sec):
    m = bytearray(sec['size'])
    for ro, _, _, _ in sec['relocs']:
        m[ro:ro + 4] = b'\1\1\1\1'
    return bytes(m)


def anchor(data, mask, lo, hi):
    """longest unmasked run inside [lo,hi) -> (off, len)"""
    best, cur, start = (lo, 0), 0, lo
    for i in range(lo, hi):
        if mask[i]:
            cur = 0
            start = i + 1
        else:
            cur += 1
            if cur > best[1]:
                best = (start, cur)
    return best


def find_all(img, data, mask, lo, hi, align, ranges, starts=None):
    """masked matches of data[lo:hi] in img; returns image addresses"""
    n = hi - lo
    aoff, alen = anchor(data, mask, lo, hi)
    if alen < 2:
        return None
    alen = min(alen, 64)
    needle = data[aoff:aoff + alen]
    rel = aoff - lo
    seg = data[lo:hi]
    mseg = mask[lo:hi]
    unmasked = [(i, j) for i, j in runs(mseg)]
    out = []
    for rs, re_ in ranges:
        a, b = rs - BASE, re_ - BASE
        p = img.find(needle, a + rel, b)
        while p >= 0:
            st = p - rel
            addr = st + BASE
            if st >= a and st + n <= b and addr % align == 0 and (starts is None or addr in starts):
                if all(img[st + i:st + j] == seg[i:j] for i, j in unmasked):
                    out.append(addr)
                    if len(out) > MAX_HITS:
                        return out
            p = img.find(needle, p + 1, b)
    return out


def runs(mask):
    i, n, out = 0, len(mask), []
    while i < n:
        if mask[i]:
            i += 1
            continue
        j = i
        while j < n and not mask[j]:
            j += 1
        out.append((i, j))
        i = j
    return out


# ---------------------------------------------------------------- main analysis
def analyse(sdk, rom, root):
    img = open(rom, 'rb').read()
    objs = load_sdk(sdk)
    # game symbols
    gsyms, fstarts = {}, set()
    for line in open(os.path.join(root, 'symbols.txt')):
        if line.startswith('#') or not line.strip():
            continue
        f = line.split()
        a = int(f[0], 16)
        gsyms.setdefault(a, (f[1], f[2]))
        if f[2] == 'func':
            fstarts.add(a)
    fsorted = sorted(fstarts)

    # sections & pieces
    S = []          # section records
    for oi, o in enumerate(objs):
        for si, s in o['secs'].items():
            gl = sorted([(y['value'], y['name']) for y in o['syms']
                         if y['shndx'] == si and y['bind'] in (1, 2) and y['name']], key=lambda t: (t[0], t[1]))
            rec = dict(oi=oi, si=si, lib=o['lib'], obj=o['obj'], name=s['name'], size=s['size'],
                       exec=s['exec'], align=s['align'], nobits=s['nobits'], data=s['data'],
                       relocs=s['relocs'], syms=gl)
            if not s['nobits']:
                rec['mask'] = mask_of(s)
            S.append(rec)
    secidx = {(r['oi'], r['si']): k for k, r in enumerate(S)}

    # 1. whole-section matches (dedupe identical patterns)
    cache = {}
    for r in S:
        if r['nobits'] or r['size'] < 4:
            r['whole'] = []
            continue
        key = (r['data'], r['mask'], r['align'], r['exec'])
        if key not in cache:
            if r['exec']:
                h = find_all(img, r['data'], r['mask'], 0, r['size'], min(r['align'], 4), CODE_RANGES)
            else:
                # data: only sections with enough non-zero unmasked content
                nz = sum(1 for b, m in zip(r['data'], r['mask']) if b and not m)
                h = find_all(img, r['data'], r['mask'], 0, r['size'], min(r['align'], 4), DATA_RANGES) if nz >= 8 else None
            cache[key] = h
        r['whole'] = cache[key] or []

    # 2. pieces of code sections
    P = []
    for k, r in enumerate(S):
        if not r['exec'] or r['nobits']:
            continue
        offs = sorted(set(v for v, _ in r['syms']))
        for i, v in enumerate(offs):
            end = offs[i + 1] if i + 1 < len(offs) else r['size']
            if end <= v:
                continue
            names = [n for vv, n in r['syms'] if vv == v]
            P.append(dict(sec=k, off=v, end=end, names=names))
    pcache = {}
    for p in P:
        r = S[p['sec']]
        key = (r['data'][p['off']:p['end']], r['mask'][p['off']:p['end']])
        if key not in pcache:
            pcache[key] = find_all(img, r['data'], r['mask'], p['off'], p['end'], 2, CODE_RANGES, fstarts) or []
        p['hits'] = pcache[key]

    # ---- section base assignment
    # candidates: section k at base b (from whole matches and piece hits)
    base = {}       # k -> (addr, how)
    def lib_rank(lib):
        return (lib.endswith('_d') or lib in ('kage_utd', 'pwnetd'), lib)

    # occupancy: address -> section k claimed (for conflicts between different sections)
    claim = {}
    def try_claim(k, b, how):
        r = S[k]
        if k in base:
            return base[k][0] == b
        rngs = CODE_RANGES if r['exec'] else (DATA_RANGES if not r['nobits'] else [(BASE + len(img), 0x8D000000)])
        if not any(s <= b and b + r['size'] <= e for s, e in rngs):
            return False
        # the game code range only holds the SHC runtime (module crt); keep other libraries out
        if GAME_CODE[0] <= b < GAME_CODE[1] and not r['lib'].startswith('sh4nlfz'):
            return False
        span = range(b, b + r['size'], 2)
        for a in (b, b + r['size'] - 2):
            c = claim.get(a)
            if c is not None and c != k:
                return False
        base[k] = (b, how)
        for a in span:
            claim.setdefault(a, k)
        return True

    # group identical sections across libs (debug/non-debug duplicates)
    def groupkey(r):
        return (r['obj'], r['name'], r['data'], r['mask'] if not r['nobits'] else None)

    # 2a. unique whole-section matches, bigger first
    order = sorted(range(len(S)), key=lambda k: -S[k]['size'])
    # count how many *different* section contents hit each address (whole)
    whole_at = collections.defaultdict(set)
    for k in order:
        for a in S[k]['whole']:
            whole_at[a].add((S[k]['data'], S[k]['obj']))
    for k in order:
        r = S[k]
        if len(r['whole']) == 1 and r['size'] >= MIN_UNIQUE:
            a = r['whole'][0]
            if len(whole_at[a]) == 1 or r['size'] >= 64:
                try_claim(k, a, 'whole')
    # 2b. unique piece hits -> section base candidates
    piece_at = collections.defaultdict(set)
    for p in P:
        for a in p['hits']:
            piece_at[a].add(tuple(p['names']))
    votes = collections.defaultdict(collections.Counter)
    for p in P:
        if len(p['hits']) == 1 and p['end'] - p['off'] >= MIN_UNIQUE and len(piece_at[p['hits'][0]]) == 1:
            votes[p['sec']][p['hits'][0] - p['off']] += p['end'] - p['off']
    for k, c in sorted(votes.items(), key=lambda t: -max(t[1].values())):
        if k in base:
            continue
        b, w = c.most_common(1)[0]
        try_claim(k, b, 'piece')
    # 2c. neighbourhood: ambiguous whole hits / piece hits consistent with nothing yet -> pick the
    # candidate adjacent to a placed section of the same object (objects are linked contiguously)
    changed = True
    while changed:
        changed = False
        placed_by_obj = collections.defaultdict(list)
        for k, (b, _) in base.items():
            placed_by_obj[S[k]['oi']].append((b, b + S[k]['size']))
        for p in P:
            k = p['sec']
            if k in base or not p['hits']:
                continue
            near = placed_by_obj.get(S[k]['oi'])
            cands = [a - p['off'] for a in p['hits']]
            if near:
                best = [b for b in cands if any(abs(b - e) < 64 or abs(b + S[k]['size'] - s) < 64 for s, e in near)]
            else:
                best = []
            if len(best) == 1 and try_claim(k, best[0], 'neighbour'):
                changed = True
        for k in order:
            r = S[k]
            if k in base or len(r['whole']) < 2:
                continue
            near = placed_by_obj.get(r['oi'])
            if not near:
                continue
            best = [b for b in r['whole'] if any(abs(b - e) < 64 or abs(b + r['size'] - s) < 64 for s, e in near)]
            if len(best) == 1 and try_claim(k, best[0], 'neighbour'):
                changed = True

    # ---- units: placed pieces (code) / placed sections (data)
    def word(a):
        o = a - BASE
        return struct.unpack_from('<I', img, o)[0] if 0 <= o <= len(img) - 4 else None

    def diffcount(k, lo, hi, b):
        r = S[k]
        if r['nobits']:
            return 0
        o = b - BASE
        if o + lo < 0 or o + hi > len(img):
            return hi - lo
        return sum(1 for i in range(lo, hi) if not r['mask'][i] and img[o + i] != r['data'][i])

    def diffratio(k, b):
        r = S[k]
        n = sum(1 for i in range(r['size']) if not r['mask'][i]) if not r['nobits'] else 1
        return diffcount(k, 0, r['size'], b) / max(n, 1)

    phits = {(p['sec'], p['off']): p['hits'] for p in P}
    fset = set(fsorted)

    def piece_bounds(r):
        offs = sorted(set(v for v, _ in r['syms']))
        if not offs or offs[0] != 0:
            offs = [0] + offs
        return [(offs[i], offs[i + 1] if i + 1 < len(offs) else r['size']) for i in range(len(offs))]

    def make_units():
        U = []
        for k, (b, how) in base.items():
            r = S[k]
            if not r['exec']:
                U.append(dict(k=k, lo=0, hi=r['size'], b=b, how=how, match=r['nobits'] or diffcount(k, 0, r['size'], b) == 0))
                continue
            for lo, hi in piece_bounds(r):
                if hi <= lo:
                    continue
                if diffcount(k, lo, hi, b) == 0:
                    U.append(dict(k=k, lo=lo, hi=hi, b=b, how=how, match=True))
                    continue
                hits = [h for h in phits.get((k, lo), []) if b - 0x800 <= h - lo <= b + r['size'] + 0x800]
                if len(hits) == 1:
                    U.append(dict(k=k, lo=lo, hi=hi, b=hits[0] - lo, how='neighbour', match=True))
                elif b + lo in fset:
                    # bytes differ (other revision): name it only when the game function has the
                    # same length and at most a quarter of its bytes differ
                    i = bisect.bisect_right(fsorted, b + lo)
                    glen = fsorted[i] - (b + lo) if i < len(fsorted) else None
                    if glen == hi - lo and diffcount(k, lo, hi, b) <= (hi - lo) // 4:
                        U.append(dict(k=k, lo=lo, hi=hi, b=b, how=how, match=False))
        return U

    # names: whole-section placements first, then majority of relocated words, then other placements
    gname = {}      # global symbol name -> address
    for k, (b, how) in base.items():
        if how == 'whole':
            for v, n in S[k]['syms']:
                gname.setdefault(n, b + v)
    for it in range(8):
        new = 0
        U = make_units()
        votes = collections.defaultdict(collections.Counter)
        for u in U:
            if not u['match'] or S[u['k']]['nobits']:
                continue
            r = S[u['k']]; o = objs[r['oi']]; b = u['b']
            for ro, symi, typ, add in r['relocs']:
                if not u['lo'] <= ro < u['hi']:
                    continue
                w = word(b + ro)
                if w is None:
                    continue
                add += struct.unpack_from('<I', r['data'], ro)[0]   # SYSROF->ELF keeps the addend in place
                tgt = (w - add) & 0xffffffff
                y = o['syms'][symi]
                if y['type'] == 3 or (y['bind'] == 0 and y['shndx'] != 0):   # section/local symbol
                    k2 = secidx.get((r['oi'], y['shndx']))
                    if k2 is None:
                        continue
                    if k2 not in base and S[k2]['size'] and try_claim(k2, tgt - y['value'], 'reloc'):
                        new += 1
                elif y['name']:
                    votes[y['name']][tgt] += 1
        for n, c in votes.items():
            if n not in gname:
                gname[n] = c.most_common(1)[0][0]
                new += 1
        for u in sorted(U, key=lambda u: not u['match']):
            for v, n in S[u['k']]['syms']:
                if u['lo'] <= v < u['hi'] and n not in gname:
                    gname[n] = u['b'] + v
                    new += 1
        # unplaced sections that define a name with a known address: best byte fit wins
        defs = collections.defaultdict(list)
        for k, r in enumerate(S):
            if k in base:
                continue
            for v, n in r['syms']:
                if n in gname:
                    defs[(n, gname[n] - v)].append(k)
        for (n, b), ks in sorted(defs.items(), key=lambda t: t[0]):
            if any(k in base for k in ks):
                continue
            ks = sorted(ks, key=lambda k: (diffratio(k, b), lib_rank(S[k]['lib'])))
            for k in ks:
                if diffratio(k, b) > 0.5:
                    break
                if try_claim(k, b, 'reloc'):
                    new += 1
                    break
        if not new:
            break
    U = make_units()

    # relocation cross-check per unit
    for u in U:
        r = S[u['k']]
        ok = bad = unk = 0
        if not r['nobits']:
            o = objs[r['oi']]
            for ro, symi, typ, add in r['relocs']:
                if not u['lo'] <= ro < u['hi']:
                    continue
                w = word(u['b'] + ro)
                add += struct.unpack_from('<I', r['data'], ro)[0]
                y = o['syms'][symi]
                exp = None
                if y['type'] == 3 or (y['bind'] == 0 and y['shndx'] != 0):
                    k2 = secidx.get((r['oi'], y['shndx']))
                    if k2 in base:
                        exp = base[k2][0] + y['value'] + add
                elif y['name'] in gname:
                    exp = gname[y['name']] + add
                if exp is None:
                    unk += 1
                elif exp & 0xffffffff == w:
                    ok += 1
                else:
                    bad += 1
        u['ok'], u['bad'], u['unk'] = ok, bad, unk
        u['diff'] = diffcount(u['k'], u['lo'], u['hi'], u['b'])

    # ---- per-symbol results
    rows = {}
    for u in U:
        r = S[u['k']]
        syms = sorted((v, n) for v, n in r['syms'] if u['lo'] <= v < u['hi'])
        offs = sorted(set(v for v, _ in r['syms'])) + [r['size']]
        for v, n in syms:
            end = min(x for x in offs if x > v) if any(x > v for x in offs) else r['size']
            addr = u['b'] + v
            sect = 'code' if r['exec'] else ('bss' if r['nobits'] else 'data')
            if r['nobits']:
                kind = 'reloc-inferred'
            elif u['match']:
                if u['how'] == 'neighbour':
                    kind = 'neighbourhood-inferred'
                elif u['bad'] == 0 and (u['ok'] > 0 or not any(u['lo'] <= x[0] < u['hi'] for x in r['relocs'])):
                    kind = 'exact'
                else:
                    kind = 'masked'
            else:
                kind = 'reloc-inferred' if u['how'] == 'reloc' and not r['exec'] else 'neighbourhood-inferred'
            row = dict(address=addr, name=n, size=end - v, library=r['lib'], object=r['obj'],
                       section=r['name'], sect=sect, kind=kind, k=u['k'], b=u['b'], match=u['match'], diff=u['diff'])
            key = addr
            if key in rows and rows[key]['name'] != n:
                key = (addr, n)
            if key in rows:
                if lib_rank(r['lib']) < lib_rank(rows[key]['library']):
                    row['alt'] = rows[key]['library']
                    rows[key] = row
                elif rows[key]['library'] != r['lib']:
                    rows[key].setdefault('alt', r['lib'])
            else:
                rows[key] = row
    # identical copies of the matched section in other libraries
    same = collections.defaultdict(set)
    for r in S:
        if not r['nobits']:
            same[(r['obj'].replace('.elf', ''), r['name'], r['data'])].add(r['lib'])
    for row in rows.values():
        r = S[row['k']]
        if not r['nobits']:
            others = sorted(same[(r['obj'].replace('.elf', ''), r['name'], r['data'])] - {row['library']})
            if others:
                row['alt'] = '|'.join(others)
            else:
                row.pop('alt', None)
    # names known only by relocation (no defining section placed)
    placed = set(r['name'] for r in rows.values())
    defining = {}
    for k, r in enumerate(S):
        for v, n in r['syms']:
            defining.setdefault(n, (r['lib'], r['obj'], 'code' if r['exec'] else ('bss' if r['nobits'] else 'data')))
    for n, a in gname.items():
        if n in placed:
            continue
        lib, obj, sect = defining.get(n, ('linker', '-', 'linker'))
        rows[(a, n)] = dict(address=a, name=n, size=0, library=lib, object=obj, section='', sect=sect,
                            kind='reloc-inferred', k=None, b=None, match=False, diff=None)
    out = sorted(rows.values(), key=lambda r: (r['address'], r['name']))
    return dict(img=img, objs=objs, S=S, P=P, base=base, U=U, rows=out, gsyms=gsyms, fstarts=fsorted,
                gname=gname)


# ---------------------------------------------------------------- reporting helpers
def coverage(res, rng):
    cov = bytearray(rng[1] - rng[0])
    for u in res['U']:
        if not u['match'] or not res['S'][u['k']]['exec']:
            continue
        for a in range(u['b'] + u['lo'], u['b'] + u['hi']):
            if rng[0] <= a < rng[1]:
                cov[a - rng[0]] = 1
    return sum(cov), len(cov)


def near_misses(res):
    """code pieces placed by their neighbours whose bytes differ"""
    out = []
    fs = res['fstarts']
    for u in res['U']:
        r = res['S'][u['k']]
        if u['match'] or not r['exec']:
            continue
        a = u['b'] + u['lo']
        i = bisect.bisect_right(fs, a)
        gl = (fs[i] - a) if i < len(fs) else None
        names = [n for v, n in r['syms'] if v == u['lo']]
        out.append(dict(addr='0x%08X' % a, name=cname(names[0]) if names else '(static)', lib=r['lib'], obj=r['obj'],
                        sdk_size=u['hi'] - u['lo'], game_size_to_next_func=gl, ndiff=u['diff']))
    return out


def call_counts(res, names_by_addr):
    """game code (minus the identified runtime functions living there): mov.l @(disp,PC),Rn whose
    pool word is a named library address; 'call' when a jsr @Rn follows within 12 instructions"""
    img = res['img']
    calls, refs = collections.Counter(), collections.Counter()
    a0, a1 = GAME_CODE
    skip = bytearray(a1 - a0)
    for u in res['U']:
        if u['match'] and res['S'][u['k']]['exec']:
            for x in range(u['b'] + u['lo'], u['b'] + u['hi']):
                if a0 <= x < a1:
                    skip[x - a0] = 1
    for a in range(a0, a1, 2):
        if skip[a - a0]:
            continue
        h = struct.unpack_from('<H', img, a - BASE)[0]
        if h >> 12 != 0xD:
            continue
        rn = (h >> 8) & 15
        pool = ((a + 4) & ~3) + (h & 0xff) * 4
        if not (a0 <= pool < a1):
            continue
        w = struct.unpack_from('<I', img, pool - BASE)[0]
        if w not in names_by_addr:
            continue
        iscall = False
        for j in range(1, 13):
            if a + 2 * j >= a1:
                break
            h2 = struct.unpack_from('<H', img, a + 2 * j - BASE)[0]
            if h2 == (0x400B | rn << 8):
                iscall = True
                break
            if (h2 >> 12 in (0xD, 0xE) and (h2 >> 8) & 15 == rn) or (h2 & 0xF00F == 0x6003 and (h2 >> 8) & 15 == rn):
                break
        (calls if iscall else refs)[w] += 1
    return calls, refs


def version_strings(img):
    pats = [rb'Ver', rb'Build:', rb'Shinobi', rb'SHINOBI', rb'Kamui', rb'KAMUI', rb'Ninja', rb'NINJA',
            rb'ADX', rb'CRI', rb'Sofdec', rb'MWSFD']
    found = {}
    for m in re.finditer(rb'[\x20-\x7e]{6,}', img):
        s = m.group()
        if any(p in s for p in pats):
            found[m.start() + BASE] = s.decode('latin1')
    return found


def hitachi_check(sdk, res, sample=400, seed=1):
    """do the ELF objects' code bytes occur in the Hitachi .lib files?"""
    lib_dir = os.path.join(sdk, 'Lib')
    raw = {}
    for fn in os.listdir(lib_dir):
        if fn.lower().endswith('.lib'):
            raw[fn[:-4].lower()] = open(os.path.join(lib_dir, fn), 'rb').read()
    rnd = random.Random(seed)
    cands = [r for r in res['S'] if r['exec'] and not r['nobits'] and r['size'] >= 32 and r['lib'] in raw]
    rnd.shuffle(cands)
    hit = tot = 0
    for r in cands[:sample]:
        off, ln = anchor(r['data'], r['mask'], 0, r['size'])
        if ln < 16:
            continue
        tot += 1
        if r['data'][off:off + 16] in raw[r['lib']]:
            hit += 1
    return hit, tot


def disasm(blob, vma):
    with tempfile.NamedTemporaryFile(suffix='.bin', delete=False) as f:
        f.write(blob)
        fn = f.name
    try:
        out = subprocess.run([CROSS + 'objdump', '-D', '-b', 'binary', '-m', 'sh4', '-EL',
                              '--adjust-vma=0x%x' % vma, fn], capture_output=True, text=True).stdout
    finally:
        os.unlink(fn)
    lines = {}
    for l in out.splitlines():
        m = re.match(r'\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} )+)\s*(.*)', l)
        if m:
            lines[int(m.group(1), 16)] = (m.group(2).strip(), re.sub(r'\s+', ' ', m.group(3)).strip())
    return lines


def spotcheck(res, n, seed):
    rnd = random.Random(seed)
    rows = [r for r in res['rows'] if r['sect'] == 'code' and r['kind'] in ('exact', 'masked')
            and r['size'] >= 8 and LIB_CODE[0] <= r['address'] < LIB_CODE[1]]
    picks = rnd.sample(rows, min(n, len(rows)))
    report = []
    for r in picks:
        S = res['S'][r['k']]
        b = r['b']
        v = r['address'] - b
        sdk_bytes = S['data'][v:v + r['size']]
        game = res['img'][r['address'] - BASE:r['address'] - BASE + r['size']]
        L1, L2 = disasm(sdk_bytes, r['address']), disasm(game, r['address'])
        relw = set()
        for ro, _, _, _ in S['relocs']:
            if v <= ro < v + r['size']:
                relw.update(range(r['address'] + ro - v, r['address'] + ro - v + 4))
        same = differ_rel = differ_other = 0
        strip = lambda t: t and (t[0], t[1].split('!')[0].strip())
        bytes_differ = sum(1 for i in range(len(game)) if game[i] != sdk_bytes[i] and r['address'] + i not in relw)
        for a in sorted(set(L1) & set(L2)):
            if L1.get(a) == L2.get(a):
                same += 1
            elif a in relw or a + 2 in relw or a + 1 in relw or (
                    strip(L1.get(a)) and strip(L1.get(a)) == strip(L2.get(a))):   # only the '! value' comment of a pool load differs
                differ_rel += 1
            else:
                differ_other += 1
        report.append(dict(address='0x%08X' % r['address'], name=r['name'], lib=r['library'], obj=r['object'],
                           size=r['size'], lines_same=same, lines_differ_at_reloc=differ_rel,
                           lines_differ_other=differ_other, lines_desynced=len(set(L1) ^ set(L2)),
                           bytes_differ_outside_relocs=bytes_differ, ok=differ_other == 0 and bytes_differ == 0))
    return report


def cname(n):
    return n[1:] if n.startswith('_') else n


GENERIC = re.compile(r'^(func_|lib_|library_|D_|B_|sub_|FUN_|unk_)', re.I)


def nm_diff_lines(res, addr):
    for u in res['U']:
        if u['match'] or u['b'] + u['lo'] != addr:
            continue
        r = res['S'][u['k']]
        sd = r['data'][u['lo']:u['hi']]
        gm = res['img'][addr - BASE:addr - BASE + len(sd)]
        rel = set()
        for ro, _, _, _ in r['relocs']:
            if u['lo'] <= ro < u['hi']:
                rel.update(range(addr + ro - u['lo'], addr + ro - u['lo'] + 4))
        L1, L2 = disasm(sd, addr), disasm(gm, addr)
        out = []
        for x in sorted(set(L1) & set(L2)):
            t1, t2 = L1[x][1].split('!')[0].strip(), L2[x][1].split('!')[0].strip()
            if t1 != t2 and x not in rel:
                out.append('    %08X  SDK  %-26s game  %s' % (x, L1[x][1].split('!')[0].strip(), L2[x][1].split('!')[0].strip()))
        return out
    return []


def render_doc(rep, res, sdk):
    L = []
    w = L.append
    fk = rep['functions_by_kind']; lk = rep['functions_in_lib_ranges']
    cb, tb, pc = rep['lib_code_bytes_covered']
    cb2, tb2, pc2 = rep['lib_code2_bytes_covered']
    w('# Library identification (Katana SDK)')
    w('')
    w('Generated by `tools/libid.py <SDK root> --doc docs/library.md` (numbers below are from that run;')
    w('full data in `build/libid_report.json`, per-symbol results in `config/lib_symbols.csv`).')
    w('SDK used: Katana SDK **R10.1** (`R10.1_000518`, built 2000-05-18), objects from `Lib/Mwerks/*.elf.lib`.')
    hs = rep.get('hitachi_same_bytes')
    if hs:
        w('The ELF libraries carry the same code as the Hitachi `Lib/*.lib` files: a 16-byte unrelocated run from')
        w('%d of %d sampled code sections was found verbatim in the Hitachi library of the same name.' % (hs[0], hs[1]))
    w('')
    w('## Summary')
    w('')
    w('| | count |')
    w('|---|---|')
    for k in ('exact', 'masked', 'neighbourhood-inferred', 'reloc-inferred'):
        w('| SDK function symbols placed, %s | %d (%d in the library ranges) |' % (k, fk.get(k, 0), lk.get(k, 0)))
    w('| data symbols placed (exact / reloc-inferred) | %d / %d |' % (rep['data_by_kind'].get('exact/data', 0), rep['data_by_kind'].get('reloc-inferred/data', 0)))
    w('| BSS symbols placed (reloc-inferred) | %d |' % rep['data_by_kind'].get('reloc-inferred/bss', 0))
    w('| linker section symbols seen in relocations (START_/END_ ...) | %d |' % rep['data_by_kind'].get('reloc-inferred/linker', 0))
    w('| library-range function starts in symbols.txt | %d |' % rep['game_lib_functions_total'])
    w('| ... named by this run | %d |' % rep['game_lib_functions_named'])
    w('| ... unidentified | %d (%d inside matched SDK code = file-static functions, the SDK objects carry no local symbols; %d outside) |' % (
        rep['game_lib_functions_unidentified'], rep['unidentified_inside_matched_code'], rep['unidentified_outside_matched_code']))
    w('| bytes of 8C0C4A00-8C165BB8 covered by byte-matched SDK code | %d / %d = **%.2f %%** |' % (cb, tb, pc))
    w('| bytes of 8C1725E0-8C17A5E4 covered | %d / %d = %.2f %% |' % (cb2, tb2, pc2))
    rc = rep['reloc_crosscheck']
    w('| relocated words cross-checked in matched code: agree / disagree / unknown | %d / %d / %d |' % (rc.get('reloc_ok', 0), rc.get('reloc_bad', 0), rc.get('reloc_unknown', 0)))
    w('')
    w('Function symbol counts exceed the number of game function starts because the SDK has aliases and')
    w('global entry points inside functions (e.g. memcpy/memmove share code), and because the crt runtime')
    w('(sh4nlfzn, %d symbols) sits in the game code range.' % rep['functions_in_game_range'].get('exact', 0))
    w('')
    w('match_kind: **exact** = masked byte match, unique (or whole-section), and every relocated word that')
    w('could be checked points at the right placed symbol; **masked** = byte match but some relocated words')
    w('unchecked or disagreeing; **neighbourhood-inferred** = ambiguous match resolved by its section base, or')
    w('bytes differ (other revision) but the function sits where its section neighbours put it and has the same')
    w('length with <= 25 % of bytes differing; **reloc-inferred** = address read from a relocated word of matched')
    w('code (the defining object did not match by bytes). Data/BSS rows carry `/data`, `/bss`, `/linker`.')
    w('')
    w('## Per library')
    w('')
    w('| library | function symbols in SDK lib | found in game | byte-matched code bytes | % of 8C0C4A00-8C165BB8 |')
    w('|---|---|---|---|---|')
    for lib, d in sorted(rep['per_library'].items(), key=lambda t: -t[1]['placed_code_bytes']):
        w('| %s | %d | %d | %d | %.2f %% |' % (lib, d['sdk_functions'], d['found'], d['placed_code_bytes'], 100.0 * d['placed_code_bytes'] / tb))
    w('')
    w('Notes: Kamui (KAMUI 1.11 / KMUTIL) is linked as part of ninja.lib (`internal_kamui_l*`, `kmutil_*` objects),')
    w('not kamui2.lib. The ADX/CRI objects exist in several SDK libraries (cri_adxs, sofdec, sofdecfx, sg_mw);')
    w('when identical copies match, the CSV names the first and lists the others after `|`. The SHC runtime')
    w('matches sh4nlfzn; part of it is byte-identical in sh4nlfzz (listed as `sh4nlfzn|sh4nlfzz`), the rest only')
    w('in sh4nlfzn, so the game linked sh4nlfzn. sofdecfx only fills a few small ADXF helpers whose cri_adxs')
    w('copies differ.')
    w('')
    w('## SDK revision')
    w('')
    w('**Verdict: the game was linked against a newer SDK than R10.1 (later than 2000-06-26), most likely the')
    w('next Katana release.** Most objects are unchanged between the two and match byte for byte (%.1f %% of the' % pc)
    w('library code); the components whose version strings are newer than R10.1 are exactly where the near-misses')
    w('and uncovered gaps are (ADX/ADXF/SFA/LSC, gdFs/syBt in Shinobi, mwRnv2/mwLib, sd).')
    w('')
    w('Version strings in the base ROM vs the same component in R10.1:')
    w('')
    w('| component | game | R10.1 | same? |')
    w('|---|---|---|---|')
    for d in rep['version_table']:
        sdkv = '; '.join(d['sdk']) or '(not in SDK libs)'
        same = any(x.startswith(d['game_ver'] + ' ' + d['game_build']) for x in d['sdk'])
        w('| %s | %s %s | %s | %s |' % (d['component'], d['game_ver'], d['game_build'], sdkv, 'yes' if same else '**no**'))
    w('')
    w('Other version/library strings (from the Ver/Build/Shinobi/Kamui/Ninja/ADX/CRI search; the many ADX/LSC error messages are left out):')
    w('')
    seen = set('%s' % d['component'] for d in rep['version_table'])
    n = 0
    for addr, t in rep['version_strings'].items():
        if 'Build:' in t or not re.search(r'Ver|Library|\(C\)|Copyright', t):
            continue
        if n >= 40:
            break
        w('- `%s` %s' % (addr, t.replace('|', '\\|').replace('`', "'")))
        n += 1
    w('')
    w('Near-misses (same object, same position, same length, few bytes differ) - systematic, in the newer components:')
    w('')
    w('| address | function | library:object | SDK size | game size | differing bytes |')
    w('|---|---|---|---|---|---|')
    for d in rep['near_misses']:
        w('| %s | %s | %s:%s | %d | %s | %d |' % (d['addr'], d['name'], d['lib'], d['obj'], d['sdk_size'], d['game_size_to_next_func'], d['ndiff']))
    w('')
    ex, objs_seen = [], set()
    for d in rep['near_misses']:
        if d['obj'] not in objs_seen and len(ex) < 3 and (not ex or d['ndiff'] >= 2):
            objs_seen.add(d['obj'])
            ex.append(d)
    for d in ex:
        w('Example `%s` (%s:%s):' % (d['name'], d['lib'], d['obj']))
        w('')
        w('```')
        L.extend(nm_diff_lines(res, int(d['addr'], 16)) or ['    (differences only in data)'])
        w('```')
        w('')
    w('Largest uncovered stretches of the library code ranges (>= 32 bytes; `game_funcs` = unnamed function starts inside):')
    w('')
    w('| start | end | bytes | game_funcs | after (named) | before (named) |')
    w('|---|---|---|---|---|---|')
    for d in sorted(rep['uncovered_gaps'], key=lambda d: -d['size'])[:30]:
        w('| %s | %s | %d | %d | %s | %s |' % (d['start'], d['end'], d['size'], d['game_funcs'], d['after'], d['before']))
    w('')
    w('## Library functions the game code calls most')
    w('')
    w('Counted in game code 8C010000-8C078468 (excluding the matched runtime itself): a `mov.l @(disp,PC),Rn`')
    w('whose pool word is the function address, followed by `jsr @Rn` within 12 instructions = call; other')
    w('loads of the address = ref. %d distinct named library functions are called.' % rep['game_called_lib_functions'])
    w('Names are C names (the ELF symbol has one more leading underscore; runtime helpers such as `_divls` are')
    w('`__divls` in the object).')
    w('')
    w('| # | address | function | library | calls | refs |')
    w('|---|---|---|---|---|---|')
    for i, d in enumerate(rep['game_calls_top'][:50], 1):
        w('| %d | %s | %s | %s | %d | %d |' % (i, d['address'], d['name'], d['lib'], d['calls'], d['other_refs']))
    w('')
    w('## Name conflicts with symbols.txt (resolved: tools/split.py makes the SDK name primary, the old guess an alias)')
    w('')
    w('Existing non-generic guesses that disagree with the SDK name at the same address (%d agree). Several' % rep['name_agreements'])
    w('are aliases (two SDK names at one address, e.g. memcpy/memmove) - the CSV lists every alias.')
    w('')
    w('| address | symbols.txt | SDK | match_kind |')
    w('|---|---|---|---|')
    for d in rep['name_conflicts']:
        w('| %s | %s | %s | %s |' % (d['address'], d['existing'], d['sdk'], d['kind']))
    w('')
    if rep.get('spotcheck'):
        w('## Spot-check')
        w('')
        w('Random identifications (seeded), both sides disassembled with sh-elf-objdump at the game address;')
        w('lines may differ only at relocated pool words or in the `! value` comment of a pool load.')
        w('')
        w('| address | function | lib:obj | size | lines same | differ at reloc | differ other | bytes differ outside relocs | ok |')
        w('|---|---|---|---|---|---|---|---|---|')
        for d in rep['spotcheck']:
            w('| %s | %s | %s:%s | %d | %d | %d | %d | %d | %s |' % (d['address'], cname(d['name']), d['lib'], d['obj'], d['size'], d['lines_same'],
                                                         d['lines_differ_at_reloc'], d['lines_differ_other'], d['bytes_differ_outside_relocs'], d['ok']))
        w('')
    w('## Not verified')
    w('')
    w('- Names of file-static functions: the SDK objects have no local symbols, so the %d unnamed function' % rep['unidentified_inside_matched_code'])
    w('  starts inside matched SDK code stay unnamed (their bytes are covered).')
    w('- reloc-inferred and neighbourhood-inferred rows rest on one relocation or on the section layout, not on')
    w('  identical bytes; the newer-revision functions (near-miss table, gaps) need the matching SDK release.')
    w('- Data symbols are placed only by whole-section byte matches or by relocations; sizes of reloc-inferred')
    w('  data/BSS symbols come from the R10.1 object and may differ in the newer revision.')
    w('- The SDK release the game actually used was not available; the verdict comes from version strings and')
    w('  near-misses only.')
    return '\n'.join(L) + '\n'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('sdk', help='Katana SDK root (contains Lib/, Include/)')
    ap.add_argument('--rom', default=None)
    ap.add_argument('--root', default=os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    ap.add_argument('--csv', default=None)
    ap.add_argument('--report', default=None)
    ap.add_argument('--spotcheck', type=int, default=0)
    ap.add_argument('--seed', type=int, default=2026)
    ap.add_argument('--check-hitachi', action='store_true')
    ap.add_argument('--doc', default=None, help='also write the markdown summary (docs/library.md)')
    a = ap.parse_args()
    root = a.root
    rom = a.rom or os.path.join(root, 'baserom', '1ST_READ.BIN')
    res = analyse(a.sdk, rom, root)
    rows = res['rows']

    csvp = a.csv or os.path.join(root, 'config', 'lib_symbols.csv')
    with open(csvp, 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['address', 'name', 'size', 'library', 'object', 'match_kind'])
        for r in rows:
            lib = r['library'] + ('|' + r['alt'] if r.get('alt') else '')
            nm = r['name'][1:] if r['name'].startswith('_') else r['name']
            w.writerow(['0x%08X' % r['address'], nm, r['size'], lib, r['object'],
                        r['kind'] + ('' if r['sect'] == 'code' else '/' + r['sect'])])

    rep = {}
    funcs = [r for r in rows if r['sect'] == 'code']
    rep['functions_by_kind'] = dict(collections.Counter(r['kind'] for r in funcs))
    rep['data_by_kind'] = dict(collections.Counter(r['kind'] + '/' + r['sect'] for r in rows if r['sect'] != 'code'))
    inlib = lambda ad: any(s <= ad < e for s, e in (LIB_CODE, LIB_CODE2))
    rep['functions_in_lib_ranges'] = dict(collections.Counter(r['kind'] for r in funcs if inlib(r['address'])))
    rep['functions_in_game_range'] = dict(collections.Counter(r['kind'] for r in funcs if GAME_CODE[0] <= r['address'] < GAME_CODE[1]))
    cb, tb = coverage(res, LIB_CODE)
    cb2, tb2 = coverage(res, LIB_CODE2)
    rep['lib_code_bytes_covered'] = [cb, tb, round(100 * cb / tb, 2)]
    rep['lib_code2_bytes_covered'] = [cb2, tb2, round(100 * cb2 / tb2, 2)]
    named = set(r['address'] for r in funcs)
    gfun = [x for x in res['fstarts'] if inlib(x)]
    rep['game_lib_functions_total'] = len(gfun)
    rep['game_lib_functions_named'] = sum(1 for x in gfun if x in named)
    rep['game_lib_functions_unidentified'] = len(gfun) - rep['game_lib_functions_named']
    cov = bytearray(LIB_CODE2[1] - LIB_CODE[0])
    for u in res['U']:
        if u['match'] and res['S'][u['k']]['exec']:
            for x in range(u['b'] + u['lo'], u['b'] + u['hi']):
                if LIB_CODE[0] <= x < LIB_CODE2[1]:
                    cov[x - LIB_CODE[0]] = 1
    un = [x for x in gfun if x not in named]
    rep['unidentified_inside_matched_code'] = sum(1 for x in un if cov[x - LIB_CODE[0]])
    rep['unidentified_outside_matched_code'] = len(un) - rep['unidentified_inside_matched_code']
    gaps, i = [], 0
    for s0, e0 in (LIB_CODE, LIB_CODE2):
        x = s0
        while x < e0:
            if cov[x - LIB_CODE[0]]:
                x += 1
                continue
            y = x
            while y < e0 and not cov[y - LIB_CODE[0]]:
                y += 1
            if y - x >= 32:
                prev = max((r for r in funcs if r['address'] < x), key=lambda r: r['address'], default=None)
                nxt = min((r for r in funcs if r['address'] >= y), key=lambda r: r['address'], default=None)
                gaps.append(dict(start='0x%08X' % x, end='0x%08X' % y, size=y - x,
                                 game_funcs=sum(1 for f in un if x <= f < y),
                                 after=prev and cname(prev['name']), before=nxt and cname(nxt['name']),
                                 after_obj=prev and prev['library'] + ':' + prev['object']))
            x = y
    rep['uncovered_gaps'] = gaps
    # per library
    per = collections.defaultdict(lambda: dict(sdk_funcs=set(), found=set(), bytes=0))
    for r in res['S']:
        if r['exec']:
            for v, n in r['syms']:
                per[r['lib']]['sdk_funcs'].add(n)
    for r in funcs:
        for lib in [r['library']] + ([r['alt']] if r.get('alt') else []):
            if lib in per:
                per[lib]['found'].add(r['name'])
    secs_by_lib = collections.Counter()
    for u in res['U']:
        r = res['S'][u['k']]
        if r['exec'] and u['match']:
            secs_by_lib[r['lib']] += u['hi'] - u['lo']
    rep['per_library'] = {lib: dict(sdk_functions=len(d['sdk_funcs']), found=len(d['found']),
                                    placed_code_bytes=secs_by_lib[lib])
                          for lib, d in sorted(per.items()) if d['found']}
    rep['sections_placed_by'] = dict(collections.Counter(h for b, h in res['base'].values()))
    chk = collections.Counter()
    for u in res['U']:
        if u['match']:
            chk['reloc_ok'] += u['ok']; chk['reloc_bad'] += u['bad']; chk['reloc_unknown'] += u['unk']
        else:
            chk['units_with_byte_diffs'] += 1
    rep['reloc_crosscheck'] = dict(chk)
    nm = near_misses(res)
    rep['near_misses'] = sorted(nm, key=lambda d: (d['ndiff'], d['addr']))
    rep['version_strings'] = {'0x%08X' % k: v for k, v in sorted(version_strings(res['img']).items())}
    # SDK version strings for comparison
    sdkv = {}
    for o in res['objs']:
        for si, s in o['secs'].items():
            if s['data'] and not s['exec']:
                for m in re.finditer(rb'[\x20-\x7e]{6,}', s['data']):
                    t = m.group()
                    if re.search(rb'Ver|Build|ver\.|VER', t):
                        sdkv.setdefault(t.decode('latin1'), o['lib'] + ':' + o['obj'])
    VR = re.compile(r'^\s*(.*?)\s*Ver(?:sion)?[ .]*([0-9][^ B]*)\s*Build:\s*(.*)$')
    def comp(t):
        m = VR.match(t)
        return (m.group(1).strip(), m.group(2), m.group(3)) if m else None
    sdkc = collections.defaultdict(set)
    for t, src in sdkv.items():
        c = comp(t)
        if c:
            sdkc[c[0]].add((c[1], c[2], src))
    table = []
    for addr, t in rep['version_strings'].items():
        c = comp(t)
        if c:
            table.append(dict(component=c[0], game_ver=c[1], game_build=c[2],
                              sdk=sorted('%s %s (%s)' % x for x in sdkc.get(c[0], ()))))
    rep['version_table'] = table
    rep['sdk_version_strings'] = {k: v for k, v in sdkv.items() if comp(k)}
    # calls from game code
    by_addr = {}
    for r in funcs:
        by_addr.setdefault(r['address'], r)
    calls, refs = call_counts(res, by_addr)
    top = sorted(set(calls) | set(refs), key=lambda x: -(calls[x] * 1000 + refs[x]))
    rep['game_calls_top'] = [dict(address='0x%08X' % x, name=cname(by_addr[x]['name']), lib=by_addr[x]['library'],
                                  calls=calls[x], other_refs=refs[x]) for x in top[:80]]
    rep['game_called_lib_functions'] = len([x for x in top if calls[x]])
    # name conflicts
    conf, agree = [], 0
    for r in funcs:
        if not (LIB_CODE[0] <= r['address'] < LIB_CODE2[1] or r['library'].startswith('sh4nlfz')):
            continue
        g = res['gsyms'].get(r['address'])
        if not g:
            continue
        sdkname = r['name'][1:] if r['name'].startswith('_') else r['name']
        if GENERIC.match(g[0]):
            continue
        if g[0] == sdkname or g[0] == r['name']:
            agree += 1
        else:
            conf.append(dict(address='0x%08X' % r['address'], existing=g[0], sdk=sdkname, kind=r['kind']))
    rep['name_agreements'] = agree
    rep['name_conflicts'] = conf
    if a.check_hitachi:
        rep['hitachi_same_bytes'] = hitachi_check(a.sdk, res)
    if a.spotcheck:
        rep['spotcheck'] = spotcheck(res, a.spotcheck, a.seed)
    if a.doc:
        # hand-written sections after KEEP_MARK (the runtime link) survive a regeneration
        keep = ''
        if os.path.exists(a.doc):
            old = open(a.doc).read()
            if KEEP_MARK in old:
                keep = '\n' + old[old.index(KEEP_MARK):]
        open(a.doc, 'w').write(render_doc(rep, res, a.sdk) + keep)
    repp = a.report or os.path.join(root, 'build', 'libid_report.json')
    os.makedirs(os.path.dirname(repp), exist_ok=True)
    json.dump(rep, open(repp, 'w'), indent=1)
    short = {k: v for k, v in rep.items() if k not in ('near_misses', 'version_strings', 'sdk_version_strings',
                                                        'game_calls_top', 'name_conflicts', 'per_library', 'spotcheck', 'uncovered_gaps', 'version_table')}
    print(json.dumps(short, indent=1))
    print('near misses:', len(rep['near_misses']), ' conflicts:', len(conf))
    if a.spotcheck:
        for s in rep['spotcheck']:
            print(s)


if __name__ == '__main__':
    main()
