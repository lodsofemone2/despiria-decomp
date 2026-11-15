#!/usr/bin/env python3
"""Compile a game function's C with Hitachi SHC and compare it with the original bytes.

    tools/match.py <function> [<function> ...]   [--src FILE] [--asm] [--quiet]
    tools/match.py <function> --prefix 'C text'   diagnostic: prepend a stand-in predecessor
                                                  (entry register context, see docs/compiler.md)
    tools/match.py --all                          every function defined in src/**/*.c
                                                  (except definitions marked /* placeholder */)

The C file is found by searching src/**/*.c for the function's definition (or given with
--src).  It is compiled with SHC_FLAGS (docs/compiler.md), converted SYSROF -> ELF with
elfcnv, and its .text is placed at the address that puts the *first* function of the file
that is in symbols.txt at its original address.  So a file must hold a contiguous run of
original functions (a fragment of an original translation unit, in original order): SHC's
O0 register choice carries over from one function to the next, and literal-pool padding
depends on the address modulo 4.

Relocations (R_SH_DIR32 pool words) are resolved by name through symbols.txt (`_foo` ->
`foo`), so a pool entry compares by symbol: the original's word must equal the symbol's
address + addend.  Calls with bsr to a function in the same file are resolved by SHC itself.

Prints MATCH, or a side-by-side disassembly with the differing instructions marked.
Exit status: 0 if every requested function matches.
"""
import argparse, difflib, glob, os, re, struct, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = 0x8C010000
GAME_END = 0x8C078468
SHC = os.path.join(ROOT, 'tools', 'shc', 'shc')
ELFCNV = os.path.join(ROOT, 'tools', 'shc', 'elfcnv')
OBJDUMP = os.environ.get('OBJDUMP', os.path.expanduser('~/.local/opt/sh-elf/bin/sh-elf-objdump'))

# The flag set that reproduces the game code (see docs/compiler.md).  It is the Katana SDK's
# dc.inc C_OPTS with -optimize=0; -size/-speed and -debug/-nodebug make no difference at O0.
SHC_FLAGS = ['-cpu=sh4', '-division=cpu', '-endian=little', '-fpu=single', '-round=nearest',
             '-pic=0', '-macsave=0', '-string=const', '-comment=nonest', '-sjis',
             '-section=p=P,c=C,d=D,b=B', '-optimize=0', '-size']


# Hitachi runtime helpers that symbols.txt knows under another (analysis-given) name.
# 0x8C074F68 is byte-identical to __quick_evn_mvn in the SDK's sh4nlfzn.lib (module __q_fmvn).
# 0x8C0750CC is byte-identical to __slow_mvn (sh4nlfzn.lib, module __s_mvn).
RUNTIME_ALIASES = {'_quick_evn_mvn': '__movmem_l',   # keys without the C '_' prefix
                   '_slow_mvn': '__movmem_b'}


def load_symbols():
    addr, funcs = {}, []
    for line in open(os.path.join(ROOT, 'symbols.txt')):
        if line.startswith('#') or not line.strip():
            continue
        p = line.split()
        a = int(p[0], 16)
        addr[p[1]] = a
        if p[2] == 'func':
            funcs.append((a, p[1]))
    funcs.sort()
    return addr, funcs


def func_extent(name, addr, funcs):
    a = addr[name]
    nxt = [f for f, _ in funcs if f > a]
    end = min(nxt[0] if nxt else GAME_END, GAME_END)
    return a, end


