# battle2-batch4 proposals (battle_work_alloc TU)

## TU splits (evidence)

1. **File split after battle_02e388 / new file at battle_02e3b4.** battle_02e388's literal pool
   (0x07D0, battle_02e098, bgm_volume_fade) sits right after its `rts` at 0x8C02E3A8. In the combined
   file SHC defers it into battle_02e3b4's loop dump point (02e388 EQUIV, 02e3b4 NEAR 40). Compiled
   as the end of a file, battle_02e388 MATCHes; compiled as the first function of a file,
   battle_02e3b4 MATCHes. Experiment: `match.py battle_02e388 --src <file ending after 02e388>`,
   `match.py battle_02e3b4 --src <file starting at 02e3b4>`.
2. **Probable file start at battle_02dbd0** (camera task: battle_02dbd0, battle_02e028,
   battle_02e098, battle_02e2ae, battle_02e388). After battle_02d9ec, battle_02dbd0's entry
   allocation differs (r2/r3 swapped: `mov.l @(28,r15),r2; mov #76,r0; mov.l @(r0,r2),r3`); as the
   first function of a file the entry matches (NEAR 89 -> 82, rest is a separate source-form
   problem, see the NEAR comment). Weaker evidence than (1).
   So the 0x8C02C1D4 TU is probably three files: battle_work_alloc..battle_02d9ec,
   battle_02dbd0..battle_02e388, battle_02e3b4..

## Header fixes (include/battle.h, functions.h)

* `battle_party_slot_unit` returns `s16` (`exts.w r0` after every call in battle_st_load).
* `battle_draw_bar(s16 x, s16 y, s16 w, s16 h, s16 e, u32, u32, u32, u32)`: the 5th (stacked)
  argument is copied `mov r0,r1; mov.l r1,@-r15` only with a short parameter (battle_st_main).
* `battle_0336ac(char *s, s16 x, s16 y, s16 w, s16 h)`: its prologue spills r5..r7 with `mov.w`.
* `battle_swap_failed_msg(BattleUnit *)`, `battle_confused_msg(char *name)` (callers pass
  `unit->unk_074`, i.e. BattleUnit+0x74 is the unit's name string), `battle_status_effects_update(BattleUnit *)`
  (not Task *), `battle_02d950(int) -> u32` (status bit for a debug index), `battle_02e2ae(f32 *blend) -> Task *`.
* `battle_alua_create(BattleUnit *, Vec3f pos)`, `battle_mind_create(BattleUnit *, int slot, int, Vec3f)`,
  `battle_enemy_create(BattleUnit *)`, `battle_enemy_model_create(BattleUnit *, int slot, int, Vec3f)`:
  the Vec3f goes by value (`_quick_odd_mvn` 12 bytes to the stack); all return `Task *`.
* `model_slot_load0(int, int)` returns the load handle (stored to B_8C2EC734..740).
* BattleUnit: 0x0BA = "present" flag (== 1 checked before every Mind/enemy model use),
  0x0A0/0x0A2 = model ids, 0x0EC/0x0F0/0x0F4 = position (copied from g_battle_pos_rows),
  0x087/0x088 = camera-settle bits / settled Mind count (battle_02dbd0), 0x122 = KO count (s8).
* BattleTask (battle_start's 0x2C work): f32 fade, fade_step; Task *task_08 (camera),
  task_0c (enemy), task_10[2] (enemy models), task_18, task_1c (Alua), task_20[2] (Minds), f_28.

## Data structs seen as one object

* `B_8C2EC784..8C` is one Vec3f (camera target): only the struct-member form reloads the pool
  word after the branch in battle_02e098 (separate floats keep it in a register).
* `B_8C2EBA38` is an array of 4-byte structs, not `s32[2]`: the loop store loads `i*4` before the
  pool address only in that form (battle_start).
* `battle_d_8C08AD4C` (message box rect, s16 x,y,w,h,e) is accessed as `[0].field`
  (`mov.w @(disp,rN)` off one pool word).
3. **File end after battle_030020.** Its final literal pool (0x00FC, 0x011C, 0x011E, 0x0120,
   battle_03a340, 88.0f) sits right after its `rts` at 0x8C03077E, before battle_load_party.
   battle_030020 MATCHes only when the file ends after it (`match.py battle_030020 --src` with the
   file 02e3b4..030020); with battle_load_party following, SHC defers the pool past it. So
   battle_02e3b4..battle_030020 is one file (the target-cursor file: 02e3b4, 02e41c, 02eb2a,
   02f122, 02f8b0, 02ff8e, 02fff6, 030020) and battle_load_party starts the next one.
