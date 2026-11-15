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
