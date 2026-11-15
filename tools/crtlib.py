#!/usr/bin/env python3
"""SHC runtime library objects linked in place of split asm (docs/library.md, "Runtime link").

The Hitachi SHC runtime of the game code range (module `crt`, 0x8C074D34-0x8C078468) comes from
the compiler's runtime library sh4nlfzn.lib (Katana SDK Lib/). This tool takes members out of that
Hitachi SYSROF library (own reader of the librarian format; the module bytes are the ones
`lbr.exe EXTRACT` writes), converts each with the SDK's elfcnv (tools/shc/elfcnv, Wine) and
caches the ELF objects under build/lib/sh4nlfzn/.

  scan     extract + convert EVERY member (build/lib/sh4nlfzn/all/), find where each member's
           sections sit in the ROM by byte comparison after relocation, and write
           config/crt_lib.csv: one row per member found in the game code range (status `link`
           when the whole member is byte-identical and covers whole crt functions, else `asm` +
           the reason) and one row per crt function no linked member covers (with the reason).
  extract  (Makefile) extract + convert the members config/crt_lib.csv links into
           build/lib/sh4nlfzn/<member>.o (only those; cached by content).
  check    re-judge the `link` rows against the cached objects (exit 1 on any difference).

Symbols: the object names the runtime `__divls` / `_memset`; symbols.txt names them `_divls` /
`memset` (one leading underscore less, like SHC's `_name` for C `name`). tools/objects.py places
each linked member at its address with ASSERTs and the aliases between the two spellings.
"""
import argparse, bisect, collections, concurrent.futures, csv, hashlib, os, struct, subprocess, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tu as T  # noqa: E402

ROOT = T.ROOT
LIBNAME = 'sh4nlfzn'
LIB = os.path.join(T.KATANA_SDK, 'Lib', LIBNAME + '.lib')
OUT = os.path.join('build', 'lib', LIBNAME)
CONF = os.path.join('config', 'crt_lib.csv')
CODE = (T.BASE, T.GAME_END)            # game code range (crt sits at its end)
OBJCOPY = os.environ.get('OBJCOPY', os.path.expanduser('~/.local/opt/sh-elf/bin/sh-elf-objcopy'))
# The runtime's own symbol names collide with symbols.txt names of other functions (object
# `_log10` = C log10 at 0x8C0781E4, symbols.txt `_log10` = the helper __log10 at 0x8C0775A4), so
# the linked copies get their symbols prefixed (objcopy --prefix-symbols; section bytes and
# relocations unchanged) and tools/objects.py maps the symbols.txt names onto them.
PREFIX = 'sh4nlfzn.'
FIELDS = ['member', 'section', 'address', 'size', 'end', 'functions', 'status', 'evidence']


# ------------------------------------------------------------------ Hitachi library reader
def members(blob):
    """[(name, SYSROF object bytes)] of a Hitachi H-series library (lbr 2.0 format): 256-byte
    blocks; block 0 = header (0xE0), from block 1 on a stream of module-directory records
    (0x62, the last one 0xE2: type, length incl. header and checksum, then per module 12-char
    date, start block, block count (big-endian 16-bit), name length + name). A module is its
    blocks, zero padded after the object's end record."""
    if blob[:1] != b'\xe0':
        raise ValueError('not a Hitachi library (no 0xE0 header)')
    out, pos = [], 0x100
    while True:
        t = blob[pos]
        if t == 0:
            pos = (pos | 0xFF) + 1
            continue
        if t & 0x7F != 0x62:
            raise ValueError('unexpected record 0x%02X at 0x%X' % (t, pos))
        ln = blob[pos + 1]
        q, end = pos + 2, pos + ln - 1
        while q < end:
            q += 12
            st, nb = struct.unpack_from('>HH', blob, q)
            q += 4
            n = blob[q]
            name = blob[q + 1:q + 1 + n].decode('latin-1')
            q += 1 + n
            obj = blob[st * 256:(st + nb) * 256]
            if obj[:1] != b'\x80':
                raise ValueError('%s: module does not start with a SYSROF object header' % name)
            out.append((name, obj))
        pos += ln
        if t == 0xE2:
            return out


def lib_members():
    if not os.path.exists(LIB):
        sys.exit('%s not found (set KATANA_SDK to the SDK root holding Lib/%s.lib)' % (LIB, LIBNAME))
    return members(open(LIB, 'rb').read())


