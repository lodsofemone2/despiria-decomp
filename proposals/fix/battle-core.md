# fix/battle-core: proposals

No TU cuts needed: battle_02e3b4 and battle_work_alloc now link whole (`/* link: all */`).

## docs/compiler.md updates (idioms found on this branch)

* **Unsigned index loads the index first** (open problem 6a, solved): `unsigned int i, n;` in
  battle_032700 gives `mov.l @(i),r3; mov.l @(s),r0; mov.b @(r0,r3)` and the `s + i` fold for
  `s[i + 1]`; with `int i` the pointer is loaded first. `i = n = 0` needs both of the same type
  (an `unsigned i` with `int n` loads a second zero). The caller battle_03b93c then needs its
  `n` unsigned too: `x + cx + n * 24` evaluates `x + cx` first only when n is unsigned
  (open problem 6d, solved).
* **Dead `break;` after `return` in a case** (open problem 6b, solved): `case 6: return ids[pos];
  break;` emits no code but moves the register choice of the next case body (r1 instead of r2 in
  `case 4: if (units[pos] != 0)`). battle_032ba8 has it in loops 3-4 only, 032f14 and 033280 in
  every loop. Not "position-dependent compiler state".
* **Forced mid-statement pool dump steered by an outer nested if** (open problem 0 instance,
  solved for battle_st_main): `if (a != 6) { if (b >= 0 && b < 6) { ... } }` instead of
  `if (a != 6 && b >= 0 && b < 6)` dumps the pool two instructions earlier (inside the
  battle_0336ac argument list) with identical instructions.

## Still open

* battle_02dbd0 (file head of battle_02dbd0, NEAR 53, open problem 6c): `g_battle_units[3].f_087 |= 1`
  is `mov.b @(r0,r3),r0; or #1,r0; mov.w #0x87,r1; add r3,r1; mov.b r0,@r1` in the ROM. Tried here
  (none moved it): `x = 1 | x`, `x = x | 1U`, `x = (char)x | 1`, `|= (s8)1`, `|= (char)1`, `|= 1U`,
  `*(u8 *)&x |= 1`, `(&f_085)[2] |= 1` (gives `or #1,r0` but address r2 = base + 0x85 once),
  a separate `extern BattleUnit B_8C2EC1A8` (folds 0x87 into the pool word).
