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
`tools/tu.py` (`SHC_FLAGS`). One file differs: the LZSS decoder util_073e6c (3 functions,
0x8C073E6C-0x8C074004) is `-optimize=1` code (no parameter spills, filled delay slots, r8-r14
locals; util_073e9e compiles to the original only at -optimize=1). A TU file states such flags
with a directive comment `/* shc: -optimize=1 */` (tools/tu.py `file_flags`; match.py, the link
and objdiff honour it).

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

### Source forms that decide a match (batch 1, deduplicated)

Each line: the form that matches, what the other form does, where it was found.

* **Array element vs named field.** A compound `w->v[2] -= w->v[0]` loads the source offset
  first; named fields (`w->b -= w->a`) set the destination offset first. Use an array when the asm
  computes the source address first (field effect work `v[]`, levelup letter `f[8]`).
* **Index folding.** `w->v[(int)(i + 2)]` keeps `i + 2` as one index (no `+8` folded into the
  displacement); plain `w->v[i + 2]` folds the constant (field_046acc).
* **`p->arr[i]` vs `p[i]`.** `DialogDef *p; p->item[i]` loads the base first; `s16 *p; p[i]` loads
  `i` first (sys_0709bc). Struct-of-array parameters behave like named fields, plain arrays
  like indexing: `Pos16 *pos; pos->x` vs `short pos[2]` gave 81 vs 2 differing halfwords
  (util_0737c0).
* **`B[0].field` vs `B->field`.** For a global array of structs, `D_8C08B8E8[0].x` gives the
  original `mov.w @(2,rN)` form; `D_8C08B8E8->x` and a separate pointer global do not
  (saveload); `B_8C6F35B8->textures = ...` matched where `[0].` did not (sys_07045c). Try both.
* **Constant-index table entries are one pool word.** `D_8C08B8B4[8]` (not a separate symbol for
  the entry) when the pool holds the entry's address (saveload_05ef9a, menu_05b580).
* **`if (f)` vs `if (f != 0.0f)`** compile differently for floats; so can `if (x)` / `x != 0`
  for ints. A float compare may need the constant first (`0.0f < x`). Try each.
* **`x /= c` vs `x = x / c`** can differ in what is reloaded (the compound form computes the
  address once); the batch used the compound form (`scale /= 2.0f`, `frames /= 30`).
* **Unsigned index caching.** Whether a scaled index stays in a register can depend on the
  index being `unsigned`; try it when the original reuses the index register (menu2 tried it).
* **Struct argument vs separate params.** A struct passed by value is copied to the stack
  (`__quick_evn_mvn`); Ghidra shows it as several params. Struct-field params (`Rect *r`) and
  array params allocate differently (draw_dialog_box: a `Rect` struct fixed most of it).
* **`if (x) continue;`** at the top of a loop body vs `if (!x) { ... }`: the continue form gives
  the original `bra` to the increment (task_run_all, mem_alloc).
* **`else if` after a `return`.** `if (a) { ...; return; } else if (b)` and the plain `if` give
  different block order; `else` after return matched in saveload_05fc24 / save_load_file.
* **Trailing switch case without `break`.** Whether the last `case` has a `break` changes the
  final `bra`; follow the asm.
* **Assignment inside a condition**: `if ((obj = t->obj) == 0)` keeps the value in its register
  for the test; a separate statement reloads it (sys task code).
* **Chained assignment stores the rightmost first.** `c.r = c.g = c.b = 1.0f` stores b, g, r;
  `p->prev = p->next = v` stores next first (popup_text_create, sound_06ffd0).
* **Argument evaluation is right to left**: the last argument is computed first; a float
  argument is evaluated in its position among the int ones (draw_window_frame_inset: the float
  3rd arg between r6 and r5; draw_ascii_string_scaled: 5th arg between the stacked col and r7).
* **Short destination -> `muls.w`** and narrow (`mov.w`) loads of int operands: `key->x = i * dx
  + x` with a `short` field reads the low halves of the int locals (popup_text_create).
* **Return types**: a callee whose result is never used proves nothing about its return type;
  `extu.b/extu.w` before `rts` in the callee means it returns `int` from a u8/u16. `strlen` must
  be compared as `(int)strlen(s) <= 10` (signed `cmp/gt`) when <string.h> is included.