def convert(name, obj, outdir):
    """<outdir>/<name>.obj (the SYSROF module) -> <outdir>/<name>.o (elfcnv); cached: skipped when
    the .obj on disk already holds these bytes and the .o is newer."""
    o_obj, o_elf = os.path.join(outdir, name + '.obj'), os.path.join(outdir, name + '.elfcnv.o')
    if os.path.exists(o_elf) and os.path.exists(o_obj) and open(o_obj, 'rb').read() == obj \
            and os.path.getmtime(o_elf) >= os.path.getmtime(o_obj):
        return o_elf, None
    with open(o_obj, 'wb') as fh:
        fh.write(obj)
    with tempfile.TemporaryDirectory(dir=outdir) as wd:      # elfcnv writes in place: no half files
        tmp = os.path.join(wd, 'm.o')
        r = T._wine([T.ELFCNV, o_obj, tmp])
        if 'successful' not in r.stdout + r.stderr or not os.path.exists(tmp):
            return None, (r.stdout + r.stderr).strip().splitlines()[-2:]
        os.replace(tmp, o_elf)
    return o_elf, None


def convert_all(pairs, outdir, jobs=5):
    os.makedirs(outdir, exist_ok=True)
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        res = list(ex.map(lambda p: convert(p[0], p[1], outdir), pairs))
    return {p[0]: r for p, r in zip(pairs, res)}


# ------------------------------------------------------------------ placement by byte comparison
def gnames(sym):
    """symbols.txt spellings of an object symbol: `__divls` -> `_divls`."""
    return sym[1:] if sym.startswith('_') else None


def secs_of(elf):
    """[(index, section)] allocated sections with a size (code, data, bss)."""
    return [(i, s) for i, s in enumerate(elf.sh) if s['flags'] & 2 and s['size']]


def find_code(elf, i, s, rom, lo, hi):
    """Addresses in [lo, hi) where section i's bytes match with relocated words masked."""
    blob = elf.data(s)
    mask = bytearray(b'\1' * len(blob))
    for off, typ, sym, add in elf.relocs(i):
        mask[off:off + 4] = b'\0\0\0\0'
    best = (0, 0); cur = bs = 0
    for k, m in enumerate(mask):
        if m:
            bs = k if cur == 0 else bs
            cur += 1
            if cur > best[1]:
                best = (bs, cur)
        else:
            cur = 0
    a0, ln = best
    if ln < 8:
        return []
    al = max(s['align'], 1)
    hits, p = [], rom.find(blob[a0:a0 + ln], lo - T.BASE, hi - T.BASE)
    while p >= 0:
        st = p - a0
        if st + T.BASE >= lo and (st + T.BASE) % al == 0 and st + len(blob) <= hi - T.BASE and \
                all(not mask[k] or rom[st + k] == blob[k] for k in range(len(blob))):
            hits.append(st + T.BASE)
        p = rom.find(blob[a0:a0 + ln], p + 1, hi - T.BASE)
    return hits


def judge(elf, code_addr, syms, rom, extra=None):
    """Whole-member check. code_addr: {section index: address} of the code sections. Places the
    data/bss sections from relocated words, then compares every byte of every section with
    contents after relocation. Undefined symbols resolve through `extra` (object symbol ->
    address, the globals of members already placed), else symbols.txt. Returns (placement
    {idx: addr}, problems [str])."""
    extra = extra or {}
    sec = dict(secs_of(elf))
    place = dict(code_addr)
    defined = {y['name']: y for y in elf.syms if y['shndx'] not in (0, 0xFFF1, 0xFFF2) and y['bind'] == 1}
    probs = []

    def target(y):
        if y['type'] == 3 or (y['shndx'] not in (0,) and y['shndx'] < 0xFF00):
            return place.get(y['shndx']), y['value']
        if y['name'] in extra:
            return extra[y['name']], 0
        n = gnames(y['name'])
        if n is None or n not in syms.addr:
            return None, 0
        return syms.addr[n], 0
    # pass 1: place sections that only relocations reach (data/const/bss)
    for i, s in sec.items():
        if i not in place or s['type'] == 8:
            continue
        for off, typ, y, add in elf.relocs(i):
            if y['shndx'] in place or not (0 < y['shndx'] < 0xFF00) or y['shndx'] not in sec:
                continue
            a = place[i] + off
            w = struct.unpack_from('<I', rom, a - T.BASE)[0]
            inpl = struct.unpack_from('<I', elf.data(s), off)[0]
            place[y['shndx']] = (w - inpl - add - y['value']) & 0xFFFFFFFF
    for i, s in sec.items():
        if i not in place:
            probs.append('section %s (%d bytes) not placed (no code match / no reference)' % (s['name'], s['size']))
    # pass 2: bytes after relocation
    for i, s in sec.items():
        if i not in place or s['type'] == 8:
            continue
        a = place[i]
        if not (T.BASE <= a and a + s['size'] <= T.BASE + len(rom)):
            probs.append('section %s placed outside the image (0x%08X)' % (s['name'], a)); continue
        blob = bytearray(elf.data(s))
        for off, typ, y, add in elf.relocs(i):
            if typ != 1:
                probs.append('%s+0x%X: relocation type %d' % (s['name'], off, typ)); continue
            base, val = target(y)
            if base is None:
                probs.append('%s+0x%X: %s does not resolve (not in symbols.txt)' % (s['name'], off, y['name']))
                continue
            v = struct.unpack_from('<I', blob, off)[0] + add + base + val
            struct.pack_into('<I', blob, off, v & 0xFFFFFFFF)
        r = rom[a - T.BASE:a - T.BASE + s['size']]
        if bytes(blob) != r:
            k = next(j for j in range(len(r)) if blob[j] != r[j])
            n = sum(1 for j in range(len(r)) if blob[j] != r[j])
            probs.append('%s: %d bytes differ after relocation, first at 0x%08X' % (s['name'], n, a + k))
    # global symbols: symbols.txt must agree where it knows the name
    for n, y in defined.items():
        g = gnames(n)
        if y['shndx'] in place and g in syms.addr and syms.addr[g] != place[y['shndx']] + y['value']:
            probs.append('%s at 0x%08X, symbols.txt has %s at 0x%08X' % (
                n, place[y['shndx']] + y['value'], g, syms.addr[g]))
    return place, probs


