#!/usr/bin/env python3
"""Translation units (TUs): the shared code behind match.py, objects.py, progress.py and
objdiff_config.py, plus a small CLI.

A TU is one original source file: a run of game functions listed in config/tu.csv
(tools/tu_map.py). Its C lives in src/<module>/<tu>.c and holds EVERY function of the TU in
the original order: real C for the decompiled ones, a one-line stub marked /* STUB */ for the
rest (`tools/tu.py new <tu>` writes that skeleton). SHC's output for a function depends on the
functions before it in its file (register choice, literal pools, bsr), so functions are only
judged and linked in that file context.

Compiler flags: SHC_FLAGS (docs/compiler.md) for every TU; a file that was built differently says
so with a directive comment `/* shc: -optimize=1 */` (file_flags, shc_flags).
Compiler release: the Katana SDK's SHC 5.1 Release 11. The environment variable SHC_DIR
(tools/shc/hitachi) compiles every file with another release instead: an experiment, see
docs/compiler-versions.md and tools/compiler_versions.py (release dirs under SHC_VERSIONS_DIR).

Linking (docs/WORKFLOW.md): a directive comment in the file,
    /* link: islands */        every function that MATCHes in the whole file is linked from C, the
                               others ("islands") from their asm objects (tools/islands.py); the
                               normal directive: no matching prefix needed, stubs allowed
    /* link: all */            the whole TU (no stubs left)
    /* link: <function> */     the TU's prefix up to and including <function>
`islands` compiles the whole file and links the MATCH runs at their original addresses. The
prefix forms make `make` compile the file truncated after that function and link the object in
place of the asm objects of those functions. A prefix may only end where config/tu_joins.csv says
cut=ok (no literal pool or bsr reaches from the prefix into the rest), so the truncated file
compiles to the original bytes. Every function of the prefix must MATCH (tools/match.py).

CLI:
  tools/tu.py cc <src.c> <out.o>     compile for linking (honours the link directive)
  tools/tu.py cc <src.c> <out.o> --whole   compile the whole file (objdiff base)
  tools/tu.py new <tu> [--force]     write the skeleton src/<module>/<tu>.c
  tools/tu.py sync [<tu> ...]        add a STUB for every TU function the file lacks (after the
                                     map changed: new hidden functions, moved boundaries); all
                                     TU files when no name is given
  tools/tu.py info <tu|function>     TU of a function, its functions and cut points
  tools/tu.py linked                 TUs linked from C (link directives) and their extent
                                     (islands TUs: from the last `make`)
"""
import csv, glob, json, os, re, struct, subprocess, sys, tempfile, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = 0x8C010000
GAME_END = 0x8C078468
DATA_END = 0x8C0C4A00
SHC = os.path.join(ROOT, 'tools', 'shc', 'shc')
ELFCNV = os.path.join(ROOT, 'tools', 'shc', 'elfcnv')
KATANA_SDK = os.environ.get('KATANA_SDK', '')
OBJDUMP = os.environ.get('OBJDUMP', os.path.expanduser('~/.local/opt/sh-elf/bin/sh-elf-objdump'))

# The flag set that reproduces the game code (docs/compiler.md): the Katana SDK's dc.inc C_OPTS
# with -optimize=0 -size. The defines are dc.inc's C_DEFS (they only matter to SDK headers).
SHC_FLAGS = ['-cpu=sh4', '-division=cpu', '-endian=little', '-fpu=single', '-round=nearest',
             '-pic=0', '-macsave=0', '-string=const', '-comment=nonest', '-sjis',
             '-section=p=P,c=C,d=D,b=B', '-optimize=0', '-size']
SHC_DEFINES = ['_NINJA_', '__SET4__', '__SET5__', '__KATANA__', '_CLX_', '_CLX2_', '_STRICT_UNION_', '__SHC__']


def katana_sdk():
    if not KATANA_SDK:
        raise CompileError('KATANA_SDK is not set (set it to the Katana SDK R10.1 root holding Include/, Lib/, Utl/)')
    return KATANA_SDK


def include_dirs():
    """Game headers first, then the SDK's (Ninja/Shinobi/Kamui...). SHC's own <string.h> etc.
    come from SHC_INC (set by tools/shc/hitachi)."""
    dirs = [os.path.join(ROOT, 'include')]
    sdk = os.path.join(katana_sdk(), 'Include')
    if os.path.isdir(sdk):
        dirs.append(sdk)
    return dirs