# ---- minimal ELF32 LE reader (relocatable objects from elfcnv) ----
class Elf:
    def __init__(self, path):
        d = self.d = open(path, 'rb').read()
        assert d[:4] == b'\x7fELF' and d[5] == 1, path
        shoff, = struct.unpack_from('<I', d, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x2E)
        self.sh = []
        for i in range(shnum):
            name, typ, flags, addr, off, size, link, info, align, entsize = \
                struct.unpack_from('<10I', d, shoff + i * shentsize)
            self.sh.append(dict(name=name, type=typ, off=off, size=size, link=link, info=info,
                                entsize=entsize))
        stro = self.sh[shstrndx]['off']
        for s in self.sh:
            s['name'] = self._str(stro, s['name'])
        self.syms = []
        for s in self.sh:
            if s['type'] == 2:  # SYMTAB
                so = self.sh[s['link']]['off']
                for k in range(s['size'] // 16):
                    nm, val, sz, info, oth, shndx = struct.unpack_from('<IIIBBH', d, s['off'] + 16 * k)
                    self.syms.append(dict(name=self._str(so, nm), value=val, shndx=shndx,
                                          type=info & 15, bind=info >> 4))

    def _str(self, off, i):
        e = self.d.index(b'\0', off + i)
        return self.d[off + i:e].decode('latin-1')

    def section(self, name):
        for i, s in enumerate(self.sh):
            if s['name'] == name:
                return i, s
        return None, None

    def data(self, s):
        return self.d[s['off']:s['off'] + s['size']]

    def relocs(self, target_idx):
        out = []
        for s in self.sh:
            if s['type'] in (4, 9) and s['info'] == target_idx:  # RELA / REL
                ent = 12 if s['type'] == 4 else 8
                for k in range(s['size'] // ent):
                    if ent == 12:
                        off, info, addend = struct.unpack_from('<IIi', self.d, s['off'] + ent * k)
                    else:
                        (off, info), addend = struct.unpack_from('<II', self.d, s['off'] + ent * k), None
                    out.append((off, info & 0xFF, self.syms[info >> 8], addend))
        return out


def find_source(name):
    pat = re.compile(r'^[A-Za-z_][\w \t\*]*\b%s\s*\([^;\n]*$' % re.escape(name), re.M)
    for path in sorted(glob.glob(os.path.join(ROOT, 'src', '**', '*.c'), recursive=True)):
        if pat.search(open(path, encoding='latin-1').read()):
            return path
    return None


def compile_c(src, workdir, want_asm=False):
    obj = os.path.join(workdir, 'out.obj')
    elf = os.path.join(workdir, 'out.elf')
    inc = os.path.join(ROOT, 'include')
    flags = SHC_FLAGS + (['-include=' + inc] if os.path.isdir(inc) else [])
    r = subprocess.run([SHC] + flags + ['-object=' + obj, src], capture_output=True, text=True)
    if r.returncode != 0 or not os.path.exists(obj):
        sys.stderr.write(r.stdout + r.stderr)
        raise SystemExit('shc failed on %s' % src)
    r = subprocess.run([ELFCNV, obj, elf], capture_output=True, text=True)
    if 'successful' not in r.stdout + r.stderr or not os.path.exists(elf):
        sys.stderr.write(r.stdout + r.stderr)
        raise SystemExit('elfcnv failed')
    asm = None
    if want_asm:
        lst = os.path.join(workdir, 'out.src')
        subprocess.run([SHC] + flags + ['-code=asmcode', '-object=' + lst, src], capture_output=True)
        asm = open(lst, encoding='latin-1').read()
    return Elf(elf), asm


def link_text(elf, addr):
    """Place .text so the first known function lands at its original address; apply relocs.
    Returns (base, bytes, {name: offset}, [unresolved])."""
    ti, ts = elf.section('.text')
    if ts is None:
        raise SystemExit('object has no .text')
    text = bytearray(elf.data(ts))
    fsyms = sorted((s['value'], s['name'][1:]) for s in elf.syms
                   if s['shndx'] == ti and s['type'] in (0, 2) and s['name'].startswith('_'))
    anchor = next(((off, n) for off, n in fsyms if n in addr), None)
    if anchor is None:
        raise SystemExit('no function of the file is in symbols.txt')
    base = addr[anchor[1]] - anchor[0]
    unresolved = []
    for off, typ, sym, addend in elf.relocs(ti):
        if typ != 1:  # R_SH_DIR32
            unresolved.append('reloc type %d at +%X' % (typ, off))
            continue
        # elfcnv writes the addend in place and leaves the RELA addend 0: use both
        a = struct.unpack_from('<I', text, off)[0] + (addend or 0)
        nm = sym['name']
        if sym['shndx'] == ti:
            v = base + sym['value']
        elif nm.startswith('_') and RUNTIME_ALIASES.get(nm[1:], nm[1:]) in addr:
            v = addr[RUNTIME_ALIASES.get(nm[1:], nm[1:])]
        else:
            unresolved.append('%s at +%X' % (nm or 'section %d' % sym['shndx'], off))
            v = 0
        struct.pack_into('<I', text, off, (v + a) & 0xFFFFFFFF)
    return base, bytes(text), dict((n, o) for o, n in fsyms), [o for o, _ in fsyms], unresolved


def disasm(code, vma):
    with tempfile.NamedTemporaryFile(suffix='.bin') as f:
        f.write(code)
        f.flush()
        out = subprocess.run([OBJDUMP, '-D', '-b', 'binary', '-m', 'sh4', '-EL',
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
            toks.append(('movl', n, rd32(ea)) if top == 0xD else ('mova', ea))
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
        elif t[0] == 'mova':
            t = ('mova', ('@%d' % pos[t[1]]) if t[1] in pos else t[1] - start)
        out.append(t)
    return out


def compare(name, addr, funcs, rom, src=None, show_asm=False, quiet=False):
    start, end = func_extent(name, addr, funcs)
    want = rom[start - BASE:end - BASE]
    src = src or find_source(name)
    if not src:
        print('%s: no C source found under src/' % name)
        return False
    with tempfile.TemporaryDirectory() as wd:
        elf, asm = compile_c(src, wd, show_asm)
    base, text, offs, starts, unresolved = link_text(elf, addr)
    if name not in offs:
        print('%s: not defined in %s' % (name, src))
        return False
    o = offs[name]
    if base + o != start:
        print('%s: lands at %08X, original at %08X (file is not a contiguous run of originals)'
              % (name, base + o, start))
    nxt = [s for s in starts if s > o]
    got = bytearray(text[o:nxt[0] if nxt else len(text)])
    # bsr to a function of the same file is encoded by SHC itself, so its displacement depends
    # on where the callee sits in *our* file (often a placeholder until the whole translation
    # unit is decompiled).  Compare it by callee name instead, like a relocation.
    byoff = dict((v, k) for k, v in offs.items())
    byaddr = dict((v, k) for k, v in addr.items())
    nbsr = 0
    for i in range(0, min(len(got), len(want)) - 1, 2):
        hg, hw = struct.unpack_from('<H', got, i)[0], struct.unpack_from('<H', want, i)[0]
        if hg >> 12 == 0xB and hw >> 12 == 0xB and hg != hw:
            dg = ((hg & 0xFFF) ^ 0x800) - 0x800
            dw = ((hw & 0xFFF) ^ 0x800) - 0x800
            tg = byoff.get(o + i + 4 + 2 * dg)
            tw = byaddr.get(start + i + 4 + 2 * dw)
            if tg and tg == tw:
                struct.pack_into('<H', got, i, hw)
                nbsr += 1
    got = bytes(got)
    if got == want:
        print('%s: MATCH (%d bytes, %s%s)' % (name, len(want), os.path.relpath(src, ROOT),
                                            ', %d bsr by name' % nbsr if nbsr else ''))
        return True
    # Same code, different layout?  (pool placement / padding / pools shared with neighbours,
    # i.e. what a file holding the whole original translation unit would fix)
    # (the compiled side is decoded at its section offsets: SHC aligned its pools to those)
    def r16o(a): return struct.unpack_from('<H', rom, a - BASE)[0]
    def r32o(a): return struct.unpack_from('<I', rom, a - BASE)[0]
    def r16c(a): return struct.unpack_from('<H', text, a)[0] if 0 <= a < len(text) - 1 else -1
    def r32c(a): return struct.unpack_from('<I', text, a)[0] if 0 <= a < len(text) - 3 else -1
    lo = layout_free(r16o, r32o, start, len(want), lambda a: byaddr.get(a))
    lc = layout_free(r16c, r32c, o, len(got), lambda a: byoff.get(a))
    if lo == lc:
        print('%s: EQUIV (same instructions, layout differs: original %d bytes, compiled %d; %s)'
              % (name, len(want), len(got), os.path.relpath(src, ROOT)))
        return False
    da, db = disasm(want, start), disasm(got, start)
    ta = ['%s %s' % (b, t) for _, b, t in da]
    tb = ['%s %s' % (b, t) for _, b, t in db]
    sm = difflib.SequenceMatcher(None, ta, tb, autojunk=False)
    ndiff = sum(max(i2 - i1, j2 - j1) for op, i1, i2, j1, j2 in sm.get_opcodes() if op != 'equal')
    print('%s: DIFF  original %d bytes, compiled %d bytes, %d differing halfwords%s'
          % (name, len(want), len(got), ndiff, ('  [unresolved: %s]' % ', '.join(unresolved)) if unresolved else ''))
    if quiet:
        return False
    w = 44
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        for k in range(max(i2 - i1, j2 - j1)):
            a = da[i1 + k] if i1 + k < i2 else None
            b = db[j1 + k] if j1 + k < j2 else None
            la = ('%08X %s %s' % (a[0], a[1], a[2]))[:w] if a else ''
            lb = ('%s %s' % (b[1], b[2]))[:w] if b else ''
            mark = '  ' if op == 'equal' else ' |' if a and b else ' <' if a else ' >'
            print('%-*s%s %s' % (w, la, mark, lb))
    if show_asm and asm:
        print('---- SHC listing ----')
        print(asm)
    return False


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('functions', nargs='*')
    ap.add_argument('--src', help='C file to compile (default: search src/)')
    ap.add_argument('--all', action='store_true', help='every function defined in src/**/*.c')
    ap.add_argument('--asm', action='store_true', help='also print the SHC assembly listing')
    ap.add_argument('--prefix', help='C text prepended to the file (diagnostic stand-in predecessor)')
    ap.add_argument('--quiet', '-q', action='store_true', help='summary line only')
    ap.add_argument('--baserom', default=os.path.join(ROOT, 'baserom', '1ST_READ.BIN'))
    a = ap.parse_args()
    addr, funcs = load_symbols()
    rom = open(a.baserom, 'rb').read()
    names = list(a.functions)
    if a.all:
        for path in sorted(glob.glob(os.path.join(ROOT, 'src', '**', '*.c'), recursive=True)):
            txt = open(path, encoding='latin-1').read()
            for m in re.finditer(r'^[A-Za-z_][\w \t\*]*?\b(\w+)\s*\([^;\n]*$', txt, re.M):
                if m.group(1) in addr and m.group(1) not in names and 'placeholder' not in m.group(0):
                    names.append(m.group(1))
    if not names:
        ap.error('no function given')
    ok = 0
    for n in names:
        if n not in addr:
            print('%s: not in symbols.txt' % n)
            continue
        src = a.src
        tmp = None
        if a.prefix:
            orig = a.src or find_source(n)
            tmp = os.path.join(os.path.dirname(orig), '_prefix_tmp.c')
            with open(tmp, 'w') as f:
                f.write(a.prefix + '\n' + open(orig, encoding='latin-1').read())
            src = tmp
        try:
            ok += compare(n, addr, funcs, rom, src, a.asm, a.quiet or a.all)
        finally:
            if tmp:
                os.remove(tmp)
    if len(names) > 1:
        print('%d/%d match' % (ok, len(names)))
    sys.exit(0 if ok == len(names) else 1)


if __name__ == '__main__':
    main()
