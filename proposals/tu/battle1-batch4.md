# Proposals from tu/battle1-batch4 (battle_mind_create)

## TU split: battle_mind_create is not a file head

* `battle_mind_create` (0x8C0194DC) is NEAR only by the entry register choice (task_create args:
  original `mov #0,r1 ... mov.l @(28,r15),r2`, ours as file head `r2 ... r1`). With any stand-in
  predecessor that ends after storing through r1..r3
  (`match.py battle_mind_create --prefix 'int g[3]; void f(void) { g[0]=1; g[1]=2; g[2]=3; }'`)
  the whole function is instruction-identical (the remaining diffs are the stubbed callees'
  bsr/jsr distance). So the file starts earlier: the predecessors `battle_lights_setup`
  (0x8C019210) and `battle_vars_reset` (0x8C0193B4, stores only through r0..r3, then an end pool)
  are battle code currently mapped into text_draw_string (joins 147/148 `same`/`boundary`).
  Proposal: move the battle_mind_create TU head to battle_lights_setup (or battle_vars_reset),
  prove with real C for those two.

## Prototypes (from the C here)

* `Task *battle_mind_create(BattleUnit *u, s32 layer, s32 hidden, Vec3f pos)` -- pos is a struct
  passed by value (stack +32..+40); r7 is not a parameter.
* `void model_set_transform(void *obj, Vec3f scale, Vec3f rot, Vec3f pos)` as called: the caller
  copies t->pos first (highest), so the stack order is scale, rot, pos (args right to left).
* `battle_icons_setup(BattleUnit *)`, `battle_icons_hide(BattleUnit *)`.
* `battle_d_8C08A5AC` is a 12-byte struct array {s16 x, y, ?, ?, z, ?} indexed by unit index
  (icon_x / icon_y / f_118).

## Hidden/bogus function: battle_alua_draw_status is the tail of battle_alua_update