FLAGS_RE = re.compile(r'/\*\s*shc:\s*([^*]*?)\s*\*/')
EXCLUSIVE = (('-size', '-speed'),)


def file_flags(text):
    """Per-TU compiler flags: a directive comment `/* shc: -optimize=1 */` anywhere in the TU file
    (one per file; most TUs have none). The game was built with one flag set per source file;
    a few files (the LZSS decoder lzss_073e6c) were optimised."""
    m = FLAGS_RE.search(text or '')
    return m.group(1).split() if m else []


def shc_flags(extra=()):
    """SHC_FLAGS with the file's directive flags applied: `-key=value` replaces the default
    `-key=...`, -size/-speed replace each other, anything else is appended."""
    out = list(SHC_FLAGS)
    for f in extra:
        key = f.split('=', 1)[0] + ('=' if '=' in f else '')
        excl = next((p for p in EXCLUSIVE if f in p), ())
        out = [g for g in out if not (('=' in f and g.startswith(key)) or g in excl or g == f)]
        out.append(f)
    return out


SHC_VERSIONS_DIR = os.environ.get('SHC_VERSIONS_DIR', '')


def release_dir(version):
    """The directory of SHC release `version` (e.g. 5.0r32) under SHC_VERSIONS_DIR."""
    if not SHC_VERSIONS_DIR:
        raise CompileError('SHC_VERSIONS_DIR is not set (set it to the directory holding shc-v<release> folders)')
    d = os.path.join(SHC_VERSIONS_DIR, 'shc-v' + version)
    if not os.path.isdir(d):
        raise CompileError('SHC release %s: no directory %s (SHC_VERSIONS_DIR)' % (version, d))
    return d


def compiler_id():
    """Which compiler judges: '' for the default, else the SHC_DIR release name (cache keys)."""
    d = os.environ.get('SHC_DIR', '')
    return os.path.basename(os.path.normpath(d)) if d else ''


def shc_args(text=None):
    return shc_flags(file_flags(text)) + ['-define=' + ','.join(SHC_DEFINES), '-include=' + ','.join(include_dirs())]


# ------------------------------------------------------------------ tables
def _rows(path):
    return list(csv.DictReader(l for l in open(path) if not l.startswith('#')))


class Symbols:
    """symbols.txt: primary names, aliases (5th column) and function extents."""
    def __init__(self):
        self.addr, self.kind, self.primary = {}, {}, {}
        funcs = []
        for line in open(os.path.join(ROOT, 'symbols.txt')):
            if line.startswith('#') or not line.strip():
                continue
            p = line.split()
            a = int(p[0], 16)
            self.addr[p[1]] = a; self.kind[p[1]] = p[2]; self.primary[p[1]] = p[1]
            for al in (p[4].split(',') if len(p) > 4 else []):
                self.addr.setdefault(al, a); self.primary.setdefault(al, p[1])
            if p[2] == 'func':
                funcs.append((a, p[1]))
        funcs.sort()
        self.funcs = funcs
        self.fstarts = [a for a, _ in funcs]
        self.byaddr = {}
        for n, a in self.addr.items():
            if self.primary[n] == n:
                self.byaddr.setdefault(a, n)

    def extent(self, name):
        import bisect
        a = self.addr[name]
        i = bisect.bisect_right(self.fstarts, a)
        end = self.fstarts[i] if i < len(self.fstarts) else GAME_END
        return a, min(end, GAME_END) if a < GAME_END else end


class TUs:
    def __init__(self):
        self.rows = _rows(os.path.join(ROOT, 'config', 'tu.csv'))
        self.by_name, self.of_fn = {}, {}
        for r in self.rows:
            r['functions'] = r['functions'].split()
            r['start'] = int(r['start'], 16); r['end'] = int(r['end'], 16)
            self.by_name[r['tu']] = r
            for f in r['functions']:
                self.of_fn[f] = r
        self.cut = {}
        for r in _rows(os.path.join(ROOT, 'config', 'tu_joins.csv')):
            self.cut[r['left']] = r['cut'] == 'ok'

    def get(self, name):
        """TU row by TU name or by the name of one of its functions."""
        return self.by_name.get(name) or self.of_fn.get(name)

    def source(self, tu):
        return os.path.join(ROOT, 'src', tu['module'], tu['tu'] + '.c')


