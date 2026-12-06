#!/usr/bin/env python3
"""Split deSPIRIA's 1ST_READ.BIN into per-function GNU as sources + data chunks.

Inputs : the original binary, config/functions.csv, config/names_all.json,
         config/lib_symbols.csv (SDK names, tools/libid.py), config/data_symbols.csv (game
         globals, tools/gen_headers.py), config/renamed.csv (old names of functions renamed by
         tools/rename.py; also the new names of functions the split finds itself, which have no
         functions.csv row), config/name_aliases.csv -- applied by apply_names()
Outputs: asm/<module>/<function>.s   one file per function (global symbol + .size)
         asm/lib_text.s, asm/lib_text2.s   library region units that .include the functions in order
         asm/game_functions.tsv            game functions: each one is its own object (section
                                           .text.<name>, see gen() and README "Per-function objects")
         asm/game_text.cls                 halfword classes of the game code (tools/tu_map.py)
         asm/game_data.s, asm/lib_data.s   data regions: labels + .incbin chunks
         linkers/1ST_READ.ld               linker script (regions at their original addresses,
                                           BSS symbols as absolute assignments)
         symbols.txt                       address name kind module [aliases]: every symbol
                                           defined; aliases = older names of the same address

Classification of each halfword in the code regions:
  insn   reached by control-flow tracing from the function entry (and its branch targets)
  pool4  word loaded by mov.l @(disp,PC)        -> .long (symbolised when it is an address)
  pool2  halfword loaded by mov.w @(disp,PC)   -> .word
  table  braf jump-table entry                 -> .word .Lcase - .Lbase
  unk    everything else (padding, unreferenced data) -> .word
Instructions the assembler would not encode identically (checked by assembling every distinct
instruction text once, and then the whole units against the original) fall back to
`.word 0xNNNN  /* mnemonic */`.
"""
import argparse, bisect, collections, csv, json, os, re, struct, subprocess, sys, tempfile

BASE = 0x8C010000
REGIONS = [  # name, start, end, kind
    ('game_text', 0x8C010000, 0x8C078468, 'code'),  # NOTES.md says 078466; that is the 2-byte pad before the 4-aligned data
    ('game_data', 0x8C078468, 0x8C0C4A00, 'data'),
    ('lib_text',  0x8C0C4A00, 0x8C165BB8, 'code'),
    ('lib_data',  0x8C165BB8, 0x8C17A5E4, 'data'),
]
BSS_END = 0x8D000000  # 16 MB main RAM
ASFLAGS = ['-little', '--isa=sh4', '--no-pad-sections']


def sext(v, bits):
    m = 1 << (bits - 1)
    return (v ^ m) - m


class Img:
    def __init__(self, path):
        self.d = open(path, 'rb').read()
        self.end = BASE + len(self.d)

    def u16(self, a):
        return struct.unpack_from('<H', self.d, a - BASE)[0]

    def u32(self, a):
        return struct.unpack_from('<I', self.d, a - BASE)[0]


def objdump_text(objdump, path):
    """addr -> 'mnemonic operands' for every halfword (objdump -D linear sweep)."""
    out = subprocess.run([objdump, '-D', '-b', 'binary', '-m', 'sh4', '-EL',
                          '--adjust-vma=0x%X' % BASE, path], capture_output=True, text=True, check=True).stdout
    txt = {}
    for line in out.splitlines():
        m = re.match(r'^([0-9a-f]{8}):\t[0-9a-f]{2} [0-9a-f]{2} \s*\t(.*)$', line)
        if m:
            t = m.group(2).split('\t!')[0].strip()
            txt[int(m.group(1), 16)] = re.sub(r'\s+', ' ', t.replace('\t', ' ')).strip()
    return txt


# ---------------------------------------------------------------- classification
def flow(op, pc):
    hi = op >> 12
    if hi == 0xA:
        return 'bra', pc + 4 + sext(op & 0xFFF, 12) * 2
    if hi == 0xB:
        return 'bsr', pc + 4 + sext(op & 0xFFF, 12) * 2
    t = op >> 8
    if t in (0x89, 0x8B):
        return 'bc', pc + 4 + sext(op & 0xFF, 8) * 2
    if t in (0x8D, 0x8F):
        return 'bcs', pc + 4 + sext(op & 0xFF, 8) * 2
    if op & 0xF0FF == 0x402B:
        return 'jmp', (op >> 8) & 15
    if op & 0xF0FF in (0x400B, 0x0003):
        return 'call', None
    if op & 0xF0FF == 0x0023:
        return 'braf', (op >> 8) & 15
    if op in (0x000B, 0x002B):
        return 'ret', None
    return None


def pcrel_target(op, pc):
    """(kind, target) for PC-relative data accesses."""
    if op >> 12 == 0xD:
        return 'l', (pc & ~3) + 4 + (op & 0xFF) * 4
    if op >> 12 == 0x9:
        return 'w', pc + 4 + (op & 0xFF) * 2
    if op >> 8 == 0xC7:
        return 'a', (pc & ~3) + 4 + (op & 0xFF) * 4
    return None


