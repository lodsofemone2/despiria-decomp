# Proposals from tu/sys-batch1

## mem_alloc TU
- symbols: func_8c070184 (292 bytes) is 4 functions. Add `0x8C0701EA func_8c0701ea func mem` (list check: counts next-chain and prev-chain, returns 1 when equal; starts after func_8c070184's dead epilogue `7F0C 000B 0009`), `0x8C070260 func_8c070260 func mem` (`D_8C656068 = 0;`), `0x8C07026A func_8c07026a func mem` (calls lib_8c0ce31a(&a,&b), stores a in a 64-entry ring). All three compile byte-identical in src/mem/mem_alloc.c (checked against the ROM by address).
- symbols: data `0x8C656068` (ring index, `&= 63` in func_8c07026a) and `0x8C65606C` (int[64] ring) are missing from symbols.txt; C uses `D_8C656068` / `D_8C65606C`.
- names: mem_0700e4 -> mem_split (splits a free block at size+32, links new header after it, updates head->prev); mem_070144 -> mem_merge_next (merges blk with blk->next when both are free); func_8c070184 -> mem_check_frag? (returns 0 when two free blocks are adjacent); func_8c0701ea -> mem_check_links.
- struct MemBlock {prev, next, used, size, pad[4]} (0x20 header) as in src/mem/mem_alloc.c; mem_d_8C08C29C is `MemBlock *` (list sentinel).