def game_functions():
    out = []
    for line in open(os.path.join(ROOT, 'asm', 'game_functions.tsv')):
        if line.startswith('#') or not line.strip():
            continue
        n, m, s, e, o = line.rstrip('\n').split('\t')
        out.append((n, m, int(s, 16), int(e, 16), int(o)))
    return out


# ------------------------------------------------------------------ C source scanning
LINK_RE = re.compile(r'/\*\s*link:\s*(\w+)\s*\*/')


def _blank(text):
    """Comments, strings, char constants and preprocessor lines replaced by spaces (newlines kept)."""
    out = list(text)
    i, n = 0, len(text)
    bol = True
    while i < n:
        c = text[i]
        if bol and c == '#' or (bol and c in ' \t' and text[i:].lstrip(' \t').startswith('#')):
            j = i
            while j < n and text[j] != '\n':
                if text[j] == '\\' and j + 1 < n and text[j + 1] == '\n':
                    j += 1
                j += 1
            for k in range(i, j):
                if out[k] != '\n':
                    out[k] = ' '
            i = j; continue
        if text.startswith('/*', i):
            j = text.find('*/', i + 2); j = n if j < 0 else j + 2
        elif text.startswith('//', i):
            j = text.find('\n', i); j = n if j < 0 else j
        elif c in '"\'':
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            j += 1
        else:
            bol = c == '\n' or (bol and c in ' \t')
            i += 1; continue
        for k in range(i, min(j, n)):
            if out[k] != '\n':
                out[k] = ' '
        i = j
    return ''.join(out)


def definitions(text):
    """[(name, start_offset, end_offset, is_stub)] of the function definitions in a C file, in
    file order. start = beginning of the declaration (after the previous top-level ; or } );
    end = just after the closing brace (+ the rest of that line). A definition is a stub when
    'STUB' appears in it or on the line of its closing brace."""
    b = _blank(text)
    out = []
    depth, i, n = 0, 0, len(b)
    stmt_start = 0
    while i < n:
        c = b[i]
        if c == '{':
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0:
                stmt_start = i + 1
        elif c == ';' and depth == 0:
            stmt_start = i + 1
        elif depth == 0 and c == '(':
            m = re.search(r'(\w+)\s*$', b[stmt_start:i])
            # find the matching ')' and what follows it
            d, j = 0, i
            while j < n:
                if b[j] == '(':
                    d += 1
                elif b[j] == ')':
                    d -= 1
                    if d == 0:
                        break
                j += 1
            k = j + 1
            while k < n and b[k] in ' \t\r\n':
                k += 1
            if m and k < n and b[k] == '{' and not re.search(r'\btypedef\b', b[stmt_start:i]) \
                    and '=' not in b[stmt_start:i]:
                name = m.group(1)
                # body end
                d2, e = 0, k
                while e < n:
                    if b[e] == '{':
                        d2 += 1
                    elif b[e] == '}':
                        d2 -= 1
                        if d2 == 0:
                            break
                    e += 1
                eol = text.find('\n', e)
                eol = n if eol < 0 else eol
                start = stmt_start
                while start < i and text[start] in ' \t\r\n':
                    start += 1
                # keep comment lines directly above the definition with it
                out.append((name, start, eol, 'STUB' in text[i:eol]))
                i = e + 1; stmt_start = i; continue
            i = j + 1; continue
        i += 1
    return out


ISLANDS = 'islands'


def link_directive(text):
    m = LINK_RE.search(text)
    return m.group(1) if m else None


