# deSPIRIA decomp

Matching decompilation of deSPIRIA (Atelier Double, Dreamcast, 2000, Japan), main executable
`1ST_READ.BIN` (SH-4 little-endian, loaded at `0x8C010000`, 1,484,260 bytes,
sha1 `87820e867f693ed27ac325431f05715c499a8616`).

The repo holds tooling, names and the linker script only. `asm/`, `build/` and the binary are
generated or local, and gitignored.

## Setup

1. **Toolchain**: GNU binutils 2.46.1 for `sh-elf` in `~/.local/opt/sh-elf` (no sudo needed):

       curl -LO https://ftp.gnu.org/gnu/binutils/binutils-2.46.1.tar.xz
       tar xf binutils-2.46.1.tar.xz && mkdir build-sh && cd build-sh
       ../binutils-2.46.1/configure --target=sh-elf --prefix=$HOME/.local/opt/sh-elf \
           --disable-nls --disable-werror --disable-gdb --disable-sim --disable-gprofng
       make -j16 && make install

   Another location can be passed with `make CROSS=/path/to/sh-elf-`.
2. **Base ROM**: `1ST_READ.BIN` from the Redump `deSPIRIA (Japan)` GD-ROM, not the English-patched
   one. To get it from track 3 of the disc image (ISO9660, LBA 45000):

       python3 tools/extract_baserom.py "deSPIRIA (Japan) (Track 3).bin" /somewhere/1ST_READ.BIN
       mkdir -p baserom && ln -s /somewhere/1ST_READ.BIN baserom/1ST_READ.BIN

   Use `BASEROM=path` for any other location.

## Build

    make split   # asm/, linkers/1ST_READ.ld, symbols.txt from the base ROM (+ build/split_report.json)
    make         # build/1ST_READ.BIN, checked against the original sha1
    make clean   # removes build/;  make distclean also removes asm/

## Layout

| Path | What |
|---|---|
| `config/functions.csv`, `config/names_all.json` | function list + names from the static analysis (`despiria-decomp/`, NOTES.md) |
| `tools/split.py` | traces control flow per function, classifies code / literal pools / jump tables, writes the sources |
| `asm/<module>/<function>.s` | one file per function: global symbol, `.type`, `.size`, its trailing literal pool |
| `asm/{game,lib}_text.s`, `lib_text2.s` | code regions; they `.include` the functions in address order (one assembly unit per region, so PC-relative loads and branches across functions resolve) |
| `asm/{game,lib}_data.s` | data regions: a global `D_xxxxxxxx` label at every address code refers to, `.incbin` between labels |
| `linkers/1ST_READ.ld` | regions at their original addresses + BSS symbols (`B_xxxxxxxx`) |
| `symbols.txt` | address, name, kind (func/data/bss), module |

Memory map: game code `8C010000-8C078468`, game data `-8C0C4A00`, library code `-8C165BB8`,
library data `-8C1725E0`, library code again `-8C17A5E4` (34 functions in the nominal data range), BSS after.

Literal-pool words that point into the image or BSS are written as `.long sym` / `.long sym+off`.
Words that are not reached by tracing stay `.word`; instructions the assembler cannot reproduce
(invalid opcodes reached by tracing, PC-relative loads whose pool lies in another region) are
`.word 0xNNNN /* mnemonic */`. split.py re-assembles its output and demotes any mismatch, so the
build stays byte-identical.

## Phases

1. **Baseline** (done): relinkable split asm, byte-identical build.
2. **SHC identification** (done): Hitachi SHC 5.1 (Katana SDK R10.1) at `-optimize=0 -size`; see
   `docs/compiler.md` and `docs/sample-20.md`. `make match` (needs the SDK and Wine, see
   `tools/shc/hitachi`) compiles `src/**/*.c` and compares each function with the original.
3. **objdiff loop**: per-function objects, objdiff config, progress report.
4. **Headers**: structs, globals and prototypes from the analysis.
5. **Game functions**: replace asm functions with C one at a time, keeping the build matching.
6. **Library**: identify / match the Sega and CRI SDK libraries.
7. **Data**: turn the `.incbin` data into real data and symbols; make the image shiftable.
