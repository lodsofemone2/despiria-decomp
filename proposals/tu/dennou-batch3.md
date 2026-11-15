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

## TU split

* **party_get_member (0x8C05E5D0) starts a new TU** (proposed join cut between menu_05e44c and
  party_get_member). Evidence: menu_05d5b0 (0x8C05D60E) calls it with `jsr` although it is only 0xFC2
  bytes ahead (in bsr range). Experiment: with party_get_member defined in dennou_create.c the call
  compiles to `bsr` and menu_05d5b0 is NEAR 87; with it only declared (file ends at menu_05e44c),
  menu_05d5b0 MATCHes (`match.py menu_05d5b0 --src <file without the party_get_member stub>`).
  The branch's dennou_create.c no longer contains party_get_member (match.py lists it MISSING).
