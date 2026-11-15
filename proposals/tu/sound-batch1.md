# Proposals from branch tu/sound-batch1

## TU splits

* **Split sound_06f8e8 into three files: {sound_06f8e8, sound_06f8fc, sound_06f920} | {main} | {sound_06fa9c ...}.**
  Evidence: in TU context sound_06f920's pool (B_8C2EDF78, sdSndSetPanMode) is deferred into main and main's
  first pool dump comes too early (EQUIV, not MATCH). Compiled as the first function of its own file, main gets
  its first pool dump exactly where the original has it (after the 4th BRA, 19 words), and its last pool
  (g_soft_reset..game_reset_init) only lands right after main when nothing follows it: main is a file of its
  own (main.c), and sound_06f920 ends a file (pool dumped at file end). The 3-function prefix links (`make` OK).
* **sound_06fa9c..sound_06fc00 is its own file: the game's copy of the SDK sample `sbinit.c`.**
  Compiled alone, all 4 MATCH (in the current TU: EQUIV/NEAR, sound_06fc00's pool is deferred past sound_06fc50).
  So the split is {sound_06f8e8, sound_06f8fc, sound_06f920} | {main} | {sound_06fa9c..sound_06fc00} | {sound_06fc50..}.

## Names (sound_06fa9c..sound_06fc00 = SDK Sample sbinit.c, USE_GDFS=1, FILES 8, BUFFERS 150)

* sound_06fb7c -> sbInitSystem(int mode, int frame, int count): set_imask(15), syHwInit, heap, njSetTextureMemorySize(0x15C000), njInitSystem, syHwInit2, pdInitPeripheral, syRtcInit, set_imask(0) -- the sample's order.
* sound_06fc00 -> sbExitSystem(void): gdFsFinish, syRtcFinish, pdExitPeripheral, njExitSystem, syMallocFinish, syHwFinish, set_imask(15).
* sound_06fa9c -> the sample's GDFS block as a function (sbInitGdFs?): `for (i = 8; i > 0; i--) err = gdFsInit(8, wk, 150, dir)`, then sys_06647a().
* sound_06fb26 -> heap init: syMallocInit(HEAP_AREA, HEAP_SIZE) from _BSG32_BGN.
* lib_8c0d0594 -> syBtExit (called after sbExitSystem on GD errors, as in the sample); lib_8c0ce2bc -> syMallocInit; lib_8c0ce316 -> syMallocFinish.
* B_8C552EE4 gdfswork, B_8C554278 gdfscurdir, B_8C53AEA4 gMapleRecvBuf, B_8C546EC4 gMapleSendBuf (pdInitPeripheral args).
* **sound_06fc50..sound_06ff50 is one file, sound_06ff60..sound_06ffe0 another.** Compiled alone, sound_06fc50..sound_06ff50
  (8 functions) all MATCH; sound_06ff50's pool (B_8C555C78) only lands right after it at file end. sound_06ff60.. alone:
  sound_06ffe0 MATCH and sound_06ff60 identical except for the hidden function below.
  Full proposed split of TU sound_06f8e8: {06f8e8,06f8fc,06f920} | {main} | {06fa9c..06fc00 sbinit} | {06fc50..06ff50 error box} | {06ff60,06ffd0,06ffe0 mem list}.
  Experiment: `tools/match.py sound_06f8e8 --src <slice>` where the slice keeps the header + those functions.

## Symbols

* New function **sound_06ffd0** at 0x8C06FFD0, 16 bytes (inside sound_06ff60's current extent, after its pool):
  `mem_d_8C08C29C->prev = mem_d_8C08C29C->next = mem_d_8C08C29C;` (asm D208 6322 6122 6022 2102 1301 000B 0009,
  pool word at 0x8C06FFF4). sound_06ff60 should end at 0x8C06FFD0.
* sound_06ff60 -> list-heap init `int (void *heap, int size)`: returns 0 for NULL/negative, aligns heap to 16,
  sentinel id -999 (0xFC19); mem_d_8C08C29C is `MemBlock *` {next, prev, id, size}.
* error_report(s32 code, char *msg): B_8C555C70 = code (index into D_8C08C28C name table), B_8C555C74 = msg (printed with "--%s--").
* sound_06fd9c -> message box draw (D_8C07AAC4 = `struct { char *line[3]; }[]` indexed by B_8C555C78; closes on pad pressed & 0x060E);
  sound_06ff2a/sound_06ff50/sound_06fd04 = set/get/clear of B_8C555C78; sound_06fd1c(id, int *width, int *lines).

## Prototypes

* draw_window_frame_inset(Rect *rect, int style, float z, int col) -- float is the 3rd argument (sound_06fd9c evaluates it between r6 and r5); functions.h has (u32, s32*, s32, s32).
* draw_rect_4color(Rect *rect, float z, int c0, int c1, int c2, int c3) (as in gfx obj_color_init.c); functions.h guess differs.

## levelup/exp_popup_update (all 6 MATCH, linked)

* exp_popup_show(s32 exp): "+N Exp." popup (task_create(0, 96, exp_popup_update, 0, 9, 0, 3, 0), sprintf "%3d", kind 1 plays se 23).
* levelup_051488 -> popup with "%3d/%3d" of (s16)gamedata_b_8C2EDFBE and gamedata_04d200() (kind 0); levelup_051594(ExpPopup *src) -> clones a popup (struct copy), returns Task *.
* levelup_051610 -> bouncing-letter task update; levelup_051780(Vec3f *pos, char *str, u32 color, int life) -> spawns one letter task per char (x + i*16, delay i*2).
* draw_ascii_string_scaled(char *s, int x, int y, int z, float scale, u32 col): float is the 5th argument (evaluated between the stacked col and r7). functions.h has (u32, s8 *, ...).
* draw_ascii_char1(int ch, int x, int y, int z, u32 col); menu_059338(Rect *, float z, int style, u32 col).
* Letter work: the floats at 0x80..0x9C are an array (`float f[8]`): `w->f[2] -= w->f[0]` matches only as array elements (source offset loaded first), named fields give the dest-first order.

## sound/sound_06e638

* **Split TU sound_06e638 at sound_06e960: {sound_06e638..sound_06e940 (+ hidden sound_06e892)} | {sound_06e960..}.**
  sound_06e960 is NEAR 12 in TU context (r2/r3 entry allocation swapped) but sound_06e960..sound_06ea6c all MATCH
  when sound_06e960 starts the file. Nothing in the TU calls sound_06e638..sound_06e940 (no xbsr into them), and
  they are battle-unit queries (battle_0327ce), not sound code.
* New function **sound_06e892** at 0x8C06E892, 112 bytes, hidden in sound_06e832's extent (sound_06e832 should end at
  0x8C06E892): `int (int id)`: 1 if any of unit's abilities[] (until < 0) has util_0742ea(ability) <= unit mp, else 0
  ("can cast anything"). Its pool words are 0x8C06E90A (0x00B0) and 0x8C06E90C (util_0742ea), inside sound_06e902's extent.
  Until it is in symbols.txt, tools/objects.py refuses a link directive past sound_06e7bc.
* battle_0327ce(int id) returns BattleUnit *; battle_0399c8(int slot, int id) == 1 when ability slot valid; util_0742ea(int ability) returns s16 MP cost.
* sound_06e638 = unit status, 06e6a4/06e6e0 = HP/MP percent, 06e740 = MP, 06e768(id, slot) = abilities[slot] or -1,
  06e7bc = unit can act (f_0E8 != 0, status bits 0 and 5 clear), 06e832 = status bit 0 set.
* sound_b_8C452A40 is `SePort[8]` (0x44 bytes: sdShot handle, state 0/1/2, no, bank, vol[2], pan[2], pitch[2], repeat, interval, timer, dirty bits, pan/pitch random ranges);
  sound_06e960(port, short no, short bank) arms a port, sound_06e9c0 = first free port, sound_06ea08 = open all ports, sound_06ea6c = per-frame port update.
* New function **sound_06f38a** at 0x8C06F38A, 44 bytes incl. pool + dead epilogue (hidden in func_8c06f368's extent; func_8c06f368 should end at 0x8C06F38A):
  `int (int ch) { return sound_b_8C452C60[ch].vol; }`. With sound_06e892 and sound_06f38a in symbols.txt every function of sound_06e638 MATCHes in TU context
  except sound_06e960 (split above) and sound_06f08c (below); the SHC listing of both hidden functions equals the original disassembly.
* sound_06f08c: NEAR 2, only the pool word pointing at its `void *bufs[3]` initializer (D_8C07AA70 = {0x8C452D80, 0x8C48ED80, 0x8C4CAD80}).
  match.py does not place const data that carries relocations. Proposed symbols for the three 0x3C000-byte BGM track buffers:
  B_8C452D80, B_8C48ED80, B_8C4CAD80 (C currently writes them as sound_b_8C452C60 + 0x120/0x3C120/0x78120).
* sound_b_8C452C60 is `BgmChan[3]` (0x60 bytes: state, ADXT handle, vol, ..., rate 44100 @0x20, track no @0x3C, file req @0x40, fade from/len/to/cnt @0x48..0x54, buf[] @0x58).
  B_8C52ED80 is `char [3][0x4060]` ADXT work (ADXT_Create matches only with `B_8C52ED80[i]`, not `B_8C52ED80 + i * 0x4060`).
* Names: sound_06f444 -> bgm_update (per-frame: load done -> ADXT_StartMem, fades); sound_06f558 -> bgm_vol_to_db `(v - 255) / 1.02f + -30.0f`;
  sound_06f694 -> bgm_set_out_vol (vol <= -280 -> -999, then lib_8c0c55ee = ADXT_SetOutVol); sound_06f64c -> bgm_destroy_all;
  sound_06eff4 -> bgm_create_all; sound_06f08c -> bgm_chan_init; sound_06f342 -> bgm_get_state; func_8c06f368 -> bgm_get_no; sound_06f278 -> bgm_pause(ch, sw);
  sound_06ec88 -> se_close_ports (bug kept: p++ only when the handle is open); sound_06ed00 -> se_play_pan; sound_06ee1c -> se_set_repeat(port, n, interval);
  sound_06ee54/sound_06ee98 -> random pan/pitch range; sound_06ef06/sound_06ef5c/sound_06efb0 -> se_set_pan/vol/pitch; sound_06eedc -> clamp to -128..127.
* SePort.bank is at 0x08 and .no at 0x0A (se_play_on: no >= 128 -> bank 1, no - 128); sdShotPlay(handle, bank, no, 0).
* file_load_afs(int dir, int no, void *buf, int, int); file_open(int dir, char *name, int, int, int); file_065ad8(char *name, int *size) returns the loaded buffer.
