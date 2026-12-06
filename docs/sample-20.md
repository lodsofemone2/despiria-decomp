# Go/no-go sample: 20 game functions

Picked by `tools/sample20.py`, not by hand: the 1,272 `kind=game` functions of `config/functions.csv`
are sorted by size (distance to the next symbol, pool included) and the function in the middle of
each of 20 equal slices is taken. The one skip rule is "asm mostly `.word`" (ratio > 0.5), which
replaced `master_get_save_drive` (ratio 0.56) with the next function by size. All C was written
against the asm and the Ghidra pseudo-C, with flags and match semantics as in `docs/compiler.md`.
The budget was about 3 compile-diff iterations for small functions and about 8 for large ones, with no grinding.

Verdicts:

* **MATCH**: byte-identical (`tools/match.py`).
* **MATCH+ctx**: byte-identical once a one-line stand-in predecessor is prepended
  (`--prefix`). The C is right; the register state at entry comes from the previous function in the
  original file.
* **EQUIV**: instruction-identical. Only layout differs: pool words shared with neighbours, or the
  address is ≡ 2 mod 4 and needs the real predecessor. The C is right.
* **NEAR n**: n differing halfwords that our C still causes.

| # | Function | Module | Size | Verdict | Iter. | What differs / notes |
|---|---|---|---|---|---|---|
| 0 | shop_draw_sell_yesno | shop | 20 | MATCH | 1 | |
| 1 | dict_has_alt_image | gamedata | 30 | MATCH | 1 | trailing dead epilogue = `return expr;` |
| 2 | draw_hgradient | gfx | 40 | MATCH | 2 | done in the identification set (same file as obj_color_init) |
| 3 | anim_frame_count | gfx | 48 | MATCH | 1 | |
| 4 | __movmem_b | crt | 56 | not attempted | 0 | Hitachi runtime `__slow_mvn`, byte-identical to sh4nlfzn.lib (asm library, not game C) |
| 5 | sc_wait_button | script | 68 | EQUIV | 1 | uses a pool word that sits in the next function, address ≡ 2 mod 4 |
| 6 | battle_unit_model_slot | battle | 76 | MATCH | 1 | `switch` |
| 7 | sc_set_gvars | script | 84 | NEAR 13 | 3 | original computes `(i+1)*4 + &args` and does not fold `+1` into the displacement. Three source forms tried, all folded |
| 8 | file_gdfs_error_callback | pad | 98 | EQUIV | 1 | predecessor's pool word inside the extent, address ≡ 2 mod 4 |
| 9 | gd_roster_find_mind_id | gamedata | 114 | EQUIV | 1 | pool shared with 2 predecessors |
| 10 | database_draw_mind_name | menu2 | 136 | MATCH+ctx | 1 (+1 probe) | 30 halfwords alone (r2/r3 swapped). Exact with `--prefix 'extern int zz; void zdummy(int a){ zz = a; }'` |
| 11 | sc_choice_begin | script | 168 | EQUIV+ctx | 3 (+1 probe) | 3 halfwords alone, with real predecessor `sc_nop5e` (matches) in the file. EQUIV with a stand-in |
| 12 | draw_digit | sprite | 200 | MATCH | 1 | |
| 13 | script_op_compare | script | 238 | EQUIV+ctx | 1 (+1 probe) | 3 halfwords alone (2 entry registers + 1 pool displacement) |
| 14 | menu_draw_top_commands | menu | 292 | MATCH+ctx | 2 (+1 probe) | 2 halfwords alone. Exact with `--prefix 'extern int zz; int zdummy(void){ return zz; }'` |
| 15 | saveload_draw_file_grid | saveload | 380 | NEAR 11 | 3 | register choice in one basic block (rect.y1 / colour expression). Cause not found |
| 16 | shop_draw_equip_preview | shop | 476 | MATCH | 2 | |
| 17 | movie_play_file | movie | 590 | MATCH | 1 | |
| 18 | menu_draw_equip_list | menu | 880 | NEAR 52 | 4 | one expression: original `((x+240)-wob)+12`, which SHC folds to `x-wob+252` for every form tried. The other 50 halfwords are its knock-on (2-byte shift, one reload). Everything else is identical |
| 19 | text_draw_char | gfx | 1764 | EQUIV | 4 | last literal pool lands after the following functions in our file, in the original right after this one |

