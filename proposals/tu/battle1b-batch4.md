# Proposals from tu/battle1b-batch4 (battle_mind_create, part 3: battle_unit_set_dead .. end)

Judged with `tools/match.py --src` on a hand-cut file: the TU file with every function before
`battle_unit_set_dead` removed (declarations kept) plus a one-line stand-in predecessor
`void standin(BtlUnit *u) { u->pending_kind = 0; }` (18 bytes: puts set_dead at 2 mod 4 as in
the ROM, so every later function compiles at the original alignment). Result: 17 MATCH, 1 EQUIV
(`battle_unit_set_dead`, see below).

## File split: none in 0x8C02ABE6..0x8C02C1D4; the file ends after battle_unit_fx_update

* `battle_unit_set_dead` is not a file head. As head it is NEAR 7 (entry register r2 vs r1);
  after any stand-in it is instruction-identical. Its pool holds `battle_b_8C2EBA50` (a word it
  never uses), which `battle_execute_action`'s last statement loads forward (`.word 0xD318` at
  0x8C02ABD2): the two share a pool, so they are one file. The 6 bytes (pad + that word) are the
  only EQUIV difference; they come back once the real `battle_execute_action` precedes it (a
  stand-in that leaves a pool entry pending past its own `rts` was not found in 3 tries: SHC
  dumped it at the stand-in's end every time).
* `battle_pick_targets` and `battle_unit_targets_mask` as file heads: NEAR 11 / NEAR 3, entry
  register choice only (r3/r2, r2/r1) -> not heads.
* Same-file links inside the range: `battle_msg_slot_alloc`'s pool words are dumped at
  `battle_msg_slot_any`'s first dump point; `battle_check_morale`'s tail loads from
  `battle_status_message`'s pool (`.word 0xD419`...); `battle_gauge_step` calls
  `battle_gauge_anim` with `bsr`.
* `battle_unit_fx_update` MATCHes as the last function of the file (SHC's end-of-file pool dump
  lands where the ROM has it), consistent with the TU end at 0x8C02C1D4 / the next TU
  `battle_work_alloc`.
* TU-context note: with the stubs `battle_status_update` / `battle_execute_action` in the file,
  `battle_status_tick_c` shows EQUIV (was MATCH) because its last pool is deferred over the stubs
  into real code now; this resolves when those two are real C.

## Shared declaration edits (separate commits)

* `s16 battle_effect_tex_cache(s16 effect)` (was `s32` param): the callee stores r4 with
  `mov.w`. The only caller (`battle_effect_spawn`) compiles identically (verdicts unchanged).
* `BtlAluaState` gets `s8 f5` at 0x05 (former padding; size stays 6): gauge direction flag
  toggled by `battle_gauge_step` (`mov.b @(5,r3),r0; xor #1`).

## Prototypes / types (from matched C here)

* `Task *field_0466e8(void)` as the battle file uses it: the field file defines it `void` (the
  task_create result is left in r0); `battle_spawn_hit_fx` uses r0. The original battle file
  declared it returning the task (or used it undeclared).
* `s32 battle_build_target_list(BtlUnit *u, s16 kind, s16 side)`, `s16 battle_unit_targets_mask
  (BtlUnit *, s16, s16)`, `s16 battle_get_unit_pos(s16 slot, Vec3f *pos, s16 side)`,
  `s32 battle_gauge_anim(void *gauge, s16 delta, s16 max, s16 dir, s16 width)` (returns the task),
  `void battle_gauge_step(BtlUnit *, BtlAluaState *)`, `void model_set_pos(obj, f32 x, f32 y, f32 z)`,
  `f32 battle_03a340(s16, s16, s16)`, `s32 party_get_member(BtlEntry *list, s32 n)`.
* `g_battle_work` is used as `BtlEntry *` (`{s32 id, key}`; `g_battle_work[r].id` loads the
  index first, `->entries[r*2]` does not match).
* Globals as structs: effect texture cache at 8C2EBA88 `{s16 slot[8]; s16 effect[8]; s16 cur;
  s16 n;}`; message slots at 8C2EB9B0 `{s16 used[5]; u16 cur;}` (separate arrays add an
  `exts.w` / change load order: msg_slot_any NEAR 7, msg_slot_alloc NEAR 2).
* BattleUnit 0x124 `tint[3]` is the model position / scale source (model_set_pos, follow_unit).

## Findings for docs/compiler.md

* **Stand-in predecessors must keep the original 2-mod-4 alignment.** A hand-cut file whose
  first function starts at 0 mod 4 while the ROM has it at 2 mod 4 shifts every later function
  by 2: pool-dump points inside switches move (battle_unit_targets_mask). Pick a stand-in whose
  size puts the head at the ROM's alignment (`compiled at -4`, not `-6`).
* **Nested ifs again**: `if (a >= 0) { if (u->f[a] != -1) ... }` (targets_mask: decides a
  mid-dispatch bra-over pool); `if (x != -1) { if (!(st & 1)) ...}` in pick_targets; in the
  target-list loops `if (a && b) { if (c && d) ... }` (only the last two nested) for
  build_target_list.
* **`effect == arr[i]` vs `arr[i] == effect`**: the param-first form loads the array base first
  and adds `exts.w` (battle_effect_tex_cache).
* `if (c) { ...; return 1; } else { tail }` vs `if (c) { ...; return 1; } tail`: the else form
  keeps the original r3/r2 choice in the tail (battle_check_morale).
* `X * 2 - X - 640` (battle_status_message): SHC keeps the first X in the register it was just
  stored from and reloads the second; `X - 640` / `X - (640 - X)` do not reproduce it.

## Earlier part (bonus)

* `battle_damage_popup` (NEAR 22 in TU context): no source change needed. In a hand-cut file
  (`battle_damage_popup` alone) after the stand-in `void standin(BtlUnit *u) { u->index = 0;
  u->pending_kind = 0; }` (keeps the ROM's 0-mod-4 start) it is MATCH; the TU-context diff is the
  entry register choice and pool alignment left by the 3946-byte `battle_damage_popup_update`
  stub before it.
* `battle_enemy_model_update` stays NEAR 104 (one pool dump: the original dumps at the case-1
  `for` entry `bra` at 0x8C02334E, ours after the case). Tried without effect or worse: nested
  `else if (timer >= 1.5f) { if (BC44 == 0) }` (NEAR 583), an empty `else { }` after that chain
  (794), braced `case 1: { }` (109), `l40 = 0; while (...)` and `l40 = 0; for (; ...)` (104),
  nested ifs in case 2's `redirect && >= 0 && <= 5` test (104). Not a source-form problem found
  so far; possibly open problem 0 (pool placement).
