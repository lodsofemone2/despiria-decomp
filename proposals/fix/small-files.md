# fix/small-files: proposals for docs/compiler.md

## New source forms that decide a match

* **`&s.arr[0]` vs the decayed array** (util_074738): `p = &rec[i].f52[0]; return p[j];` keeps p
  in r0 (value tracking) and loads j into r3; `p = rec[i].f52;` reloads p.
* **`continue` inside an if/else, statements after the else** (util_07330c): `if (a && b) {
  continue; } else { started = 1; dst[j] = ...; } value -= ...; j++;` -- the sibling util_07322c
  has the same shape. Plain `if (..) continue;` + body rotates every scratch register by one.
* **long (`s32`) locals change operand order**: `480 + y` with `s32 y` loads the constant first
  (util_0737c0); with `int y` y is loaded first.
* **`s32` struct field index + nested if** (shop_0507a0): `s32 pos[2]` keeps `pos[1] + 1` as an
  `add #1` (int folds it into the displacement); the `&&` then had to become a nested `if` to
  keep the pool register live into the then-block.
* **Nested `if` instead of `&&`** again (pad_064938): `if (id >= 0) { if (g_minds[id].dead == 0)`.
* **`register` at -optimize=1** (util_073e6c): `register int size` gives the original r5/r1
  assignment.
* **Explicit `(Uint32)` cast on a global operand** makes SHC evaluate the global before the local
  in `ox + (Uint32)G` (func_8c0669c8, NEAR 7 -> 2); an implicit conversion (unsigned local) does not.
* **Unsigned arithmetic stops constant re-association**: `(int)(240U + x) - wob + 12` keeps
  `240 + x` and `+ 12` apart (menu_05ba20 NEAR 24 -> 3), but then loads 240 before x; not adopted
  (not plausible source, and still NEAR).

## Open problem 1 (mem/task list-head compare): new evidence

A scan of the game code (0x8C010000-0x8C078468) for `mov.l pool,rX; mov.l @rX,rY; mov.l
@(n,r15),rZ; cmp/eq rY,rZ`: the triples (X,Y,Z) = (1,2,3) x9, (1,3,2) x6, (2,1,3) x1 all sit in
mem/task code + sc_msg_close; our compiler gives (3,2,1) / (2,3,1) there, i.e. pool and local
registers exactly swapped. Our (3,2,1) does occur elsewhere (battle 0x8C02B1DA ...), so it is a
register-rotation state difference at the loop-condition label, not a fixed operand order.
Tried here (bench file with ~35 condition forms + real file): casts to unsigned/void*/char*/long,
`H != b`, comma, ternary, `!(b == H)`, `(b != H) != 0`, const/volatile pointer, struct member
(offset 0, 2-3 members) +- operand swap, `&H[0]`, `&*H`, while/goto/for(;;) loops, unsigned
locals (coordinator idiom 1): all keep (3,2,1).
