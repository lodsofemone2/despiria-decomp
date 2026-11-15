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
