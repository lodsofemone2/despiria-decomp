# Compiler identification (phase 2)

## Result

The game code (`8C010000-8C078468`) was built with **Hitachi SHC at `-optimize=0 -size`** and the
Katana SDK's standard options. The compiler from Katana SDK R10.1,
`SH SERIES C/C++ Compiler Ver. 5.1 (Release11)`, reproduces it byte for byte:
**15 functions (2,122 bytes) match exactly** with one flag set (list below, `make match`).
No difference so far points to another compiler version. Every remaining difference traces back to
the C we wrote, the register state a function inherits from the one before it in its file, or literal
pools placed by neighbouring functions (see *Idioms*).

```
shc -cpu=sh4 -division=cpu -endian=little -fpu=single -round=nearest -pic=0 -macsave=0
    -string=const -comment=nonest -sjis -section=p=P,c=C,d=D,b=B -optimize=0 -size
```

These are `Sample/dc.inc`'s `C_OPTS` plus what its `DEBUG=TRUE` branch adds (`-size -debug`), with
`OPTIMIZE=0`. In other words, the game was built with the SDK sample makefile settings, in debug
mode, with optimisation off. `-debug` and `-show=` do not change `.text`. The flag set lives in
`tools/match.py` (`SHC_FLAGS`).

### How the flags were pinned down

| Flag | Evidence |
|---|---|
| `-optimize=0` | params spilled to the stack, every value reloaded, `rts; nop` (no delay-slot filling). `-optimize=1` gives completely different code. |
| `-size` (not `-speed`) | with `-speed`, a 16-byte struct copy is inlined (`mov.l`×8). The game calls the runtime helper (`draw_gradient_quad`, `text_draw_char`), as `-size` does. |
| `-fpu=single` | `-fpu=double` changes the float code. The game uses single-precision `fmov`/`float`/`ftrc`. |
| `-cpu=sh4 -endian=little -division=cpu` | `fmac`, `fldi1`, little-endian pools. `-division=cpu` is untested against a game division, see *Not verified*. |
| `-macsave -loop -rtnext -noinline` | no change at `-optimize=0` (tested on `src/gfx/obj_color.c`). `-inline` only renumbers labels in that file. |
| `-extra=a=800` | changes the object. dc.inc notes it was removed from the standard flags, and it is not needed for any match. |

The flags were measured on `src/gfx/obj_color.c` (4 functions, 350 bytes) by comparing the `.text` md5
of each flag variant. Only `-size -optimize=0` (± `-debug`, `-macsave`, `-loop`, `-rtnext`,
`-noinline`) gives the matching bytes.

### Matched functions (byte-identical, `tools/match.py`)

| Function | Bytes | Source | Notes |
|---|---|---|---|
| obj_color_init | 70 | src/gfx/obj_color.c | first function of the first game TU |
| draw_gradient_quad | 200 | src/gfx/obj_color.c | struct copy via `__quick_evn_mvn`, bsr to a same-file function |
| draw_hgradient | 40 | src/gfx/obj_color.c | |
| draw_vgradient | 40 | src/gfx/obj_color.c | |
| anim_frame_count | 48 | src/gfx/anim_frame_count.c | 2-D array index |
| text_draw_char | 1764 | src/gfx/text_draw_char.c | *EQUIV* only: same instructions, last pool placed differently |
| mem_free | 74 | src/mem/mem.c | |
| color_rgba_to_argb | 44 | src/util/color.c | |
| util_073024 | 204 | src/util/color.c | struct passed by value on the stack |
| shop_04fa8c | 20 | src/shop/shop_04fa8c.c | |
| shop_04faa0 | 476 | src/shop/shop_04faa0.c | |
| gamedata_04dfa4 | 30 | src/gamedata/gamedata_04dfa4.c | |
| battle_03264a | 76 | src/battle/battle_03264a.c | `switch` → compare chain |
| draw_digit | 200 | src/sprite/draw_digit.c | reproduces an uninitialised-variable bug |
| movie_play_file | 590 | src/movie/movie_play_file.c | block-scoped locals, vtable calls, r8 |
| sc_nop5e | 10 | src/script/sc_choice_begin.c | |

That is 15 MATCH, 2,122 bytes (text_draw_char is not counted). The identification set was the first 8:
`obj_color_init`, `draw_gradient_quad`, `draw_hgradient`, `draw_vgradient`, `mem_alloc`, `mem_free`,
`color_rgba_to_argb`, `util_073024`. Seven of them match. `mem_alloc` is near: 8 halfwords of
register choice in the `for` condition, still unexplained after 3 tries.

`menu2_0614cc` and `menu_05b580` also match exactly once a stand-in predecessor function is
prepended (`--prefix`, see below). They are not counted above.

## SDK / library versions (sbver)

`tools/shc/hitachi sbver baserom/1ST_READ.BIN`, compared with the same tool run on R10.1's libs:

