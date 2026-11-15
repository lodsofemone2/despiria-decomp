# gamedata batch 2 (branch tu/gamedata-batch2)

## TU gamedata_04b4b4: one file, 85/85 MATCH, `/* link: all */`

* No split. Every function matches in the whole-file context, the head matches as the file head,
  and pools/`bsr` run across the whole range (`.word 0xD0xx` loads from neighbours' pools in
  04b6ec, 04be04, 04c1a8, 04ce86; bsr from 04b4b4 to 04bd34, 04d200 to 04d31a, 04dfe0 to
  dict_set_state). `confidence low` in tu.csv can become high for this TU.
* The file's const data is defined in C so that `tu.py place_data` finds a unique run:
  `D_8C0793C8` (u16[42], level table) and `D_8C079424` (int[7], grade thresholds), plus the
  initialised local `"FEDCBAS"` arrays (04c832, 04c9c8), `"Lv%02d "` and the SJIS title string
  of gd_party_name_level. With only the string, "FEDCBAS\0" occurs twice (0x8C07941C,
  0x8C079440) and was refused as an unresolved relocation.

## Names (config/name_aliases.csv)

* `gd_party_name_level` (0x8C04D524) builds the VMS backup image of the save
  (`void *f(void *buf)`: syMalloc(0xD60) save block, BUS_BACKUPFILEHEADER, buMakeBackupFileImage,
  returns buf or a new block). Proposed: `gd_save_image_build`.
* `gamedata_04db0c` restores the game from a backup image (`void f(char *buf)`, data at buf+0x280).
  Proposed: `gd_save_image_load`.
* `gamedata_04d200` returns the player's max HP with equipment (`gd_hp_max`); `gamedata_04d31a`
  sums equipment stats (`gd_equip_stats`); `gamedata_04c73c/04c780/04c7c8` set/clear/test the
  "Mind discovered" bit (`gd_found_set/clear/test`); `gamedata_04ded4` returns the 4-bit
  dictionary state (`dict_get_raw`).

## Header / struct proposals (include/globals.h, gamedata.h)

Evidence: the matching C in src/gamedata/gamedata_04b4b4.c.

* `menu_b_8C2EDFB0` is one struct (`GameData`, 0x10D4 bytes; cleared with a byte loop of
  `sizeof`): f00 int, level s16 @4, stats s16 @6..@12 (0x0C max HP, 0x0E HP), exp **u32** @0x14
  (gd_exp_add compares with cmp/hi), money s32 @0x18, equip s16[4] @0x1C, found u8[9] @0x24
  (g_mind_discovered), count u16 @0x2E (g_memory_size), party s16[6] @0x30 (g_memory_roster),
  reserve s16[2] @0x3C (g_field_minds), dict u8[150] @0x40, chars MindRecord[66] @0xD6 (g_minds).
  The separate names stay valid as aliases; functions match with `B_8C2EDFB0.field` forms.
* `g_story_flags` is the head of a 0x48C struct (`GdFlags`): story u8[256], gvars s32[8] @0x100
  (g_gvars), items s32[144] @0x120 (g_items), playtime @0x364 (g_play_time), int @0x368, bits
  u16[64] @0x36C (g_bitflags16), u8[160] @0x3EC. **Accessing g_items / g_gvars / g_bitflags16 as
  separate arrays does not match** (gd_item_set, gd_var_set, 04cb14: the pool address is loaded
  after the value only for the struct-member form).
* `D_8C08B264..D_8C08B274` are one float struct (func_8c04e050 matches only as struct fields).
* MindRecord in gamedata.h: `resist[2]` @0x10 is accessed as two named fields; 0x3A (`dead`) is
  compared with 1 and used as "skip" flag; matches with named fields, not `s16 st[]` arrays.
* Save image types (SaveFile 0xD60, SaveGame @0x350, SaveChar 36 bytes) are in the C file; the
  signedness of each field is read off 04db0c's loads (extu.b vs not).

## Prototypes (functions.h, after verified_protos.py)

`void gd_item_add(int id, int n)`, `int gd_item_get(int id)`, `void gd_item_set(int id, int n)`,
`int gd_var_get(int)`, `void gd_var_set(int, int)`, `void gd_money_add(int)`,
`void gd_exp_add(int)`, `void dict_set_state(int id, char st)` (signed char: no extu on load),
`int dict_get_state(int)`, `int gamedata_04deb2(void)` (returns buCalcBackupFileSize(1,0,0xD60)),
`float gamedata_04c410(int slot)` / `float gamedata_04c44c(int slot)` (HP / MP ratio).
