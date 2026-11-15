#!/usr/bin/env python3
"""Asm islands: link every MATCH function of a TU file from C, the rest from asm (`/* link: islands */`).

`tools/tu.py cc` calls carve() for a TU file whose link directive is `islands`. The file is
compiled once, whole (stubs included), and every function is judged exactly like
`tools/match.py` does in whole-file context (match.Unit + match.judge on the same object). Then:

  runs     maximal sequences of consecutive TU functions that are MATCH. Each run's compiled bytes
           [first function's offset, end of the last one's compiled extent) become one section
           `.text.c.<first>` of the output object, placed at the first function's ORIGINAL
           address. MATCH means the compiled extent has the original length and, after relocation,
           the original bytes (instructions, pool words, padding), so the run fills exactly the
           original range of its functions; where the run sits in the compiled .text does not
           matter (the bytes are position-independent except for relocations, which ld applies).
  islands  every other function (EQUIV, NEAR, STUB, MISSING): its compiled bytes and their
           relocations are dropped; `make` links its asm object build/asm/<module>/<fn>.o at its
           original address instead (tools/objects.py).
  pools    ownership is by address range: a pool word belongs to the function whose extent holds
           it. A run may load from a pool inside an island (the island's asm holds the original
           word at the original address) and vice versa (the run's pool words are the original's).
  relocs   only relocations inside runs are kept. A reference to the compiled .text (SHC refers
           to same-file functions through the .text section symbol + offset) is re-based on the
           function that owns the target: symbol `_<owner>` + offset into it, the same rule
           match.py resolves it with. `_<owner>` is defined by the run when the owner is MATCH,
           else it is the asm function (alias `_owner = owner;` in build/game_text.ld).
  data     the file's .rodata/.data are linked only when match.py's placement accepts them
           (every byte and pointer word equal to the original, Unit.verify_data). A run that
           refers to an unplaced data section is an error (it cannot be MATCH).

Output: the carved object (<out>) and <out minus .o>.islands.json (verdicts, runs, data placement)
for tools/objects.py. Env ISLANDS_FORCE_MATCH=fn[,fn] treats those functions as MATCH: only for the
negative test (the post-link check in `make` must then fail).
"""
import json, os, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tu as T  # noqa: E402

SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_RELA = 1, 2, 3, 4
R_SH_DIR32 = 1


class IslandError(Exception):
    pass


def manifest_path(obj):
    return obj[:-2] + '.islands.json' if obj.endswith('.o') else obj + '.islands.json'


