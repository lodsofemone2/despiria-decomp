#!/usr/bin/env python3
"""Compile a translation unit's C with Hitachi SHC and compare each function with the original.

    tools/match.py <function|tu> [...]   judge one function (with a diff when it differs) or
                                         every function of a TU, in TU context
    tools/match.py --all                 every TU file under src/
    options: --src FILE (another C file for the TU), --prefix 'C text' (prepended, diagnostic),
             --asm (SHC listing), -q (summary lines only), -d (always print diffs), --json

Functions are judged in their TU file (src/<module>/<tu>.c, see tools/tu.py): SHC's code for a
function depends on the functions before it in the same file (register choice, shared literal
pools, bsr), so the whole file is compiled -- real C plus /* STUB */ one-liners for the rest --
and placed so that the TU's first function sits at its original address. Relocations are
resolved by name through symbols.txt (`_foo` -> `foo`, aliases included); a reference to a
function of the same file resolves to that function's ORIGINAL address, and the file's string /
const data (.rodata, .data) to where those bytes sit in the original data region.

Verdict per function:
  MATCH    bytes identical over the function's extent: every instruction halfword, every pool
           word (float/int constants included) and the padding. The only words not taken
           literally are the ones that carry a relocation in our object: they are resolved to
           an address (symbols.txt by name, aliases included; a same-file function = its
           original address; the file's .rodata/.data = where those bytes sit in the original
           data region) and that address must equal the ROM word. Data sections are placed only
           when all their bytes match the ROM and every pointer word in them (named or
           section-relative) resolves to the ROM's value (Unit.verify_data).
  EQUIV    same instruction stream once layout is factored out (pool words and alignment
           padding dropped, PC-relative loads -- mov.w, mov.l and mova targets in data -- compared
           by value, branches by target ordinal, bsr out of the function by callee name). Also a
           function whose only difference is a bsr displacement to the same callee (a function
           between differs in size). The C is right; neighbours are not yet.
  Map pass 4 audit: until then MATCH tolerated bsr displacements (callee compared by name) and
  EQUIV compared a `mova` target by its offset only, not its value (a wrong float constant
  loaded through mova was reported EQUIV).
  NEAR n   n differing halfwords (side-by-side diff printed for single-function requests)
  STUB     still a stub;  MISSING  not defined in the file
"(after stub)" means an earlier function of the TU is still a stub or missing, so the register
state and pools this function inherits are not the original's: decompile in TU order.

Exit status 0 when every judged (non-stub) function is MATCH.
"""
import argparse, collections, difflib, glob, json, os, re, struct, subprocess, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tu as T  # noqa: E402

ROOT = T.ROOT
BASE = T.BASE


def disasm(code, vma):
    with tempfile.NamedTemporaryFile(suffix='.bin') as f:
        f.write(code)
        f.flush()
        out = subprocess.run([T.OBJDUMP, '-D', '-b', 'binary', '-m', 'sh4', '-EL',
                              '--adjust-vma=0x%X' % vma, f.name], capture_output=True, text=True).stdout
    lines = []
    for line in out.splitlines():
        m = re.match(r'^\s*([0-9a-f]+):\t([0-9a-f]{2} [0-9a-f]{2})\s*\t(.*)$', line)
        if m:
            lines.append((int(m.group(1), 16), m.group(2), m.group(3).split('\t!')[0].replace('\t', ' ').strip()))
    return lines


