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