## Numbers

* Sample: 20 functions, 5,758 bytes. 19 attempted (5,702 bytes). 1 not attempted (runtime library).
* **MATCH: 8 / 20, 1,480 bytes** (26 % of the attempted bytes).
* MATCH+ctx: 2 more, 428 bytes. **Byte-exact once the predecessor's register state is supplied:
  10 / 20, 1,908 bytes**.
* EQUIV (incl. +ctx): 6, 2,450 bytes. Only file layout is missing: neighbour functions, pool
  sharing, alignment.
* **C judged correct (MATCH + EQUIV, ± ctx): 16 / 19 attempted, 4,358 / 5,702 bytes (76 %)**.
* NEAR: 3 (sc_set_gvars 13, saveload_draw_file_grid 11, menu_draw_equip_list 52 halfwords), 1,344 bytes.
* No function showed a systematic compiler difference (instruction selection, frame layout, pool
  format and helper calls all agree).
* **Median iterations per match: 1** (8 MATCH: 1,1,1,1,1,1,2,2; with the 2 MATCH+ctx: still 1).
  Mean over all 19 attempts: 1.8.

## Reading

The compiler and flags are right. Where the C is right, a function matches on the first or second
compile, including the large ones (590 and 476 bytes on the first try; 1,764 bytes instruction-
identical after 4). What stops *byte* matches is file context, not the compiler:

1. Register choice carries over from the previous function in the same file (4 of the 19).
2. Literal pools are shared with neighbouring functions, and functions at 2 mod 4 need their
   predecessor for pool alignment (5 of the 19).
3. Same-file calls are `bsr`, so the callees must be in the file.

All three disappear when whole translation units are decompiled in their original order, which
is how phase 3 should be organised (`docs/compiler.md`, *What phase 3 needs*). The real C
mismatches are local expression-shape puzzles (3 of the 19).

Reproduce: `python3 tools/sample20.py`, then `make match` (or `python3 tools/match.py <fn>`). The
`+ctx` lines need the `--prefix` text from the table.

### Picker output

```
# 1272 game functions; pick = sorted index round((k+0.5)*N/K)
# k idx size address name module word_ratio [SKIP]
#   skip 31 20 0x8C0481B8 master_get_save_drive master word_ratio=0.56
 0   32    20 0x8C04FA8C shop_draw_sell_yesno shop 0.00
 1   95    30 0x8C04DFA4 dict_has_alt_image gamedata 0.27
 2  159    40 0x8C01018E draw_hgradient gfx 0.00
 3  222    48 0x8C016348 anim_frame_count gfx 0.22
 4  286    56 0x8C0750CC __movmem_b crt 0.00
 5  349    68 0x8C068F6A sc_wait_button script 0.09
 6  413    76 0x8C03264A battle_unit_model_slot battle 0.08
 7  477    84 0x8C06BE00 sc_set_gvars script 0.07
 8  540    98 0x8C065726 file_gdfs_error_callback pad 0.26
 9  604   114 0x8C04BEB6 gd_roster_find_mind_id gamedata 0.13
10  667   136 0x8C0614CC database_draw_mind_name menu2 0.15
11  731   168 0x8C06915E sc_choice_begin script 0.04
12  795   200 0x8C016CC8 draw_digit sprite 0.05
13  858   238 0x8C067C2A script_op_compare script 0.02
14  922   292 0x8C05B580 menu_draw_top_commands menu 0.12
15  985   380 0x8C05F464 saveload_draw_file_grid saveload 0.12
16 1049   476 0x8C04FAA0 shop_draw_equip_preview shop 0.08
17 1113   590 0x8C072210 movie_play_file movie 0.10
18 1176   880 0x8C05C600 menu_draw_equip_list menu 0.14
19 1240  1764 0x8C011740 text_draw_char gfx 0.09
```
