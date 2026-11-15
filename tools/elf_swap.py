#!/usr/bin/env python3
"""Convert a little-endian SH ELF32 relocatable object to big-endian, for objdiff only.

objdiff's SuperH backend (3.8.x) decodes instructions big-endian whatever the ELF says, so
objdiff.json points at copies converted by this script (build/objdiff/...). Headers, symbol
and relocation tables are re-encoded; code sections are byte-swapped per halfword (every
instruction reads right; a 32-bit literal shows its halfwords swapped, the same way on both
sides of a diff). Other sections are copied unchanged. GNU objcopy refuses this conversion
("unable to change endianness") for objects with relocations.
Usage: elf_swap.py in.o out.o [--c-names]
"""
import struct, sys

SHT_SYMTAB, SHT_RELA, SHT_REL, SHT_DYNSYM, SHT_GROUP = 2, 4, 9, 11, 17
SHF_EXECINSTR = 4
EHDR = 'HHIIIIIHHHHHH'
SHDR = 'IIIIIIIIII'


def conv(fmt, data, off, out):
    v = struct.unpack_from('<' + fmt, data, off)
    struct.pack_into('>' + fmt, out, off, *v)
    return v


def main(src, dst, c_names=False):
    """c_names: drop SHC's leading '_' from symbol names (`_foo` -> `foo`), so that objdiff pairs
    the functions of an SHC object with the asm objects' symbols."""
    d = open(src, 'rb').read()
    if d[:4] != b'\x7fELF' or d[4] != 1:
        sys.exit('%s: not ELF32' % src)
    if d[5] == 2:
        open(dst, 'wb').write(d); return
    out = bytearray(d)
    out[5] = 2
    eh = conv(EHDR, d, 16, out)
    shoff, shentsize, shnum = eh[5], eh[10], eh[11]
    for i in range(shnum):
        sh = conv(SHDR, d, shoff + i * shentsize, out)
        _, typ, flags, _, off, size, _, _, _, entsize = sh
        if typ in (SHT_SYMTAB, SHT_DYNSYM):
            stroff = struct.unpack_from('<I', d, shoff + sh[6] * shentsize + 16)[0]
            for o in range(off, off + size, 16):
                v = conv('IIIBBH', d, o, out)
                if c_names and v[0] and d[stroff + v[0]:stroff + v[0] + 2] in (b'__', ) + tuple(
                        bytes([95, c]) for c in range(65, 123)):
                    struct.pack_into('>I', out, o, v[0] + 1)
        elif typ == SHT_RELA:
            for o in range(off, off + size, 12):
                conv('IIi', d, o, out)
        elif typ in (SHT_REL, SHT_GROUP):
            for o in range(off, off + size, 4):
                conv('I', d, o, out)
        elif typ == 1 and flags & SHF_EXECINSTR:
            for o in range(off, off + size - 1, 2):
                out[o], out[o + 1] = d[o + 1], d[o]
    open(dst, 'wb').write(out)


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2], '--c-names' in sys.argv)