def crt_functions():
    return [(n, s, e) for n, m, s, e, o in T.game_functions() if m == 'crt']


def bounds(elf, code_addr, funcs, starts, fstart, rom):
    """Rows (one per code section) and problems: a linked code section must start at a function
    start, end where the next function starts (after 0-padding to 4) and cover crt only."""
    rows, probs = [], []
    mod = {n: m for n, m, s, e, o in funcs}
    for i, a0 in sorted(code_addr.items()):
        s = elf.sh[i]
        e = a0 + s['size']
        k = bisect.bisect_left(starts, e)
        nxt = starts[k] if k < len(starts) else T.GAME_END
        fns = [fstart[x] for x in starts if a0 <= x < e]
        if a0 not in fstart:
            probs.append('%s starts at 0x%08X, not at a function start' % (s['name'], a0))
        if (e + 3) & ~3 != nxt or any(rom[x - T.BASE] for x in range(e, nxt)):
            probs.append('%s ends at 0x%08X; the next function starts at 0x%08X (gap is not 0-padding to 4)'
                         % (s['name'], e, nxt))
        other = {mod[f] for f in fns} - {'crt'}
        if other:
            probs.append('covers functions of module(s) %s' % ' '.join(sorted(other)))
        rows.append(dict(section=s['name'], address='0x%08X' % a0, size=s['size'], end='0x%08X' % nxt,
                         functions=' '.join(fns)))
    return rows, probs


