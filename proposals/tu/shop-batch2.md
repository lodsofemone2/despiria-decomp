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
