# Compiler identification (phase 2)

## Result

The game code (`8C010000-8C078468`) was built with **Hitachi SHC at `-optimize=0 -size`** and the
Katana SDK's standard options. The compiler from Katana SDK R10.1,
`SH SERIES C/C++ Compiler Ver. 5.1 (Release11)`, reproduces it byte for byte:
**15 functions (2,122 bytes) match exactly** with one flag set (list below, `make match`).
No difference so far points to another compiler version; a sweep of 10 other releases
(docs/compiler-versions.md) confirms it: 5.1 Release 04/08/11 are indistinguishable on this code,
every other release loses MATCHes, none gains one. Every remaining difference traces back to
the C we wrote, the register state a function inherits from the one before it in its file, or literal
pools placed by neighbouring functions (see *Idioms*).

```
shc -cpu=sh4 -division=cpu -endian=little -fpu=single -round=nearest -pic=0 -macsave=0
    -string=const -comment=nonest -sjis -section=p=P,c=C,d=D,b=B -optimize=0 -size
```

These are `Sample/dc.inc`'s `C_OPTS` plus what its `DEBUG=TRUE` branch adds (`-size -debug`), with
`OPTIMIZE=0`. In other words, the game was built with the SDK sample makefile settings, in debug
mode, with optimisation off. `-debug` and `-show=` do not change `.text`. The flag set lives in
`tools/tu.py` (`SHC_FLAGS`). One file differs: the LZSS decoder lzss_init (3 functions,
0x8C073E6C-0x8C074004) is `-optimize=1` code (no parameter spills, filled delay slots, r8-r14
locals; lzss_get_size compiles to the original only at -optimize=1). A TU file states such flags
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
| color_lerp_bytes | 204 | src/util/color.c | struct passed by value on the stack |
| shop_draw_sell_yesno | 20 | src/shop/shop_draw_sell_yesno.c | |
| shop_draw_equip_preview | 476 | src/shop/shop_draw_equip_preview.c | |
| dict_has_alt_image | 30 | src/gamedata/dict_has_alt_image.c | |
| battle_unit_model_slot | 76 | src/battle/battle_unit_model_slot.c | `switch` → compare chain |
| draw_digit | 200 | src/sprite/draw_digit.c | reproduces an uninitialised-variable bug |
| movie_play_file | 590 | src/movie/movie_play_file.c | block-scoped locals, vtable calls, r8 |
| sc_nop5e | 10 | src/script/sc_choice_begin.c | |

That is 15 MATCH, 2,122 bytes (text_draw_char is not counted). The identification set was the first 8:
`obj_color_init`, `draw_gradient_quad`, `draw_hgradient`, `draw_vgradient`, `mem_alloc`, `mem_free`,
`color_rgba_to_argb`, `color_lerp_bytes`. Seven of them match. `mem_alloc` is near: 8 halfwords of
register choice in the `for` condition, still unexplained after 3 tries.

`database_draw_mind_name` and `menu_draw_top_commands` also match exactly once a stand-in predecessor function is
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
  holes (`mem_free`, `menu_draw_top_commands`, `shop_draw_equip_preview`, `text_draw_char`), so the source declared
  variables it never used. `draw_digit` reads a local that is never written: an uninitialised
  variable in the original, which our C reproduces.
* **Block-scoped locals share storage** with other blocks (`movie_play_file`: `float quad[5]` in
  one branch and `int adxf, sj` in another occupy the same bytes).
* Offsets above 60 go through `mov #off,r0; mov.l @(r0,r15)`, or through `mov.w #off` + `add r15` above 127.
* **Every `return` emits its own epilogue**. A function whose source ends with an explicit `return;` or
  `return expr;` gets one more unreachable epilogue at the end (`.word 0x7F0C 0x4F26 0x000B 0x0009`
  in split's output). That shows whether the original had a trailing return. Example:
  `file_gdfs_error_callback` has one, `mem_free` has none.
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
  it. Proof: `database_draw_mind_name` (30 differing halfwords) and `menu_draw_top_commands` (2) match **exactly**
  once a one-line stand-in function is prepended. `sc_choice_begin` and `script_op_compare` become
  instruction-identical the same way. Matching is therefore per file, in original order, ideally from
  a TU head.
* **Value tracking within a basic block**: a value just stored stays in its register and is reused
  (`mov r2,r5` in `mem_alloc`, `mov r3,r6` in `shop_draw_equip_preview`). So `x = e; if (x ...)` and
  `y += 16; f(x, y)` both compile without reloads.
* Expressions: the more complex operand is evaluated first, then the right one, and the result lands
  in the left operand's register. `switch` becomes a `cmp/eq #k` chain. `a <= b` compiles to
  `cmp/gt` + `bt`. Compound assignment computes the address once. Signed `/2` compiles to
  `cmp/gt; addc; shar`, and `%2` to the `not/add/and` sequence. A store to a `short` uses `muls.w`.
  Chained `a = b = c = d = v` loads all addresses first. Constant terms are folded and
  re-associated: `x + 240 - w + 12` becomes `x - w + 252`, which is why `menu_draw_equip_list` is still near.
* Calls: args are evaluated right to left. Floats go in FR4.. regardless of position. A **struct
  argument is copied to the stack**. For **variadic** calls, the last fixed argument and the varargs
  go on the stack (`sprintf(buf, fmt, n)`: only `buf` is in r4). An argument evaluated before a
  nested call is parked with `mov.l rN,@-r15`.
* Struct copy: `__quick_evn_mvn` (r0 = size, r1 = dst, r2 = src) for even-aligned structs and
  `__slow_mvn` for byte structs.
* Globals are accessed through a pool word holding the address, folded with constant offsets
  (`D_8C08B4E4 + 2`). A string table entry with a constant index becomes one pool word, and so does a
  pointer global. These allocate registers differently: `menu_draw_top_commands` matches only with
  `D_8C08B480[12]`, not with a separate `D_8C08B4B0` pointer.

### Source forms that decide a match (batch 1, deduplicated)

Each line: the form that matches, what the other form does, where it was found.

* **Array element vs named field.** A compound `w->v[2] -= w->v[0]` loads the source offset
  first; named fields (`w->b -= w->a`) set the destination offset first. Use an array when the asm
  computes the source address first (field effect work `v[]`, levelup letter `f[8]`).
* **Index folding.** `w->v[(int)(i + 2)]` keeps `i + 2` as one index (no `+8` folded into the
  displacement); plain `w->v[i + 2]` folds the constant (field_fx_zoom_sprite_update).
* **`p->arr[i]` vs `p[i]`.** `DialogDef *p; p->item[i]` loads the base first; `s16 *p; p[i]` loads
  `i` first (dialog_box_size). Struct-of-array parameters behave like named fields, plain arrays
  like indexing: `Pos16 *pos; pos->x` vs `short pos[2]` gave 81 vs 2 differing halfwords
  (random_popup_pos).
* **`B[0].field` vs `B->field`.** For a global array of structs, `D_8C08B8E8[0].x` gives the
  original `mov.w @(2,rN)` form; `D_8C08B8E8->x` and a separate pointer global do not
  (saveload); `B_8C6F35B8->textures = ...` matched where `[0].` did not (sys_init_3d). Try both.
* **Constant-index table entries are one pool word.** `D_8C08B8B4[8]` (not a separate symbol for
  the entry) when the pool holds the entry's address (saveload_draw_file_panel, menu_draw_top_commands).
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
  different block order; `else` after return matched in saveload_st_save_wait / save_load_file.
* **Trailing switch case without `break`.** Whether the last `case` has a `break` changes the
  final `bra`; follow the asm.
* **Assignment inside a condition**: `if ((obj = t->obj) == 0)` keeps the value in its register
  for the test; a separate statement reloads it (sys task code).
* **Chained assignment stores the rightmost first.** `c.r = c.g = c.b = 1.0f` stores b, g, r;
  `p->prev = p->next = v` stores next first (popup_text_create, mem_reset_list).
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
  `state[2]`, `cur` = g_pad, `port_init`) turns database_st_mind_viewer, map_st_main, sysmenu_st_main,
  party_menu_st_top, game_frame, save_check_file and five shop functions into MATCHes (map pass 2: a
  struct holding only `cur`, at 8C2EF608, gives the same; `volatile`, an array element and a
  second alias name do not reproduce all of them). Also found: master's 40-byte struct at
  8C2EDF68 (g_master_state, g_field_task, ...), g_mode_bits/g_play_time, gamedata's `GdFlags`
  (g_gvars/g_items/g_bitflags16 match only as members, not as separate arrays). Not universal:
  the debug cursor D_8C08BAF4..FC and B_8C386508 (vmu_init) get worse as members.
