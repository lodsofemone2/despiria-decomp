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
3. **Katana SDK R10.1** (not in the repo; `KATANA_SDK=<dir holding Lib/ Include/ Utl/>`, default
   in `tools/shc/hitachi`) and Wine: `make` compiles the C with its Hitachi SHC 5.1 and takes the C
   runtime from its `Lib/sh4nlfzn.lib` (members converted with its `elfcnv` into `build/lib/`).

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
| `asm/lib_text.s`, `lib_text2.s` | library code regions; they `.include` the functions in address order (one assembly unit per region) |
| `asm/game_functions.tsv` | game functions (one object each): name, module, start, end, symbol offset in its section |
| `include/macro.inc` | `xbsr`/`xbra`: branches out of a per-function object as `.word` + explicit `R_SH_IND12W` |
| `config/tu.csv`, `config/tu_joins.csv`, `config/tu_overrides.csv` | translation units (original source files) and the evidence per function join (`tools/tu_map.py`, `make tumap`) |
| `src/<module>/<tu>.c` | one file per TU: real C + `/* STUB */` one-liners, in original order; `/* link: ... */` links it ([docs/WORKFLOW.md](docs/WORKFLOW.md)) |
| `tools/tu.py`, `tools/match.py` | TU helpers + SHC compile (`cc`, `new`, `info`, `linked`); judge functions in TU context |
| `config/lib_symbols.csv`, `config/data_symbols.csv` | SDK library names (`tools/libid.py`), game globals (`tools/gen_headers.py`); applied by split.py |
| `config/c_functions.txt` | hand-asm slot: functions assembled from `src/<module>/<fn>.s` |
| `tools/objects.py` | object list (`build/objects.mk`) + placement of asm functions and linked TUs (`build/game_text.ld`) |
| `tools/objdiff_config.py`, `tools/elf_swap.py`, `tools/progress.py`, `tools/cpath_roundtrip.sh` | see below |
| `asm/{game,lib}_data.s` | data regions: a global `D_xxxxxxxx` label at every address code refers to, `.incbin` between labels |
| `linkers/1ST_READ.ld` | regions at their original addresses + BSS symbols (`B_xxxxxxxx`) |
| `symbols.txt` | address, name, kind (func/data/bss), module, aliases (older names of the same address) |

Memory map: game code `8C010000-8C078468`, game data `-8C0C4A00`, library code `-8C165BB8`,
library data `-8C1725E0`, library code again `-8C17A5E4` (34 functions in the nominal data range), BSS after.

Literal-pool words that point into the image or BSS are written as `.long sym` / `.long sym+off`.
Words that are not reached by tracing stay `.word`; instructions the assembler cannot reproduce
(invalid opcodes reached by tracing, PC-relative loads whose pool lies in another region) are
`.word 0xNNNN /* mnemonic */`. split.py re-assembles its output and demotes any mismatch, so the
build stays byte-identical.

## Per-function objects (phase 3)

Every game function (`8C010000-8C078468`, 1,329 functions) is its own object
`build/asm/<module>/<fn>.o` with its own section `.text.<fn>`; the library stays in region units.
`build/game_text.ld` (INCLUDEd by `linkers/1ST_READ.ld`) gives each function an output section
at its original address. Touching one `.s` reassembles only that object and relinks.

- **2 mod 4 functions**: GNU as computes `mov.l @(disp,PC)` and checks `.long` alignment
  relative to the section start, so a function at 2 mod 4 starts after a 2-byte pad (a copy of
  the halfword before it) and its section is placed 2 bytes early. The pad overlaps the end of
  the previous object with identical bytes, hence `ld --no-check-sections`; per-function
  `ASSERT`s in `build/game_text.ld` catch real overruns, the sha1 check the rest.
  `as --no-pad-sections` keeps section sizes exact.
- **References out of the function**: `bra`/`bsr` use `xbra`/`xbsr` (relocation, any target
  symbol + offset). PC-relative loads (`mov.l`/`mov.w`/`mova`) into another function's pool
  have no usable relocation (`R_SH_DIR8WPL` rejects targets at 2 mod 4 from the PC) and are
  `.word 0xNNNN /* mnemonic */`: 484 instructions, nearly all loads from pools SHC emitted
  inside the *next* function (pending literals flushed at its first branch) -- a hint that
  phase 5 will have to compile neighbouring functions as one translation unit.

