# proposals from tu/master-batch2 (TU master_create)

## TU split: master_create ends at 0x8C0481CC; field_set_view_range starts a new file
* Confirmed with the finished C: `src/master/master_create.c` cut into two files
  (master_create..master_0481b8 + the hidden empty function / field_set_view_range..title_04b32c):
  every function of the second file MATCHes in it except title_update and title_04acc4 (same NEAR
  as in the combined file), and field_set_view_range goes from NEAR 2 to MATCH.
* `field_set_view_range` (0x8C0481CC) is NEAR 2 in TU context (r1 instead of r2 for the task
  load) whatever precedes it (master_0481b8, master_0481b8 + the hidden empty function below),
  but MATCHes as the first function of a file:
  `match.py field_set_view_range --src <file with only field_set_view_range>` -> MATCH.
* The layout before it fits a file end: master_0481b8 code, its dead `rts/nop`, an empty function
  (`rts/nop` at 0x8C0481C4), then master_0481b8's pool word (B_8C2EDF80) at 0x8C0481C8 -- a pool
  dumped at the end of a file. Proposed: master_create = 0x8C047CE0-0x8C0481CC (12 functions with
  the hidden one), new TU `field_set_view_range` 0x8C0481CC-0x8C04B4B4 (or further splits).

## Hidden function
* 0x8C0481C4, 4 bytes, `void master_0481c4(void) {}` (`rts; nop`). Evidence: master_0481b8 has two
  `000B 0009` pairs after its `rts`; SHC's listing for
  `int master_0481b8(void){return B_8C2EDF80;} void master_0481c4(void){}` gives exactly
  code / dead rts / rts nop / pool, with field_set_view_range landing at 0x8C0481CC.
  For config/hidden_functions.csv.

## Header fixes
* `g_play_time` (0x8C2EF3E8) is `u32` (compared with `cmp/hs`), and it is the second member of a
  struct whose first member is `g_mode_bits` (0x8C2EF3E4): see "globals are struct members".
* B_8C2EDF90 / B_8C2EDF94 are ARGB colours (0xC04545D0, 0xC0202020), stored with `mov.l`:
  `u32`, not float as Ghidra shows.
* B_8C2EDF98 is a byte (`mov.b`).
* `field_turn_to(Task *task, float angle, int frames)`: r4 spilled first, then fr4, then r5
  (Ghidra had float first). `field_set_view_range(Task *, int, int)` returns int 1.
* `master_create`, `field_create` return `Task *`.
* FieldWork (field.h): 0x34 turn counter, 0x38 turn frame count (int, not `void *`),
  0x3C per-frame turn step (float), 0x40/0x44 view range floats (h, w; 1680 = panorama width).

## Globals are struct members (new idiom; may bear on compiler.md open problem 1)
A plain `extern T *g;` keeps the pool address of `g` in a register across statements and basic
blocks; the original reloads the pool word at every access in several places. Declaring the
global as a member of an extern struct reproduces that exactly:
* `B_8C2EDF68` is a 40-byte struct (master_create memsets 40 bytes from 0x8C2EDF68):
  +0 g_master_state, +4 g_field_task, +8 battle task (8C2EDF70), +0xC g_movie_flags,
  +0x10 (8C2EDF78, title copies it), +0x14 (8C2EDF7C), +0x18 (8C2EDF80), +0x24 texture load mask
  (8C2EDF8C). With separate globals master_st_field_load was NEAR 2, field_st_fade_in_setup NEAR 25,
  master_st_field NEAR 59; as struct members they MATCH / NEAR 1.
* `g_pad` (8C2EF608) as member 0 of a struct (`B_8C2EF608.cur`): field_st_idle NEAR 29 -> MATCH;
  needed in field_st_main, title_update, title_04af84.. too. compiler.md mentions game_frame and
  draw_dialog_box "reload `&g_pad` from a new pool word": worth retrying them with this.
* `g_mode_bits`/`g_play_time` (8C2EF3E4/8C2EF3E8) as one struct: fixes the reload after
  `g_play_time++` (earlier only `volatile` did).
* The mem/task pointer-global compare (open problem 1) has the same shape; not tried here.
For include/globals.h: these want struct declarations (names are mine: MasterGlobals, PadGlobals,
GameState in the C file).

## Other header / prototype findings (all from MATCHing C)
* `afs_find_by_name` is called with a `char *` (field_st_load_panorama) and with an int file
  number (title_04b32c): the original had no prototype; the TU declares `int afs_find_by_name();`.
* The original did not include SHC's <string.h> (its strcpy/strcmp macros expand to builtins);
  the TU declares memset/strcpy/strcmp/strlen itself.
* `sprite_create_child_a(int, int, float x, float y, float z, u32 color)` returns Task *;
  `sprite_create_child(int, int, float, float, float, u32, float, float)`;
  `sprite_create_b(int, float x, float y, float z, float, float sx, float sy)` returns Task *;
  `sprite_create_c(int, float, float, float)`; `sprite_draw(SpriteDraw *, float, Vec3f, Vec3f)`;
  `field_draw(u8 alpha, Vec3f pos, Vec3f size)`; `field_hotspot_test(PosFile *, HotspotQuery *, u32)`;
  `draw_sprite_uv_c(float *q, int slot, float z, u32 color)`; `menu_059338(IRect *, float z, int, u32)`;
  `draw_rect_4color(int *rect, float z, int c0..c3)`; `menu_0589e4(int *, int *, int, int, int, int, int, int)`;
  `print_text_wrapped_desc(char *, TextDesc *, int)`; `draw_ascii_string(char *, int x, int y, int z, u32)`.
* FieldWork 0x0C..0x1B is a sub-struct (HotspotQuery: x, hits, f14, cur, sel, f1A) passed to
  field_hotspot_test; 0x40/0x44 are the rot.y max/min (not w/h); 0x50 short[4], 0x58 short[4].
* TitleWork (title_b_8C2EDFAC, 0x50): task[3], int menu[5] at 0x0C (constant-index addresses
  compile as two adds, `&menu[2]` = `add #12; add #8`), int f20[5], buf 0x34, timer, fade, ...
* `D_8C08B214` is read as `D_8C08B214[0]` (array of char *; loads straight into r4).
* g_tex_slots (8C17A600): TexSlot +0x0C is an array of frame-rect pointers (`rect[k]`).