* **No `<string.h>`.** The original declared strcpy/strcmp/strlen/memset itself: SHC's
  `<string.h>` maps them to builtins (inline code). Declare them by hand in the TU file.
* **`for (;;)` vs `while (1)`.** `for (;;)` emits the entry `bra` to a bottom `bra top`
  (file_change_dir, tex_upload_from_file match only with it).
* **`do {} while (c)` vs `while (c) {}`.** `while` emits `bra cond; nop` (an empty pool-dump
  point) before the loop, `do-while` does not (vmu_exit = do-while, save_vmu_info = while).
* **Empty then-branch.** `if (f & 1) { } else { ... }` gives `bt else; bra end` plus a pool dump
  (script_op_command).
* **Dead code is compiled.** `if (1) { ... } else { ... }` keeps the else branch's code in the ROM
  (map_create debug switch); `return; call();` still makes SHC save pr (file_set_dir_noop).
* **Explicit `default: break;`** produces the switch's dead `bra` + its dispatch target
  (master_st_field; solved with `if (1) { break; } break;`, see the fix-branch idioms below).
* **Nested `if` vs `&&`** compile differently (different block order): database_st_entries needs nested
  ifs (finally `if (a && b) { if (c) }`, see the fix-branch idioms below). **Case bodies in source order**: SHC emits the bodies in the order written, the dispatch
  in case-value order.
* **Operand order is visible**: `y + a * 24` and `a * 24 + y` differ (dennou_create).
* **Float to colour byte**: `(Uint32)(f * 255.0f) & 0xFF` (objdraw_panorama_draw); **int to float in a
  difference**: `((float)a.x - a.x0) * f + a.x0` (shop_get_panel_pos).
* **Char store from `int` vs `long`**: `buf[11] = i + '0'` loads an `int i` with `mov.b`
  (narrowed), a `long`/`Sint32 i` with `mov.l` (save_vmu_info).
* **Unsigned 16-bit compare without extu**: `u16 > u16` is `mov.w; mov.w; cmp/hi` with no
  `extu.w` (PadState.f_030/f_032, pad_read_port); an s16 operand adds extu and a signed compare.
  Uint32 loop counters against Sint32 fields compare with `cmp/hs`, `unsigned int` with `cmp/ge`
  (file_list_dir).
* **Named fields vs array (again)**: `PadState.saved` as five named fields (`mov #72,r0;
  mov.l rN,@(r0,rB)`), not `u32 saved[5]` (`add #72` first) (pad_suspend, pad_read_port).
* **Index folding (again)**: `v[(int)(i + 1)]` keeps the `+1` in the index where `v[i + 1]` folds
  it into the displacement; in shop_st_sell_confirm the cast also makes SHC reload g_shop_work after the
  `&&`, so it stays NEAR 6 with the folded form.

### Source forms that decide a match (batch 3 + map pass 3, deduplicated with the above)

* **One comma expression for a rect fill.** `r.x0 = x, r.y0 = y, r.x1 = x + w, r.y1 = y + h;`
  (a SET_RECT-style macro in the original) keeps the original's register choice where four
  statements make SHC hold w/h in another register: menu_draw_cursor_rect, saveload_draw_file_grid, menu_draw_scaled_box_z,
  title_draw_options, database_draw_mind_grid, sysmenu_draw_reset_prompt, party_menu_draw_options, party_menu_draw_money, shop_draw_message_bar, draw_dialog_box
  (map pass 3). Elsewhere comma statements matter too: `x += 96, y += 0xD0;` (synth_draw_warning_badge).
  Comma operands in a `for` increment are emitted left to right; a body-final `n++` before the
  increment gives the other order (sprite_draw_3d).
* **A braced case body** (`case 0: { ... break; }`) ends SHC's register tracking from the switch
  head: the next case reloads what it needs (pool word / register), as the original does
  (shop_load case 0, title_update case 11; map pass 3; script_msg_show case 1, found by
  tools/permute.py).
