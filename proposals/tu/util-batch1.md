# Proposals from tu/util-batch1 (util color_rgba_to_argb, movie movie_stop_all)

## Symbols
* ADD `0x8C07319E util_07319e` (function, 82 bytes, util TU color_rgba_to_argb): hidden inside
  util_0730f0's extent; starts `7FEC 1F44 1F53` after util_0730f0's pool + dead epilogue, its pool word
  0x8C07B220 sits at 0x8C073200 inside util_0731f0. C in src/util/color_rgba_to_argb.c compiles
  byte-identical at that address (`int util_07319e(char *digits, int n)`: sum of digits[j] * D_8C07B220[i]).
  Until it is added, util_0730f0 reads NEAR (extent ends at the new function) and the link stops at util_073024.
* `D_8C07B220` -> `g_pow10` (int[]): util_07319e multiplies a digit string by it, util_07322c divides by it.

## Prototypes
* `unsigned int util_0730f0(unsigned int a, unsigned int b, float t)`: per-byte lerp of two packed colours (caller sc_bg_fade) -> `color_lerp_packed`.
* `int util_0731f0(int n)`: number of decimal digits of n -> `int_digit_count`.
* ADD `0x8C073DFE util_073dfe` (function, 110 bytes, last of TU color_rgba_to_argb): hidden after
  func_8c073db8's dead epilogue (`7FEC 1F44 1F53`). `void util_073dfe(int *list, int n)`: packs the
  non-negative entries to the front and fills the rest with -1; compiles byte-identical at that address.
  With both symbols added the TU is 21 MATCH + 2 NEAR (util_07330c, util_0737c0) and links through util_0731f0.
* `D_8C07B240` / `D_8C07B250`: sprintf formats of format_playtime (h, m, s) and func_8c07364c (s, 1/100 s).

## Prototypes / names (util)
* `int util_0733e0(char *list, char *key)`: index of a 2-byte code in a 0-terminated list of pairs, -1 if absent.
* `int util_073432(char *s, int width)` / `util_07347c`: x offset to centre s in width (24 px full-width / 16 px glyphs) -> `text_center_x24`, `text_center_x16`.
* `char util_0734bc(char *s)`, `void util_073504(char *s, char c)`, `void util_07354e(char *s, char *ext)`: get / set the character before '.', replace the 3-char extension.
* `void func_8c07364c(char *buf, int frames)` -> `format_seconds_centi` (frames < 3000: s and hundredths).
* `int util_0736bc(unsigned short bcd)` -> `bcd_to_int` (4 BCD digits).
* `int util_073780(int n)`: random in [-n, n) without 0 -> `random_signed_nonzero`.
* `void util_0737c0(int mode, Pos16 *pos)`: random popup position by mode 0-5 (caller popup_text_create); `Pos16 { short x, y; }` -- the field form is needed (array indexing gives a different register cache, 81 vs 2 differing halfwords).
* `void func_8c073a08(float, float, float, float, float)`: empty stub.
* `util_073a2a` / `unsigned int util_073a3c(void)` -> `prof_begin` / `prof_end_us` (syTmrGetCount into B_8C6F383C, syTmrCountToMicro(syTmrDiffCount)).
* `SortItem { int id; float key; }`: `util_073a74(u16 lo, u16 hi, SortItem *a)` insertion sort -> `sort_items_insertion`; `func_8c073b3c(SortItem *, SortItem *)` -> `sort_item_swap`; `util_073b74(short lo, short n, SortItem *a)` quicksort with explicit stack, falls back to the insertion sort -> `sort_items`.
* `int func_8c073db8(int a, int b, float scale)`: re-centre a span of length b scaled by scale.
* `util_0734bc` returns `char` (mov.b, no extend), not `int` as src/movie declares it; `char util_0734bc(char *name)`.

## movie (TU movie_stop_all)
* ADD `0x8C072A86 movie_072a86` (46 bytes, hidden at the end of movie_service's extent): `for (i = 1; i < 4; i++) func_8c07245e(i);` -- byte-identical.
* ADD `0x8C072AC0 movie_072ac0` (316 bytes incl. pools, inside movie_072ab4's extent): debug camera from g_pad->held (0x40/0x80 rotate ry +-2 wrapping at 360, 0x10000 + 0x10/0x20 zoom dist 15..60, else rx -60..60). NEAR (pool dump + one register reload, see C comment).
* ADD `0x8C072F44 movie_072f44` (inside movie_072eb4's extent): `void (u8 a, u8 r, u8 g, u8 b, u32 *out)` packs ARGB -- byte-identical.
* TU head: movie_stop_all is EQUIV only with a stand-in predecessor (`--prefix 'extern int zz; void zdummy(int a){ zz = a; }'`). sys_071c16 calls movie_0724b4 with jsr, so it is in another file; something else preceded movie_stop_all in movie.c, or the head is wrong. Blocks linking the movie TU.
* Movie struct (0x108): 0x40 srf_buf, 0x44 srf_size (mwPlySetSrfPntBuf args), 0x48 adxf handle (closed by movie_0728e4 via lib_8c0c6ab8 = ADXF_Close?), 0x4C nsrf, 0x50 `MvQuad quad[9]` (float x, y, w, h, z; 20 bytes), 0x2C state (0 idle, 1 starting, 2 playing), 0x30 short_name / auto-stop flag, 0x38 bit 0 = destroy at end, 0x3C bit 0 = no skip, 0x104 passed to vt+0x2C every frame.
* MwPlyVt: +0x20 `int get_stat(ply)` (2 = playing, 3/4 = ended), +0x2C `void f2c(ply, int)`.
* `D_8C08C514` -> `g_movie_cam` (`MvCam { float px, py, pz, rx, ry, dist, fov; }`): movie_072bfc(ry, rx, dist) / movie_072c3c(x, y, z) setters, movie_072c7c reset, movie_072ca0 applies it to the Ninja camera movie_b_8C555CA0.
* Names: func_8c07245e -> `movie_destroy`, movie_0724f0 -> `movie_is_active`, movie_072550 -> `movie_get_short_name`, movie_07257e -> `movie_set_loop`, movie_0725d2 -> `movie_skip`, movie_07267c / 0726b4 / 0726e8 -> setters for 0x104 / 0x3C / 0x38, movie_07271c -> `movie_set_video_sw`, func_8c07275c / func_8c0727ec -> `movie_set_disp` / `movie_set_disp_centered` (idx, x, y, z, w, h), movie_0728e4 -> `movie_close_adxf`, movie_072db8 -> `reloc_offsets` (adds the table base to entries <= 0xFFFFFF until a non -1 large entry), movie_072e0e -> `next_set_bit_cyclic`, movie_072e7e -> `argb_to_bytes`, movie_072eb4 -> `argb_to_floats`, movie_072fa0 -> `rgba_pack_argb`.
