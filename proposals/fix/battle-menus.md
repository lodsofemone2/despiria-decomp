# fix/battle-menus (battle_03c480) proposals

## Data shapes found (symbols / headers)

* `D_8C08AFD0` is a `char *[3]` table ("HP" / "MP" / kind label): AFD4/AFD8 are `[1]`/`[2]`.
  The constant-index form fixes battle_menu_mind_or_space (NEAR 66 -> 36).
* `D_8C08AE88` is a `u32[4]` colour table (AE8C/AE90/AE94 = `[1]..[3]`), separate from
  `D_8C08AE78[]` (that one gives NEAR 442). Fixes mind_or_space; select_mind 406 -> 273.
* `D_8C08A85B` is `s8[]` (signed: no `extu.b` before `tst #32`; array element: loaded straight
  into r0). battle_03f848.

## TU boundary

* Not a boundary before battle_st_exp_wait: a hand-cut file starting at st_exp_wait (header +
  st_exp_wait..battle_045d78) still gives st_exp_wait NEAR 5 / st_exp NEAR 6 as the file head,
  so the "stand-in predecessor makes it EQUIV" result does not point to a file start. No row.