* **Array elements are not reused.** `d[1] * d[1]` loads the element twice; `fx * fx` with a
  scalar local reuses the register (objdraw_panorama_draw's sqrt term, map pass 3). Likewise a pointer
  to a struct (`p->state`) vs `int *p; p[1]`: the struct pointer is reloaded after a `!= 0` test
  where the indexed pointer stays in its register (vmu_boot_check_update).
* **Struct-member globals (more).** include/gvars.h (map pass 3): the player status at 8C2EDFB0
  (`menu_b_8C2EDFB0.roster[i]` loads with `mov.w @(r0,rN)` and no `exts.w`, a separate `short[]`
  global adds `exts.w`), the master globals at 8C2EDF68 (`.movie_flags`), the frame counter /
  flash colour / alpha at 8C555CE8, the menu line colours at 8C2EDF90 (two ARGB words in a union
  with their bytes: sysmenu_st_debug_colors edits `.light.argb.a` ...). The encounter globals at 8C2EBA24
  (area, enabled, last steps) are one struct: encounter_check reloads the pool word between
  `last != 0` and `last + 30` (old open problem 3, solved).
* **`if (x)` vs `if (x != 0)`** for an int also moves registers (draw_dialog_box needs
  `if (p->item[i])`). **Return type**: a function that returns a `char` value as `int` has the
  `exts.b` before `rts` (enemy_get_attack_id).
* **Block-scoped locals and bare blocks.** A bare `{ locals; ... return x; }` block after an early
  `if (!t) return 0;` moves the final pool dump before the trailing dead epilogue and gives the
  original register order (synth_create); block-scoped locals share stack slots (synth_st_enhance_sweep,
  synth_draw_gene_editor, synth_st_swap).
* **Signedness of a local** changes register rotation: `s32 col` vs `u32 col` (synth_draw_gene_editor).
* **Floats**: `if (f)` loads the value first, `if (f != 0.0f)` loads 0 first. A folded constant
  division (`1.0f / 20.0f`) is loaded through an integer pool word (`mov.l; lds; fsts`), a literal
  `0.05f` through `mova`. `(float)a / f()` keeps the left operand in fr12 across the call.
  `x = c - y` with c in a register can come out as `fneg; fadd` (draw_gauge).
* **Compound vs plain**: `x -= expr` evaluates expr before x; `x = x - expr` does not.
* **Returns**: `if (c) { return a; } else { return b; }` and `if (c) return a; return b;` allocate
  differently (menu_get_selected_mind needs `else`). A then-block ending in a nested `if/else` whose branches
  both `return` is followed by a dead `bra`; one ending in a plain `return;` is not (menu_st_items).
  `goto end; end:` right before a `return` gives the original's `bra` to the next instruction
  (tex_err_init).
* **Conditions**: `if (a) { return x; } else if (b) { if (c) ... }` (nested if in the else
  branch, not `b && c`) keeps the pool address register live (tex_cache_find);
  `if (a && b) { if (c) f(); }` reuses the compared value as the argument (model_task_update).
  A one-case `switch (g) { case 1: ... break; default: break; }` reproduces `cmp/eq #1; bt; bra
  end` with the then-register state where `if (g == 1)` does not (overlay_draw). A `case` that
  ends in `break;` inside an `if` with no else reproduces `bra end` directly.
* **`ok |= req = f(...);`** keeps a different register state from `req = f(...); ok |= req;`
  (model_slot_load_afs and siblings).
* **Indexing**: `&tbl[(int)f + 1]` compiles to `f*20 + base + 20` (sprite_draw_3d), `tbl +
  (int)f + 1` does not. `Rect r` fields vs `s32 r[4]` decide register choice (synth_draw_memory_list needs
  the array, synth_draw_bank_list the struct).
* **bsr vs jsr** to a same-file callee is decided on the real distance, with a threshold below
  4 KB (jsr at +0xFC2, dennou menu_st_items): stubs in between shorten the distance, so such a call
  only matches once the functions in between are real C. A `jsr` to a callee within ~3.7 KB means
  a file boundary only when the code in between is final (model_draw -> battle_lights_setup at
  +0xEA8 was a real boundary, confirmed by the split).
* **Struct arguments**: two `Vec3` by value are two 12-byte copies (text_draw_char,
  sprite_draw); a float parameter before an int one is spilled first (`model_create(float, int,
  Vec3)`).

### Source forms that decide a match (battle core, batch 4: battle_work_alloc / battle_swirl_update / battle_target_cursor_reset)

* **Nested `if` per test group** is the most productive single fix of the batch: where the ROM
  reloads a base pointer or keeps a pool address between groups of an `&&` chain, the source had
  a nested `if` there (Ghidra's parenthesisation of the chain hints where the groups are).
  battle_resolve_item (`status`/`user` tests, then `poison_dose < hit_damage`: NEAR 410 -> MATCH in two
  steps), battle_build_abil_targets (`category == 0`, then `B_8C2EC83E == side` around battle_try_mind_cover),
  battle_resolve_ability (the hp test after `!powered`), 038f68, 03936a, 039ce6, 03a6e4, 03a39c.
* **`if (c) { k++; continue; }` instead of `else if`** in the target-list loops (`k < 0`, `k > 5`,
  then the store): the else-if chain gives the same control flow with r1/r2/r3 rotated
  (0389a4, 0398c0, 03a39c, and in the merge battle_build_item_targets / battle_build_abil_targets).
* **Struct-member globals, the other way round.** battle_load_enemies (NEAR 287) keeps
  `&battle_b_8C6F4880` (enemy table pointer) in r3 across ten statements and loads the battle id's
  address into r8 each time; that only happens when the id (8C2EB9E0) is a struct member
  (`battle_b_8C2EB9E0.id`) and the table pointer a plain extern. As two plain globals SHC evicts
  r3 and reloads both. So a re-fetched pool word marks the struct member, and the *other* global
  staying in a register is a symptom of the same declaration.
* **`for (i = powered = 0; ...)`** stores `powered` then `i` from one zero register; `powered = 0;
  for (i = 0; ...)` loads a second zero (battle_resolve_ability). `for (i = start, n = 0; ...)` stores i
  then n (03a08c).
* **`if (!g)` vs `if (g == 0)`** on a short global changes the register choice in the then-block
  (battle_swirl_update: the `task->obj->f4C += c` fold went away, NEAR 77 -> 53). Same family as
  `if (x)` vs `if (x != 0)` (02e41c, swap_failed_msg, 030020: an integer-pool float constant
  `mov.l; lds; fsts` instead of `mova` just means r0 was busy).
* **`int` vs `s32` (long) index**: with `int i` SHC folds `p[i + 1]` into `@(1,rN)`, with a long
  index it does not (text_center_x).
* **`x = e; if (x >= c)` vs `if ((x = e) >= c)`**: the separate statement keeps exts.w value
  tracking and a different constant register (battle_roll_hit).
* **`if ((err += dx) >= dy)`** reuses the sum; a separate statement reloads it (03a08c).
  A `default:` holding an if/else + `break` gives the extra `bra next; nop` (03a39c).
* **Statements duplicated in both branches stay duplicated** (no tail merging at -O0;
  battle_target_select_alive's `g_battle_targets[1] = -1;`).
* **Late-file NEARs**: NEAR 1-2 register swaps measured with a stub-filled or cut file
  (02e41c, 02eb2a, 02f8b0) vanished once the file was complete through its real last function;
  re-judge in the finished file before spending tries.
* Struct-shaped globals found: `B_8C2EC784..8C` is one Vec3f (camera target; only the member form
  reloads after the branch in battle_swirl_outro); `B_8C2EBA38` is an array of 4-byte structs
  (battle_start); `battle_d_8C08AD4C[0].field` (message box rect); `u32 D_8C08AC38[2]` as an
  array, not two scalars (battle_draw_reward_money). Unused `s16` holes between float temporaries in the
  three damage functions (0340e0, 0342ec, 034490).
* **Data of a linked prefix**: a prefix whose `.rodata` is too short to be unique in the game
  data (battle_target_cursor_reset through text_center_x holds only the 9-byte "Alua" literal, 3 hits) is
  placed through the whole TU file's section, which starts with the same bytes
  (tools/objects.py `place_prefix_data`).
* **File boundaries by experiment** (battle core): a head that is NEAR as a file head but MATCHes
  after its real predecessor's C proves "same file" (battle_resolve_ability NEAR 13 / MATCH; 035990,
  033dd4, 03b6f4..03bb14); a join where both the left function MATCHes as a file end and the right
  one as a file head, with no bsr or pool across it, stays undecided (20 such joins inside
  battle_target_cursor_reset; the file is kept whole, 105 functions, 57.5 KB).

### Source forms that decide a match (battle scene file, batch 4 + map pass 4: battle_lights_setup / battle_turn_alua)

* **Nesting moves literal-pool dump points**, not only registers: same instructions, but SHC's
  size estimate for the pending pool differs. battle_mind_update NEAR 72 with `if (a && b && c)`,
  byte-identical as `if (a) { if (b) { if (c) ...` (two places); battle_effect_update's
  `se >= 0 && !played && wait-- <= 0` MATCHes only fully nested; battle_execute_action case 4
  (`if (a > 0) { if (a == K) ... }`) moved a dump from mid-statement to the next then-block;
  battle_unit_targets_mask (`if (a >= 0) { if (u->f[a] != -1) ...`), battle_pick_targets,
  battle_build_target_list (only the last two tests nested). Symptom: a pool dump earlier in the
  original. Try nestings with a byte metric before calling it a pool-placement problem.
* **`&&` keeps a compared constant's register live** for the next test or the body; a nested `if`
  frees it (battle_slot_is_set `i < 3 && p->on[i] == 1`, battle_status_tick_c).
* **Empty `else { }`**: `if (c) { ... } else { }` emits the `bra next; nop` empty dump point the
  original has at the end of an if-body (battle_effect_spawn case 1).
* **`goto` past a block** instead of an empty then-branch or a range-forced `bf/bra`
  (battle_menu_main `if (DB9C) goto sel;`, battle_menu_swap_space `goto cancel`, battle_menu_recover
  `goto step`, mind_or_space / select_mind `goto draw`).
* **`if (x == -1) continue;` at the top of a loop body** instead of wrapping the body in
  `if (A || B) { ... }`: the `bra` to the increment is the source's, not a range fix (battle_turn_alua
  head, battle_turn_mind, battle_turn_enemy).
* **`else` after a returning then-block** keeps the original registers in the tail:
  `if (c) { ...; return 1; } else { tail }` vs `... return 1; } tail` (battle_check_morale,
  battle_popup_letter_update, battle_faint_check, battle_menu_recover).
* **`x == 0` vs `!x`** on a loaded field picks the register of the next global address
  (battle_execute_action case 16 needs `u->index == 0`; battle_damage_popup_update needs `!w->f20`).
  Same family as the batch-4 `if (!g)` item above.
* **Operand order in array compares**: `effect == arr[i]` (parameter first) loads the array base
  first and adds an `exts.w`; `arr[i] == effect` does not (battle_effect_tex_cache).
* **`d = a - b; if (d >= 30)`** (difference kept in a local, then compared) and `if (a - b >= 30)`
  differ in register use, like `x = e; if (x >= c)` above (worker report, battle files; no
  proposal row names the function).
* **`int` vs `s32` index** (`p[i + 1]` folds into `@(1,rN)` only with `int`; text_center_x, see
  batch 4 above) applies to the battle files' loops too.
* **`X * 2 - X - 640`**: SHC keeps the first X in the register it was stored from and reloads the
  second (battle_status_message); `X - 640` and `X - (640 - X)` do not reproduce it.
* **`char` parameters** turn the callers' `0xFF` into `mov #-1` (battle_damage_popup's alpha).
* **Constant-index tables**: strings as one `char *tbl[]` with constant indices
  (`D_8C08A4E0[13]` = `mov.l pool,r5; mov.l @r5,r5`), not separate `char *` globals (r3/r1).
