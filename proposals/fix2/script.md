# fix2/script: proposals (script_get_string, pad_065208)

## docs/compiler.md: new source forms

* **Dead `if (0) { x = c; }` at the top of a loop body** (sys_0660fa): emits the original's
  `bra next; nop` at the loop top AND advances the register rotation by one (`found` in r2).
  Other label-binding forms give the bra with the rotation reset (r3: `goto l; l:`,
  `while (0) {}`, `if (0) {}`, `if (1) {} else {}`, `for (; 0;) {}`), `if (0) { continue; }`
  gives it without the reset (r1), `if (0) { break; }` r1, `if (0) { return; }` r3. So a dead
  block's *contents* matter: an assignment allocates a register without emitting code.
  Macro residue (compiled-out debug code).
* **One-case `switch` instead of `if (x == K) { ... } else { ... }`** (script_portrait_load):
  `switch (slot = sc->args[1]) { case 6: ... break; default: ... }` keeps the original register
  state in the then-block after `cmp/eq #6; bt; bra` (the overlay_draw idiom, now with an
  else part: `default:` holds it).
* **`else` after a `break`-ending then-block inside a case** (script_portrait_load case 0:
  `if (f == 0) { g(); break; } else { ... }`), the case-level twin of "else after return".
* **Empty `else { }` as the pool dump point of the PREVIOUS function's pool** (script_06cb16):
  its `bra` takes script_06ca88's 0.1f and the own 1/6 constant; without it 06ca88 dumps after
  itself (+6 bytes).
* **`int i < sizeof(arr) / sizeof(arr[0])`** (file_load_done): unsigned bound -> `cmp/hs` with a
  signed i, and i stays in its register for the ring index (an `unsigned int i` reloads it).
* **Comma rect fill** again (sc_choice_run: `B_8C386580.x = ..., .y = ..., .w = ..., .h = ...;`).
* **Nested `if` moves a forced dump earlier** again (battle_ai_update `if (mask) { if
  (file_load_done(mask) == 1)`).

## Data shapes (struct-member globals)

* `g_file_ring_head` (8C2EF620) is a struct member: `file_load_name` / `file_load_afs` reload
  its pool word for the wrap test after `head++` (a plain or volatile int keeps the address).
  In the TU file: `typedef struct { int head; } FileRingHead; extern FileRingHead g_file_ring_head;`
  (B_8C2EF624 and g_file_ring stay separate; the minimal form, a larger struct not tried).
  sys_0664b4.c also declares `extern volatile int g_file_ring_head;` (untouched).
* `battle_b_8C452950 .. B_8C4529A8` are ONE struct (AI candidate lists + lengths):
  `short l950[6], l95c[3], l962[3], l968[7], l976[7], l984[7], l992[7]; short n9a0, n9a2,
  n9a4, n9a6, n9a8;` -- offsets fit exactly; battle_ai_06ced2 NEAR 24 -> MATCH (the `[n] = -1`
  terminators load -1 before the base only as members). Proposed for globals.h / symbols:
  one symbol `battle_b_8C452950` of that type, the other 11 names become member aliases.

## Still open

* script_msg_show NEAR 7 (sc kept in r0 for `sc->work[0]--`; ~35 forms, list in the C comment).
* sc_msg_close NEAR 11 (open problem 1; block-scoped t/next and do-while-in-if tried).
* battle_ai_post_cmd EQUIV: the ROM dumps its second pool after its own rts, ours defers it to
  battle_ai_06d3d4's while-entry bra; this -2 shift makes 06d3d4, 06d44a and the sc_ai_* bsr
  callers EQUIV (9 functions).