* `battle_alua_draw_status` (0x8C01EE78, 2236 bytes) has no prologue: it starts in the middle
  of a statement (`mov.l @(60,r15),r2; mov #27,r3; mov.l r3,@(60,r2)` -- r15+60 is
  battle_alua_update's unit pointer local), and its last block `bra`s back to 0x8C01EE48 inside
  battle_alua_update. battle_alua_update's far `goto end` jumps (`mov.l #battle_alua_draw_status+0xF4;
  jmp`) land at 0x8C01EF6C inside it; the epilogue (`add #72,r15; lds.l pr; mov.l r8`) of
  battle_alua_update's 72-byte frame is at its end. So battle_alua_update spans
  0x8C01CDA0-0x8C01F734 (10644 bytes) and the symbol battle_alua_draw_status should be dropped
  (symbols.txt / config/tu.csv / functions.h). The C for battle_alua_update in this branch is
  written as one function covering both extents.

## Bogus functions: nop_21f78 and battle_021f82 are parts of battle_enemy_update

* battle_enemy_update's far `goto end` jumps go to `battle_021f82+0xE` (0x8C021F90), which uses
  battle_enemy_update's frame (`mov.l @(40,r15)` = its unit pointer, `@(44,r15)` = the task).
  `nop_21f78` (0x8C021F78) is the epilogue of battle_enemy_update's 48-byte frame
  (`add #48,r15; lds.l pr; mov.l r8; rts`), i.e. a `return;` inside it, and battle_021f82 starts
  with a `bra` over a literal pool (an SHC dump point), not a prologue. So battle_enemy_update
  spans 0x8C01F848-0x8C022274; drop nop_21f78 and battle_021f82 as functions.

## Findings for docs/compiler.md (batch 4)

* **Nested ifs vs `&&` decide literal-pool dump points** (not only registers). Same
  instructions, but SHC's size estimate differs: battle_mind_update was NEAR 72 with
  `if (a && b && c)` and byte-identical with `if (a) { if (b) { if (c) ...` (two places);
  battle_effect_update's two `se >= 0 && !played && wait-- <= 0` tests MATCH only fully nested.
  A pool dump "earlier in the original" is the symptom; try nestings with a byte metric
  (callees padded to their real distance) before calling it an open problem.
* **`&&` keeps a compared constant's register live** for the next condition/body; a nested `if`
  frees it (battle_slot_is_set `i < 3 && p->on[i] == 1`, tick_c `status & 0x100 && !f_030`).
* **Empty else** `if (c) { ... } else { }` emits the `bra next; nop` empty dump point the
  original has at the end of an if-body (battle_effect_spawn case 1).
* Struct-member globals (re-fetched address) also for B_8C2EB9DC (AI message id) and
  battle_b_8C2EBA54 (enemy speech window task) -- declared here as one-member structs.
* `mova` vs integer-pool float constants is not a source difference: `mova` needs r0, so a float
  constant is loaded through an integer pool word whenever r0 already holds the
  `fmov @(r0,rN)` offset.

## Prototypes / types (from matched C here)

* `Task *battle_effect_spawn(s16 target, s32 effect, char kind, s16 se0, Vec3f pos, s16 se1,
  s32 wait0, s32 wait1, s16 mode, s16 x)`.
* `Task *battle_damage_popup(s32 value, u8 r, u8 g, u8 b, f32 scale, Vec3f pos, u8 a, s16 c,
  s16 d, s16 e, s16 f, s16 idx)` (a `char a` turns the callers' `0xFF` into `mov #-1`).
* `Task *battle_status_panel_create(s16 kind, BattleUnit *u, s16 a, s16 b, Vec3f pos, s16 c..h)`.
* `BattleUnit *battle_unit_index(s32 slot)`, `Task *battle_get_unit_task(s32 slot)`,
  `s16 battle_party_slot_unit(s16)`, `s16 battle_effect_tex_cache(s32)`, `s16 battle_slot_next(slots*)`,
  `s32 battle_slot_is_set(slots*, char)`, `void battle_slot_set/clear(slots*, char)` with the
  effect slots `{ char on[3]; char cur; }` at battle_b_8C2EBA5C (p->on[i] form: base first).
* `s32 anim_frame_count(s32 tex_slot, s32 anim)`; `sprite_draw(SpriteDraw *, s32, Vec3f, Vec3f)` as
  called from battle_draw_icon_row (the 2nd argument is passed in r5 here, not fr4).
* BattleUnit: 0x0CE..0xD4 are four named fields (`&u->action_param2` is one constant),
  0x134 `f32 icon_a[9]`, 0x158 `char icon_on[9]`, 0x190 `Task *ai_task`, 0x074 `char name[17]`,
  stat_delta (0x4A) is a named field (`mov #74,r0; mov.w r2,@(r0,r1)`).

## Part 2: battle_status_update, battle_execute_action

* Both functions are instruction-identical to the original when the later stubs are padded to
  their real size (a copy of the TU with every STUB body filled by calls to a dummy, judged with
  `match.py <fn> --src`): battle_status_update MATCH in TU context already, battle_execute_action
  EQUIV padded / NEAR 245 unpadded (only `bsr battle_gauge_anim` vs `jsr` and the shifted jump
  table / far-break targets that follow from it; real distance to battle_gauge_anim > 4 KB).
* Prototypes: `void battle_status_update(BtlUnit *u, s16 phase)` and
  `void battle_execute_action(BtlUnit *u, s16 kind)` (both spill r5 with `mov.w`); `kind` is
  the damage-popup channel passed through as its 11th argument.
* BtlUnit: 0x052 `s16 f_052` (resist-gauge delta, case 8 adds it to f_104 with base f_100) and
  0x054 `s16 f_054` (case 9, same on stat_resist 0x106 with base f_102). 0x00C..0x01C are three
  stat triples (base 0x0C.., current 0x12.., equipped 0x18..); case 5 clamps `def` but stores the
  clamp into f_01A (original bug, reproduced).
* B_8C2EC88C is an array of 0x194-byte records whose first word is cleared
  (`B_8C2EC88C[battle_b_8C2EBA60].on = 0`); declared here as `BtlFxSlot`.
* Popup scale constant 0x3DCCCCCE (not 0.1f = 0x3DCCCCCD) is `1.0f / 30.0f * 3.0f` folded
  (case 12's stat popups).

### Findings for docs/compiler.md

* **Shift-tolerant compare for a long function**: compile with the unfinished cases empty plus
  a filler in the last case (calls to a dummy) sized to the real total, so far breaks stay
  `mov.l/jmp` and pools land as in the original; compare instruction text with pool loads
  resolved to their values and branch targets masked. The first differing block is the matched
  prefix; case bodies can then be added in memory order (source order) one at a time.
* **`if (x == 0)` vs `if (!x)` on a loaded field** changes the register picked for the next
  global address (case 16: `u->index == 0` gives the original r3, `!u->index` r1).
* **Nested `if (a > 0) { if (a == K) ... }` instead of `&&` moved a pool dump from mid-statement
  to the start of the following then-block** (case 4's power_down/rage overrides) -- the same
  size-estimate effect as batch 4's nesting note, here with an `if (pct != 0.0f)` long branch
  (`bf body; bra else`) right after.
