This is a byte matching decompilation of DeSpiria for use in your own projects. Don't feel the need to give credit if you use this, I'm purely putting this out here so it exists.
This *DOES NOT* come with an accompanying rebuild. I am (or rather was) working on one privately, but it *WILL NOT BE MADE PUBLIC* until it meets my standards. do not hold your breath. 

# deSPIRIA decomp

Matching decompilation of deSPIRIA (Atelier Double, Dreamcast, 2000, Japan), main executable
`1ST_READ.BIN` (SH-4 little-endian, loaded at `0x8C010000`, 1,484,260 bytes,
sha1 `87820e867f693ed27ac325431f05715c499a8616`).

The repo holds the decompiled C source (`src/`, `include/`), tooling, symbol/TU tables and the
linker script. Currently **1,289 of 1,372** game functions (**412,852 / 427,112 bytes, 96.66%**)
match and are linked from C across 46 translation units, **81** C runtime functions
(**14,052 bytes, 3.29%**) are linked from the SDK runtime library, and **2** functions
(**208 bytes, 0.05%**) remain as assembly (`make progress`). `asm/`, `build/`, `baserom/` and the
game binary are generated or local, and gitignored.

## Using the code in your own project

What is here: the game logic of `1ST_READ.BIN` as C (46 files in `src/`, about 49,500 lines), the
game's structs, globals and prototypes (`include/`, layouts explained in
[docs/structs.md](docs/structs.md)) and a name for every address (`symbols.txt`).

What to expect before you build on it:

- **No game data.** No art, sound, text or tables. `D_8Cxxxxxx` (data) and `B_8Cxxxxxx` (BSS) symbols
  are fixed addresses of the original image, without C definitions: the data contents come from
  your own copy of the binary at build time, and BSS is zero-initialised RAM. The code is therefore
  not relocatable or portable as it stands (see *Phases*, 7).
- **Library code is not decompiled.** Graphics, files, pads, sound and movies go through the Sega
  Katana SDK (Ninja, Kamui2, Shinobi, CRI ADX / Sofdec). The game calls it by SDK name where the
  function was identified and as `lib_8c......` where it was not ([docs/library.md](docs/library.md)).
- **Names.** 1,279 of the 1,290 game functions outside the C runtime have descriptive names. 804
  of them were named in one pass on 2026-12-06 by reading the code; `config/renames/*.csv` records
  each with a confidence (788 high, 16 medium) and one sentence of evidence to check it against,
  and the old address names stay as aliases in `symbols.txt` (`config/renamed.csv`). The 11 left
  as `<module>_<address>` or `func_8c......` are empty or unreferenced functions. Still
  address-named: most data and BSS symbols, some struct fields (`f_050`), and 27 of the 46 source
  files, which keep their translation-unit id (`src/sys/sys_0664b4.c`).
- **Dialect.** C89 as Hitachi SHC 5.1 accepts it: SH-4, little endian, 32-bit `int`, `long` and
  pointers (`include/types.h` defines `u32` as `unsigned long`, and the code stores pointers in
  `int`). On a 64-bit host, compile as 32-bit or adapt the types first.
- **Faithful, not tidy.** The source is written to reproduce the original bytes, so it keeps the
  compiler-driven forms described in [docs/compiler.md](docs/compiler.md). One line in
  `battle_alua_flee` is a tagged non-original stand-in ([docs/remaining.md](docs/remaining.md)).