* **Predecessor matters.** A function NEAR only in its register choice at entry (r2/r3 swapped)
  usually needs its real predecessor in the file (or starts a file): test with
  `match.py <fn> --prefix '...'` and with the real neighbour's C (`--src` with both).

### Source forms that decide a match (batch 2, deduplicated with batch 1)

* **Globals that are struct members reload their address at every access.** For a plain
  `extern T *g;` SHC keeps the pool address (and often the value) of `g` in a register across
  statements and branches; for a member of an extern struct (`S.cur`) it reloads the pool word at
  every access. Where the ROM re-fetches a global's pool word in an `else if` test or between two
  consecutive statements, the original declared it as a struct member. Settled for the pad
  pointer: `g_pad_work.cur` (include/pad.h `PadWork` = the pad file's globals at 8C2EF550:
  `state[2]`, `cur` = g_pad, `port_init`) turns menu2_061cf8, menu3_0628dc, menu3_0637dc,
  pad_0645f8, game_frame, save_check_file and five shop functions into MATCHes (map pass 2: a
  struct holding only `cur`, at 8C2EF608, gives the same; `volatile`, an array element and a
  second alias name do not reproduce all of them). Also found: master's 40-byte struct at
  8C2EDF68 (g_master_state, g_field_task, ...), g_mode_bits/g_play_time, gamedata's `GdFlags`
  (g_gvars/g_items/g_bitflags16 match only as members, not as separate arrays). Not universal:
  the debug cursor D_8C08BAF4..FC and B_8C386508 (sys_0664b4) get worse as members.
* **No `<string.h>`.** The original declared strcpy/strcmp/strlen/memset itself: SHC's
  `<string.h>` maps them to builtins (inline code). Declare them by hand in the TU file.
* **`for (;;)` vs `while (1)`.** `for (;;)` emits the entry `bra` to a bottom `bra top`
  (file_065dac, tex_upload_from_file match only with it).
* **`do {} while (c)` vs `while (c) {}`.** `while` emits `bra cond; nop` (an empty pool-dump
  point) before the loop, `do-while` does not (sys_0664d6 = do-while, save_vmu_info = while).
* **Empty then-branch.** `if (f & 1) { } else { ... }` gives `bt else; bra end` plus a pool dump
  (script_op_command).
* **Dead code is compiled.** `if (1) { ... } else { ... }` keeps the else branch's code in the ROM
  (menu3_062164 debug switch); `return; call();` still makes SHC save pr (file_065f88).
* **Explicit `default: break;`** produces the switch's dead `bra` + its dispatch target
  (master_st_field; still NEAR 1 there, see the note in master_create.c).
* **Nested `if` vs `&&`** compile differently (different block order): menu2_06185c needs nested
  ifs. **Case bodies in source order**: SHC emits the bodies in the order written, the dispatch
  in case-value order.
* **Operand order is visible**: `y + a * 24` and `a * 24 + y` differ (dennou_create).
* **Float to colour byte**: `(Uint32)(f * 255.0f) & 0xFF` (objdraw_04e104); **int to float in a
  difference**: `((float)a.x - a.x0) * f + a.x0` (shop_04eafc).
* **Char store from `int` vs `long`**: `buf[11] = i + '0'` loads an `int i` with `mov.b`
  (narrowed), a `long`/`Sint32 i` with `mov.l` (save_vmu_info).
* **Unsigned 16-bit compare without extu**: `u16 > u16` is `mov.w; mov.w; cmp/hi` with no
  `extu.w` (PadState.f_030/f_032, pad_read_port); an s16 operand adds extu and a signed compare.
  Uint32 loop counters against Sint32 fields compare with `cmp/hs`, `unsigned int` with `cmp/ge`
  (func_8c065e32).
* **Named fields vs array (again)**: `PadState.saved` as five named fields (`mov #72,r0;
  mov.l rN,@(r0,rB)`), not `u32 saved[5]` (`add #72` first) (pad_064f0c, pad_read_port).
* **Index folding (again)**: `v[(int)(i + 1)]` keeps the `+1` in the index where `v[i + 1]` folds
  it into the displacement; in shop_0507a0 the cast also makes SHC reload g_shop_work after the
  `&&`, so it stays NEAR 6 with the folded form.

### Open problems