def scan(a):
    import itertools
    syms, rom = T.Symbols(), T.rom()
    funcs = T.game_functions()
    fstart = {s: n for n, m, s, e, o in funcs}
    starts = sorted(fstart)
    crt = crt_functions()
    pairs = lib_members()
    res = convert_all(pairs, os.path.join(OUT, 'all'), a.jobs)
    failed = [n for n, (p, err) in res.items() if p is None]
    # candidates: members whose every code section has a masked byte match in the game code range
    cands = {}
    for name, (path, err) in sorted(res.items()):
        if path is None:
            continue
        elf = T.Elf(path)
        code = [i for i, s in secs_of(elf) if s['flags'] & 4]
        hits = {i: find_code(elf, i, elf.sh[i], rom, *CODE) for i in code}
        if code and any(hits.values()):
            cands[name] = (elf, hits)
    # fixpoint: a member is linked at an address when its whole-member check passes there
    # (relocated bytes, data/bss, symbols.txt names, function boundaries) and no other placement
    # remains for it. Each member is linked once, so addresses taken by accepted members are no
    # longer candidates (elimination). Several byte-identical members at one address (abs/labs,
    # atan2/atan2f): the one whose global symbols.txt names there wins, else none (ambiguous).
    # The globals of accepted members resolve the references of the others (_quick_strcpy1).
    accepted, extra, tried, taken = {}, {}, {}, set()
    while True:
        new, single = False, collections.defaultdict(list)
        for name, (elf, hits) in cands.items():
            if name in accepted:
                continue
            if not all(hits.values()):
                tried[name] = ['code section(s) %s not found' % ' '.join(
                    elf.sh[i]['name'] for i, h in hits.items() if not h)]
                continue
            ok, best = [], None
            keys = sorted(hits)
            for combo in itertools.islice(itertools.product(*[hits[i] for i in keys]), 64):
                if any(x in taken for x in combo):
                    continue
                ca = dict(zip(keys, combo))
                place, probs = judge(elf, ca, syms, rom, extra)
                rows, bp = bounds(elf, ca, funcs, starts, fstart, rom)
                probs += bp
                if not probs:
                    ok.append((place, rows))
                elif best is None or len(probs) < len(best):
                    best = probs
            if len(ok) == 1:
                single[tuple(r['address'] for r in ok[0][1])].append((name, ok[0]))
                tried[name] = ['byte-identical here, but so is: %s' % '{}']
            elif ok:
                tried[name] = ['%d placements pass: %s' % (len(ok), ' '.join(
                    r['address'] for o in ok for r in o[1]))]
            else:
                tried[name] = best or ['code section(s) not placed']
        for addrs, lst in single.items():
            if len(lst) > 1:
                named = [(n, o) for n, o in lst if any(
                    gnames(y['name']) is not None and syms.addr.get(gnames(y['name'])) == int(addrs[0], 16)
                    for y in cands[n][0].syms if y['bind'] == 1 and y['shndx'] in o[0])]
                others = ', '.join(n for n, o in lst)
                for n, o in lst:
                    tried[n] = ['byte-identical members at %s: %s (%s)' % (
                        ' '.join(addrs), others, 'symbols.txt names none of them here: ambiguous'
                        if len(named) != 1 else 'symbols.txt names %s' % named[0][0])]
                if len(named) != 1:
                    continue
                lst = named
            name, (place, rows) = lst[0]
            for r in rows:
                r['evidence_extra'] = '' if len(single[addrs]) == 1 else \
                    '; byte-identical to %s, symbols.txt names this one' % ', '.join(
                        n for n, o in single[addrs] if n != name)
            accepted[name] = (place, rows)
            tried.pop(name, None)
            taken.update(int(r['address'], 16) for r in rows)
            for y in cands[name][0].syms:
                if y['bind'] == 1 and y['shndx'] in place:
                    extra[y['name']] = place[y['shndx']] + y['value']
            new = True
        if not new:
            break
    rows, covered = [], {}
    for name, (place, crows) in accepted.items():
        elf = cands[name][0]
        for r in crows:
            r.update(member=name, status='link',
                     evidence='whole member byte-identical after relocation' + data_note(elf, place)
                     + r.pop('evidence_extra', ''))
            rows.append(r)
            for f in r['functions'].split():
                covered[f] = name
        for i, s in secs_of(elf):
            if not s['flags'] & 4:
                rows.append(dict(member=name, section=s['name'], address='0x%08X' % place[i], size=s['size'],
                                 end='0x%08X' % (place[i] + s['size']), functions='', status='link',
                                 evidence='%s section, address from relocated words; bytes identical'
                                 % ('bss' if s['type'] == 8 else 'data')))
    # crt functions no accepted member covers: one row each, with the members that byte-match
    # there with relocated words masked and why each fails
    near = collections.defaultdict(list)
    for name, probs in sorted(tried.items()):
        for i, h in cands[name][1].items():
            for a0 in h:
                if fstart.get(a0) is not None:
                    near[fstart[a0]].append((name, probs))
    for n, s, e in crt:
        if n in covered:
            continue
        ns = near.get(n, [])
        ident = [m for m, p in ns if p[0].startswith('byte-identical members')]
        if ident:
            ev = dict(ns)[ident[0]][0]
            rest = [m for m, p in ns if m not in ident]
            if rest:
                ev += '; %d more members match with relocated words masked but differ after relocation' % len(rest)
        elif ns:
            ev = '; '.join('%s: %s' % (m, ' | '.join(p)) for m, p in ns)
        else:
            ev = 'no %s member matches here (masked byte search over the game code range)' % LIBNAME
        rows.append(dict(member='|'.join(ident) or '-', section='-', address='0x%08X' % s, size=e - s,
                         end='0x%08X' % e, functions=n, status='asm', evidence=ev))
    rows.sort(key=lambda r: (int(r['address'], 16), r['member']))
    with open(CONF, 'w', newline='') as fh:
        fh.write('# generated by tools/crtlib.py scan -- %s.lib members in the game code range\n' % LIBNAME)
        fh.write('# status link: tools/objects.py links the member here (asm objects of `functions` dropped);\n')
        fh.write('# status asm: stays split asm (evidence = why). member - = no member matches; a|b = byte-identical members, undecided\n')
        w = csv.DictWriter(fh, FIELDS, lineterminator='\n')
        w.writeheader()
        w.writerows(rows)
    lk = [r for r in rows if r['status'] == 'link' and r['functions']]
    nm = len({r['member'] for r in lk})
    nf = sum(len(r['functions'].split()) for r in lk)
    nb = sum(int(r['end'], 16) - int(r['address'], 16) for r in lk)
    print('%s: %d members linked (%d functions, %d code bytes incl. padding); %d crt functions stay asm; '
          '%d of %d members did not convert (%s)' % (CONF, nm, nf, nb, sum(1 for n, s, e in crt if n not in covered),
                                                   len(failed), len(pairs), ' '.join(failed) or '-'))