def classify(img, funcs, regions, txt=None, hidden_regions=None, overrides=None):
    cls = {}          # addr -> 'insn' | 'pool4' | 'pool4b' | 'pool2' | 'table'
    tables = {}       # table entry addr -> (base, target)
    def trace(start, end, cls=cls, tables=tables):
        work = [start]
        seen = set()
        while work:
            pc = work.pop()
            regs = {}
            while start <= pc < end and pc not in seen:
                seen.add(pc)
                if cls.get(pc, 'insn') != 'insn':
                    break           # ran into data: stop this path
                cls[pc] = 'insn'
                op = img.u16(pc)
                pr = pcrel_target(op, pc)
                if pr:
                    k, la = pr
                    if k == 'l' and BASE <= la and la + 4 <= img.end:
                        regs[(op >> 8) & 15] = img.u32(la)
                        if cls.get(la) != 'insn' and cls.get(la + 2) != 'insn':
                            cls[la] = 'pool4'; cls[la + 2] = 'pool4b'
                    elif k == 'w' and BASE <= la < img.end:
                        regs.pop((op >> 8) & 15, None)
                        if cls.get(la) != 'insn':
                            cls.setdefault(la, 'pool2')
                    elif k == 'a':
                        regs['mova'] = la
                f = flow(op, pc)
                if not f:
                    pc += 2
                    continue
                kind, x = f
                if kind == 'bc':
                    work.append(x); pc += 2; continue
                if kind == 'bcs':
                    work.append(x)
                    if start <= pc + 2 < end: seen.discard(pc + 2); work.append(pc + 2)
                    break
                slot = pc + 2
                if start <= slot < end and slot not in seen:
                    seen.add(slot)
                    if cls.get(slot, 'insn') == 'insn':
                        cls[slot] = 'insn'
                        sop = img.u16(slot)
                        spr = pcrel_target(sop, slot)
                        if spr and spr[0] == 'l' and BASE <= spr[1] and spr[1] + 4 <= img.end \
                                and cls.get(spr[1]) != 'insn' and cls.get(spr[1] + 2) != 'insn':
                            cls[spr[1]] = 'pool4'; cls[spr[1] + 2] = 'pool4b'
                        elif spr and spr[0] == 'w' and BASE <= spr[1] < img.end and cls.get(spr[1]) != 'insn':
                            cls.setdefault(spr[1], 'pool2')
                if kind == 'bra':
                    work.append(x); break
                if kind in ('bsr', 'call'):
                    pc += 4; regs = {}; continue
                if kind == 'jmp':
                    t = regs.get(x)
                    if t is not None and start <= t < end and not t & 1:
                        work.append(t)
                    break
                if kind == 'braf':
                    base = pc + 4
                    tab = regs.get('mova')
                    if tab is not None and start <= tab < end:
                        a, lo = tab, end
                        tgts = []
                        while a < lo and a + 2 <= end:
                            t = base + sext(img.u16(a), 16)
                            if not (start <= t < end) or t & 1 or t <= a:
                                break
                            tgts.append((a, t)); lo = min(lo, t); a += 2
                        for a, t in tgts:
                            cls[a] = 'table'; tables[a] = (base, t); work.append(t)
                    break
                break   # rts / rte
        return seen

    for start, end, name, mod in funcs:
        trace(start, end)
    # functions functions.csv does not list (unreferenced, or reached only through tables the
    # scanner did not follow): an unclassified run that starts, after nop/zero padding, with a
    # function prologue is traced as a new function; repeat until nothing new turns up.
    extra = []
    bounds = sorted((f[0], f[1], f[3]) for f in funcs)
    while True:
        new = []
        for start, end, mod in bounds:
            a = start
            while a < end:
                if a in cls:
                    a += 2; continue
                b = a
                while b < end and img.u16(b) in (0x0009, 0x0000) and b not in cls:
                    b += 2
                if b < end and b not in cls and is_prologue(img.u16(b)) and \
                        (b == a or a - 2 >= start and cls.get(a - 2) == 'insn'):
                    new.append((b, end, mod))
                    trace(b, end)
                while a < end and a not in cls:
                    a += 2
        if not new:
            break
        extra += new
    hidden = find_hidden(img, cls, tables, trace, bounds, hidden_regions or [], txt or {}, overrides or {},
                         [b for b, e, m in extra])
    return cls, tables, extra, hidden


# dead epilogue / padding alphabet: add #+n,r15; lds.l @r15+,pr; mov.l @r15+,rN; fmov.s @r15+,frN;
# rts; nop; 0x0000 padding
def _epi(op):
    return (op >> 8 == 0x7F and not op & 0x80) or op == 0x4F26 or op & 0xF0FF == 0x60F6 or \
        op & 0xF0FF == 0xF0F9 or op in (0x000B, 0x0009, 0x0000)


def _pop(op):
    """frame teardown: add #+n,r15 / add r1,r15 / lds.l @r15+,pr / mov.l @r15+,rN / fmov.s @r15+,frN"""
    return (op >> 8 == 0x7F and not op & 0x80) or op in (0x3F1C, 0x4F26) or op & 0xF0FF == 0x60F6 or \
        op & 0xF0FF == 0xF0F9


def _frame_epilogue(img, f):
    """The epilogue SHC pairs with the prologue of the function at f (normalised: the pc-relative
    displacement of `mov.w #big,r1` dropped): push rN -> pop rN, sts.l pr -> lds.l pr,
    add #-n -> add #n, mov.w #big,r1; sub r1,r15 -> mov.w; add r1,r15, fmov push -> pop; then
    rts; nop."""
    pops, a = [], f
    while True:
        op = img.u16(a)
        if op & 0xFF0F == 0x2F06:                         # mov.l rN,@-r15
            pops.append(0x60F6 | (op & 0xF0) << 4)
        elif op == 0x4F22:                                # sts.l pr,@-r15
            pops.append(0x4F26)
        elif op & 0xFF0F == 0xFF0B:                       # fmov.s frN,@-r15
            pops.append(0xF0F9 | (op & 0xF0) << 4)
        elif op >> 8 == 0x7F and op & 0x80:               # add #-n,r15
            pops.append(0x7F00 | (-((op & 0xFF) - 256)) & 0xFF)
        elif op >> 8 == 0x91 and img.u16(a + 2) == 0x3F18:  # mov.w #n,r1; sub r1,r15
            pops.append(0x3F1C); pops.append(0x9100); a += 2
        else:
            break
        a += 2
    return pops[::-1] + [0x000B, 0x0009]


def _empty_fn(img, cls, run, p, a, mod, fstart):
    """`rts; nop` at p (inside the unreached run [run, a) of the function starting at fstart)
    is an empty function `void f(void) {}` unless it is that function's dead epilogue. SHC emits
    a dead epilogue (explicit trailing `return`) as the frame teardown that matches the
    prologue + rts + nop, right after the code or after the literal pool dumped there (pool
    words loaded with mova are not classified, so the run can start inside a pool). So the
    halfwords ending at p+4 are a dead epilogue when they equal _frame_epilogue(fstart) and no rts
    of the run comes before them. Anything else -- a second rts/nop after a dead epilogue, a bare
    rts/nop after a framed function's code or pool -- is an empty function (master_0481c4,
    menu3_063df0, pad_064ec0). The SDK runtime (hand asm) is skipped."""
    if mod == 'crt' or p + 2 >= a or img.u16(p) != 0x000B or img.u16(p + 2) != 0x0009:
        return False

    x = run - 2                         # the enclosing function's last traced rts
    while x > fstart and not (cls.get(x) == 'insn' and img.u16(x) == 0x000B):
        x -= 2
    if img.u16(x + 2) != 0x0009:
        return False                    # delay slot filled: optimised code (pos_parse), not SHC -optimize=0

    def norm(z):                        # pc-relative displacement of mov.w #big,r1 differs per copy
        return img.u16(z) & 0xFF00 if img.u16(z) >> 8 == 0x91 else img.u16(z)
    want = _frame_epilogue(img, fstart)
    ws = p + 4 - 2 * len(want)
    if ws >= run and [norm(z) for z in range(ws, p + 4, 2)] == want and \
            0x000B not in [img.u16(z) for z in range(run, ws, 2)]:
        return False                    # the dead epilogue
    return True