1. **Pointer-global compare in mem.c / task code.** `blk != D_8C08C29C`, `t != g_task_list`:
   the original emits pool address -> value -> local with the address in r1 and the LOCAL in r3
   (allocated first, emitted last): mem_alloc at 0x8C070062 `mov.l pool,r1; mov.l @r1,r2;
   mov.l @r15,r3; cmp/eq r2,r3`; ours gives r3/r2/r1, i.e. the original allocates ascending
   where our SHC allocates descending. Ruled out (batch 1 + map passes): loop forms, operand swap,
   void*/int/char* casts, volatile, array and `*&` forms, `(a!=b)!=0`, stand-in and real
   predecessors (sound_06ff60..sound_06ffe0 match before it), a constant-address macro,
   `register`, `b - G == 0`, the head as a struct member at offset 0 (NEAR 11), **as a member at
   offset 0x10 of the neighbouring data (D_8C08C28C, NEAR 11), at offset 0 of a larger struct
   (NEAR 11), as element [4] of an array (NEAR 14), volatile member**, and per-file flags
   `-cpu=sh2/sh3/sh3e`, `-fpu=double`, `-string=data`, `-speed` (map pass 2). The ROM has the
   sequence 16 times (15 in mem/task code 0x8C06FFF8-0x8C0719E0, 1 in sc_msg_close); the head is
   an initialised `.data` pointer (D_8C08C29C = &sentinel in BSS), not BSS like g_pad. Unsolved;
   the mem/task files may have been built with another SHC release or option set.
   The **g_pad variant** of this problem (game_frame, draw_dialog_box, the `else if (g_pad->...)`
   reloads) is solved: see struct-member globals above. draw_dialog_box's NEAR 17 is a separate
   r1/r2/r3 rotation.
2. **Empty pool-dump point before a switch** (saveload_06004c): the original has `bra next; nop`
   with an empty dump right before the switch and keeps r0 = &B_8C2EF534 across it; ours has
   none. Tried default first/last, do-while(0), goto label.
3. **encounter_check: an address reload** (NEAR 2 in substance; match.py counts 22 halfwords
   because the extra instruction shifts the pools): the original reloads a pool address for a
   second test where ours reuses the register. Tried &&/|| inversions, nested if with goto,
   if/else, casts, (map pass 2: not the struct-member form, no pad global involved).
4. **Value reuse across a conditional branch** (pad batch 2): sys_066c78 (15), script_task_update
   (15), script_run (6), script_op_command (8), func_8c0669c8 (7 after the g_pad fix): after a
   `tst; bt` the original reloads a value it had in a register (a loaded pointer or address);
   ours reuses it. Many other else-if chains match. The struct-member form makes the two tried
   here worse (D_8C08BAF4.., B_8C386508).
5. **-optimize=1 register allocation** (util_073e6c, the LZSS decoder): control flow, pools and
   loop shapes match, the register assignment does not (util_073e6c NEAR 13, pos_parse NEAR 120);
   declaration order, parameter use and `-speed` do not move it.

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
  `util_07322c`, `saveload_create` through `saveload_05ef9a`.
* A prefix is compiled from the file **cut after its last function**, and SHC dumps every pending
  literal pool at the end of a file. A function whose pool the whole file defers into the next
  function (EQUIV in TU context) can therefore MATCH as the end of a linked prefix; `match.py`
  judges the linkable prefix that way (sound_06f920).
* Functions after a stub are judged in TU context anyway (`match.py`: EQUIV / NEAR / "after stub"),
  so out-of-order work is visible but only a matched prefix is linked.
* String literals and `const` data, including tables of pointers / initialised local arrays
  (`void *bufs[3] = {...}` in bgm_chan_init), are placed where their bytes are in the original
  (`tu.py place_data` resolves the relocated words through symbols.txt).

## Not verified

* That the game used exactly 5.1 Release 11. No version string exists, and only O0 code generation
  has been compared.
* `-division=cpu` against an actual game division: no sampled function divides by a variable.
* String literals in section C, `static` data and initialised data from C (all sources here use
  `extern` symbols from symbols.txt).
* Whether `-loop`/`-rtnext`/`-macsave` matter in other code (tested on one file only).
* String literals and `const` data from C are placed by searching the game data region for their
  bytes (`tools/tu.py place_data`, relocated words resolved through symbols.txt); proven in the
  build by sound_06e960 (bgm_chan_init's pointer initialiser). A section whose bytes occur twice
  is refused. C-defined `static`/initialised variables and `.bss` are refused by the link
  (globals stay in asm).
