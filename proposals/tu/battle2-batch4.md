# battle2-batch4 proposals (battle_work_alloc TU)

**Merged into main (battle core merge):** one file became three TUs (battle_work_alloc,
battle_02dbd0, battle_02e3b4; config/tu_overrides.csv); final verdicts, idioms and the open
NEARs are in docs/compiler.md (batch 4 section, open problem 6). The status below is the branch's.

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

## New idioms (for docs/compiler.md)

* **`if (x)` vs `if (x != 0)` decides register allocation downstream**, not just the test: in
  battle_02e41c `if (battle_b_8C2EC824)` (not `!= 0`) made the following `g -= 0.1f` keep the
  global's address out of r0, so the 0.1f comes through `mova` instead of an integer pool word
  (`lds/fsts`). Same in battle_swap_failed_msg (`!u->f_086`) and battle_030020 (`if (!kind)`).
  An integer-pool float constant (`mov.l #H'3DCCCCCD; lds; fsts`) just means r0 was busy.
* **A statement duplicated in both branches stays duplicated** (`g_battle_targets[1] = -1;` in the
  then and the else of battle_02e41c); SHC never merges tails at -O0.
* **NEAR 1-2 register swaps can vanish in whole-file context**: battle_02e41c/02eb2a/02f8b0 were
  NEAR 2 (`mov.l @(16,r15),r1` vs r3 after a call) with a stub-filled or cut file and MATCH once
  the file is complete through its real last function (battle_030020). Judge late-file NEARs
  again after the file is finished before spending tries.
* `x -= c` on a field whose base pointer offset equals the field offset (task->obj at 0x4C,
  obj->f4C at 0x4C) is CSE'd by our SHC (`mov.l @(28),r0; mov #76,r2`), the ROM is not
  (battle_02dbd0, unsolved).

## Status (branch tu/battle2-batch4)

MATCH in their (proposed) file context: battle_work_alloc..battle_02d9ec except battle_st_main
(NEAR 57, pool timing); battle_02e028..battle_02e388 (battle_02dbd0 NEAR 77); battle_02e3b4..
battle_030020 (all 8). Linked: `/* link: battle_st_turn_start */` (10 functions). Not started:
battle_load_party (0x8C030790) onward.

## Part 2 (battle_load_party .. battle_035a28)

* **Correction to split 3: battle_030020 is NOT a file end.** battle_load_party calls battle_030020
  with `bsr`, so they share a file. With battle_load_party's real C following it, battle_030020
  MATCHes in the file starting at battle_02e3b4 (its pool lands after its `rts` as in the ROM);
  the earlier "file end" result came from battle_load_party being a stub. Experiment:
  `match.py battle_030020 battle_load_party --src <file 02e3b4..battle_load_party>` -> both MATCH.
* **BattleUnit 0x0A0 / 0x0A4 are arrays** (committed, "battle: BattleUnit 0xA0 arrays"):
  `s16 mind_model[2]` (field Minds' model ids, from g_minds[g_field_minds[i]].id) and
  `s16 roster_model[6]` (from g_memory_roster). battle_load_party matches only with
  `unit->roster_model[i]` (member array: base+0xA4 then + i*2); `(&u->f_0A4)[i]` is NEAR 216.
* **BattleUnit 0x04A..0x054** as named fields (delta_atk, delta_def, delta_spd, crit_rate, delta_052,
  delta_054), text agreed with the part-3 worker; battle_034fd8 writes them.
* **Stub signatures outside part 2** changed so the whole file compiles: battle_03bf4e, battle_03c0fe,
  battle_03c1bc, battle_03c370 return `int` (their values are used); part 2 declares them (and
  battle_03c2ec, battle_03c35c, battle_0387a8, battle_039ce6) unprototyped until part 3 defines them.
* New data structs (in the part-2 declaration block): `EnemyDef` (92 bytes, battle_b_8C6F4880[]:
  name, stats, resist[2], n_parts, parts[6], pool[8], u16 exp, s32 money at 0x44 (030eac reads its
  low half), f_50, attack0..2 (named, not an array), rank 0x56, death_se/death_se2 (named));
  `BtlAttack` (44 bytes, battle_b_8C6F4888[]: [0] bare hands, [75 + item] weapons, power 0x12);
  `BtlItemDef` (g_itemdata, abil 0x40, power 0x44); `BtlAbility` (g_abidata, 88 bytes: f_14,
  effect 0x16, f_3A, se 0x3C, power 0x42, p_atk..p_4C, element 0x54).
* g_battle_targets[1] is the "battle_b_8C2EDB42" pool word (constant-index element, address first).
* Header fixes: `battle_party_slot_unit`/`battle_032418(s16) -> s16` (switch), `battle_0325b2`,
  `battle_0325fe`, `battle_032480(short) -> int`, `battle_0327ce(short) -> BattleUnit *`,
  `battle_03372c(BattleUnit *)`, `battle_0340e0/0342ec/034490(BattleUnit *a, BattleUnit *t, ...)
  -> s16` (damage), `battle_03408e(s16) -> float` (crit 1.0/1.25), `battle_0348f0(s16) -> s16`,
  `battle_034acc(s16 kind, s16 side)`, `battle_035a28(s16 kind, s16 side, s16 abil)`,
  `battle_033ed0(s16, s16 side, s16 v) -> int`, Alua's name is a string literal in battle_load_party.

### Part 2 idioms

* **`int` vs `s32` (long) index decides `p[i + 1]` folding**: with `int i` SHC folds the +1 into the
  displacement (`mov.b @(1,rN)`), with a `long` index `i + 1` gets a conversion and is not folded
  (text_center_x MATCH only with `int`; `*(pool + k + 1)` folds for a long k).
* **`x = e; if (x >= c)` vs `if ((x = e) >= c)`**: the separate statement keeps `exts.w` value
  tracking and a different constant-register rotation (battle_033e00 MATCH only as two statements).
* **Nested `if` resets value tracking**: where the ROM reloads a pool word in the middle of an `&&`
  chain, the source had a nested if at that point (battle_034fd8: `if (index != 0 && index != 3) {
  if (!(status & 8) && ...) }`, NEAR 410 -> 31). Also `if (!dir)` vs `if (dir == 0)` changed the
  register choice in the following loop (battle_032ba8).
* Unused locals again: an `s16` hole between the float temporaries and `d` in all three damage
  functions (0340e0, 0342ec, 034490 has three holes).

### Status part 2 (battle_load_party .. battle_035a28, 46 functions)

File context = the file starting at battle_02e3b4 cut after battle_035a28: 37 MATCH (incl. the old
battle_03264a), NEAR: battle_load_enemies 287 (pool-address reuse), battle_032700 12, battle_0327ce 56
(jump-table pad; alignment from the NEARs before it), battle_032ba8 12, battle_032f14 24,
battle_033280 18, battle_034acc 11, battle_034fd8 31, battle_035a28 17. In the whole TU file (stubs
after 036058) battle_034fd8/035990/035a28 read worse (237/21/228) because the stubbed rest moves
their pools; battle_030020 now MATCHes in the whole file.