def find_hidden(img, cls, tables, trace, bounds, regions, txt, overrides, extra_starts=()):
    """Functions hidden inside another function's extent (functions.csv missed them): SHC never
    emits unreachable code except a dead epilogue (`return` at the end of a function), so code
    that the enclosing function's control flow does not reach, after its rts/bra + delay slot
    [+ literal pool] [+ dead epilogue] [+ 0x0000 padding], is a function of its own when it
      * starts like an entry: a call target anywhere (bsr target, a traced literal-pool word,
        a 4-aligned word of the data region = a function pointer), or an SHC prologue
        (sts.l pr / mov.l rN,@-r15 / add #-n,r15 / fmov.s frN,@-r15), or -- weakest -- it is
        plain code (leaf function) that is reached by no fall-through, and
      * traces cleanly: every path ends in rts inside the extent, decodes, and never runs into
        the enclosing function's code or literal pools.
    Repeats until nothing new turns up (a hidden function's pool can hide the next one).
      * or it is an empty function: an unreached `rts; nop` that is not a dead epilogue
        (_empty_fn; tier `empty`).
    Returns [(address, end of its region, module, tier)] with tier call|prologue|leaf|empty|override."""
    refs = set()
    for a, c in list(cls.items()):
        if c == 'insn':
            op = img.u16(a)
            f = flow(op, a)
            if f and f[0] == 'bsr':
                refs.add(f[1])
        elif c == 'pool4' and not a & 3:
            refs.add(img.u32(a))
    for s, e in regions:                       # function pointers in the data regions
        for a in range(s, e - 3, 4):
            v = img.u32(a)
            if 0x8C010000 <= v < 0x8C078468 and not v & 1:
                refs.add(v)
    out = []
    empties = False                    # empty functions last: they need every enclosing function's start
    while True:
        new = []
        fstarts = sorted({b[0] for b in bounds} | set(extra_starts) | {h[0] for h in out})
        for start, end, mod in bounds:
            if not (0x8C010000 <= start < 0x8C078468):
                continue
            a = start
            while a < end:
                if a in cls:
                    a += 2; continue
                run = a
                while a < end and a not in cls:
                    a += 2
                lead = True            # still in padding / dead epilogue after the unreachable point
                for p in range(run, a, 2):
                    op = img.u16(p)
                    tier = 'override' if p in overrides else 'call' if p in refs else \
                        'prologue' if is_prologue(op) else 'leaf' if lead and not _epi(op) else \
                        'empty' if empties and _empty_fn(img, cls, run, p, a, mod, max(
                            f for f in fstarts if f <= run)) else None
                    if not _epi(op):
                        lead = False
                    if not tier:
                        continue
                    # dry-run trace into an overlay: must stay clean
                    c2 = collections.ChainMap({}, cls)
                    seen = trace(p, end, c2, collections.ChainMap({}, tables))
                    ins = [x for x in seen if c2.get(x) == 'insn']
                    bad = any(x in cls for x in seen)     # ran into traced code or pool words
                    bad |= any(txt.get(x, '').startswith('.word') for x in ins)
                    bad |= not any(img.u16(x) in (0x000B, 0x002B) for x in ins)
                    if tier == 'leaf' and (mod == 'crt' or len(ins) < 3 or any(
                            x != p and (x in refs or is_prologue(img.u16(x))) or _pop(img.u16(x)) for x in ins)):
                        # too short; runs into a stronger entry; pops a frame it never pushed (the
                        # tail of a dead epilogue); or the SDK runtime (hand asm with several entries)
                        bad = True
                    if bad and tier != 'override':
                        continue
                    trace(p, end)
                    new.append((p, end, mod, tier))
                    break
        if not new:
            if empties:
                break
            empties = True
            continue
        out += new
    return out


def read_hidden_overrides(root):
    """config/hidden_functions.csv: address,name,evidence -- hidden functions the heuristic of
    find_hidden() misses (each row says why it is a function). {address: name or ''}."""
    p = os.path.join(root, 'config', 'hidden_functions.csv')
    out = {}
    if os.path.exists(p):
        for r in csv.DictReader(l for l in open(p) if not l.startswith('#')):
            out[int(r['address'], 16)] = r['name'].strip()
    return out


def _frame_size(img, s):
    """Stack frame of a non-leaf SHC function: n of `add #-n,r15` in its prologue (sts.l pr seen)."""
    pr, n = False, None
    for a in range(s, s + 32, 2):
        op = img.u16(a)
        if op == 0x4F22:
            pr = True
        elif op >> 8 == 0x7F and op & 0x80:
            n = 0x100 - (op & 0xFF)
            break
        elif not is_prologue(op):
            break
    return n if pr else None


def find_tails(img, funcs):
    """functions.csv starts that are tails of the function before them, not functions: SHC reaches
    them with far `goto` jumps (`mov.l #tail+n,rN; jmp @rN`, jump-table words) from the function
    before, they use that function's stack frame and end in its epilogue. A start T is merged into
    its predecessor P (same module, game code) when
      * T does not start with a prologue,
      * T pops P's frame without pushing one: `add #n,r15; lds.l @r15+,pr` before any
        `sts.l pr,@-r15` in T, with n = P's `add #-n,r15`,
      * every 4-aligned word of the image that holds an address inside T lies in P or T (P's
        pools / jump tables), and there is at least one.
    Applied to the final list (functions.csv + split's extra and hidden functions). Repeats (a
    merged tail can be followed by the next). Returns (merged funcs, [(T, name, P name, frame,
    refs)]). Map pass 4: battle_alua_draw_status, nop_21f78, battle_021f82."""
    vals = []
    for off in range(0, len(img.d) - 3, 4):
        v = struct.unpack_from('<I', img.d, off)[0]
        if 0x8C010000 <= v < 0x8C078468:
            vals.append((v, BASE + off))
    vals.sort()
    out, fs, i = [], list(funcs), 1
    while i < len(fs):
        ps, pe, pn, pm = fs[i - 1]
        ts, te, tn, tm = fs[i]
        if 0x8C010000 <= ts < 0x8C078468 and pm == tm and pe == ts and not is_prologue(img.u16(ts)):
            frame = _frame_size(img, ps)
            pops = set()
            for a in range(ts, te - 2, 2):
                op = img.u16(a)
                if op == 0x4F22:
                    break
                if op >> 8 == 0x7F and 0 < op & 0xFF < 0x80 and img.u16(a + 2) == 0x4F26:
                    pops.add(op & 0xFF)
            lo = bisect.bisect_left(vals, (ts, 0))
            hi = bisect.bisect_left(vals, (te, 0))
            refs = [r for v, r in vals[lo:hi]]
            if frame and frame in pops and refs and all(ps <= r < te for r in refs):
                fs[i - 1] = (ps, te, pn, pm)
                del fs[i]
                out.append((ts, tn, pn, frame, len(refs)))
                continue
        i += 1
    return fs, out