def carve(tu, text, src, elf_path, out, syms=None):
    """Judge the compiled whole file `elf_path` and write the carved object `out` + manifest.
    Returns the manifest dict."""
    import match as M
    syms = syms or T.Symbols()
    elf = T.Elf(elf_path)
    unit = M.Unit(tu, src, syms, text=text, elf=elf)
    fns = tu['functions']
    ti, ts = elf.section('.text')
    compiled = elf.functions()                      # [(offset, name)]
    names = [n for o, n in compiled]
    extra = [n for n in names if n not in fns]
    if extra:
        raise IslandError('%s: defines functions that are not in TU %s: %s (static functions are not allowed)'
                          % (src, tu['tu'], ', '.join(extra)))
    if names != [f for f in fns if f in names]:
        raise IslandError('%s: functions out of TU order' % src)
    rom = T.rom()
    force = set(filter(None, os.environ.get('ISLANDS_FORCE_MATCH', '').split(',')))
    verdict = {}
    for f in fns:
        v = M.judge(unit, f, rom, False)
        verdict[f] = [v[0], v[1]]
        if f in force and f in unit.off:
            verdict[f] = ['MATCH', 0]
            print('islands: %s forced to MATCH (ISLANDS_FORCE_MATCH, negative test)' % f, file=sys.stderr)
    for i, s in elf.data_sections():
        if s['type'] == 8:
            raise IslandError('%s: %d bytes of %s: define globals in asm (use extern), not in the TU file'
                              % (src, s['size'], s['name']))
    # runs of consecutive MATCH functions
    runs, cur = [], []
    for f in fns:
        if verdict[f][0] == 'MATCH':
            cur.append(f)
        elif cur:
            runs.append(cur); cur = []
    if cur:
        runs.append(cur)
    rinfo = []
    for r in runs:
        o0 = unit.off[r[0]]
        o1 = unit.extent(r[-1])[1]
        start = syms.addr[r[0]]
        end = syms.extent(r[-1])[1] if r[-1] != fns[-1] else tu['end']
        size = o1 - o0
        pad = end - start - size
        # MATCH guarantees equal lengths; the TU's last function may be 2 short (linker padding)
        if not (pad == 0 or (pad == 2 and r[-1] == fns[-1] and end % 4 == 0)):
            raise IslandError('%s: run %s..%s compiles to %d bytes, original %d' % (src, r[0], r[-1], size, end - start))
        rinfo.append(dict(section='.text.c.' + r[0], functions=r, off=o0, size=size, start=start, end=end))

    # ---- output ELF
    shstr, strtab = [b'\0'], [b'\0']

    def sname(tab, s):
        off = sum(len(x) for x in tab)
        tab.append(s.encode('latin-1') + b'\0')
        return off
    sections = [None]                     # dicts: name, type, flags, data, align, link, info, entsize
    secidx = {}
    for r in rinfo:
        secidx[r['section']] = len(sections)
        sections.append(dict(name=r['section'], type=SHT_PROGBITS, flags=6, align=2,
                             data=bytearray(elf.data(ts)[r['off']:r['off'] + r['size']]), link=0, info=0, entsize=0))
    dmap, dplaced = {}, []
    for i, s in elf.data_sections():
        a = unit.dplace.get(i)
        if a is None:
            continue
        dmap[i] = len(sections)
        sections.append(dict(name=s['name'], type=SHT_PROGBITS, flags=s['flags'], align=max(s['align'], 1),
                             data=bytearray(elf.data(s)), link=0, info=0, entsize=0))
        dplaced.append(dict(section=s['name'], addr=a, size=s['size']))
    unplaced = {i: s['name'] for i, s in elf.data_sections() if i not in dmap}
    # symbols: null, one section symbol per output section, then globals
    syml = [(0, 0, 0, 0)]                  # (name offset, value, info, shndx)
    secsym = {}
    for k in range(1, len(sections)):
        secsym[k] = len(syml)
        syml.append((0, 0, 3, k))                    # STB_LOCAL, STT_SECTION
    nlocal = len(syml)
    gsym = {}
    starts = [o for o, n in compiled]
    owner_at = dict(compiled)
    c_linked = {f for r in rinfo for f in r['functions']}
    for r in rinfo:
        for f in r['functions']:
            gsym['_' + f] = len(syml)
            syml.append((sname(strtab, '_' + f), unit.off[f] - r['off'], (1 << 4) | 2, secidx[r['section']]))

    def undef(name):
        if name not in gsym:
            gsym[name] = len(syml)
            syml.append((sname(strtab, name), 0, (1 << 4) | 0, 0))
        return gsym[name]

    def rebase(where, word, sym):
        """(new symbol index, new in-place word) for a relocation in a kept range."""
        if sym['shndx'] == ti:
            t = sym['value'] + word
            own = [o for o in starts if o <= t]
            if not own:
                raise IslandError('%s: %s refers to .text+%X, before the first function' % (src, where, t))
            o = own[-1]
            nm = '_' + owner_at[o]
            return (gsym[nm] if nm in gsym else undef(nm)), t - o
        if sym['shndx'] in dmap:
            return secsym[dmap[sym['shndx']]], word + sym['value']
        if sym['shndx'] in unplaced:
            raise IslandError('%s: %s refers to %s, which does not place in the original data '
                              '(a MATCH function cannot do that: tools/match.py)' % (src, where, unplaced[sym['shndx']]))
        if sym['shndx'] == 0 and sym['name']:
            return undef(sym['name']), word
        raise IslandError('%s: %s: unsupported relocation target %r' % (src, where, sym))

    relas = []                              # (target output section index, [(off, symidx)])
    for r in rinfo:
        ents = []
        for off, typ, sym, addend in elf.relocs(ti):
            if not (r['off'] <= off < r['off'] + r['size']):
                continue
            if off + 4 > r['off'] + r['size'] or typ != R_SH_DIR32 or addend:
                raise IslandError('%s: relocation type %d at .text+%X (addend %d) not supported in run %s'
                                  % (src, typ, off, addend, r['section']))
            sec = sections[secidx[r['section']]]
            w = struct.unpack_from('<I', sec['data'], off - r['off'])[0]
            si, nw = rebase('%s+%X' % (r['functions'][0], off - r['off']), w, sym)
            struct.pack_into('<I', sec['data'], off - r['off'], nw & 0xFFFFFFFF)
            ents.append((off - r['off'], si))
        relas.append((secidx[r['section']], ents))
    for i, k in dmap.items():
        ents = []
        sec = sections[k]
        for off, typ, sym, addend in elf.relocs(i):
            if typ != R_SH_DIR32 or addend:
                raise IslandError('%s: relocation type %d in %s not supported' % (src, typ, sec['name']))
            w = struct.unpack_from('<I', sec['data'], off)[0]
            si, nw = rebase('%s+%X' % (sec['name'], off), w, sym)
            struct.pack_into('<I', sec['data'], off, nw & 0xFFFFFFFF)
            ents.append((off, si))
        relas.append((k, ents))
    symtab_idx = len(sections) + sum(1 for k, e in relas if e)
    for k, ents in relas:
        if not ents:
            continue
        data = b''.join(struct.pack('<IIi', off, (si << 8) | R_SH_DIR32, 0) for off, si in ents)
        sections.append(dict(name='.rela' + sections[k]['name'], type=SHT_RELA, flags=0, align=4,
                             data=data, link=symtab_idx, info=k, entsize=12))
    assert len(sections) == symtab_idx
    symdata = b''.join(struct.pack('<IIIBBH', n, v, 0, info, 0, sh) for n, v, info, sh in syml)
    sections.append(dict(name='.symtab', type=SHT_SYMTAB, flags=0, align=4, data=symdata,
                         link=symtab_idx + 1, info=nlocal, entsize=16))
    sections.append(dict(name='.strtab', type=SHT_STRTAB, flags=0, align=1, data=b''.join(strtab),
                         link=0, info=0, entsize=0))
    sections.append(dict(name='.shstrtab', type=SHT_STRTAB, flags=0, align=1, data=None,
                         link=0, info=0, entsize=0))
    for s in sections[1:]:
        s['nameoff'] = sname(shstr, s['name'])
    sections[-1]['data'] = b''.join(shstr)
    body = bytearray(b'\0' * 52)
    for s in sections[1:]:
        while len(body) % 4:
            body.append(0)
        s['off'] = len(body)
        body += bytes(s['data'])
    while len(body) % 4:
        body.append(0)
    shoff = len(body)
    body += b'\0' * 40
    for s in sections[1:]:
        body += struct.pack('<10I', s['nameoff'], s['type'], s['flags'], 0, s['off'], len(s['data']),
                            s['link'], s['info'], s['align'], s['entsize'])
    hdr = bytearray(elf.d[:52])                  # elfcnv's header: ident, type REL, machine SH, flags
    struct.pack_into('<I', hdr, 0x18, 0)         # e_entry
    struct.pack_into('<I', hdr, 0x1C, 0)         # e_phoff
    struct.pack_into('<I', hdr, 0x20, shoff)
    struct.pack_into('<HHHHHH', hdr, 0x28, 52, 0, 0, 40, len(sections), len(sections) - 1)
    body[:52] = hdr
    os.makedirs(os.path.dirname(out) or '.', exist_ok=True)
    with open(out, 'wb') as fh:
        fh.write(body)
    man = dict(tu=tu['tu'], module=tu['module'], start=tu['start'], end=tu['end'],
               verdicts=verdict, forced=sorted(force & set(unit.off)),
               runs=[{k: r[k] for k in ('section', 'functions', 'start', 'end', 'size')} for r in rinfo],
               data=dplaced, unplaced_data=sorted(unplaced.values()),
               c_functions=[f for f in fns if f in c_linked])
    with open(manifest_path(out), 'w') as fh:
        json.dump(man, fh, indent=1)
    return man
