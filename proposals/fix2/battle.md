# fix2/battle: proposals

## Results

* battle_lights_setup: battle_enemy_model_update NEAR 104 -> MATCH, file `/* link: all */` (60/60).
* battle_02dbd0: battle_02dbd0 NEAR 53 -> MATCH, file `/* link: all */` (5/5).
* battle_03c480: battle_menu_abilities NEAR 529 -> 66; battle_03f848 (3), battle_0402d6 (24),
  st_exp_wait (5) / st_exp (6) unchanged (tries listed above each function).

## Header proposal (include/battle.h, BattleUnit)

* The byte at 0x87 is an element of an array member: `g_battle_units[3].f_087 |= 1` compiles to
  the ROM's value-first `mov.b @(r0,r3),r0; or #1,r0; mov.w #0x87,r1; add r3,r1; mov.b r0,@r1`
  only as `<array member>[const] |= 1` (battle_02dbd0 uses `name[19]`, 0x74 + 19). Candidates:
  `char name[20]` (0x74..0x87; f_085/f_086/f_087 = name[17..19]) or `s8 f_085[3]`. Either needs
  the other users of f_085/f_086/f_087 (battle_02e3b4.c, battle_03c480.c) re-checked; with the
  header fixed, battle_02dbd0.c should use the new member name instead of name[19].

## docs/compiler.md updates (idioms found on this branch)

* **Nesting moves a free (end-of-block) dump point too**, not only forced mid-statement dumps:
  battle_enemy_model_update's pool belongs at the inner `for` entry `bra` (ROM); nesting
  `else if (t >= 1.5f && g == 0)` into `else if (t >= 1.5f) { if (g == 0) ... }` moved it there,
  and the next dump (end of case 2) then needed case 2's `a && b && c` as `if (a) { if (b && c) }`.
  The earlier "NEAR 583" result for the first nesting alone was the second dump, not a dead end:
  re-check the next pool after each fix.
* **`do { ... } while (0)` ends register tracking with no code**: the loop-top label it binds
  makes SHC forget values held in registers, so the next allocation starts from r3 again
  (battle_enemy_model_update: the call address after `if (g_battle_units[0].hp > 0)` is r3 in the
  ROM, r1 without the do-while). Use it where the ROM picks a "fresh" register right after a
  test and no `bra` is emitted (macro residue; mark it).
* **Byte-colour globals are scalars**: `a << 24 | r << 16 | g << 8 | b` over 16 separate `u8`
  globals (each its own pool word) gives the ROM's address-then-value register order;
  a `u8 tbl[16]` with constant indices (also one pool word each) allocates value-then-address
  (battle_menu_abilities NEAR 529 -> 66).
* **`|= imm` on a byte, value first (`or #imm,r0`)** needs an array member with a constant index
  (`s.arr[k] |= 1`); a scalar member, casts, `(&s.f)[k]` or bitfields keep the address first.
* **Switch case entry state** (battle_03f848, unsolved): the registers SHC treats as busy at a
  case label follow the previous case's structure (bracing the previous case clears them; an
  unbraced previous case leaves r3 busy). The store pair's registers are (value = next free below
  the address reg); the ROM's r0/r2 needs r3 and r1 busy at case 1, which no tried form gives.

## Not solved here

* battle_menu_abilities NEAR 66: the cursor rect's y argument (`i * 24 + ADD0[0].y`) goes through
  `mov r0,r2; add r2,r5` in the ROM, `add r0,r5` in ours (all five battle_draw_bar calls).
* battle_0402d6 NEAR 24: `status & 0x11E` allocates address r1 / mask r3 / value r2 in the ROM;
  no grouping or operand form moved it.
* st_exp_wait / st_exp: entry register state from battle_st_rewards_items (MATCH) differs.