def is_prologue(op):
    return (op & 0xFF0F) == 0x2F06 or op == 0x4F22 or (op >> 8 == 0x7F and op & 0x80) or (op & 0xFF0F) == 0xFF0B


# ---------------------------------------------------------------- emission
class Syms:
    def __init__(self, funcs, data_labels, bss, dnames=None):
        self.fa = [f[0] for f in funcs]
        self.fn = {f[0]: f[2] for f in funcs}
        self.data = sorted(data_labels)
        self.bss = bss
        self.dn = dnames or {}

    def expr(self, v, img_end):
        if BASE <= v < img_end:
            if any(s <= v < e for _, s, e, k in REGIONS if k == 'data'):
                i = bisect.bisect_right(self.data, v) - 1
                d = self.data[i]
                return self.dn.get(d, 'D_%08X' % d) + ('+0x%X' % (v - d) if v != d else '')
            i = bisect.bisect_right(self.fa, v) - 1
            f = self.fa[i]
            return self.fn[f] + ('+0x%X' % (v - f) if v != f else '')
        if img_end <= v < BSS_END:
            return self.dn.get(v, 'B_%08X' % v)
        return None


GENERIC_NAME = re.compile(r'^(func_|lib_|library_|D_|B_|sub_|FUN_|unk_)|^\w+_[0-9a-f]{5,8}$')


def apply_names(root, funcs, data_labels, bss):
    """SDK names (config/lib_symbols.csv) and game data names (config/data_symbols.csv).

    Functions: exact/masked SDK matches always take the SDK name (the old guess becomes an
    alias); neighbourhood-/reloc-inferred ones only replace a generic name (lib_..., func_...,
    <module>_<hex>). Several SDK names at one address (memcpy/memmove): the current name stays
    primary if it is one of them, else the first in the CSV; the rest become aliases.
    Data/BSS: SDK data names (exact/data, reloc-inferred/data|bss) first, then the game names
    of data_symbols.csv, each only at an existing D_/B_ label and only if the name is not taken.
    Names already used elsewhere are skipped (counted in the report).
    Returns (funcs, {addr: data name}, {primary name: [aliases]}, report)."""
    rep = collections.Counter()
    sdk = collections.defaultdict(list)
    p = os.path.join(root, 'config', 'lib_symbols.csv')
    for r in (csv.DictReader(open(p)) if os.path.exists(p) else []):
        sdk[int(r['address'], 16)].append((r['name'], r['match_kind']))
    fstart = {f[0] for f in funcs}
    taken = {}                       # name -> address
    for s, e, n, m in funcs:
        taken[n] = s
    # old names of functions renamed by tools/rename.py (config/renamed.csv) are reserved for
    # their address before any SDK or data name is applied, so no other symbol can take one; they
    # become aliases of the function's primary name below. A row that cannot be honoured (old
    # name already owned by another address, or still the primary name) stops the split.
    p = os.path.join(root, 'config', 'renamed.csv')
    renamed_rows = [(int(r['address'], 16), r['old_name'].strip())
                    for r in (csv.DictReader(l for l in open(p) if not l.startswith('#'))
                              if os.path.exists(p) else [])]
    bad = []
    for a, old in renamed_rows:
        if a not in fstart or taken.get(old, a) != a:
            bad.append('0x%08X %s' % (a, old)); continue
        taken[old] = a
    if bad:
        sys.exit('split.py: config/renamed.csv rows that cannot become aliases (no function at the '
                 'address, or the old name is owned by another address): '
                 + ', '.join(bad))
    for d in data_labels:
        taken['D_%08X' % d] = d
    for b in bss:
        taken['B_%08X' % b] = b
    aliases = collections.defaultdict(list)
    newname = {a: [(n, k) for n, k in sdk[a] if '/' not in k] for a in fstart if a in sdk}
    out = []
    for s, e, n, m in funcs:
        rows = newname.get(s)
        if rows:
            names = [x for x, k in rows]
            strong = any(k in ('exact', 'masked') for x, k in rows)
            if n in names:
                prim = n; rep['func_agree'] += 1
            elif strong or GENERIC_NAME.match(n):
                cand = [x for x in names if taken.get(x, s) == s]
                if cand:
                    prim = cand[0]
                    rep['func_renamed_' + ('conflict' if not GENERIC_NAME.match(n) else 'generic')] += 1
                else:
                    prim = n; rep['func_name_clash'] += 1
            else:
                prim = n; rep['func_inferred_kept_existing'] += 1
            if prim != n:
                del taken[n]; taken[prim] = s
                aliases[prim].append(n)
            for x in names:
                if x != prim and x not in taken:
                    taken[x] = s; aliases[prim].append(x)
            n = prim
        out.append((s, e, n, m))
    # data / bss
    dn = {}
    labels = set(data_labels) | set(bss)
    cands = collections.defaultdict(list)
    for a, rows in sdk.items():
        for x, k in rows:
            if k.split('/')[-1] in ('data', 'bss'):
                cands[a].append((x, 'sdk'))
    p = os.path.join(root, 'config', 'data_symbols.csv')
    for r in (csv.DictReader(open(p)) if os.path.exists(p) else []):
        cands[int(r['address'], 16)].append((r['name'], 'game'))
    clashes = []
    for a in sorted(cands):
        if a not in labels:
            rep['data_no_label'] += len(cands[a]); continue
        old = ('D_%08X' if a in data_labels else 'B_%08X') % a
        prim = old
        for x, src in cands[a]:
            if not re.match(r'^[A-Za-z_]\w*$', x):     # 'g_units[3].f_000': a field, not a symbol
                rep['data_field_ref_skipped'] += 1; continue
            if x == prim or x in aliases[prim]:
                continue
            if x in taken and taken[x] != a:
                rep['data_name_clash'] += 1; clashes.append((a, x, taken[x])); continue
            if prim == old:
                del taken[old]; taken[x] = a; dn[a] = prim = x; aliases[prim].append(old)
                rep['data_named_' + src] += 1
            else:
                taken[x] = a; aliases[prim].append(x); rep['data_alias_' + src] += 1
    # functions renamed by tools/rename.py (config/renamed.csv, reserved in taken above): the old
    # name stays an alias of the function's primary name at that address
    prim_of = {s: n for s, e, n, m in out}
    for a, old in renamed_rows:
        prim = prim_of[a]
        if old == prim or taken.get(old) != a:
            sys.exit('split.py: config/renamed.csv old name %s of 0x%08X lost to %s'
                     % (old, a, prim if old == prim else '0x%08X' % taken.get(old, 0)))
        aliases[prim].append(old); rep['renamed_alias'] += 1
    # descriptive names with evidence (config/name_aliases.csv) as further aliases
    p = os.path.join(root, 'config', 'name_aliases.csv')
    prim_at = {n: s for s, e, n, m in out}
    prim_at.update({v: a for a, v in dn.items()})
    for b in labels:
        if b not in dn:              # a named label's primary name is its data name
            prim_at.setdefault(('D_%08X' if b in data_labels else 'B_%08X') % b, b)
    byaddr = {v: k for k, v in prim_at.items()}
    for r in (csv.DictReader(l for l in open(p) if not l.startswith('#')) if os.path.exists(p) else []):
        sym = r['symbol'].strip()
        a = int(sym, 16) if sym.startswith('0x') else prim_at.get(sym)
        if a is None:
            a = taken.get(sym)
        prim = byaddr.get(a)
        if prim is None or r['alias'] in taken:
            rep['alias_skipped'] += 1; continue
        taken[r['alias']] = a; aliases[prim].append(r['alias']); rep['alias_named'] += 1
    rep = dict(sorted(rep.items()))
    rep['data_clash_examples'] = ['0x%08X %s (taken by 0x%08X)' % c for c in clashes[:8]]
    return out, dn, {k: v for k, v in aliases.items() if v}, rep