* **Stand-in predecessors keep the ROM's 2-mod-4 alignment.** A hand-cut file whose first
  function starts at 0 mod 4 where the ROM has 2 mod 4 shifts every later function by 2 and moves
  pool-dump points inside switches (battle_unit_targets_mask). Pick a stand-in size that gives
  `compiled at -4`, not `-6` (18-byte `void standin(BattleUnit *u) { u->pending_kind = 0; }`).
* **Shift-tolerant compare for a giant function** (battle_execute_action, 10.7 KB): compile with
  the unfinished cases empty plus a filler in the last case (calls to a dummy) sized to the real
  total, so far breaks stay `mov.l/jmp` and pools land as in the original; compare instruction
  text with pool loads resolved to values and branch targets masked; the first differing block is
  the matched prefix. Add case bodies in memory order one at a time.
* **Far-goto tails are not functions** (map pass 4): code reached only by `mov.l #L,rN; jmp @rN`
  or jump-table words from the function before, with no prologue and that function's epilogue
  (`add #n,r15; lds.l @r15+,pr` with its frame size), is the end of that function
  (battle_alua_update 10644 bytes, battle_enemy_update 10796); tools/split.py find_tails merges
  such starts, and the C is one function with `goto end`.
* **A head that is NEAR only by entry registers** (battle_mind_create NEAR 8: `r2 ... r1` vs
  the ROM's `r1 ... r2` for task_create's args) is not a file head: it MATCHes after its real
  predecessor (battle_vars_reset); the file starts at battle_lights_setup.

