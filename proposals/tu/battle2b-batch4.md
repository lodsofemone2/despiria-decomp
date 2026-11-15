# battle2b-batch4 proposals (battle_work_alloc TU, part 3: 0x8C036058-0x8C03C480)

**Merged into main (battle core merge):** one file became three TUs (battle_work_alloc,
battle_02dbd0, battle_02e3b4; config/tu_overrides.csv); final verdicts, idioms and the open
NEARs are in docs/compiler.md (batch 4 section, open problem 6). The status below is the branch's.

## Status

The 51 functions from battle_036058 to battle_03c452 are written. 49 MATCH, judged with
`tools/match.py <fn> --src <cut>`, where the cut file is the shared header block of
battle_work_alloc.c + the part-3 declaration block + all 51 functions (one SHC compile).
- battle_036058: NEAR 23. Only the entry register allocation differs (param spill / zero init
  use r3/r2 where the ROM uses r2/r1), plus one reload of `i` (r2 for r1). See the file split
  section below.
- battle_03b93c: NEAR 15. In the print_text_c x argument the ROM evaluates `x + cx` before
  `n * 24`; ours does `n * 24` first. Tried `24 * n`, casts, parentheses.

The full TU file does not compile in this branch while part 2 is unfinished. The part-2 stubs
`void battle_033e00(void)`, `battle_034490`, `battle_034696`, `battle_0348a0`, `battle_0349cc`,
`battle_0342ec`, `battle_0325b2`, `battle_0327ce`, `battle_032700` (all `void f(void)`)
conflict with the real prototypes that part 3 declares and calls. This goes away once part 2's
definitions land with the signatures below. `make` is unaffected: the link directive still
ends at battle_st_turn_start.

## File splits (experiments)

1. **battle_036058..battle_03c452 behaves as one file.** All 51 functions compiled in one file,
   starting at battle_036058, give 49 MATCH. This includes every bsr (036058>0373b4,
   0389a4>038834/03894c, 0398c0>038bdc..03936a, 039ce6>039f10, 03a39c>039ce6, 03a6e4>03aec2,
   03af3c>draw_bar, 03bb14>03bf78, 03c1bc>rand_percent) and every deferred pool:
   - 039a78's pool is in 039ce6.
   - 039ce6's tail pool sits at the head of 039f10.
   - 03bf00's pool is in 03bf24.
   - rand_percent's pool is in 03c1bc.
   - 03c35c's 0x0130 is in 03c370.

   The file ends at battle_03c452: it MATCHes as the last function, and the next TU starts at
   0x8C03C480. No split inside 036058..03c452 is needed. A split there cannot be ruled out,
   but every candidate join (endpool hints after 03b29c, 03b6f4, 03b7f8, 03b93c, 03bf78,
   03c00c, 03c0fe, 03c15a) matches in continuous context.
2. **battle_036058 is probably not a file head.** As the first function of a file it is
   NEAR 23, and the difference is entry register state only. Stand-in predecessors
   (`void zz(void){}` and four others) give NEAR 45..511. The real predecessor (battle_035a28,
   part 2) is the thing to test next: `match.py battle_036058 --src <035a28 C + part 3>`.
   If that MATCHes, the file runs from at least 035a28 to 03c452.

## Shared declaration changes made (with coordinator approval)

- BattleUnit 0xA0..0xAF: `s16 mind_model[2]; s16 roster_model[6];` (coordinator text). The
  4 uses in battle_st_load were changed to `mind_model[0]/[1]`, and it still MATCHes.
- BattleUnit 0x4A..0x55: `delta_atk, delta_def, delta_spd, crit_rate, delta_052, delta_054`.
  BattleUnit 0xCE..0xD5: `swap_slot, f_0D0, swap_mind, f_0D4`. The ROM uses named-field code
  (`mov.w @(r0,r3)` compound `+= 4`, field-to-field copies).
- `void battle_03b29c(s16 a, s16 b);` (callee spills r4/r5 with mov.w). Part-1 match results
  are identical before and after (diffed match.py output of the part-1+2 file).

## Prototypes (from the callee's own code or from the call sites in matched C)