def lab(a):
    return '.L%08X' % a


PEROBJ_UNITS = ('game_text',)   # regions whose functions are assembled as one object each


def gen(img, funcs, cls, tables, txt, raw_force, syms, unit_of, outdir):
    """Write per-function sources. Returns stats + per-unit include lists.

    Functions of a PEROBJ_UNITS region are written as standalone objects (section
    .text.<name>, see the module docstring); everything they reference outside their own
    address range is resolved by the linker or encoded raw:
      bra/bsr          -> xbra/xbsr macro (include/macro.inc): .word + explicit R_SH_IND12W
      mov.l/mov.w/mova, bt/bf, jump-table entries -> .word 0xNNNN /* mnemonic */ (st 'xraw')
    """
    st = collections.Counter()
    fstart = {f[0]: f[2] for f in funcs}
    lines_of = {}    # path -> {line number: address}
    # first pass: decide items and collect label targets
    items_by_func = []
    labels = set()
    for start, end, name, mod in funcs:
        items = []   # (addr, size, kind, payload)
        per = unit_of(start) in PEROBJ_UNITS
        a = start
        while a < end:
            c = cls.get(a)
            if c == 'pool4' and a + 4 <= end and not a & 3:
                items.append((a, 4, 'pool4', None)); a += 4; continue
            if c == 'insn' and a not in raw_force:
                op = img.u16(a)
                t = txt.get(a, '')
                ok = not t.startswith('.word')
                pr = pcrel_target(op, a)
                f = flow(op, a)
                tgt = None
                if pr:
                    tgt = pr[1]
                elif f and f[0] in ('bra', 'bsr', 'bc', 'bcs'):
                    tgt = f[1]
                if per and ok and tgt is not None and not start <= tgt < end:
                    e = syms.expr(tgt, img.end) if f and f[0] in ('bra', 'bsr') else None
                    if e and any(s <= tgt < e_ for _, s, e_, k in REGIONS if k == 'code'):
                        items.append((a, 2, 'xbr', (f[0], e))); a += 2; continue
                    if unit_of(tgt) == unit_of(a):
                        st['xraw'] += 1          # symbolic in a region unit, raw as an object
                    ok = False
                elif tgt is not None and unit_of(tgt) != unit_of(a):
                    ok = False
                if ok:
                    items.append((a, 2, 'insn', tgt)); a += 2; continue
                items.append((a, 2, 'rawinsn', None)); a += 2; continue
            if c == 'table':
                if per and not all(start <= x < end for x in tables[a]):
                    st['xraw'] += 1
                    items.append((a, 2, 'pool2', None)); a += 2; continue
                items.append((a, 2, 'table', tables[a])); a += 2; continue
            if c == 'pool2':
                items.append((a, 2, 'pool2', None)); a += 2; continue
            items.append((a, 2, 'unk', None)); a += 2
        items_by_func.append(items)
        for it in items:
            if it[2] == 'insn' and it[3] is not None:
                labels.add(it[3])
            elif it[2] == 'table':
                labels.update(it[3])
    # split any pool4 that a label points into the middle of
    for items in items_by_func:
        for i, it in enumerate(items):
            if it[2] == 'pool4' and it[0] + 2 in labels:
                items[i:i + 1] = [(it[0], 2, 'unk', None), (it[0] + 2, 2, 'unk', None)]
    units = collections.defaultdict(list)
    numeric = symbolic = 0
    for (start, end, name, mod), items in zip(funcs, items_by_func):
        L = ['/* %s  0x%08X..0x%08X  module %s */' % (name, start, end, mod)]
        if unit_of(start) in PEROBJ_UNITS:
            # own section; aligned to 4 so PC-relative pool loads and .long alignment are
            # computed as in the final image. A function at 2 mod 4 starts after a 2-byte pad
            # (copy of the halfword before it), and the linker places the section 2 bytes early.
            L += ['\t.include "include/macro.inc"', '\t.section .text.%s, "ax"' % name, '\t.balign 4']
            if start & 2:
                L.append('\t.word 0x%04X  /* pad: overlaps the previous object at link time */' % img.u16(start - 2))
        L += ['\t.global %s' % name, '\t.type %s, @function' % name, '%s:' % name]
        lm = {}
        for a, size, kind, p in items:
            if a in labels:
                L.append('%s:' % lab(a))
            lm[len(L) + 1] = a
            if kind == 'insn':
                t = txt[a]
                if p is not None:
                    ref = fstart.get(p, lab(p)) if pcrel_target(img.u16(a), a) is None else lab(p)
                    t = re.sub(r'0x%x\b' % p, ref, t, count=1)
                L.append('\t' + t)
                st[unit_of(a), 'insn'] += 2
            elif kind == 'xbr':
                L.append('\tx%s %s' % p)
                st[unit_of(a), 'insn'] += 2; st['xbr'] += 1
            elif kind == 'rawinsn':
                L.append('\t.word 0x%04X /* %s */' % (img.u16(a), txt.get(a, '?')))
                st[unit_of(a), 'rawinsn'] += 2
            elif kind == 'pool4':
                v = img.u32(a)
                e = syms.expr(v, img.end)
                if e:
                    L.append('\t.long %s' % e); symbolic += 1
                else:
                    L.append('\t.long 0x%08X' % v); numeric += 1
                st[unit_of(a), 'pool'] += 4
            elif kind == 'pool2':
                L.append('\t.word 0x%04X' % img.u16(a)); st[unit_of(a), 'pool'] += 2
            elif kind == 'table':
                L.append('\t.word %s - %s' % (lab(p[1]), lab(p[0]))); st[unit_of(a), 'pool'] += 2
            else:
                L.append('\t.word 0x%04X' % img.u16(a)); st[unit_of(a), 'unk'] += 2
        L.append('\t.size %s, . - %s' % (name, name))
        path = os.path.join('asm', mod, name + '.s')
        lines_of[path] = lm
        os.makedirs(os.path.join(outdir, 'asm', mod), exist_ok=True)
        with open(os.path.join(outdir, path), 'w') as fh:
            fh.write('\n'.join(L) + '\n')
        units[unit_of(start)].append(path)
    # base labels of tables (braf pc+4) may sit in the delay-slot successor; ensure all labels exist
    return st, units, numeric, symbolic, labels, lines_of


