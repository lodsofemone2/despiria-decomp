# Proposals from tu/shop-batch2 (util_073e6c, objdraw_04e0b0)

## util_073e6c: the first three functions are a separate, OPTIMISED file

* `util_073e6c` (0x8C073E6C), `util_073e9e` (0x8C073E9E) and `pos_parse` (0x8C073EA4) are not
  -optimize=0 code: no parameter spills, filled delay slots (`bf.s`, `rts; add #4,r15`),
  callee-saved r8-r14 for locals. They are an LZSS decoder (4 KB ring buffer B_8C6F3840 cleared
  in util_073e6c, start position 0xFEE, state struct B_8C6F4858; pos_parse is the decode step,
  util_073e9e returns B_8C6F4864).
* Experiment (shc by hand, same flags with `-optimize=1`): `int util_073e9e(void) { return
  B_8C6F4864; }` gives exactly `mov.l pool,r2; rts; mov.l @r2,r0` (the original); at
  -optimize=0 it cannot. util_073e6c at -optimize=1 gives the original's shape (store sequence
  `mov.l r4,@r1 .. mov.l r3,@(28,r1)`, `mov.l r5,@r15`), loop form still to adjust.
* So: split the TU at 0x8C074004. Proposed TU `lzss_073e6c` = util_073e6c..pos_parse
  (0x8C073E6C-0x8C074004, needs an -optimize=1 build option per TU, which the tools do not
  have yet); the O0 TU starts at `func_8c074004`.
* Evidence for the head: `func_8c074004` MATCHes as the first function of a file
  (`match.py util_073e6c --src <file without the 3 head stubs>`); with the three stubs in front
  it is only EQUIV (pool alignment).
* Until the split lands, nothing of this TU can be linked (the linkable prefix starts at the
  optimised head).

## objdraw_04e0b0: the file starts at least one function earlier, at func_8c04e050

* `objdraw_04e0b0` is NEAR 14 as the TU head (r2/r3 swapped from its first statement). With the
  real C of its predecessor `func_8c04e050` (0x8C04E050, today the last function of
  gamedata_04b4b4) as `--prefix`, it MATCHes:

      void func_8c04e050(float a, float b, float c, float d)
      { D_8C08B264 = c / 640.0f; D_8C08B268 = d / 480.0f; D_8C08B270 = a; D_8C08B274 = b; }

  Stand-ins (`void f(void) {}`, `int f(int *a) { return a[1]; }`) do not (NEAR 23 / 14).
  func_8c04e050 also writes D_8C08B264..D_8C08B274, the neighbours of objdraw's D_8C08B27C..
  D_8C08B2A0. Proposal: move the join gamedata_04b4b4 | objdraw_04e0b0 to before func_8c04e050
  (whether it starts even earlier was not tested).

## objdraw_04e0b0: the shop file starts at objdraw_04e800 (0x8C04E800), not at shop_create

* `objdraw_04e800` stores its 4 args to g_shop_work->0x90C..0x918 and is called only by shop
  functions (Ghidra: shop_create, shop_load, shop_050154 ... shop_050d0c).
* A file that starts at objdraw_04e800 (objdraw_04e0b0..objdraw_04e104 removed) gives
  objdraw_04e800, shop_create, shop_04e99a, shop_04e9e4 all MATCH; with the
  objdraw_04e104 stub in front, objdraw_04e800 is NEAR 13 (register choice), but with the real
  (NEAR) objdraw_04e104 C in front it MATCHes as well, so the bytes do not decide the boundary;
  the evidence is the call graph (only shop functions call it) and the g_shop_work access.
* Proposal: TU `objdraw_04e0b0` (or rather objdraw from func_8c04e050) ends after
  objdraw_04e104 (join 0x8C04E800 is `cut ok`); new TU `shop` from 0x8C04E800 to 0x8C050EC4;
  objdraw_04e800 could be renamed shop_04e800.

## What a split would make linkable (measured with --src)

* util: a file starting at func_8c074004 MATCHes func_8c074004..util_07435a..util_0746d4..
  util_074708 in order; first non-MATCH is util_074738 (NEAR 3), so the prefix
  func_8c074004..util_074708 would link (the join before util_074738 is `cut ok`).
* shop: a file starting at objdraw_04e800 MATCHes objdraw_04e800..shop_04f41c (14 functions);
  first non-MATCH is shop_04f50c (NEAR 7, register choice). The join after shop_04f41c is
  `cut ok`.

## Header / name proposals

* `g_itemdata` (8C6F4878) is `ItemData *` (0x50-byte records), `g_abidata` (8C6F487C) is
  `AbiData *` (0x58), `util_b_8C6F4884` -> 0x50-byte records with Stat5 at +0x14,
  `battle_b_8C6F4880` -> 0x5C-byte records; layouts in src/util/util_073e6c.c.
* `sprite_create_a(int, int, float x, float y, float z)`, `sprite_create_child(int, int, float,
  float, float, int color, float sx, float sy)`, `sprite_create_child_a(int, int, float, float,
  float, int color)`, `sprite_create_c(int, float, float, float)`,
  `print_text_wrapped_desc(char *, TextDesc *, int)`, `menu_0589e4` 8 ints, `menu_059176(int)`
  (from matched callers in objdraw_04e0b0.c).
* TextDesc is 0x18 bytes here (float scale at +0x14, set to 1.0f by shop_04f284).
* ShopWork: 0x8C0 int[6], 0x8D8 int[2] (`&w->pos[1]` is computed as +0x8D8 then +4, so it is an
  array), 0x90C char * (help text), 0x930 texture slot, 0x934/0x938 prev/next TaskFunc.
* util_0740d6 returns int (callers do not sign-extend), util_074338/util_074312/util_0742c8
  return short (util_074100 sign-extends the result).