### Source forms that decide a match (fix branches after batch 4: battle-core, battle-menus, pool-placement, small-files; deduplicated)

* **Unsigned index and count locals** (battle_str_char_count, old open problem 6a): `unsigned int i, n;`
  loads the index before the pointer (`mov.l @(i),r3; mov.l @(s),r0; mov.b @(r0,r3)`) and folds
  `s + i` for `s[i + 1]`; with `int i` the pointer comes first. `i = n = 0` needs both of the same
  type (mixed types load a second zero). battle_draw_reward_exp's `x + cx + n * 24` evaluates `x + cx` first
  only with an unsigned `n` (old 6d).
* **Dead `break;` after `return` in a case group** (battle_cursor_step_alive / 032f14 / 033280, old 6b):
  `case 6: return ids[pos]; break;` emits no code but changes the register choice of the next case
  body (r1 instead of r2). Where the ROM varies "by position" between identical blocks, look for it.
* **Nested `if` vs `&&` moves a forced (bra-over) pool dump, both ways.** Instructions stay
  identical; only the pool position differs. More nesting (more internal labels) dumps EARLIER,
  flattening into `&&` dumps LATER. ROM dump earlier than ours: split the nearest `&&` above it
  (party_menu_st_revive_pick `if (id >= 0) { if (g_minds[id].dead == 1)`, battle_st_main `if (a != 6) { if (b >= 0
  && b < 6)`); later: merge a nested `if` (database_st_entries `if (a && b) { if (c) }`; neither fully flat
  nor fully nested matched). Extends "Nesting moves literal-pool dump points" above.
* **`if (1) { break; } break;` for the dead second `bra` at a switch end** (master_st_field,
  msgwin_update, overlay_draw; the old "switch default" pool family). SHC drops a jump that follows
  an unconditional jump unless a label is bound between them; `default: break;` binds one but the
  dispatch then targets it. An unreferenced label between two breaks gives the ROM exactly
  (default/out-of-range -> end, dead second `bra`, pool, end label): `if (1) { break; } break;`,
  `break; lbl: break;`, `break; do { } while (0); break;`. Not natural C: probably a macro residue
  or a constant-folded debug test. Rule: ROM `bra X; nop` followed by another `bra X` nothing jumps
  to = a construct binding a label there.
* **`bra next` before a pool dump: `goto l; l:` or `while (0) { }`** (file_load_service NEAR 48 ->
  MATCH; saveload_st_save_select 102 -> 2): the ROM's dumps behind a `bra` to the next instruction come
  from a label-binding no-op (also `if (1) { } else { }`); with them in place SHC also stops using
  an earlier free dump point (it picks dump points knowing later ones exist).
* **`!x` vs `x == 0`, term by term.** In a long `&&`/`||` chain each test can need its own form
  (the register of the next global address follows it); vary one term at a time instead of the
  whole chain (battle_execute_action case 16 `u->index == 0`, battle_damage_popup_update `!w->f20`,
  battle_swirl_update `!g`).
* **Constant-index tables, not scalar globals**: `char *D_8C08AFD0[3]` ("HP"/"MP"/kind label,
  battle_menu_mind_or_space NEAR 66 -> 36), `u32 D_8C08AE88[4]` colour table (separate from
  `D_8C08AE78[]`), `D_8C08A4E0[13]`: one pool word + `mov.l @(k,rN)`, where separate globals load
  each address.
* **`&arr[0]` vs the decayed array** (enemy_get_attack_id): `p = &rec[i].f52[0]; return p[j];` keeps p in
  r0 and loads j into r3; `p = rec[i].f52;` reloads p.
* **`s32` vs `int` operands**: a long (`s32`) local loads the constant first in `480 + y`
  (random_popup_pos; `int y` loads y first); an `s32` index does not fold `pos[1] + 1` into the
  displacement (`add #1`, shop_st_sell_confirm), `int` does (text_center_x). An explicit `(Uint32)` cast on
  a global operand evaluates the global before the local (`ox + (Uint32)G`, sys_vmu_lcd_debug_edit NEAR 7 ->
  2); an implicit conversion does not.
* **`register` at -optimize=1** (lzss_init): `register int size` gives the original r5/r1
  assignment (at -optimize=0 `register` changes nothing).
* **`continue` inside if/else with statements after the else** (format_sjis_int, format_sjis_int_padded):
  `if (a && b) { continue; } else { started = 1; dst[j] = ...; } value -= ...; j++;`; a plain
  `if (..) continue;` + body rotates every scratch register by one.
* **Separate compound statement vs `(x += c) >= k`**: `if ((err += dx) >= dy)` reuses the sum, a
  separate `err += dx;` reloads it (03a08c; see batch 4 above), as `x = e; if (x >= c)` vs
  `if ((x = e) >= c)` keeps exts.w tracking (battle_roll_hit).
* **Signed char global read as an array element** (battle_alua_flee): `s8 D_8C08A85B[]` loads
  straight into r0 with no `extu.b` before `tst #32`; a scalar or unsigned declaration adds it.
* **Unsigned arithmetic stops constant re-association**: `(int)(240U + x) - wob + 12` keeps
  `240 + x` and `+ 12` apart (menu_draw_item_list NEAR 24 -> 3) but loads 240 before x: not adopted
  (implausible source). Solved by a unary plus on the literal: open problem 2.

### Source forms that decide a match (fix2 branches + map pass 5; deduplicated with the above)

* **Entry register rule.** SHC carries its register-allocation cursor across function boundaries:
  a function's first scratch register is the LAST one the previous function in the file allocated;
  a true file head starts at r3. A wrong entry register therefore points to a wrong file boundary
  (movie_cam_pad_update: r2 after movie_destroy_sub_slots's loop increment, r3 in the ROM -> new TU at movie_cam_init,
  map pass 5) or to a predecessor whose C differs. Test with `match.py <fn> --src <hand-cut file>`
  (file head) and `--prefix` stand-ins (`extern int a, b; void f(void) { a = b + 1; }` ends one step
  further than `a = 0;`). It acts at the entry only: a label inside the function (loop condition,
  case) has its own state (open problem 1 is not explained by it, see below).