| Library | Game | SDK R10.1 |
|---|---|---|
| Shinobi | 1.70, Jun 26 2000 | 1.68, Mar 02 2000 |
| gdFs | 1.10, Jun 26 2000 | 1.09, Nov 25 1999 |
| Ninja | 01100113, Jun 07 2000 | 01100111, Feb 23 2000 |
| syStart (strt2) | 1.17, Dec 01 1999 | 1.17 (same) |
| KAMUI / KMUTIL | 1.11.0.0 / 1.0.0.0, Jul 1999 | same |
| sd for DC (sg_sd) | 2.02.07, May 29 2000 | 2.02.02, Feb 16 2000 |
| ADXT / SFA / ADXF | 5.88 / 5.88 / 5.77, Jun 2000 | 5.78 / 5.78 / 5.55 |
| mwLib / mwRnv2 / mwPly | 2.41 / 2.41 / 2.05, May 2000 | 2.30 / 2.13 / 2.05 |
| CRI LSC | 1.03, Apr 2000 | 1.02 |

Also present: syCache/syMalloc 2.01 (Mar/Apr 2000), syBt 1.07 (Jun 22 2000), syG2 1.02.00,
gdCi/cvFs 1.02, mwSfd 2.28, mwSb 1.33, SJ 5.53, CRI SFD 1.31, CRI SFH 1.06, CRI DCT 1.18, and
ADXENC 1.00. Full output: `docs/sbver-baserom.txt`.

So the game links **newer libraries than R10.1** (June 2000 builds: an R11-era SDK or library
updates on top of R10.x). syStart is identical. Phase 6 (library matching) needs those newer libs.
R10.1's would differ. The binary has no compiler version string: a grep for
Hitachi/SHC/compiler/Release finds only library banners and CRI/SEGA/NEC copyrights. The
compiler is therefore pinned by code generation only. It behaves exactly like 5.1 R11 at `-optimize=0`,
but a later 5.1 release with identical O0 output cannot be ruled out.

### Runtime helpers

Two `crt` symbols in symbols.txt are misnamed (analysis names borrowed from GCC):

* `__movmem_l` (0x8C074F68) is Hitachi `__quick_evn_mvn`: byte-identical to module `__q_fmvn` in
  `Lib/sh4nlfzn.lib`.
* `__movmem_b` (0x8C0750CC) is `__slow_mvn` (module `__s_mvn`).

`match.py` maps them (`RUNTIME_ALIASES`). They should be renamed when symbols are next regenerated.
`__divls`, `__divlu` and the like are also present in sh4nlfzn.lib byte for byte. The `crt` module is
mostly that runtime library, not game C.

## Code-generation idioms at -optimize=0 (what the original C looked like)

* **Frame**: `sts.l pr` (+ `mov.l r8` when needed). Params r4–r7 are spilled to the top of the frame
  (r4 highest), then locals **in declaration order, first-declared at the highest address**.
  Arrays and structs follow the same rule. **Unused locals still take a slot**: many functions have
  holes (`mem_free`, `menu_05b580`, `shop_04faa0`, `text_draw_char`), so the source declared
  variables it never used. `draw_digit` reads a local that is never written: an uninitialised
  variable in the original, which our C reproduces.
* **Block-scoped locals share storage** with other blocks (`movie_play_file`: `float quad[5]` in
  one branch and `int adxf, sj` in another occupy the same bytes).