def data_note(elf, place):
    d = [s['name'] for i, s in secs_of(elf) if not s['flags'] & 4 and i in place]
    return ' (+ %s placed from relocations)' % ' '.join(d) if d else ''


# ------------------------------------------------------------------ build side
def linked_rows():
    if not os.path.exists(os.path.join(ROOT, CONF)):
        return []
    return [r for r in T._rows(os.path.join(ROOT, CONF)) if r['status'] == 'link']


def linked_members():
    """{member: [rows]} of the members the link takes from the library."""
    out = {}
    for r in linked_rows():
        out.setdefault(r['member'], []).append(r)
    return out


def object_path(member):
    """The object the link takes: elfcnv's output with every symbol prefixed by PREFIX."""
    return os.path.join(OUT, member + '.o')


def elfcnv_path(member):
    return os.path.join(OUT, member + '.elfcnv.o')


def sym(name):
    """Linker name of an object symbol of a linked member."""
    return PREFIX + name


def extract(a):
    want = linked_members()
    have = dict(lib_members())
    missing = [m for m in want if m not in have]
    if missing:
        sys.exit('%s: members not in %s: %s' % (CONF, LIB, ' '.join(missing)))
    res = convert_all([(m, have[m]) for m in want], OUT, a.jobs)
    bad = ['%s: %s' % (m, ' '.join(err or [])) for m, (p, err) in res.items() if p is None]
    if bad:
        sys.exit('elfcnv failed:\n  ' + '\n  '.join(bad))
    for m in want:
        src, dst = elfcnv_path(m), object_path(m)
        if not os.path.exists(dst) or os.path.getmtime(dst) < os.path.getmtime(src):
            subprocess.run([OBJCOPY, '--prefix-symbols=' + PREFIX, src, dst + '.tmp'], check=True)
            os.replace(dst + '.tmp', dst)
    with open(os.path.join(OUT, 'members.stamp'), 'w') as fh:
        fh.write(''.join('%s %s\n' % (m, hashlib.sha1(have[m]).hexdigest()) for m in want))
    print('lib: %d %s members in %s' % (len(want), LIBNAME, OUT))


def check(a):
    """Re-judge the linked members (cached elfcnv output) at the addresses config/crt_lib.csv gives."""
    syms, rom = T.Symbols(), T.rom()
    lm = linked_members()
    elfs, placed, extra = {}, {}, {}
    for m, rows in lm.items():
        elf = elfs[m] = T.Elf(elfcnv_path(m))
        idx = {s['name']: i for i, s in enumerate(elf.sh)}
        placed[m] = {idx[r['section']]: int(r['address'], 16) for r in rows}
        for y in elf.syms:
            if y['bind'] == 1 and y['shndx'] in placed[m]:
                extra[y['name']] = placed[m][y['shndx']] + y['value']
    bad = 0
    for m, rows in lm.items():
        elf = elfs[m]
        code = {i: x for i, x in placed[m].items() if elf.sh[i]['flags'] & 4}
        place, probs = judge(elf, code, syms, rom, extra)
        probs += ['%s placed at 0x%08X, config says 0x%08X' % (elf.sh[i]['name'], place.get(i, 0), x)
                  for i, x in placed[m].items() if place.get(i) != x]
        if probs:
            bad += 1
            print('%s: %s' % (m, '; '.join(probs)), file=sys.stderr)
    if bad:
        sys.exit('%d linked members differ from the ROM' % bad)
    print('check: %d members byte-identical at their config/crt_lib.csv addresses' % len(lm))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('mode', choices=('scan', 'extract', 'check'))
    ap.add_argument('-j', '--jobs', type=int, default=5)
    a = ap.parse_args()
    os.chdir(ROOT)
    {'scan': scan, 'extract': extract, 'check': check}[a.mode](a)


if __name__ == '__main__':
    main()