Checked on 2026-12-06: a fresh clone builds the original binary byte for byte by following *Setup*
below; `make check-headers` passes under host GCC and SHC; and with GCC 16
(`-m32 -std=gnu89 -fsyntax-only`, the SDK's `Include/` on the include path) 29 of the 46 source
files parse unchanged. The other 17 stop inside the SDK's own headers, not in game code: `ninja.h`
includes its parts under a different file-name case than the files have, and under GCC the SDK
selects its SH-4 inline-assembly header. Nothing here has been run outside the original binary.

## Setup

1. **Toolchain**: Python 3 and GNU binutils 2.46.1 for `sh-elf` in `~/.local/opt/sh-elf` (no sudo needed):

       curl -LO https://ftp.gnu.org/gnu/binutils/binutils-2.46.1.tar.xz
       tar xf binutils-2.46.1.tar.xz && mkdir build-sh && cd build-sh
       ../binutils-2.46.1/configure --target=sh-elf --prefix=$HOME/.local/opt/sh-elf \
           --disable-nls --disable-werror --disable-gdb --disable-sim --disable-gprofng
       make -j16 && make install

   Another location can be passed with `CROSS=/path/to/sh-elf-`.
2. **Base ROM**: `1ST_READ.BIN` from the Redump `deSPIRIA (Japan)` GD-ROM, not the English-patched
   one (not included). To extract it from track 3 of the disc image (ISO9660, LBA 45000):

       python3 tools/extract_baserom.py "deSPIRIA (Japan) (Track 3).bin" /somewhere/1ST_READ.BIN
       mkdir -p baserom && ln -s /somewhere/1ST_READ.BIN baserom/1ST_READ.BIN

   Use `BASEROM=/path/to/1ST_READ.BIN` for any other location.
3. **Katana SDK R10.1** (not included in this repository) and Wine: you need a local copy of
   **Katana SDK R10.1** containing its `Include/`, `Lib/`, and `Utl/` folders, plus Wine to run
   the SDK's Hitachi SHC 5.1 compiler and `elfcnv` tool (`tools/shc/hitachi`). `make` compiles
   the C source with SHC 5.1 and links the C runtime from `Lib/sh4nlfzn.lib` (members converted
   with `elfcnv` into `build/lib/`).

### Environment variables and local config

Tools read external paths exclusively from environment variables (no machine-specific defaults):

| Variable | Required | Purpose |
|---|---|---|
| `KATANA_SDK` | Yes (build / match) | Path to the **Katana SDK R10.1** root containing `Include/`, `Lib/`, `Utl/` |
| `WINEPREFIX` | Yes (build / match) | Dedicated Wine prefix directory for the Hitachi tools (created on first run; `K:` is linked to `KATANA_SDK`) |
| `WINE` | Optional | Path to the `wine` binary (default: `wine` from `PATH`) |
| `BASEROM` | Optional | Path to `1ST_READ.BIN` (default: `baserom/1ST_READ.BIN`) |
| `CROSS` | Optional | `sh-elf-` binutils prefix (default: `$HOME/.local/opt/sh-elf/bin/sh-elf-`) |
| `SHC_DIR` | Optional | Directory of an alternate Hitachi SHC release (`docs/compiler-versions.md`); unset uses the SDK's SHC 5.1 Release 11 |
| `SHC_VERSIONS_DIR` | Optional | Directory holding `shc-v<release>` folders (required only by `tools/compiler_versions.py`) |
| `DESPIRIA_GHIDRA` | Optional | Directory of Ghidra pseudo-C `.c` files (required only by `tools/gen_headers.py`) |

`Makefile` includes a gitignored `config.local.mk` if present, so you can set these once in Make
syntax (do not wrap paths containing spaces in shell quotes) instead of passing them on every
command:

```makefile
KATANA_SDK := /path/to/katana-sdk-r10.1
WINEPREFIX := /path/to/wineprefix-shc
# WINE := /path/to/wine
# BASEROM := /path/to/1ST_READ.BIN
```

## Build

After configuring the environment variables (or creating `config.local.mk`) and placing/pointing
`BASEROM`:

    make split   # asm/, linkers/1ST_READ.ld, symbols.txt from the base ROM (+ build/split_report.json)
    make -j4     # build/1ST_READ.BIN, verified per function and against the original sha1
    make clean   # removes build/;  make distclean also removes asm/

## Layout

| Path | What |
|---|---|
| `config/functions.csv`, `config/names_all.json` | function list + names from the static analysis |
| `tools/split.py` | traces control flow per function, classifies code / literal pools / jump tables, writes the sources |
| `asm/<module>/<function>.s` | one file per function: global symbol, `.type`, `.size`, its trailing literal pool |
| `asm/lib_text.s`, `lib_text2.s` | library code regions; they `.include` the functions in address order (one assembly unit per region) |
| `asm/game_functions.tsv` | game functions (one object each): name, module, start, end, symbol offset in its section |
| `include/*.h`, `include/macro.inc` | game structs, globals, prototypes; `xbsr`/`xbra` macros for cross-object branches (`R_SH_IND12W`) |
| `config/tu.csv`, `config/tu_joins.csv`, `config/tu_overrides.csv` | translation units (original source files) and the evidence per function join (`tools/tu_map.py`, `make tumap`) |
| `src/<module>/<tu>.c` | one file per TU: real C, in original order; `/* link: ... */` links it ([docs/WORKFLOW.md](docs/WORKFLOW.md)) |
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

Every game function (`8C010000-8C078468`, 1,372 functions) is its own object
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
  inside the *next* function (pending literals flushed at its first branch) -- which is
  why game C is compiled per translation unit.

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

## Status

`make progress`: **1,289 of 1,372 game functions match and are linked from C (412,852 of 427,112
bytes, 96.66 %)**; 46 TU files, all 46 linked whole (one line in `battle_alua_flee` is a tagged
non-original stand-in, documented in [docs/remaining.md](docs/remaining.md) and
[docs/compiler.md](docs/compiler.md) *Open problems*). `make` rebuilds the original byte for byte
(sha1 above).

The remaining 83 functions (14,260 bytes) without a TU file are not game C — they are the C runtime
(`crt`, 82 functions: `_divls`, `memset`, `sprintf`, ...) and the startup stub `rom_entry_start`:

* **81 functions (14,052 bytes, 3.29 %)** are linked from the compiler's runtime library
  (`sh4nlfzn.lib` members via `elfcnv`, `config/crt_lib.csv`, `docs/library.md` *Runtime link*);
  `make progress` counts them as *library*, never as matched C.
* **2 functions (208 bytes, 0.05 %)** remain as assembly: `crt_075114` (80 bytes, `atan2`/`atan2f`,
  byte-identical library members) and the startup stub `rom_entry_start` (128 bytes).

`make progress` ALL line by link category: C (decompiled) 1,289 functions / 412,852 bytes (96.66 %),
library (SDK objects) 81 / 14,052 (3.29 %), asm 2 / 208 (0.05 %).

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