* **A dead block's contents decide the register rotation** (sys_tex_init_surface): `if (0) { x = c; }`
  emits `bra next; nop` AND advances the rotation by one per assignment (an assignment allocates a
  register without emitting code); label-only forms (`goto l; l:`, `while (0) {}`, `if (0) {}`,
  `if (1) {} else {}`, `for (; 0;) {}`) emit the same bra but reset the rotation to r3;
  `if (0) { continue; }` / `{ break; }` give r1, `if (0) { return; }` r3. Code-free expressions
  (`0 && (x = 0);`, `0 ? (x = 0) : 0;`) do not advance it. Macro residue: tag `/* RESIDUE: */`.
* **`do { } while (0)` ends register tracking with no code** (battle_enemy_model_update): the loop
  label it binds makes SHC forget values held in registers; the next allocation starts at r3.
* **One-case `switch` with the else part in `default:`** (script_portrait_load):
  `switch (slot = x) { case 6: ... break; default: ... }` keeps the then-block's register state
  after `cmp/eq #6; bt; bra` (extends the overlay_draw one-case switch above). Inside a case,
  `if (f == 0) { g(); break; } else { ... }` is the case-level "else after return".
* **Empty `else { }` as the dump point of the PREVIOUS function's pool** (script_fx_fade_out_update): its `bra`
  takes script_msgwin_slide_update's 0.1f and the own 1/6 constant; without it 06ca88 dumps after itself.
* **Unsigned `sizeof` bound with a signed index** (file_load_done): `int i; i < sizeof(a) /
  sizeof(a[0])` compares with `cmp/hs` and keeps i in its register for the ring index; an
  `unsigned int i` reloads it.
* **Nesting moves a FREE (end-of-block) dump point too**, not only forced dumps
  (battle_enemy_model_update: `else if (t >= 1.5f) { if (g == 0) ... }`); re-check the next pool
  after each fix: an apparent regression can be the next dump moving.
* **Byte-colour globals are scalars** (battle_menu_abilities NEAR 529 -> 66): 16 separate `u8`
  globals give the ROM's address-then-value order in `a << 24 | r << 16 | g << 8 | b`; a
  `u8 tbl[16]` with constant indices allocates value-then-address.
* **`|= imm` on a byte, value first (`mov.b @(r0,rN),r0; or #imm,r0`)**, needs an element of an
  ARRAY MEMBER with a constant index (battle_swirl_update: BattleUnit `s8 f_085[3]`, `f_085[2] |= 1`);
  a scalar member, casts, `(&s.f)[k]` or bitfields keep the address first.
* **Unsigned globals with int casts in the clamps** (sys_vmu_lcd_debug_edit): `Uint32 D_8C08BAF4/F8` give
  the ROM's y-half register in `NJM_LOCATION(ox + X, oy + Y)`; the clamps are `(int)X < 0`.
* **Pointer/handler tables as arrays of one-member structs** (script_op_command): `ScCmd { void
  (*fn)(ScVm *); } tbl[]` and `tbl[op - 64].fn(vm)` load the entry into a fresh register instead of
  reusing the index register.
* **A case falling into `default: break;`** (script_run): the ROM's dispatch default targets the
  last case's trailing `bra`; leave `break` out of that case and end the switch with `default: break;`.
* **Struct fields vs byte-pointer indexing** (rgba_to_bytes): `out->a = col; col >>= 8; ...` on a
  `{ u8 r, g, b, a; }` struct re-reads col's low byte from the stack after each shift; `out[3] =
  col` on an `unsigned char *` reuses the shifted register.
* **Script globals as one struct** (script_system_create / script_task_update / script_free_all_ctx):
  globals the ROM addresses from one pool word plus offsets, or reloads after a `!= 0` test, are
  members of one struct (ScriptSys: `vm[5]` + `f_14[5]`); the AI candidate lists 8C452950..9A8 are
  one struct too (battle_ai_build_lists).
* **-optimize=1: a constant in a local live across a call gets a callee-saved register**
  (pos_parse): `mask = N - 1;` assigned before the prof_begin call lives in r14 as in the ROM,
  `bit = 256;` after the header loads takes the ROM's spilled stack slot.

### Source forms that decide a match (permuter, 2026-11-15)

* **A block-local in a braced case, and no `break;` after the last case** (menu_st_item_target, NEAR 54 ->
  MATCH): `case 1: { int cnt; cnt = 0; ... break; }` instead of a function-level `cnt`, and the
  last case ending without `break;`. Both are needed (each alone: NEAR 54 / 14); with them the
  next case reloads the g_menu_work pool address as the ROM does. Moving a local into a block does
  not help where no case/label boundary is involved (menu_draw_item_list's wob: unchanged).
* **`b != 0` in the outer test plus a nested `if` for the last term** (battle_check_mind_abils, NEAR 24 ->
  MATCH): `if (!(s & 1) && u.f_0BA != 0) { if (s & 0x11E) x = 1; }` gives the ROM's (address,
  mask, value) = (r1, r3, r2); `a && b && c`, `a && b != 0 && c`, or the nested form with a plain
  `b` all give r3/r2/r1. Explicit `!= 0` elsewhere is not a general fix (battle_menu_abilities
  66 -> 252).

### Source forms that decide a match (round 2, 2026-11-15)

* **Sentinel by member address** (open problem 1, solved): a circular list's end test compares with
  `&head->first_member` (`&heap->top`, `(Task *)&g_task_list->next`), not with the head pointer.
* **Unary plus on a literal blocks constant re-association** (open problem 2, solved): `+240 + x -
  wob + 12`; probably a macro `#define X_CENTER +240` (inference).
* **If/else that both return leaves a dead `rts; nop` after the pool** (task_iter_next, 54 bytes): the
  trailing `rts; nop` past a leaf function's literal pool looks exactly like a hidden empty function
  but is the function's own dead epilogue. Check with `--src`: if the function compiles to the full
  extent, the empty "function" is not one (map fix: sys_071984 dropped).
* **Conversely, an empty function after a function defers that function's pool past it** (pos_parse
  + util_073ff6): the ROM shows `rts; nop; .res.w 1; pool` after the real epilogue; the `rts; nop` is
  `void f(void) {}` and the pool belongs to the function before it (map fix: util_073ff6 added).