def layout_free(rd16, rd32, start, length, symname):
    """Instruction stream of [start, start+length) with layout taken out: pool words and their
    alignment padding dropped, PC-relative loads replaced by the loaded value, branches by the
    ordinal of their target instruction (or the callee name for bsr out of the function)."""
    skip, toks, pos = set(), [], {}
    dead, after_jump = False, 0
    for a in range(start, start + length, 2):
        if a in skip:
            continue
        if rd16(a) == 0 and (a + 2) in skip:
            continue
        if dead:  # after rts/bra/jmp + delay slot: pool words of a neighbour, padding
            if rd16(a) == 0:
                continue
            if a % 4 == 0 and a + 4 <= start + length and 0x8C010000 <= rd32(a) < 0x8D000000:
                skip.update((a, a + 2))
                continue
            dead = False
        h = rd16(a)
        if after_jump:
            after_jump -= 1
            dead = after_jump == 0
        if h == 0x000B or h >> 12 == 0xA or (h & 0xF0FF) == 0x402B:   # rts / bra / jmp
            after_jump = 1
        pos[a] = len(toks)
        top, n = h >> 12, (h >> 8) & 15
        if top == 0x9:                                   # mov.w @(disp,pc),Rn
            ea = a + 4 + 2 * (h & 0xFF)
            skip.add(ea)
            toks.append(('movw', n, rd16(ea)))
        elif top == 0xD or (h >> 8) == 0xC7:             # mov.l @(disp,pc),Rn / mova
            ea = (a & ~3) + 4 + 4 * (h & 0xFF)
            skip.update((ea, ea + 2))
            # mova: the target is usually a float pool word (`mova L,r0; fmov @r0,frN`); its value
            # is compared like a mov.l pool word (before the map pass-4 audit only its offset was)
            toks.append(('movl', n, rd32(ea)) if top == 0xD else ('mova', ea, rd32(ea)))
        elif top in (0xA, 0xB) or (h >> 8) in (0x89, 0x8B, 0x8D, 0x8F):
            d = ((h & 0xFFF) ^ 0x800) - 0x800 if top in (0xA, 0xB) else ((h & 0xFF) ^ 0x80) - 0x80
            toks.append(['br', h & 0xF000 if top in (0xA, 0xB) else h & 0xFF00, a + 4 + 2 * d])
        else:
            toks.append(('op', h))
    out = []
    for t in toks:
        if isinstance(t, list):
            tgt = t[2]
            t = ('br', t[1], ('@%d' % pos[tgt]) if tgt in pos else symname(tgt) or 'out')
        elif t[0] == 'mova':      # into code (jump table base): by ordinal; into data: by value
            t = ('mova', ('@%d' % pos[t[1]]) if t[1] in pos else ('=%08X' % (t[2] & 0xFFFFFFFF)))
        out.append(t)
    return out


class Unit:
    """One compiled TU file, placed and relocated."""

    def __init__(self, tu, src, syms, prefix=None, listing=False, text=None, elf=None):
        """elf: an already compiled object of `text` (tools/islands.py judges the object `make`
        links instead of compiling the file a second time)."""
        self.tu, self.src, self.syms = tu, src, syms
        if text is None:
            text = open(src, encoding='latin-1').read()
        if prefix:
            text = prefix + '\n' + text
        self.defs = {d[0]: d for d in T.definitions(text)}
        self.order = [d[0] for d in T.definitions(text)]
        if elf is None:
            with tempfile.TemporaryDirectory() as wd:
                self.elf, self.listing, self.diag = T.compile_text(text, wd, tu['tu'], listing)
        else:
            self.elf, self.listing, self.diag = elf, None, ''
        elf = self.elf
        ti, ts = elf.section('.text')
        if ts is None:
            raise T.CompileError('object has no .text')
        self.code = bytearray(elf.data(ts))
        fl = elf.functions()
        self.off = {n: o for o, n in fl}
        self.starts = sorted(o for o, n in fl)
        self.byoff = {o: n for o, n in fl}
        anchor = next((n for n in tu['functions'] if n in self.off), None)
        if anchor is None:
            raise T.CompileError('%s defines none of the TU\'s functions' % src)
        self.base = syms.addr[anchor] - self.off[anchor]
        self.unresolved = []
        dplace = {}
        for i, s in elf.data_sections():
            dplace[i] = T.place_data(elf, i, s, syms)
        self.verify_data(elf, ti, dplace, syms)
        self.dplace = dplace
        for off, typ, sym, addend in elf.relocs(ti):
            if typ != 1:  # R_SH_DIR32
                self.unresolved.append('reloc type %d at +%X' % (typ, off))
                continue
            a = struct.unpack_from('<I', self.code, off)[0] + (addend or 0)
            nm = sym['name']
            v = None
            if sym['shndx'] == ti:
                t = sym['value'] + a
                own = [o for o in self.starts if o <= t]
                if own and self.byoff[own[-1]] in syms.addr:
                    v = syms.addr[self.byoff[own[-1]]] + t - own[-1]
                else:
                    v = self.base + t
                a = 0
            elif sym['shndx'] in dplace:
                if dplace[sym['shndx']] is not None:
                    v = dplace[sym['shndx']] + sym['value']
            elif nm.startswith('_') and nm[1:] in syms.addr:
                v = syms.addr[nm[1:]]
            if v is None:
                self.unresolved.append('%s at +%X' % (nm or 'section %d' % sym['shndx'], off))
                v = 0
            struct.pack_into('<I', self.code, off, (v + a) & 0xFFFFFFFF)

    def verify_data(self, elf, ti, dplace, syms):
        """Strict data check (map pass 4 audit): T.place_data masks every relocated word it cannot
        resolve by name -- pointers into the file's own sections (a `char *tbl[]` of string
        literals, a table of same-file function pointers). Once all sections are placed, compute
        those words (target section's placement / the function's original address + addend) and
        compare them with the ROM; a section with a differing or unresolvable word is not placed
        (its references stay unresolved, so no function using it can MATCH)."""
        rom = T.rom()
        changed = True
        while changed:
            changed = False
            for i, s in elf.data_sections():
                base = dplace.get(i)
                if base is None:
                    continue
                blob = elf.data(s)
                for off, typ, sym, addend in elf.relocs(i):
                    nm = sym['name']
                    if typ == 1 and nm.startswith('_') and nm[1:] in syms.addr:
                        continue                  # resolved by name and compared by place_data
                    a = struct.unpack_from('<I', blob, off)[0] + (addend or 0)
                    v = None
                    if typ == 1 and sym['shndx'] in dplace and dplace[sym['shndx']] is not None:
                        v = dplace[sym['shndx']] + sym['value'] + a
                    elif typ == 1 and sym['shndx'] == ti:
                        t = sym['value'] + a
                        fl = sorted(elf.functions())
                        own = [(o, n) for o, n in fl if o <= t]
                        if own and own[-1][1] in syms.addr:
                            v = syms.addr[own[-1][1]] + t - own[-1][0]
                    r = struct.unpack_from('<I', rom, base - T.BASE + off)[0]
                    if v is None or (v & 0xFFFFFFFF) != r:
                        self.unresolved.append('data %s+%X: %s (ROM %08X)' % (
                            s['name'], off, 'unresolvable' if v is None else '%08X' % (v & 0xFFFFFFFF), r))
                        dplace[i] = None
                        changed = True
                        break

    def extent(self, name):
        o = self.off[name]
        nxt = [s for s in self.starts if s > o]
        return o, nxt[0] if nxt else len(self.code)


