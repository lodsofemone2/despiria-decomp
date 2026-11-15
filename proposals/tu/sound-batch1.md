# Proposals from branch tu/sound-batch1

## TU splits

* **Split sound_06f8e8 into three files: {sound_06f8e8, sound_06f8fc, sound_06f920} | {main} | {sound_06fa9c ...}.**
  Evidence: in TU context sound_06f920's pool (B_8C2EDF78, sdSndSetPanMode) is deferred into main and main's
  first pool dump comes too early (EQUIV, not MATCH). Compiled as the first function of its own file, main gets
  its first pool dump exactly where the original has it (after the 4th BRA, 19 words), and its last pool
  (g_soft_reset..game_reset_init) only lands right after main when nothing follows it: main is a file of its
  own (main.c), and sound_06f920 ends a file (pool dumped at file end). The 3-function prefix links (`make` OK).