- `int battle_033e00(s16 spd_a, s16 spd_b)` (no exts.w after the call in battle_03a6e4)
- `s16 battle_034490(BattleUnit *caster, BattleUnit *t, AbilDef *ab)`
- `s16 battle_034696(BattleUnit *caster, AbilDef *ab)`
- `s16 battle_0348a0(BattleUnit *u)`
- `s16 battle_0349cc(s16 elem_a, s16 elem_b)` (exts.w after the call)
- `s16 battle_0342ec(BattleUnit *a, BattleUnit *t, EnemyAct *act)` (exts.w after the call)
- `s16 battle_0325b2(s16 slot)`
- `BattleUnit *battle_0327ce(s16 who)`
- `int battle_032700(char *s, int n)`
- `void battle_gauge_anim(f32 *gauge, s16 v, s16 max, int a, int b)` (5th arg pushed without
  the short copy)
- `void gamedata_04c1a8(int id)` (only r4 is set)
- `void draw_color_quad_f(char *s, f32 x, f32 y, f32 sc, f32 r, f32 g, f32 b, f32 a)`
  (r4 is a pointer)
- `void draw_window_frame_inset(Rect *r, int a, float z, int c)`
- Part 3's own: `battle_03bbd0(BattleUnit *, int category, int kind)` (mov.l spills),
  `u8 battle_03c0fe(s16 who, s16 id)` (caller extu.b), `s16 battle_03bf4e(s16)`, etc.

## Data types introduced (part 3 declaration block)

- `AbilDef` (g_abidata records, 0x58 bytes): 0x14 category, 0x16 kind, 0x3C delay class,
  0x3E mp_cost, 0x40 hit, 0x44..0x4C stat deltas, 0x54 element, 0x57 target group (u8).
- `EnemyAct` (battle_b_8C6F4888 records, 0x2C bytes): 0x14 hit, 0x16 ailment, 0x1A effect,
  0x1C target, 0x1E..0x22 deltas, 0x28 delay, 0x2B target group (u8).
- `HitAnim` (battle_b_8C6F488C, 0x1C bytes): fields 0x12..0x18 read by 03bed8..03bf4e.
- `BattleBar` (12-byte s16 rects at battle_d_8C08AA7C / battle_b_8C2EBA70), `BarColors`
  (battle_d_8C08A85C[2+]), `Rgb8` (D_8C08AC40), `Rect` (as in src/gfx/obj_color_init.c).
- `char *D_8C08A8AC[16]` is a string pointer table (each entry is loaded through its pool word).
- `u32 D_8C08AC38[2]`: as an array the register order MATCHes; two scalars do not
  (battle_03b7f8).

## New idioms (for docs/compiler.md)

1. **`if (c) { i++; continue; }` vs `else if`**: in the target-list loops (0389a4, 0398c0,
   03a39c) the ROM's register choice in the final store matches only with separate `if`s that
   end in `continue`. The else-if chain gives the same control flow but rotates r1/r2/r3.
2. **Nested ifs per test group**: the ROM reloads the base pointer between groups of tests
   (index != 0 && != 3 / status bits / hp > 0). Only nested `if`s reproduce that; a flat
   `&&` keeps the register (038f68, 03936a, 039ce6, 03a6e4, 03a39c). Ghidra's parenthesisation
   of the `&&` chain hints where the groups are.
3. **`switch` with a `default:` holding if/else + `break`** gives the extra `bra next; nop`
   after the last branch (03a39c). Also: `for (i = start, n = 0; ...)` reproduces the store
   order i then n, and `if ((err += dx) >= dy)` reuses the sum where a separate statement
   would reload it (03a08c).

## Merge notes (against the current tu/battle2-batch4 tip, not merged)

Part 2 has since defined `BtlAbility` and `BtlAttack`. They are the same records as part 3's
`AbilDef` and `EnemyAct`, so one name should be picked and the field names unified. Part 2
also declares `int battle_0325b2(short)`; part 3 declares it as returning s16. The call site
only stores the result to an s16 field, so both forms should compile the same, but this has
not been verified. Part 2 now defines `int battle_032700(char *, int)`,
`BattleUnit *battle_0327ce(short)`, `int battle_033e00(s16, s16)`, `s16 battle_0342ec`,
`battle_034490`, `battle_034696`, `battle_0348a0` and `battle_0349cc`; those return types and
widths agree with part 3's declarations.
