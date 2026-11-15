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
