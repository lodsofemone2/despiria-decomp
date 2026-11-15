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