def write_units(units, outdir):
    for u, paths in units.items():
        if u in PEROBJ_UNITS:
            continue
        with open(os.path.join(outdir, 'asm', u + '.s'), 'w') as fh:
            fh.write('\t.section .text, "ax"\n')
            for p in paths:
                fh.write('\t.include "%s"\n' % p)


def write_data(img, data_labels, outdir, baserom_name, dn):
    for name, s, e, k in REGIONS:
        if k != 'data':
            continue
        cuts = sorted({s, *[d for d in data_labels if s <= d < e]})
        L = ['\t.section .data, "aw"']
        for i, c in enumerate(cuts):
            n = cuts[i + 1] if i + 1 < len(cuts) else e
            lb = dn.get(c, 'D_%08X' % c)
            if c != s or c in data_labels:
                L += ['\t.global %s' % lb, '\t.type %s, @object' % lb, '%s:' % lb]
            L.append('\t.incbin "%s", 0x%X, 0x%X' % (baserom_name, c - BASE, n - c))
            if c != s or c in data_labels:
                L.append('\t.size %s, . - %s' % (lb, lb))
        with open(os.path.join(outdir, 'asm', name + '.s'), 'w') as fh:
            fh.write('\n'.join(L) + '\n')


def write_ld(bss, outdir, dn, funcs):
    entry = [n for s, e, n, m in funcs if s == BASE]       # the startup stub at 0x8C010000
    if len(entry) != 1:
        sys.exit('split.py: no single function at 0x%08X for the linker ENTRY' % BASE)
    L = ['/* generated by tools/split.py */', 'OUTPUT_ARCH(sh)', 'ENTRY(%s)' % entry[0], 'SECTIONS', '{']
    for name, s, e, k in REGIONS:
        sec = '.text' if k == 'code' else '.data'
        if name in PEROBJ_UNITS:
            L.append('    INCLUDE build/%s.ld  /* one output section per function: tools/objects.py */' % name)
            continue
        L.append('    .%s 0x%08X : { build/asm/%s.o(%s) }' % (name, s, name, sec))
        L.append('    ASSERT(ADDR(.%s) + SIZEOF(.%s) == 0x%08X, "%s size mismatch")' % (name, name, e, name))
    L += ['    /DISCARD/ : { *(*) }', '}', '']
    for b in sorted(bss):
        L.append('%s = 0x%08X;' % (dn.get(b, 'B_%08X' % b), b))
    with open(os.path.join(outdir, 'linkers', '1ST_READ.ld'), 'w') as fh:
        fh.write('\n'.join(L) + '\n')