def linked_part(tu, text, tus):
    """(list of linked functions, truncated text) for a TU file with a link directive, else
    (None, reason). Raises ValueError for an invalid directive."""
    d = link_directive(text)
    if not d:
        return None, 'no link directive'
    if d == ISLANDS:
        return None, ISLANDS
    fns = tu['functions']
    defs = definitions(text)
    names = [x[0] for x in defs]
    if d == 'all':
        through = fns[-1]
    elif d in fns:
        through = d
    else:
        raise ValueError('%s: link: %s is not a function of TU %s' % (tu['tu'], d, tu['tu']))
    k = fns.index(through)
    part = fns[:k + 1]
    if names[:len(part)] != part:
        raise ValueError('%s: the file must define %s in TU order first (found %s)' %
                         (tu['tu'], ', '.join(part[:6]) + ('...' if len(part) > 6 else ''),
                          ', '.join(names[:len(part)][:6])))
    stubs = [x[0] for x in defs[:len(part)] if x[3]]
    if stubs:
        raise ValueError('%s: link: %s covers stubs: %s' % (tu['tu'], d, ', '.join(stubs[:5])))
    if through != fns[-1] and not tus.cut.get(through):
        raise ValueError('%s: cannot cut after %s (config/tu_joins.csv cut=no: a pool or bsr reaches '
                         'into the next function); link through a later function' % (tu['tu'], through))
    end = defs[k][2]           # the file is cut after the last linked function (also for all)
    return part, text[:end] + '\n'


# ------------------------------------------------------------------ SHC
def compile_text(text, workdir, stem='tu', listing=False):
    """Compile C text with SHC + elfcnv. Returns (Elf, listing text or None, diagnostics)."""
    src = os.path.join(workdir, stem + '.c')
    with open(src, 'w', encoding='latin-1') as fh:
        fh.write(text)
    obj = os.path.join(workdir, stem + '.obj')
    elf = os.path.join(workdir, stem + '.o')
    r = _wine([SHC] + shc_args(text) + ['-object=' + obj, src])
    diag = readable(r.stdout + r.stderr, stem + '.c')
    if r.returncode != 0 or not os.path.exists(obj):
        raise CompileError(diag)
    r2 = _wine([ELFCNV, obj, elf])
    if 'successful' not in r2.stdout + r2.stderr or not os.path.exists(elf):
        raise CompileError('elfcnv failed:\n' + r2.stdout + r2.stderr)
    lst = None
    if listing:
        lp = os.path.join(workdir, stem + '.src')
        _wine([SHC] + shc_args(text) + ['-code=asmcode', '-object=' + lp, src])
        lst = open(lp, encoding='latin-1').read() if os.path.exists(lp) else None
    return Elf(elf), lst, diag


_MSGS = None


def readable(out, name):
    """SHC prints its message texts from shcerr.msg at offsets meant for CRLF lines, so under Wine
    they come out shifted ('2115al parameter storage class'). Re-attach the right text by number
    and shorten the Wine path of the source file."""
    global _MSGS
    if _MSGS is None:
        _MSGS = {}
        if KATANA_SDK:
            p = os.path.join(KATANA_SDK, 'Utl', 'Dev', 'Hitachi', 'shcerr.msg')
            if os.path.exists(p):
                lines = open(p, encoding='latin-1').read().splitlines()
                for i, l in enumerate(lines[:-1]):
                    if re.fullmatch(r'\d{4}', l.strip()):
                        _MSGS[l.strip()] = lines[i + 1].strip()
    res = []
    for l in out.splitlines():
        l = l.rstrip()
        m = re.match(r'^(\S*?)([^\\/]+)\((\d+)\) : (\d{4})(.*)$', l)
        if m:
            l = '%s(%s): %s %s' % (name if m.group(2) == name else m.group(2), m.group(3), m.group(4),
                                   _MSGS.get(m.group(4), m.group(5)))
        if l:
            res.append(l)
    return '\n'.join(res)


def _wine(cmd, tries=4):
    """Run a Wine tool; retry when the shared wineserver was just shutting down (parallel runs:
    'wine client error ... Connection reset by peer')."""
    for k in range(tries):
        r = subprocess.run(cmd, capture_output=True, text=True, encoding='latin-1')
        if 'wine client error' not in r.stdout + r.stderr:
            return r
        time.sleep(0.2 * (k + 1))
    return r


class CompileError(Exception):
    pass


