# dennou_create (batch 3) proposals

## Globals / headers

* `g_memory_size` (8C2EDFDE, u16) and `g_memory_roster` (8C2EDFE0, s16[6]) only match as members of one
  struct global: `struct { u16 size; s16 roster[6]; }` at 8C2EDFDE. As a separate `s16[]` global,
  `g_memory_roster[i]` gets an extra `exts.w` after `mov.w @(r0,rN)` (menu_058dd4: NEAR 70 -> MATCH).
  This is very likely the open NEAR in menu3 `pad_064800` ("ours sign-extends the roster entry").
* `MindRecord.rank` (0x3C) is signed `char`, not `u8`: menu_058dd4 loads it with `mov.b` and no `extu.b`
  (`13 - p->rank`).
* `g_pad` (8C2EF608): the menu_0589e4 tests only match as `B_8C2EF608.cur` (struct member, pool word
  re-fetched per access), as in master_create.