def check_insns(asm, objcopy, texts):
    """Assemble each distinct non-PC-relative instruction text; return the set that round-trips."""
    texts = sorted(texts)
    good = set()
    with tempfile.TemporaryDirectory() as td:
        remaining = list(texts)
        for _ in range(20):
            src = os.path.join(td, 't.s'); obj = os.path.join(td, 't.o')
            open(src, 'w').write('\t.text\n' + ''.join('\t%s\n' % t for t in remaining))
            r = subprocess.run([asm, *ASFLAGS, src, '-o', obj], capture_output=True, text=True)
            bad = {int(m.group(1)) - 2 for m in re.finditer(r't\.s:(\d+): Error', r.stderr)}
            if not bad and r.returncode == 0:
                break
            remaining = [t for i, t in enumerate(remaining) if i not in bad]
        else:
            return good
        binf = os.path.join(td, 't.bin')
        subprocess.run([objcopy, '-O', 'binary', '-j', '.text', obj, binf], check=True)
        raw = open(binf, 'rb').read()
        enc = {}
        for i, t in enumerate(remaining):
            enc[t] = raw[i * 2:i * 2 + 2]
    return enc


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('baserom')
    ap.add_argument('--asm', default='sh-elf-as')
    ap.add_argument('--ld', default='sh-elf-ld')
    ap.add_argument('--objdump', default='sh-elf-objdump')
    ap.add_argument('--objcopy', default='sh-elf-objcopy')
    ap.add_argument('--out', default='.')
    a = ap.parse_args()
    img = Img(a.baserom)
    root = a.out
    rows = list(csv.DictReader(open(os.path.join(root, 'config', 'functions.csv'))))
    names = json.load(open(os.path.join(root, 'config', 'names_all.json')))
    # library functions found inside the nominal library-data range (NOTES.md map): the tail of
    # that range from the first such function on is code (lib_text2)
    stray = [int(r['address'], 16) for r in rows if 0x8C165BB8 <= int(r['address'], 16) < 0x8C17A5E4]
    if stray:
        REGIONS[3] = ('lib_data', 0x8C165BB8, min(stray), 'data')
        REGIONS.append(('lib_text2', min(stray), 0x8C17A5E4, 'code'))
    code_regions = [(s, e, n) for n, s, e, k in REGIONS if k == 'code']
    starts = sorted(int(r['address'], 16) for r in rows)
    meta = {int(r['address'], 16): r for r in rows}
    funcs = []
    for i, s in enumerate(starts):
        reg_end = next(e for rs, e, n in code_regions if rs <= s < e)
        e = min(starts[i + 1], reg_end) if i + 1 < len(starts) else reg_end
        nm = names.get('0x%x' % s, meta[s]['name'])
        funcs.append((s, e, nm, meta[s]['module']))
    # every byte of each code region must be owned by a function
    for rs, re_, n in code_regions:
        assert any(f[0] == rs for f in funcs), n

    def unit_of(x):
        for n, s, e, k in REGIONS:
            if s <= x < e:
                return n
        return None

    txt = objdump_text(a.objdump, a.baserom)
    overrides = read_hidden_overrides(root)
    cls, tables, extra, hidden = classify(img, funcs, code_regions, txt,
                                          [(s, e) for n, s, e, k in REGIONS if k == 'data'], overrides)
    # SDK functions identified byte for byte (config/lib_symbols.csv, exact/masked) that start
    # inside another library function's extent (e.g. njPrintColor = njPrintSize+0xC, which game
    # code calls): a function start of their own (a label in the library unit; the classification
    # is left as it is), so references get the SDK name
    have = {f[0] for f in funcs} | {b for b, e, m in extra} | {b for b, e, m, t in hidden}
    sdk_inner = []
    for r in csv.DictReader(open(os.path.join(root, 'config', 'lib_symbols.csv'))):
        x = int(r['address'], 16)
        if r['match_kind'] in ('exact', 'masked') and x not in have and not x & 1 and \
                any(rs <= x < e and n != 'game_text' for rs, e, n in code_regions) and \
                cls.get(x) in (None, 'insn'):
            have.add(x)
            sdk_inner.append((x, None, r['name'], next(f[3] for f in reversed(funcs) if f[0] < x)))
    if extra or hidden or sdk_inner:
        allf = sorted(funcs + [(b, None, 'func_%08x' % b, mod) for b, e, mod in extra] +
                      [(b, None, overrides.get(b) or '%s_%06x' % (mod, b & 0xFFFFFF), mod) for b, e, mod, t in hidden] +
                      sdk_inner)
        funcs = [(s, allf[i + 1][0] if i + 1 < len(allf) and any(rs <= allf[i + 1][0] < re_ and rs <= s < re_
                  for rs, re_, n in code_regions) else next(re_ for rs, re_, n in code_regions if rs <= s < re_), nm, mod)
                 for i, (s, e, nm, mod) in enumerate(allf)]
    # functions found by the split itself (func_<address>, <module>_<hex>) have no row in
    # config/functions.csv: their rename (tools/rename.py) is taken from config/renamed.csv
    p = os.path.join(root, 'config', 'renamed.csv')
    ren = collections.defaultdict(dict)
    for r in (csv.DictReader(l for l in open(p) if not l.startswith('#')) if os.path.exists(p) else []):
        ren[int(r['address'], 16)][r['old_name'].strip()] = r['new_name'].strip()
    if ren:
        def renamed(s, nm):
            seen = set()
            while nm in ren.get(s, {}) and nm not in seen:
                seen.add(nm); nm = ren[s][nm]
            return nm
        funcs = [(s, e, renamed(s, nm), mod) for s, e, nm, mod in funcs]
    n_extra = len(extra)
    # tails reached by far gotos from the function before them (find_tails): not functions; the
    # classification above is unchanged (they were traced from their own start), only the
    # function list merges them into their predecessor
    funcs, tails = find_tails(img, funcs)

    # distinct non-PC-relative instruction texts -> round-trip check
    cand = set()
    for adr, c in cls.items():
        if c == 'insn':
            op = img.u16(adr); f = flow(op, adr)
            if pcrel_target(op, adr) is None and not (f and f[0] in ('bra', 'bsr', 'bc', 'bcs')):
                t = txt.get(adr, '')
                if t and not t.startswith('.word'):
                    cand.add(t)
    enc = check_insns(a.asm, a.objcopy, cand)
    raw_force = set()
    for adr, c in cls.items():
        if c == 'insn' and txt.get(adr) in cand:
            if enc.get(txt[adr]) != img.d[adr - BASE:adr - BASE + 2]:
                raw_force.add(adr)

    # data / bss symbols referenced from literal pools
    data_labels, bss = set(), set()
    for adr, c in cls.items():
        if c == 'pool4' and not adr & 3:
            v = img.u32(adr)
            if any(s <= v < e for n, s, e, k in REGIONS if k == 'data'):
                data_labels.add(v)
            elif img.end <= v < BSS_END:
                bss.add(v)
    funcs, dnames, aliases, name_report = apply_names(root, funcs, data_labels, bss)
    syms = Syms(funcs, data_labels, bss, dnames)
    baserom_name = os.path.basename(a.baserom)

    for it in range(4):
        st, units, numeric, symbolic, labels, lines_of = gen(img, funcs, cls, tables, txt, raw_force, syms, unit_of, root)
        write_units(units, root)
        write_data(img, data_labels, root, baserom_name, dnames)
        write_ld(bss, root, dnames, funcs)
        # self-check: assemble each code unit, compare against the original, demote mismatches
        newbad = set()
        with tempfile.TemporaryDirectory() as td:
            perobj = [f for f in funcs if unit_of(f[0]) in PEROBJ_UNITS]
            newbad |= check_objects(a, root, td, img, perobj, lines_of)
            for u in units:
                if u in PEROBJ_UNITS:
                    continue
                obj = os.path.join(td, u + '.o')
                r = subprocess.run([a.asm, *ASFLAGS, '-I', root, os.path.join(root, 'asm', u + '.s'), '-o', obj],
                                   capture_output=True, text=True, cwd=root)
                for m in re.finditer(r'^(asm/[^:]+\.s):(\d+): Error', r.stderr, re.M):
                    newbad.add(lines_of.get(m.group(1), {}).get(int(m.group(2))))
                if r.returncode != 0:
                    continue
                s = next(s for n, s, e, k in REGIONS if n == u)
                e = next(e for n, s, e, k in REGIONS if n == u)
                binf = os.path.join(td, u + '.bin')
                subprocess.run([a.objcopy, '-O', 'binary', '-j', '.text', obj, binf], check=True)
                got = open(binf, 'rb').read()
                want = img.d[s - BASE:e - BASE]
                if len(got) != len(want):
                    print('unit %s: size %d != %d' % (u, len(got), len(want)), file=sys.stderr)
                for o in range(0, min(len(got), len(want)), 2):
                    if got[o:o + 2] != want[o:o + 2]:
                        newbad.add(s + o)
        newbad = {x for x in newbad if x is not None and cls.get(x) == 'insn'} - raw_force
        print('pass %d: %d instructions demoted to .word' % (it, len(newbad)))
        if not newbad:
            break
        raw_force |= newbad

    # per-object function list for tools/objects.py, objdiff_config.py, progress.py:
    # name, module, start, end, offset of the symbol inside its object's section
    with open(os.path.join(root, 'asm', 'game_functions.tsv'), 'w') as fh:
        fh.write('# name\tmodule\tstart\tend\tsymoff -- generated by tools/split.py\n')
        for s0, e0, n, m in funcs:
            if unit_of(s0) in PEROBJ_UNITS:
                fh.write('%s\t%s\t0x%08X\t0x%08X\t%d\n' % (n, m, s0, e0, s0 & 2))

    # halfword classes of the game code for tools/tu_map.py: one character per halfword from
    # 0x8C010000 (i insn, l pool4, L pool4 second half, w pool2, t jump table, u unclassified)
    gs, ge = REGIONS[0][1], REGIONS[0][2]
    code = {'insn': 'i', 'pool4': 'l', 'pool4b': 'L', 'pool2': 'w', 'table': 't'}
    with open(os.path.join(root, 'asm', 'game_text.cls'), 'w') as fh:
        fh.write(''.join(code.get(cls.get(x), 'u') for x in range(gs, ge, 2)) + '\n')

    # symbols.txt
    with open(os.path.join(root, 'symbols.txt'), 'w') as fh:
        fh.write('# address name kind module [aliases] -- generated by tools/split.py (module - = none;\n'
                 '# aliases = comma-separated older names of the same address: guesses, D_/B_ labels, SDK aliases)\n')
        allsym = [(s, n, 'func', m) for s, e, n, m in funcs] + \
                 [(d, dnames.get(d, 'D_%08X' % d), 'data', '-') for d in data_labels] + \
                 [(b, dnames.get(b, 'B_%08X' % b), 'bss', '-') for b in bss]
        for adr, n, k, m in sorted(allsym):
            al = aliases.get(n)
            fh.write('0x%08X %s %s %s%s\n' % (adr, n, k, m or '-', (' ' + ','.join(al)) if al else ''))

    # stats per region (from the items actually emitted)
    report = {}
    for n, s0, e0, k in REGIONS:
        if k != 'code':
            continue
        c = {kk: st[n, kk] for kk in ('insn', 'pool', 'rawinsn', 'unk')}
        tot = e0 - s0
        assert sum(c.values()) == tot, (n, c, tot)
        report[n] = {'bytes': tot, 'insn': c['insn'], 'pool': c['pool'], 'raw_insn': c['rawinsn'], 'unk': c['unk'],
                     'pct_insn_or_pool': round(100.0 * (c['insn'] + c['pool']) / tot, 2)}
    report['pool_entries'] = {'symbolic': symbolic, 'numeric': numeric}
    nper = sum(1 for f in funcs if unit_of(f[0]) in PEROBJ_UNITS)
    report['per_object'] = {'units': list(PEROBJ_UNITS), 'functions': nper, 'grouped_fallback': 0,
                            'xbr_reloc_branches': st['xbr'], 'xraw_newly_forced_words': st['xraw']}
    report['names'] = name_report
    report['symbols'] = {'functions': len(funcs), 'functions_added_by_split': n_extra, 'data': len(data_labels), 'bss': len(bss)}
    report['hidden_functions'] = {'total': len(hidden), 'by_tier': dict(collections.Counter(t for b, e, m, t in hidden)),
                                  'list': ['0x%08X %s %s' % (b, m, t) for b, e, m, t in sorted(hidden)]}
    report['tails_merged'] = ['0x%08X %s -> %s (frame %d, %d refs)' % t for t in tails]
    report['game_functions'] = nper
    os.makedirs(os.path.join(root, 'build'), exist_ok=True)
    json.dump(report, open(os.path.join(root, 'build', 'split_report.json'), 'w'), indent=1)
    print(json.dumps(report, indent=1))