* **Unused static functions are dropped** (also `#pragma inline` ones): they emit nothing and leave
  the register state of the next function unchanged; a non-static stand-in does change it.

### Source forms that decide a match (round 3, 2026-11-15)

* **A callee's prototype in scope must equal its real definition** (battle_menu_abilities,
  battle_st_exp_wait / battle_st_exp). s16 vs s32 parameters change the argument evaluation order
  at the call: with an s16 parameter, `p.y + i * 24` computes `i * 24` into the argument register
  first and copies the late y load out of r0 (`mov r0,rN; add rN,r5`); with s32 the y loads first.
  They also change the register state the CALLER leaves behind without changing the caller's bytes:
  battle_st_rewards_items compiles identically with the Ghidra `s32` prototype of battle_draw_reward_exp and
  with the real `s16` one, but only the real one gives battle_st_exp_wait / battle_st_exp the ROM's
  entry registers (the s16 parameters count; the return type does not). **Check every callee
  prototype in the file against its definition before chasing carried-in (class i) state.**
  Correcting prototypes that already match changes nothing (battle_draw_reward_panel, battle_draw_reward_money,
  text_center_x, prof_end_us returning `unsigned int`).
* **Nested if + struct-member global together** (script_run case 62):
  `if (vm->id != 999) { if (B_8C2EDF68.field_task) { *(int *)B_8C2EDF68.field_task->work = 1; } }`.
  The nested if keeps the register rotation going (an `&&` then-part restarts it at r3); the struct
  member re-fetches the pool word as the ROM does. A nested if with a plain `extern Task *` reuses
  the test's address register (NEAR 27); either change alone does not match.
* **-optimize=1 register priority** (pos_parse, lzss_init; the only -optimize=1 file, so the rule
  is inferred from experiments, not a formula):
  * Priority follows the **use pattern per statement**: `left--;` as its own statement (not folded
    into the loop test) moves left from a callee-saved register to the ROM's scratch r5; so does
    where an increment sits (`n++` after the ring store).
  * **A global used through its address gets a held register** (r13 = &B_8C6F4858, r4 =
    &B_8C6F3840, also r8 = constant 0): the ROM's "pointer locals" `s` and `ring` were not locals but
    direct global accesses.
  * Okumura's form for the flag byte (`c = *src++; flags = c | 0xFF00;`) and the header read order
    (r before flags) count.
  * **Declaration order decides the last halfwords** once the use pattern is right (`int i` declared
    first: NEAR 9 -> MATCH via the permuter). This corrects the earlier note "declaration / header
    order has no effect, allocation follows the use pattern only": that held only while the use
    pattern was still wrong.
  * No effect or worse: `register` on any local (130-200), `u8 *src` (adds extu.b), `r = (r + 1) &
    mask`, no `bit` local (77), `mask` as a constant (88), inverted wrap test (63).

### Literal pool budget dumps (round 4, 2026-11-15)

SHC dumps the literal pool (behind a `bra next; nop`) not only at the 1020-byte `mov.l` range limit
but also at a **size budget** counted from the function start. Numbers are **approximate**
(measured on saveload_st_save_select test files; FPU and `mova` costs not measured, frames over 127 bytes
not tested):

* Cost per instruction: 2 bytes; an r15-relative (stack) access 12; a `bt`/`bf` 14; a `bsr` 4; a
  `mov #d,r0` used only to address the stack 0.
* First budget dump at about 350 from the function start, later ones every 445-480, but only while
  stack accesses or `mov.w` literals are pending. With only `mov.l` literals pending there is no
  budget dump, just the 1020-byte range. An `rts` resets the count.
* A budget dump **flushes every pending literal and keeps register tracking** across its `bra`.
  This explains draw_rect_color's two dumps with no source construct (r1 reused after them).
* So a ROM `bra next` that does NOT flush the pending literals (saveload_st_save_select: `_B` and others
  stay pending until 0x180; 8 tests, budget dumps always flush) is not a budget dump but a source
  construct. Padding the function with 8 stack statements puts a budget dump at the ROM spot, but it
  flushes the pool (rejected).

### Source forms that decide a match (round 4, 2026-11-15)