def judge(unit, name, rom, want_diff):
    """(verdict, n, detail lines)."""
    syms = unit.syms
    start, end = syms.extent(name)
    if end > unit.tu['end'] or name == unit.tu['functions'][-1]:
        end = unit.tu['end']
    want = rom[start - BASE:end - BASE]
    if name not in unit.off:
        if name in unit.defs and unit.defs[name][3]:
            return 'STUB', 0, []
        return ('STUB' if name in unit.defs and unit.defs[name][3] else 'MISSING'), 0, []
    if unit.defs.get(name, (0, 0, 0, False))[3]:
        return 'STUB', 0, []
    o, oe = unit.extent(name)
    got = bytearray(unit.code[o:oe])
    if name == unit.tu['functions'][-1] and len(want) == len(got) + 2 and want[-2:] == b'\0\0' \
            and unit.tu['end'] % 4 == 0:
        want = want[:-2]          # linker padding before the next (4-aligned) object
    byaddr = syms.byaddr
    if bytes(got) == want:
        return 'MATCH', 0, []
    # a bsr whose displacement differs only because a function between caller and callee has
    # another size (a stub, a NEAR) is not a MATCH (strict rule, map pass 4): it is EQUIV, with
    # the callee named in the detail
    nbsr = 0
    for i in range(0, min(len(got), len(want)) - 1, 2):
        hg, hw = struct.unpack_from('<H', got, i)[0], struct.unpack_from('<H', want, i)[0]
        if hg >> 12 == 0xB and hw >> 12 == 0xB and hg != hw:
            dg = ((hg & 0xFFF) ^ 0x800) - 0x800
            dw = ((hw & 0xFFF) ^ 0x800) - 0x800
            tg = unit.byoff.get(o + i + 4 + 2 * dg)
            tw = byaddr.get(start + i + 4 + 2 * dw)
            if tg and tg == tw:
                struct.pack_into('<H', got, i, hw)
                nbsr += 1
    got = bytes(got)
    if got == want:
        return 'EQUIV', 0, (['  bsr displacement only (%d bsr): a function between caller and callee '
                             'differs in size' % nbsr] if want_diff else [])
    code = unit.code

    def r16o(a): return struct.unpack_from('<H', rom, a - BASE)[0]
    def r32o(a): return struct.unpack_from('<I', rom, a - BASE)[0]
    def r16c(a): return struct.unpack_from('<H', code, a)[0] if 0 <= a < len(code) - 1 else -1
    def r32c(a): return struct.unpack_from('<I', code, a)[0] if 0 <= a < len(code) - 3 else -1
    lo = layout_free(r16o, r32o, start, len(want), lambda a: byaddr.get(a))
    lc = layout_free(r16c, r32c, o, len(got), lambda a: unit.byoff.get(a))
    if lo == lc:
        return 'EQUIV', 0, (['  original %d bytes, compiled %d bytes' % (len(want), len(got))] if want_diff else [])
    da, db = disasm(want, start), disasm(got, start)
    ta = ['%s %s' % (b, t) for _, b, t in da]
    tb = ['%s %s' % (b, t) for _, b, t in db]
    sm = difflib.SequenceMatcher(None, ta, tb, autojunk=False)
    ndiff = sum(max(i2 - i1, j2 - j1) for op, i1, i2, j1, j2 in sm.get_opcodes() if op != 'equal')
    lines = []
    if want_diff:
        lines.append('  original %d bytes, compiled %d bytes%s' % (
            len(want), len(got), ('  [unresolved: %s]' % ', '.join(unit.unresolved)) if unit.unresolved else ''))
        w = 44
        for op, i1, i2, j1, j2 in sm.get_opcodes():
            for k in range(max(i2 - i1, j2 - j1)):
                a = da[i1 + k] if i1 + k < i2 else None
                b = db[j1 + k] if j1 + k < j2 else None
                la = ('%08X %s %s' % (a[0], a[1], a[2]))[:w] if a else ''
                lb = ('%s %s' % (b[1], b[2]))[:w] if b else ''
                mark = '  ' if op == 'equal' else ' |' if a and b else ' <' if a else ' >'
                lines.append('%-*s%s %s' % (w, la, mark, lb))
    return 'NEAR', ndiff, lines


