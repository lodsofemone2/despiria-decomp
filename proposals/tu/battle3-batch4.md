# battle_03c480 (batch 4) proposals

## TU head

* `battle_03c480` stays the head. With a stand-in predecessor (`--prefix` with the real
  battle_03c452 C) the head gets worse, and alone it is NEAR 23 (register rotation only, see the
  note above the function). No evidence for a different start. The `jsr` from battle_03c480 to
  battle_03c452 (in the previous TU) is consistent with the boundary.
* All 57 functions are real C now (no stubs). `bsr` vs `jsr` to the far callees (battle_045928,
  battle_0453d8, battle_faint_check, battle_043e40, battle_menu_prompt_mind, battle_03e066, ...)
  all reproduce, so the TU extent in config/tu.csv looks right.

## Header fixes (include/battle.h, BattleUnit)

* 0x0A0: `s16 active[2]` (the two Minds in the field, party unit) instead of `f_0A0`, `f_0A2`.
  battle_03dc10 indexes `g_battle_units[0].active[DD50 - 1]`, battle_0419b2/st_escape/st_victory
  `g_battle_units[3].active[i]`, battle_044404 `a->active[slot]`.
* 0x0A4: `s16 roster[6]` (party Mind roster) instead of `f_0A4` + `unk_0A6[10]`. As an array member
  `g_battle_units[0].roster[i]` loads without `exts.w` (mind_or_space, select_mind, 03dc10,
  item_target, 0453d8, 04570c); `(&u->f_0A4)[i]` adds `exts.w`. The TU file carries a local copy of
  BattleUnit with both fixes.
* 0x098 `status`: u32 is fine (s32 makes no difference anywhere in this TU).
* `g_battle_targets` (8C2EDB40, globals.h says `s32[]`) is `s16[]`: stored with `mov.w`
  (battle_0453d8, battle_04570c); `battle_b_8C2EDB42` is `g_battle_targets[1]`.
* `battle_target_scope_text(s16 scope, char *buf)`: the definition spills the scope with `mov.w`
  (functions.h / verified line says `int`; callers pass ints, which is fine).
* `battle_044058(BattleUnit *u, s8 sel)`, `battle_0440a8(s16 id, s16 mode)`,
  `battle_044138(s16 kind, s16 idx, s16 type)` (returns s16), `battle_0442d8(s16, s16)` (s16),
  `battle_044a8c(s16 item)` (s16), `battle_044df4(s16 party, s8 lv, s16 a, s8 *kind)` (s16),
  `battle_0402d6(s16 idx)` (s16), `battle_03dc10(s8 sel)`, `battle_03f790(s8 sel)`,
  `battle_menu_item_target(s32 idx, s8 cur, s8 sel, s8 confirm)`, `battle_menu_recover(void)`
  (the Ghidra param is noise), `battle_045c5a(void)`, `battle_045ce2(void)` (no args),
  `battle_0438b0(s32 x, s32 y, s32 spr, s32 delay)` returns `Task *`,
  `battle_0451de/0452dc(s32 spr, s32 frame, f32 x, y, z, sx, sy, rot, alpha)` return s32,
  `battle_draw_bar(s32 x, y, w, h, s16 z, s32 c0..c3)` (the colours are `int`: 0x80000000 is
  re-loaded per argument, 0x08000000 reused; `s16 z` reproduces the `mov r0,r1` before the push),
  `battle_03bf78(char *s, f32 x, y, z, c0, c1, c2, c3, int flag)`,
  `draw_rect_4color(Rect *, float z, u32 c0..c3)` (u32: 0xFF000000 is reused for all four).

## Globals that only match as struct members (address re-fetched per access)

* 8C2EBA54 (`battle_b_8C2EBA54`, a Task*): `if (x) task_kill(x)` re-fetches the pool word
  (battle_0419b2, st_escape, st_victory, st_gameover).
* 8C2EB9E0 (`battle_b_8C2EB9E0`, battle id): the three `!= 34 / 42 / 110` tests re-fetch it
  (battle_st_victory).
* Panels at 8C08AD64.. (12-byte {x, y, w, h, z, pad} rows) are arrays read as `[0].field`
  (displacement form); `battle_d_8C08AD3C` is a u8[16] colour table (each byte its own pool word:
  `c[k]` constant index, not `c[n][k]` nor a struct).
* The 12-flag "battle idle" chain (8C2EC7AE, 8C2EB9B0..B9C0, 8C2EBA50, 8C2EBA5C..5E) reproduces
  chain 1 of the head exactly only with this mix: B9B0..B9B8 and B9BE as elements of an
  `s16 battle_b_8C2EB9B0[]`, B9C0 scalar, BA5C scalar, BA5D/BA5E elements of `s8 BA5C[]`.
  Probably a struct of mixed scalars/arrays in the original.

## Data names

* D_8C08AF9C[0..4] are one `char *` table (escape messages; AFAC = [4]); D_8C08AFF0[0..2] another
  (": ", item/exp labels); D_8C08B014[0..3] the abilities-menu fixed entries.
* D_8C08AFDC: 10-byte item tabs {char name[6]; u8 r, g, b, pad}; D_8C08B036: s16 kind per tab.
* D_8C07916C: `f32 mul[3] = {1.1f, 1.0f, 0.9f}` initialised local in battle_044df4 (MATCH with the
  local initialiser: the TU's const data is placeable).

## Source forms found in this TU (see the final report)

* `goto` past a block instead of an empty then-branch or a range-forced `bf/bra`: battle_03ca76
  (`if (DB9C) goto sel;`), battle_03dc10 (`goto cancel`), battle_menu_recover (`goto step`),
  mind_or_space/select_mind (`goto draw`, `goto step`).
* `if (x == -1) continue;`-style `continue` at the head of the unit-scan loops (head, 03fbbc,
  043960) instead of `if (A || B) { ... }`: the bra to the increment is the source's, not range.
* `else` after a returning then-block changes the next block's registers (045d78, faint_check,
  menu_recover); a pre-increment in the test (`if (++w->idx == 3)`).
* `&g_battle_units[0]` as the argument (not `g_battle_units`) keeps the pool register for the
  `g_battle_units[0].status = f(...)` store (0419b2, st_escape, st_victory).