### C path

Game C is written per translation unit: `src/<module>/<tu>.c` holds every function of a TU from
`config/tu.csv`, in order. `/* link: islands */` makes `make` compile it with SHC (`tools/tu.py
cc`) and link every function that MATCHes from C, the others from their asm objects
(`tools/islands.py`); `/* link: all */` / `/* link: <function> */` link the whole file or a matched
prefix. ASSERTs check every address, `tools/objects.py verify` each C function, the sha1 the bytes. Workers: see
[docs/WORKFLOW.md](docs/WORKFLOW.md). `tools/cpath_roundtrip.sh [fn]` still proves the hand-asm
slot (`config/c_functions.txt` + `src/<module>/<fn>.s`).

### objdiff and progress

    make objdiff     # objdiff.json + big-endian copies under build/objdiff/
    make progress    # matched (tools/match.py, TU context) and linked functions / bytes per module
    make check-headers   # include/*.h under host gcc and SHC 5.1 (+ SDK headers)

One objdiff unit per TU (`<module>/<tu>`); target = the TU's asm objects (`ld -r`), base = the
whole TU file compiled with SHC (only when it exists). objdiff 3.8's SuperH backend decodes big-endian only, so both
sides are converted by `tools/elf_swap.py` (code halfword-swapped; 32-bit literals show
halfword-swapped, equally on both sides). `objdiff-cli` 3.8.3 goes in `~/.local/bin`:

    curl -fsSL -o ~/.local/bin/objdiff-cli \
        https://github.com/encounter/objdiff/releases/download/v3.8.3/objdiff-cli-linux-x86_64
    chmod +x ~/.local/bin/objdiff-cli
    objdiff-cli diff -p . -u gfx/obj_color_init draw_hgradient

## Status (round 3, 2026-11-15)

`make progress`: **1,287 of 1,372 game functions match and are linked from C (411,484 of 427,112
bytes, 96.34 %)**; 46 TU files, 44 of them linked whole, 2 with asm islands (`/* link: islands */`).
`make` rebuilds the original byte for byte (sha1 above).

What is left (85 functions, 15,628 bytes, not decompiled; 4 of them, 1,576 bytes, still assembly):

* 2 functions (1,368 bytes) in TU files, both NEAR (battle_03f848 NEAR 3, saveload_06004c NEAR 2),
  listed in
  [docs/remaining.md](docs/remaining.md) with its class (first difference: entry register, pool
  position, later register choice, other), what was tried and the best hypothesis; the open
  problems behind them are in [docs/compiler.md](docs/compiler.md) (*Open problems*).
* 83 functions (14,260 bytes) without a TU file, not game C: the C runtime (`crt`, 82: `_divls`,
  `memset`, `sprintf`, ...) and `gfx_010000`. **81 of them (14,052 bytes) are linked from the
  compiler's runtime library** (`sh4nlfzn.lib` members via elfcnv, `config/crt_lib.csv`,
  docs/library.md *Runtime link*); `make progress` counts them as *library*, never as matched C.
  Still asm: `crt_075114` (atan2/atan2f, byte-identical members) and the startup stub `gfx_010000`.

`make progress` ALL line by link category: C (decompiled) 1,287 functions / 411,484 bytes (96.34 %),
library (SDK objects) 81 / 14,052 (3.29 %), asm 4 / 1,576 (0.37 %).

## Phases

1. **Baseline** (done): relinkable split asm, byte-identical build.
2. **SHC identification** (done): Hitachi SHC 5.1 (Katana SDK R10.1) at `-optimize=0 -size`; see
   `docs/compiler.md` and `docs/sample-20.md`. `make match` (needs the SDK and Wine, see
   `tools/shc/hitachi`) compiles `src/**/*.c` and compares each function with the original.
3. **objdiff loop** (done): per-function objects, objdiff config, progress report; TU map and
   TU-based C path (`docs/WORKFLOW.md`, `docs/compiler.md` *Phase 3 integration*).
4. **Headers** (done, checked under SHC): structs, globals and prototypes from the analysis.
5. **Game functions** (running; see Status above).
6. **Library**: SDK names applied (`docs/library.md`); matching the Sega and CRI libraries.
7. **Data**: turn the `.incbin` data into real data and symbols; make the image shiftable.
