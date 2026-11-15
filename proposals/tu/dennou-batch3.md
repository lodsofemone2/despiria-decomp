# dennou_create (batch 3) proposals

## Globals / headers

* `g_memory_size` (8C2EDFDE, u16), `g_memory_roster` (8C2EDFE0, s16[6]) and `g_field_minds` (8C2EDFEC)
  are members of the player-status struct at 8C2EDFB0 (`menu_b_8C2EDFB0`: +0x2E size, +0x30 roster,
  +0x3C field minds; func_8c059da0 walks them through a `&B_8C2EDFB0` pointer). They only match as struct
  members. As a separate `s16[]` global,
  `g_memory_roster[i]` gets an extra `exts.w` after `mov.w @(r0,rN)` (menu_058dd4: NEAR 70 -> MATCH).
  This is very likely the open NEAR in menu3 `pad_064800` ("ours sign-extends the roster entry").
* `MindRecord.rank` (0x3C) is signed `char`, not `u8`: menu_058dd4 loads it with `mov.b` and no `extu.b`
  (`13 - p->rank`).
* `g_pad` (8C2EF608): the menu_0589e4 tests only match as `B_8C2EF608.cur` (struct member, pool word
  re-fetched per access), as in master_create.
* `menu_b_8C2EDF90` / `menu_b_8C2EDF94` (menu line colours) only match as members of one struct at
  8C2EDF90 (menu_0595a8: NEAR 35 -> MATCH; as scalars a pool address is reused across stores).
* `MenuPanel` table at 8C08B4E4 (16-byte entries): s16 x, y, w, h, x0, y0; s32 corner at 0x0C.
* `draw_window_frame_inset(rect, int style, float z, int color)`: z is the 3rd argument.
* The TU's const data starts at 8C079898 ("dennou.sfd"): the original file used string literals and
  initialised local arrays (menu_draw_mind_card colour table 8C07992C, menu_05b038 icon/text tables
  8C079980/8C079990) in one section, so the C file uses literals throughout (SHC merges duplicates).

## bsr vs jsr (no split)

* menu_05d5b0 calls party_get_member with `jsr` (0xFC2 bytes ahead) while menu_05de0c calls it with
  `bsr` (0x766 ahead): both are in this TU; SHC switches to `jsr` somewhere below the 4 KB bsr range,
  measured on the real code size. A first-pass "split before party_get_member" was wrong: with stubs
  for the functions in between, the distance is short and SHC emits `bsr`, so menu_05d5b0 only matches
  once everything up to party_get_member is real C (or with party_get_member left out for the test).

## Idioms found (for docs/compiler.md)

* A `short` array element that is a struct member (`G.roster[i]`) loads with `mov.w @(r0,rN)` and no
  `exts.w`; as a standalone `short[]` global, SHC adds `exts.w` when the value goes to an int local.
* `if (c) { return a; } else { return b; }` and `if (c) return a; return b;` allocate differently
  (menu_059d4c matched only with `else`).
* A then-block ending in a nested `if/else` whose branches both `return` is followed by a dead
  `bra` (SHC does not see the block as returning); a then-block ending in a plain `return;` is not
  (menu_05d5b0).
* `bsr` vs `jsr` to a same-file callee is decided on the real distance, with a threshold below 4 KB
  (jsr at +0xFC2): stubs in between shorten the distance, so such a call only matches once the
  functions in between are real C.
* `(float)a / f()` keeps the left operand in fr12 across the call (`fmov fr12,@-r15` in the prologue).

## NEAR left (not linked past menu_058af0)

* menu_058b38 NEAR 8: one register (h into r2 vs ROM r3) before a mid-function pool dump.
* menu_059414 NEAR 5: float register choice in the last two rect stores.
* menu_05ba20, menu_05c600: constant fold `240 + x - wob + 12` (documented open problem).
* menu_05da10 NEAR 54: ROM reloads the g_menu_work pool address at `case 2:`.