# ------------------------------------------------------------------ ELF reader
class Elf:
    def __init__(self, path):
        self.path = path
        d = self.d = open(path, 'rb').read()
        assert d[:4] == b'\x7fELF' and d[5] == 1, path
        shoff, = struct.unpack_from('<I', d, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x2E)
        self.sh = []
        for i in range(shnum):
            name, typ, flags, addr, off, size, link, info, align, entsize = \
                struct.unpack_from('<10I', d, shoff + i * shentsize)
            self.sh.append(dict(name=name, type=typ, flags=flags, off=off, size=size, link=link, info=info,
                                align=align, entsize=entsize))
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
        return self.d[s['off']:s['off'] + s['size']] if s['type'] != 8 else b''

    def relocs(self, target_idx):
        out = []
        for s in self.sh:
            if s['type'] in (4, 9) and s['info'] == target_idx:  # RELA / REL
                ent = 12 if s['type'] == 4 else 8
                for k in range(s['size'] // ent):
                    if ent == 12:
                        off, info, addend = struct.unpack_from('<IIi', self.d, s['off'] + ent * k)
                    else:
                        (off, info), addend = struct.unpack_from('<II', self.d, s['off'] + ent * k), 0
                    out.append((off, info & 0xFF, self.syms[info >> 8], addend))
        return out

    def functions(self):
        """[(offset, C name)] of the global functions in .text (SHC names are '_' + C name)."""
        ti, _ = self.section('.text')
        return sorted((s['value'], s['name'][1:]) for s in self.syms
                      if s['shndx'] == ti and s['bind'] == 1 and s['name'].startswith('_'))

    def undefined(self):
        return sorted({s['name'] for s in self.syms if s['shndx'] == 0 and s['name']})

    def data_sections(self):
        """Allocated non-code sections with content or size: [(index, section)]."""
        return [(i, s) for i, s in enumerate(self.sh)
                if s['flags'] & 2 and not s['flags'] & 4 and s['size']]


_ROM = None


def rom():
    global _ROM
    if _ROM is None:
        _ROM = open(os.environ.get('BASEROM') or os.path.join(ROOT, 'baserom', '1ST_READ.BIN'), 'rb').read()
    return _ROM


def place_data(elf, idx, sec, syms=None):
    """Original address of a C object's data section (.rodata: strings/const, .data), found by
    searching the game data region for its bytes. None if not unique. Relocated words (tables
    of pointers, initialised local arrays such as `void *bufs[3] = {...}`) are filled in with
    their final value when `syms` (Symbols) resolves the target by name, else masked."""
    if sec['type'] == 8:          # .bss: no bytes to look for
        return None
    blob = bytearray(elf.data(sec))
    mask = bytearray(b'\xff' * len(blob))
    for off, typ, sym, addend in elf.relocs(idx):
        nm = sym['name']
        if syms is not None and typ == 1 and nm.startswith('_') and nm[1:] in syms.addr:
            v = struct.unpack_from('<I', blob, off)[0] + (addend or 0) + syms.addr[nm[1:]]
            struct.pack_into('<I', blob, off, v & 0xFFFFFFFF)
            continue
        mask[off:off + 4] = b'\0\0\0\0'
    blob = bytes(blob)
    r = rom()
    lo, hi = GAME_END - BASE, DATA_END - BASE
    # anchor on the longest unmasked run
    best, cur, bs = (0, 0), 0, 0
    for i, m in enumerate(mask):
        if m:
            if cur == 0:
                bs = i
            cur += 1
            if cur > best[1]:
                best = (bs, cur)
        else:
            cur = 0
    a0, ln = best
    if ln < 4:
        return None
    needle = blob[a0:a0 + ln]
    hits = []
    p = r.find(needle, lo, hi)
    while p >= 0 and len(hits) < 3:
        st = p - a0
        al = max(sec['align'], 1)
        if st >= lo and st % al == 0 and all(not mask[k] or r[st + k] == blob[k] for k in range(len(blob))):
            hits.append(st)
        p = r.find(needle, p + 1, hi)
    return BASE + hits[0] if len(hits) == 1 else None


# ------------------------------------------------------------------ skeleton
def proto_table():
    """name -> (return type, [param types]) from include/functions.h."""
    out = {}
    p = os.path.join(ROOT, 'include', 'functions.h')
    if not os.path.exists(p):
        return out
    for line in open(p):
        m = re.match(r'^([\w\s\*]+?)\s*\b(\w+)\(([^()]*)\);', line)
        if m:
            args = [a.strip() for a in m.group(3).split(',')] if m.group(3).strip() not in ('', 'void') else []
            out[m.group(2)] = (m.group(1).strip(), args)
    return out


def stub_line(name, protos, start, size):
    ret, args = protos.get(name, ('void', []))
    if '...' in args:
        args = [a for a in args if a != '...'] + ['...']
    params = ', '.join(a if a == '...' else '%s p%d' % (a, i) for i, a in enumerate(args)) or 'void'
    body = '{ }' if ret == 'void' else '{ return 0; }'
    return '%s %s(%s) %s /* STUB 0x%08X %d bytes */' % (ret, name, params, body, start, size)


def skeleton(tu, syms):
    protos = proto_table()
    L = ['/* %s.c -- translation unit %s (%s), 0x%08X-0x%08X, %d functions.' %
         (tu['tu'], tu['tu'], tu['module'], tu['start'], tu['end'], len(tu['functions'])),
         ' * Every function of the TU, in original order: real C, or a one-line stub marked STUB.',
         ' * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp\'s',
         ' * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says',
         ' * MATCH for every function it covers. */',
         '',
         '#include "types.h"',
         '#include "globals.h"',
         '']
    for f in tu['functions']:
        s, e = syms.extent(f)
        L.append(stub_line(f, protos, s, e - s))
    return '\n'.join(L) + '\n'


def sync(tu, syms):
    """Insert stubs for the functions of `tu` its file does not define, in TU order. Returns the
    names added (the file is rewritten only when something is missing)."""
    p = TUs.source(None, tu)
    text = open(p, encoding='latin-1').read()
    defs = definitions(text)
    have = {d[0]: d for d in defs}
    protos = proto_table()
    added = []
    ins = []                       # (offset, text)
    fns = tu['functions']
    for k, f in enumerate(fns):
        if f in have:
            continue
        s, e = syms.extent(f)
        line = stub_line(f, protos, s, e - s)
        prev = next((have[x] for x in reversed(fns[:k]) if x in have), None)
        if prev is not None:
            ins.append((prev[2], '\n' + line))
        else:
            nxt = next((have[x] for x in fns[k + 1:] if x in have), None)
            ins.append((nxt[1] if nxt else len(text), line + '\n'))
        added.append(f)
    if not added:
        return added
    # several stubs at one offset keep TU order
    out, last = [], 0
    for off, t in sorted(enumerate(ins), key=lambda x: (x[1][0], x[0])):
        o, txt = t
        out.append(text[last:o]); out.append(txt); last = o
    out.append(text[last:])
    with open(p, 'w', encoding='latin-1') as fh:
        fh.write(''.join(out))
    return added


# ------------------------------------------------------------------ CLI
def linked_tus(tus):
    """[(tu row, source path, linked function list, truncated text)] for every TU file with a
    link directive. Raises ValueError on bad directives."""
    out = []
    for path in sorted(glob.glob(os.path.join(ROOT, 'src', '*', '*.c'))):
        tu = tus.by_name.get(os.path.splitext(os.path.basename(path))[0])
        if tu is None:
            continue
        text = open(path, encoding='latin-1').read()
        part, txt = linked_part(tu, text, tus)
        if part:
            out.append((tu, path, part, txt))
    return out


def islands_tus(tus):
    """[(tu row, source path)] for every TU file with /* link: islands */."""
    out = []
    for path in sorted(glob.glob(os.path.join(ROOT, 'src', '*', '*.c'))):
        tu = tus.by_name.get(os.path.splitext(os.path.basename(path))[0])
        if tu is not None and link_directive(open(path, encoding='latin-1').read()) == ISLANDS:
            out.append((tu, path))
    return out


def object_path(tu):
    """The object `make` links for a TU file (relative to ROOT)."""
    return 'build/src/%s/%s.o' % (tu['module'], tu['tu'])


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    cmd = sys.argv[1]
    tus = TUs()
    if cmd == 'cc':
        src, out = sys.argv[2], sys.argv[3]
        tu = tus.by_name.get(os.path.splitext(os.path.basename(src))[0])
        if tu is None:
            sys.exit('%s: not a TU file (name must be a tu of config/tu.csv)' % src)
        whole = '--whole' in sys.argv
        src_text = open(src, encoding='latin-1').read()
        if not whole and link_directive(src_text) == ISLANDS:
            import islands
            with tempfile.TemporaryDirectory() as wd:
                try:
                    elf, _, diag = compile_text(src_text, wd, tu['tu'])
                    man = islands.carve(tu, src_text, src, elf.path, out)
                except CompileError as e:
                    sys.exit('%s: SHC failed\n%s' % (src, e))
                except islands.IslandError as e:
                    sys.exit(str(e))
            n = len(man['c_functions'])
            print('CC %s -> %s (islands: %d/%d functions from C in %d runs%s)' % (
                os.path.relpath(src, ROOT), out, n, len(tu['functions']), len(man['runs']),
                (', FORCED %s' % ','.join(man['forced'])) if man['forced'] else ''))
            return
        try:
            if whole:       # objdiff base: the whole file, stubs included
                text = open(src, encoding='latin-1').read()
                part = [d[0] for d in definitions(text)]
            else:
                part, text = linked_part(tu, open(src, encoding='latin-1').read(), tus)
        except ValueError as e:
            sys.exit(str(e))
        if not part:
            sys.exit('%s: no /* link: ... */ directive' % src)
        with tempfile.TemporaryDirectory() as wd:
            try:
                elf, _, diag = compile_text(text, wd, tu['tu'])
            except CompileError as e:
                sys.exit('%s: SHC failed\n%s' % (src, e))
            os.makedirs(os.path.dirname(out) or '.', exist_ok=True)
            with open(elf.path, 'rb') as fi, open(out, 'wb') as fo:
                fo.write(fi.read())
        got = [n for o, n in Elf(out).functions()]
        if got != part and not whole:
            sys.exit('%s: object defines %s, expected %s (static functions are not allowed)' % (src, got, part))
        print('CC %s -> %s (%d functions through %s)' % (os.path.relpath(src, ROOT), out, len(part), part[-1]))
    elif cmd == 'new':
        tu = tus.get(sys.argv[2])
        if tu is None:
            sys.exit('%s: no such TU or function' % sys.argv[2])
        p = tus.source(tu)
        if os.path.exists(p) and '--force' not in sys.argv:
            sys.exit('%s exists (use --force to overwrite)' % os.path.relpath(p, ROOT))
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'w') as fh:
            fh.write(skeleton(tu, Symbols()))
        print('wrote %s (%d stubs)' % (os.path.relpath(p, ROOT), len(tu['functions'])))
    elif cmd == 'sync':
        syms = Symbols()
        names = sys.argv[2:] or [os.path.splitext(os.path.basename(p))[0]
                                 for p in sorted(glob.glob(os.path.join(ROOT, 'src', '*', '*.c')))]
        for n in names:
            tu = tus.by_name.get(n)
            if tu is None or not os.path.exists(tus.source(tu)):
                print('%s: no TU file' % n); continue
            a = sync(tu, syms)
            if a:
                print('%s: added stubs for %s' % (n, ' '.join(a)))
    elif cmd == 'info':
        tu = tus.get(sys.argv[2])
        if tu is None:
            sys.exit('%s: no such TU or function' % sys.argv[2])
        syms = Symbols()
        print('%s  module %s  0x%08X-0x%08X  %d bytes  %d functions  confidence %s  source %s' % (
            tu['tu'], tu['module'], tu['start'], tu['end'], tu['size'] if isinstance(tu['size'], int) else int(tu['size']),
            len(tu['functions']), tu['confidence'], os.path.relpath(tus.source(tu), ROOT)))
        for f in tu['functions']:
            s, e = syms.extent(f)
            print('  0x%08X %5d  %-32s %s' % (s, e - s, f, '' if f == tu['functions'][-1] else
                                                  ('cut ok' if tus.cut.get(f) else '')))
    elif cmd == 'linked':
        try:
            for tu, path, part, _ in linked_tus(tus):
                print('%s  %s  %d/%d functions through %s' % (tu['tu'], os.path.relpath(path, ROOT), len(part),
                                                             len(tu['functions']), part[-1]))
        except ValueError as e:
            sys.exit(str(e))
        import islands
        for tu, path in islands_tus(tus):
            mp = islands.manifest_path(os.path.join(ROOT, object_path(tu)))
            if os.path.exists(mp):
                man = json.load(open(mp))
                print('%s  %s  %d/%d functions from C (islands, %d runs)' % (
                    tu['tu'], os.path.relpath(path, ROOT), len(man['c_functions']), len(tu['functions']),
                    len(man['runs'])))
            else:
                print('%s  %s  islands (not built yet: make)' % (tu['tu'], os.path.relpath(path, ROOT)))
    else:
        sys.exit(__doc__)


if __name__ == '__main__':
    main()
