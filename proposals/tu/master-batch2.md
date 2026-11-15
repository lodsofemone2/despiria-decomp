# proposals from tu/master-batch2 (TU master_create)

## TU split: master_create ends at 0x8C0481CC; field_set_view_range starts a new file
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
* `g_play_time` (0x8C2EF3E8): `volatile u32`, not `s32`. master_st_field compares it with
  `cmp/hs` (unsigned) and reloads it right after `g_play_time++` (only `volatile` gives the reload;
  ++ / += 1 / = +1 / unsigned cast tried). The C uses the alias `B_8C2EF3E8`.
* B_8C2EDF90 / B_8C2EDF94 are ARGB colours (0xC04545D0, 0xC0202020), stored with `mov.l`:
  `u32`, not float as Ghidra shows.
* B_8C2EDF98 is a byte (`mov.b`).
* `field_turn_to(Task *task, float angle, int frames)`: r4 spilled first, then fr4, then r5
  (Ghidra had float first). `field_set_view_range(Task *, int, int)` returns int 1.
* `master_create`, `field_create` return `Task *`.
* FieldWork (field.h): 0x34 turn counter, 0x38 turn frame count (int, not `void *`),
  0x3C per-frame turn step (float), 0x40/0x44 view range floats (h, w; 1680 = panorama width).
