# Proposals from tu/sys-batch1

## mem_alloc TU
- symbols: func_8c070184 (292 bytes) is 4 functions. Add `0x8C0701EA func_8c0701ea func mem` (list check: counts next-chain and prev-chain, returns 1 when equal; starts after func_8c070184's dead epilogue `7F0C 000B 0009`), `0x8C070260 func_8c070260 func mem` (`D_8C656068 = 0;`), `0x8C07026A func_8c07026a func mem` (calls lib_8c0ce31a(&a,&b), stores a in a 64-entry ring). All three compile byte-identical in src/mem/mem_alloc.c (checked against the ROM by address).
- symbols: data `0x8C656068` (ring index, `&= 63` in func_8c07026a) and `0x8C65606C` (int[64] ring) are missing from symbols.txt; C uses `D_8C656068` / `D_8C65606C`.
- names: mem_0700e4 -> mem_split (splits a free block at size+32, links new header after it, updates head->prev); mem_070144 -> mem_merge_next (merges blk with blk->next when both are free); func_8c070184 -> mem_check_frag? (returns 0 when two free blocks are adjacent); func_8c0701ea -> mem_check_links.
- struct MemBlock {prev, next, used, size, pad[4]} (0x20 header) as in src/mem/mem_alloc.c; mem_d_8C08C29C is `MemBlock *` (list sentinel).

## sys_init TU
- names: func_8c0703a4 -> sum of 5 slot widths (each <0 counts 500, else 4*n, +352); sys_07077c/func_8c070794/sys_0707a4 = or/set/get of D_8C08C2A4 (flags); sys_070752 returns sys_b_8C555CFC; sys_0707b4 -> boot logo (njSetTextureInfo/Name/LoadTexture on D_8C07C098, draws it 3 frames via sys_070880); sys_070880 -> draw_texture_rect (4 NJS_TEXTURE_VTX, njDrawTexture).
- types: B_8C6F35B8 is NJS_TEXLIST[] (matches only as `B_8C6F35B8->textures = ...`, see compiler idiom), B_8C6F35AC NJS_TEXNAME[], B_8C6F3580 NJS_TEXINFO, B_8C656180 NJS_MATRIX[64], B_8C657180 NJS_VERTEX_BUF[], B_8C655E58 Float[], B_8C655FF0 NJS_VIEW, B_8C555D00 NJS_LIGHT, movie_b_8C555CA0 NJS_CAMERA (all from sys_07045c's Ninja calls, which match).
- prototypes: game_init/sys_init return void; game_frame returns 1; sys_0707b4(int x, int y); sys_070880(int x, int y, int w, int h, Uint16 *tex); sys_070584(int a, int b) stores b->B_8C555CF4, a->B_8C555CF8.

## sys_0709bc TU
- TU split: a new file starts at sys_070ea8 (0x8C070EA8), the task system. Experiment: compiling sys_0709bc..draw_dialog_box as one file puts draw_dialog_box's last literal pool right after its epilogue as in the ROM (otherwise SHC defers it past sys_070ea8's `return 1;`), and sys_070ea8 then matches byte for byte including its dead `rts/nop`; in the combined file sys_070ea8 cannot match. Proposed TUs: sys_0709bc = sys_0709bc, sys_070a74, draw_dialog_box; task (new) = sys_070ea8 .. sys_071c16.
- symbols: sys_070ea8's extent (144 bytes) holds a second function at 0x8C070ED0 (`func_8c070ed0`: walks g_task_list, destroys and mem_free()s tasks with kill > 0). Its C is in src/sys/sys_0709bc.c; 4 halfwords NEAR (loop condition registers, same pattern as mem_alloc).
- types: D_8C07AEE8 is DialogDef[] {s16 item[8]} (16 bytes): sys_0709bc only matches with `DialogDef *p; p->item[i]` (`s16 *p; p[i]` loads i first). D_8C08C328 is DialogItem[8] {sprite, x, y, f0c, text_y, f14, line_y} (28 bytes); D_8C08C344 is just &D_8C08C328[1] (drop the symbol). D_8C08C2A8 is char *[] (text table).
- prototypes (draw_dialog_box's calls): draw_rect_4color(Rect *, f32 pri, u32 c0..c3); draw_window_frame_inset(Rect *, int style, f32 pri, u32 color); draw_line(int x0, int y0, int x1, int y1, f32 pri, u32 c0, u32 c1); print_text_desc(char *, TextDesc *); sprite_create_c(int id, f32 x, f32 y, f32 pri) returns Task * (callers OR flags at obj+0x60). draw_dialog_box(int n, int unused).
- names: sys_0709bc -> dialog_box_size(n, &w, &h); sys_070a74 -> dialog_box_close (B_8C6F35C0 = 0); sys_070ea8 -> task_init.