def prefix_candidates(tu, unit, res, tus, link):
    """Cut points worth compiling as a prefix: every function up to them is MATCH or EQUIV
    (at least one EQUIV), longest first, beyond the current linkable prefix; at most 3."""
    fns = tu['functions']
    have = 0 if link is None else (len(fns) if link == 'all' else fns.index(link) + 1)
    out = []
    for k in range(len(fns) - 1, have - 1, -1):
        n = fns[k]
        if k != len(fns) - 1 and not tus.cut.get(n):
            continue
        part = fns[:k + 1]
        vs = [res.get(f, ('MISSING', 0))[0] for f in part]
        if all(v in ('MATCH', 'EQUIV') for v in vs) and 'EQUIV' in vs and \
                [x for x in unit.order if x in part][:len(part)] == part:
            out.append((k, n, part))
        if len(out) == 3:
            break
    return out


def unit_def_end(text, name):
    """Offset just after the definition of `name` in the TU file text (as tools/tu.py cc cuts)."""
    for d in T.definitions(text):
        if d[0] == name:
            return d[2]
    return len(text)


def run_tu(tu, names, syms, tus, rom, a, want_diff):
    """Judge `names` (None = every function) of one TU. Returns {fn: (verdict, n)}."""
    src = a.src or tus.source(tu)
    if not os.path.exists(src):
        print('%s: no TU file %s (tools/tu.py new %s)' % (tu['tu'], os.path.relpath(src, ROOT), tu['tu']))
        return {n: ('MISSING', 0) for n in (names or tu['functions'])}
    try:
        unit = Unit(tu, src, syms, a.prefix, a.asm)
    except T.CompileError as e:
        print('%s: compile failed\n%s' % (os.path.relpath(src, ROOT), e))
        return {n: ('FAIL', 0) for n in (names or tu['functions'])}
    fns = tu['functions']
    order = [n for n in unit.order if n in fns]
    if order != [n for n in fns if n in order]:
        print('%s: functions out of TU order (expected %s ...)' % (os.path.relpath(src, ROOT), ' '.join(fns[:5])))
    res = {}
    clean = True
    for n in fns:
        if names is None or n in names:
            v, k, lines = judge(unit, n, rom, want_diff)
            res[n] = (v, k)
            if v not in ('STUB',) or names is not None:
                s, e = syms.extent(n)
                tag = '' if clean else '  (after stub)'
                pos = ''
                if n in unit.off and unit.base + unit.off[n] != s:
                    pos = '  [compiled at %+d]' % (unit.base + unit.off[n] - s)
                if not a.quiet or v != 'STUB':
                    print('%-32s %-6s%s %5d bytes%s%s' % (n, v, (' %d' % k) if v == 'NEAR' else '  ',
                                                         min(e, tu['end']) - s, tag, pos))
                for l in lines:
                    print(l)
        d = unit.defs.get(n)
        if d is None or d[3]:
            clean = False
    if names is None:
        link = None
        for i, n in enumerate(fns):
            if res[n][0] != 'MATCH':
                break
            if i == len(fns) - 1:
                link = 'all'
            elif tus.cut.get(n):
                link = n
        # judge like the link does: a linked prefix is compiled from the file cut after its last
        # function (tools/tu.py cc), and SHC then dumps the pending pools at that file end, so an
        # EQUIV in the whole file can be a MATCH as a prefix (e.g. a function whose pool the whole
        # file defers into a stub after it)
        upgraded = []
        for k, n, part in prefix_candidates(tu, unit, res, tus, link):
            text = open(src, encoding='latin-1').read()
            end = unit_def_end(text, n)
            try:
                pu = Unit(tu, src, syms, a.prefix, False, text[:end] + '\n')
            except T.CompileError:
                continue
            pres = {f: judge(pu, f, rom, False) for f in part}
            if all(v[0] == 'MATCH' for v in pres.values()):
                for f in part:
                    if res[f][0] != 'MATCH':
                        res[f] = ('MATCH', 0)
                        upgraded.append(f)
                        if not a.quiet:
                            print('%-32s MATCH  (as the linked prefix through %s; EQUIV in the whole file)' % (f, n))
                link = 'all' if k == len(fns) - 1 else n
                break
        c = collections.Counter(v for v, k in res.values())
        # /* link: islands */ links every function that MATCHes in the whole file (tools/islands.py);
        # a prefix directive is only worth it when a function MATCHes as a cut prefix alone
        nwhole = sum(1 for f in fns if res[f][0] == 'MATCH') - sum(1 for f in fns if f in upgraded)
        hint = '/* link: islands */ (%d MATCH from C)' % nwhole if nwhole else 'nothing yet'
        if link and (link == 'all' or upgraded):
            hint = '/* link: %s */' % link + (' (%d MATCH only as this prefix)' % len(upgraded) if upgraded else '')
        print('== %s: %d functions: %s; linkable: %s' % (
            tu['tu'], len(fns), ', '.join('%d %s' % (c[k], k) for k in ('MATCH', 'EQUIV', 'NEAR', 'STUB', 'MISSING', 'FAIL') if c[k]),
            hint))
    if unit.unresolved and not a.quiet:
        print('  unresolved relocations: %s' % ', '.join(unit.unresolved[:8]))
    if a.asm and unit.listing:
        print('---- SHC listing ----')
        print(unit.listing)
    return res


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('targets', nargs='*', help='function or TU names')
    ap.add_argument('--src', help='C file to compile instead of src/<module>/<tu>.c')
    ap.add_argument('--all', action='store_true', help='every TU file under src/')
    ap.add_argument('--asm', action='store_true', help='also print the SHC assembly listing')
    ap.add_argument('--prefix', help='C text prepended to the file (diagnostic stand-in predecessor)')
    ap.add_argument('--quiet', '-q', action='store_true', help='no diffs, no stub lines')
    ap.add_argument('--diff', '-d', action='store_true', help='print diffs for every differing function')
    ap.add_argument('--json', action='store_true', help='print {tu: {function: [verdict, n]}} at the end')
    a = ap.parse_args()
    syms, tus = T.Symbols(), T.TUs()
    rom = T.rom()
    jobs = collections.OrderedDict()      # tu name -> None (all) or [functions]
    for t in a.targets:
        if t in tus.by_name:
            jobs[t] = None
        elif t in tus.of_fn:
            k = tus.of_fn[t]['tu']
            if jobs.get(k, []) is not None:
                jobs.setdefault(k, []).append(t)
        else:
            print('%s: not a TU or a game function (config/tu.csv)' % t)
    if a.all:
        for p in sorted(glob.glob(os.path.join(ROOT, 'src', '*', '*.c'))):
            k = os.path.splitext(os.path.basename(p))[0]
            if k in tus.by_name:
                jobs[k] = None
    if not jobs:
        ap.error('nothing to do')
    out, ok = {}, True
    for k, names in jobs.items():
        tu = tus.by_name[k]
        want_diff = a.diff or (not a.quiet and names is not None and len(names) == 1)
        r = run_tu(tu, names, syms, tus, rom, a, want_diff)
        out[k] = r
        ok &= all(v in ('MATCH', 'STUB') for v, n in r.values()) if names is None else \
            all(v == 'MATCH' for v, n in r.values())
    if a.json:
        print(json.dumps({k: {f: list(v) for f, v in r.items()} for k, r in out.items()}))
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