* **RESIDUE idiom `if (0) { } else { S }`** (saveload_st_save_select NEAR 2 -> MATCH): emits `bra next`
  and **keeps register tracking** across it (the ROM's r0 = &B_8C2EF534 survives); `if (0) ; else S`
  matches too. Every label-binding form (`while (0) { }`, `goto l; l:`, `if (1) { } else { }`, ...)
  emits the same bra but resets tracking. Most likely a compiled-out debug macro (our inference, not
  proven). Tag it `/* RESIDUE: */`. It is not a general fix: around battle_alua_flee's case-1 stores
  the extra `bra` gives NEAR 157.
* **Register state at a case label is decided by what immediately precedes `case N:`**
  (battle_alua_flee, many test compiles): a closing `}`, a label, `return`, `goto` or fall-through give
  one state (case 1 stores in value/address 2,3 | 1,0); a statement followed by `break;` gives
  another (1,2 | 0,1, the same as right after the switch dispatch). The content of the previous case
  otherwise does not matter (25+ shapes).
* **An r0-only immediate operator gives its operand r0 even when the operation folds away**:
  `100 | (B = 0)`, `(B = 0) | 100`, `100 ^ (B = 0)` put the zero in r0 (`or #imm` / `xor #imm` need
  r0); `100 - (B = 0)`, `(B = 0) + 100`, `100 * (B = 0 + 1)` and the comma form do not (100 in a register first does
  not matter either: `100 - (B = 0)` keeps the old registers). Constant expressions (`&= 0`,
  `*= 0`, `^=` on a constant) fold before allocation and get no r0.

### Open problems

Per-function detail, class of the first difference and what was tried: docs/remaining.md (map
pass 5; `python3 tools/nonmatch_classes.py` re-derives the classes). Solved since the last list:
battle_swirl_update (array member), movie_cam_pad_update / reloc_offsets / rgba_to_bytes (TU split, Rgba8),
file_load_partitions (whole TU), script_portrait_load, script_fx_fade_out_update, battle_ai_update, battle_ai_build_lists,
sc_choice_run, script_op_command, script_task_update, script_system_create, battle_enemy_model_update,
battle_ai_post_cmd + 8 EQUIVs after it (TU split at battle_ai_find_status: a file end, map pass 5);
permuter (2026-11-15): script_msg_show, battle_check_mind_abils, menu_st_item_target (+ menu_st_equip, menu_st_minds);
round 2 (2026-11-15): problems 1 and 2 below (11 functions), task_iter_next (map fix);
round 3 (2026-11-15): problems 3 and 4 below and battle_menu_abilities (problem 5): 6 functions;
round 4 (2026-11-15): saveload_st_save_select (`if (0) { } else { switch }`).

**Not the compiler release** (2026-11-15, docs/compiler-versions.md): 10 other SHC releases
(5.0 r10-r32, 5.1 r01-r13) were swept over every TU file. None gains a function anywhere;
5.1 r04/r08/r11 give byte-identical objects, all others lose MATCHes, and none of the 25
functions then open improves under any release. Per-file compilers are ruled out for these
families: the causes are in the C (or the carried-in state), not the compiler version.

1. **List-head compare (mem / task / sc_msg_close): SOLVED (round 2, 2026-11-15).** The loop end is
   the sentinel compared by the address of the head's first member, not the head pointer:
   `blk != &heap->top` with `typedef struct MemHeap { MemBlock top; } MemHeap;` (mem_alloc file),
   `t != (Task *)&g_task_list->next` (task file, sc_msg_close). SHC then allocates the compare's
   (pool, value, local) registers as the ROM does ((1,2,3) / (1,3,2)). `(MemBlock *)&D->prev` and
   `(void *)&D->prev` match too; `&D[0]`, `&*D`, `&blk->prev != &D->prev` do not. task_create needs
   the sentinel at all four head compares (partial versions 11-44); mem_check_links also needed `nfwd ==
   nback` (not `nback == nfwd`). Held mem_alloc, mem_check_coalesced, mem_check_links, task_reap_killed, task_run_all,
   task_create, task_iter_first, task_count_or_kill_type, sc_msg_close: all MATCH. (Earlier tries, all without
   effect: ~35 forms -- loop forms, operand order, casts, const/volatile, struct-member heads,
   `register`, per-file flags -- and 31 entry-register experiments, map pass 5.)
2. **The unfolded constant** (dennou_create: menu_draw_item_list, menu_draw_equip_list): **SOLVED (round 2).** A unary
   plus on the literal, `sprite_create_c(7, +240 + x - wob + 12, ...)`, keeps the ROM's tree
   `((240 + x) - wob) + 12` with 240 as the left operand (x loads first, the sum lands in 240's
   register); SHC otherwise re-associates the chain to `x - wob + 252`. Most likely the original
   used a macro such as `#define X_CENTER +240` (our inference, not proven). No effect: `+(240 + x)`
   (NEAR 3: no fold, but 240 loads first), unary plus on x / wob / 12, `(char *)240`, `sizeof(char[240])`,
   comma, `* 1`, `/ 1`, `<< 0`, `| 0`, `~~`, `-(-...)`, `1 ? ... : 0` (all fold), a `const int`
   local (stored to the stack), a `#pragma inline` helper (parameters spilled).
3. **pos_parse at -optimize=1**: **SOLVED (round 3).** Use pattern per statement, globals direct
   (not via `s` / `ring` locals), `int i` declared first: see *round 3* above. (Was NEAR 90.)
4. **Carried-in entry state without a boundary** (class i): **SOLVED (round 3).** battle_st_exp_wait
   / battle_st_exp needed the real s16 prototype of battle_draw_reward_exp (the caller's exit state, same
   bytes); script_decode_operand followed script_run's fix (nested if + struct member). The earlier
   stand-in results ("two rotation steps past rewards_items") were the symptom.
5. **Other residuals**: battle_menu_abilities SOLVED (round 3: real battle_draw_bar prototype +
   `p.y + i * 24`). saveload_st_save_select SOLVED (round 4: `if (0) { } else { switch }`; the `bra next`
   was a source construct, not a budget pool dump). Open, the last game function: battle_alua_flee 3
   (break state before `case 1:` + an r0 preference on the zero value; byte-exact only with the
   implausible `100 | (B_8C2EBA30 = 0)`). Detail: docs/remaining.md.

## Tools

* `tools/shc/hitachi <tool> args…` runs any SDK tool (`shc`, `elfcnv`, `sbver`, `asmsh`, `lnk`…)
  under Wine (`WINE`, default `wine` from `PATH`). `tools/shc/shc` and `tools/shc/elfcnv` are
  shortcuts. The SDK comes from `KATANA_SDK` (required, `<katana-sdk>/` holding `Include/`, `Lib/`,
  `Utl/`), mapped as drive `K:` in the prefix `WINEPREFIX` (required). Linux paths are translated.
  **SHC rejects any `-` in a path** ("Invalid command parameter"), so the wrapper reaches each
  directory through a hyphen-free symlink in a per-call temp dir. File names themselves must not
  contain `-`.
* `tools/match.py <fn|tu>` (rewritten in the integration step): compiles the function's whole TU
  file `src/<module>/<tu>.c` (real C + one-line stubs, `tools/tu.py`) and prints MATCH / EQUIV /
  NEAR n per function. Workflow: `docs/WORKFLOW.md`. Strict since map pass 4: MATCH = every
  halfword and pool word identical, relocated words resolved to addresses (symbols.txt) and compared;
  a bsr whose displacement differs only because a function between caller and callee has another
  size is EQUIV; EQUIV compares `mova` targets (float constants) by value.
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
  `encounter_pick` is linked through `encounter_roll_range` (4 of 5), `color_rgba_to_argb` through
  `format_sjis_int_padded`, `saveload_create` through `saveload_draw_file_panel`.
* A prefix is compiled from the file **cut after its last function**, and SHC dumps every pending
  literal pool at the end of a file. A function whose pool the whole file defers into the next
  function (EQUIV in TU context) can therefore MATCH as the end of a linked prefix; `match.py`
  judges the linkable prefix that way (sound_set_stereo).
* Functions after a stub are judged in TU context anyway (`match.py`: EQUIV / NEAR / "after stub").
* What works better: **asm islands** (`/* link: islands */`, tools/islands.py, docs/WORKFLOW.md):
  the whole file is compiled once, every function that MATCHes in it is linked from C at its
  original address, the others from their asm objects. Since 2026-11-15 this links every MATCH
  function (886 -> 1,222 functions); prefixes remain for the cut-file case above.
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
  build by se_port_start (bgm_chan_init's pointer initialiser). A section whose bytes occur twice
  is refused. C-defined `static`/initialised variables and `.bss` are refused by the link
  (globals stay in asm).
