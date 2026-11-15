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
* **`bsr` means the callee is defined in the same file** (even later in the file). Every other call is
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
* `tools/match.py <fn>`: compiles the file under `src/` that defines `<fn>` with `SHC_FLAGS`, converts
  it with elfcnv, places `.text` so that the first known function of the file sits at its original
  address, resolves `R_SH_DIR32` relocations by name via symbols.txt, and compares the function's
  extent (up to the next symbol) with the base ROM. The result is one of:
  * `MATCH`: bytes identical. `bsr` to a same-file function is compared **by callee name** (like a
    relocation), because its displacement depends on where the callee sits in *our* file.
  * `EQUIV`: identical instruction stream once layout is factored out: pool words and alignment
    padding dropped, PC-relative loads compared by loaded value, branches by target instruction. This
    means the C is right and the file needs its original neighbours (pools shared with
    neighbours, address ≡ 2 mod 4).
  * `DIFF`: side-by-side disassembly (`<` original only, `>` ours only, `|` changed).
  * `--prefix 'C text'` prepends a stand-in predecessor, for the register-context diagnosis.
    `--asm` prints SHC's listing. `--all` (`make match`) checks every function under `src/`, except
    definitions marked `/* placeholder */`. Those are empty stand-ins for same-TU callees, so that SHC
    emits `bsr`.
* `tools/sample20.py`: the scripted go/no-go sample (`docs/sample-20.md`).

## What phase 3 needs

* **Object format**: SHC writes SYSROF. `elfcnv` converts a *relocatable* object to ELF32-SH
  (`.text`/`.data`/`.bss` from sections P/D/B; C, the `-string=const` literal section, untested).
  Relocations come out as `.rela.text` `R_SH_DIR32`, with the **addend stored in place and
  r_addend = 0**.
* **GNU ld links elfcnv objects**: `sh-elf-ld -Ttext=0x8C010080` on the `obj_color.c` object
  reproduces 0x8C010080–0x8C0101DE byte for byte (tested). The Hitachi linker is therefore not
  needed, and the existing GNU link can stay.
* **Symbol names**: SHC prefixes C names with `_` (`_mem_alloc`). The split asm defines `mem_alloc`.
  GNU sh-elf strips one `_` when it *prints* names, but `--defsym`/linker scripts use the raw name
  (`__quick_evn_mvn`). Phase 3 needs aliases (`_foo = foo;` in the linker script, or `_`-prefixed
  labels in the asm) and the two runtime renames above.
* **Granularity is the translation unit.** bsr displacements, pool placement and register state are
  all decided inside one SHC file. A C file must start at a TU head (or carry its real predecessors)
  and contain every same-TU callee of its functions, at the right positions. The placeholders used
  here are fine for measuring but cannot go into the linked build. Options: decompile TU by TU from
  its head (TU heads: 4-byte aligned, bsr-graph clusters, module boundaries in functions.csv), or
  test whether SHC `#pragma inline_asm` can carry not-yet-decompiled functions as exact-size
  placeholders (untested).
* Per-function objdiff (phase 3 plan) therefore needs TU-level units, with `match.py`'s
  by-name bsr and EQUIV logic for partially done TUs.

## Not verified

* That the game used exactly 5.1 Release 11. No version string exists, and only O0 code generation
  has been compared.
* `-division=cpu` against an actual game division: no sampled function divides by a variable.
* String literals in section C, `static` data and initialised data from C (all sources here use
  `extern` symbols from symbols.txt).
* Whether `-loop`/`-rtnext`/`-macsave` matter in other code (tested on one file only).
* `#pragma inline_asm` placeholders, and linking C objects into the full build (phase 3).