* Offsets above 60 go through `mov #off,r0; mov.l @(r0,r15)`, or through `mov.w #off` + `add r15` above 127.
* **Every `return` emits its own epilogue**. A function whose source ends with an explicit `return;` or
  `return expr;` gets one more unreachable epilogue at the end (`.word 0x7F0C 0x4F26 0x000B 0x0009`
  in split's output). That shows whether the original had a trailing return. Example:
  `pad_065726` has one, `mem_free` has none.
* **`bsr` means the callee is defined in the same file** (even later in the file) **and within bsr
  range** (tested: a same-file callee more than 4 KB away is called with `jsr`, e.g. gfx
  `letterbox_update` -> `draw_rect_4color`). Every other call is
  `mov.l @pool,rN; jsr @rN`. The bsr graph therefore marks translation-unit boundaries.
* **Literal pools** are dumped lazily after an unconditional branch, when range demands it, and
  shared across functions. A function's pool can sit after its successor, and it can hold a
  predecessor's entries. `bra next; nop` around an *empty* dump point is SHC's own artefact: the
  game has it, and our builds reproduce it.
* **Register choice depends on the previous function in the file.** The scratch registers are R0–R3,
  with R8 saved when they run out. The first allocations of a function differ with what came before
  it. Proof: `menu2_0614cc` (30 differing halfwords) and `menu_05b580` (2) match **exactly**
  once a one-line stand-in function is prepended. `sc_choice_begin` and `script_op_compare` become
  instruction-identical the same way. Matching is therefore per file, in original order, ideally from
  a TU head.
* **Value tracking within a basic block**: a value just stored stays in its register and is reused
  (`mov r2,r5` in `mem_alloc`, `mov r3,r6` in `shop_04faa0`). So `x = e; if (x ...)` and
  `y += 16; f(x, y)` both compile without reloads.
* Expressions: the more complex operand is evaluated first, then the right one, and the result lands
  in the left operand's register. `switch` becomes a `cmp/eq #k` chain. `a <= b` compiles to
  `cmp/gt` + `bt`. Compound assignment computes the address once. Signed `/2` compiles to
  `cmp/gt; addc; shar`, and `%2` to the `not/add/and` sequence. A store to a `short` uses `muls.w`.
  Chained `a = b = c = d = v` loads all addresses first. Constant terms are folded and
  re-associated: `x + 240 - w + 12` becomes `x - w + 252`, which is why `menu_05c600` is still near.
* Calls: args are evaluated right to left. Floats go in FR4.. regardless of position. A **struct
  argument is copied to the stack**. For **variadic** calls, the last fixed argument and the varargs
  go on the stack (`sprintf(buf, fmt, n)`: only `buf` is in r4). An argument evaluated before a
  nested call is parked with `mov.l rN,@-r15`.
* Struct copy: `__quick_evn_mvn` (r0 = size, r1 = dst, r2 = src) for even-aligned structs and
  `__slow_mvn` for byte structs.
* Globals are accessed through a pool word holding the address, folded with constant offsets
  (`D_8C08B4E4 + 2`). A string table entry with a constant index becomes one pool word, and so does a
  pointer global. These allocate registers differently: `menu_05b580` matches only with
  `D_8C08B480[12]`, not with a separate `D_8C08B4B0` pointer.

## Tools

* `tools/shc/hitachi <tool> args…` runs any SDK tool (`shc`, `elfcnv`, `sbver`, `asmsh`, `lnk`…)
  under Proton's wine. `tools/shc/shc` and `tools/shc/elfcnv` are shortcuts. The SDK comes from
  `KATANA_SDK` (default: the R10.1 path on tforce), mapped as drive `K:` in the prefix
  `WINEPREFIX=/mnt/tforce/despiria/wineprefix-shc`. Linux paths are translated. **SHC rejects any
  `-` in a path** ("Invalid command parameter"), so the wrapper reaches each directory through a
  hyphen-free symlink in a per-call temp dir. File names themselves must not contain `-`.
* `tools/match.py <fn|tu>` (rewritten in the integration step): compiles the function's whole TU
  file `src/<module>/<tu>.c` (real C + one-line stubs, `tools/tu.py`) and prints MATCH / EQUIV /
  NEAR n per function. Workflow: `docs/WORKFLOW.md`. The `bsr`-by-name and EQUIV logic above stay.
* `tools/sample20.py`: the scripted go/no-go sample (`docs/sample-20.md`).

## Phase 3 integration (done)

* Object format, symbol names, relocations: as described here, now in the build: a TU file with a
  `/* link: ... */` directive is compiled by `tools/tu.py cc` and linked in place of its functions'
  asm objects (`tools/objects.py`: `name = _name`, `_X = X` aliases, ASSERTs per function). The two
  runtime helpers are named from the SDK (`_quick_evn_mvn`, `_slow_mvn`; `__quick_evn_mvn` in objects).
* Translation units: `config/tu.csv` from `tools/tu_map.py` (pools, `bsr`, 2-mod-4 starts, linker
  padding, `jsr` in bsr range, SDK runtime objects; experiments in `config/tu_overrides.csv`).

### Partially decompiled TUs

* `#pragma inline_asm` placeholders do not work. With object output SHC rejects the pragma
  (error 2808 "Illegal option for #pragma inline_asm"); it is only accepted with
  `-code=asmcode`. There, a function whose body calls an inline_asm function holding the original
  bytes of `draw_rect_4color` (406 bytes) gets SHC's own frame and parameter spills (7
  instructions), a `BRA/NOP` around a literal-pool dump before the body, `.ALIGN 4` and an
  `ADD/RTS/NOP` epilogue after it, so everything after it moves. Register state after such a
  placeholder is not the original's either: in a test file the function after an inline_asm
  function got R0/R1, continuing the allocation of the function before the placeholder.
* What works: **TU prefixes**. A C file holding the TU from its head up to function f compiles to
  the original bytes of that prefix when nothing in the prefix reaches past f (no forward pool load
  or `bsr`: `cut=ok` in `config/tu_joins.csv`). The rest of the TU stays asm. Proven in the build:
  gfx `obj_color_init` was linked through `draw_box_shaded` (9 of 17 functions) before the whole TU,
  `encounter_pick` is linked through `encounter_050fd4` (4 of 5), `color_rgba_to_argb` through
  `util_073024` (2 of 25).
* Functions after a stub are judged in TU context anyway (`match.py`: EQUIV / NEAR / "after stub"),
  so out-of-order work is visible but only a matched prefix is linked.

## Not verified

* That the game used exactly 5.1 Release 11. No version string exists, and only O0 code generation
  has been compared.
* `-division=cpu` against an actual game division: no sampled function divides by a variable.
* String literals in section C, `static` data and initialised data from C (all sources here use
  `extern` symbols from symbols.txt).
* Whether `-loop`/`-rtnext`/`-macsave` matter in other code (tested on one file only).
* String literals and `const` data from C are placed by searching the game data region for their
  bytes (`tools/tu.py place_data`); no linked TU has any yet. C-defined `static`/initialised
  variables and `.bss` are refused by the link (globals stay in asm).