def check_objects(a, root, td, img, funcs, lines_of):
    """Assemble each per-object function on its own and compare its section with the original
    bytes (instructions only: relocated fields are still zero). Returns addresses to demote."""
    import concurrent.futures as cf
    def one(f):
        start, end, name, mod = f
        path = os.path.join('asm', mod, name + '.s')
        obj = os.path.join(td, name + '.o'); binf = os.path.join(td, name + '.bin')
        r = subprocess.run([a.asm, *ASFLAGS, '-I', root, path, '-o', obj], capture_output=True, text=True, cwd=root)
        bad = set()
        for m in re.finditer(r'^(asm/[^:]+\.s):(\d+): Error', r.stderr, re.M):
            bad.add(lines_of.get(m.group(1), {}).get(int(m.group(2))))
        if r.returncode != 0:
            return bad or {start}
        subprocess.run([a.objcopy, '-O', 'binary', '-j', '.text.' + name, obj, binf], check=True)
        got = open(binf, 'rb').read()
        pad = start & 2
        want = img.d[start - pad - BASE:end - BASE]
        if len(got) != len(want):
            print('object %s: size %d != %d' % (name, len(got), len(want)), file=sys.stderr)
        xbr = set()
        src = open(os.path.join(root, path)).read().splitlines()
        for ln, ad in lines_of.get(path, {}).items():
            if src[ln - 1].startswith('\tx'):
                xbr.add(ad)       # field filled in by the linker
        for o in range(0, min(len(got), len(want)), 2):
            ad = start - pad + o
            if got[o:o + 2] != want[o:o + 2] and ad not in xbr:
                bad.add(ad)
        return bad
    out = set()
    with cf.ThreadPoolExecutor(os.cpu_count() or 4) as ex:
        for b in ex.map(one, funcs):
            out |= b
    return out


if __name__ == '__main__':
    main()
