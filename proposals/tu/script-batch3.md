# script/script_get_string (batch 3) -- proposals

## TU boundary / head (experiment)

* `script_get_string` MATCHes both as the file head and after stand-ins of its real predecessors
  (`script_068040`, `script_06806c` from src/pad/pad_065208.c prepended via `--src`); the rest of the
  file is unchanged by the prefix (script_msg_show NEAR 7, item_message, msg_close identical). Register
  choice therefore does not decide whether the script VM file starts at `sys_067168` or here. No split
  proposed; no function in 0x8C06810C-0x8C06CD8A needed a file head.

## Header fixes (include/script.h, ScriptCtx) -- evidence: matched C in src/script/script_get_string.c

* 0x000 `short event`, 0x002 `short entry` (sc_goto_event, saveload_05eb74(slot, &event, &entry)).
* 0x008 `short *pc` (set to &f16e by script_06cd64), 0x010 `unsigned short *code` (code[1] read).
* 0x018 `unsigned short *str_index`, 0x01C `unsigned short *str_data` (script_get_string).
* 0x020 `int var[10]` (v9 = result), 0x060 `int args[64]`, 0x160 `int argc`.
* 0x168 `short`, 0x16E `short[]` (battle-AI code buffer), 0x370 `int` (wait frames for the caller).
* 0x374 `unsigned int cmd_step` (compared with cmp/hs in script_item_message).
* 0x378 `unsigned short area` (extu.w everywhere; area = room * 2 + 1).
* 0x37C `int work[4]` -- MUST be an array: script_portrait_load stores work[1] through
  `sc + 0x37C + r3` with r3 = 4 left from `argc >= 4`; with plain fields choice_run / portrait_alpha
  / msg_show do not match. work[2]/work[3] were f384/f388.
* 0x38C `Task *portrait[8]` (portrait[7] = 0x3A8 is the fade-out copy), 0x3AC `MsgWin msgwin[8]`
  (8 bytes: two Task *), 0x3EC `Task *bg`, 0x3F0 `Task *choice`, 0x3F4 `Task *fade`,
  0x3F8 `Task *letterbox`, 0x3FC `struct {short x, y;} slot_pos[50]`, 0x4C4 `int ctx_param`.

## Prototypes (callers in matched C)

* `void script_06cc3c(short w, short h, short *pos)` -- with int params script_item_message does
  not match (NEAR 4 -> MATCH when the params are short).
* `int script_06cd00(unsigned int area)`, `int script_06cd1e(unsigned int area)` (shlr).
* `void fade_retarget(Task *, int, int r, int g, int b, int a)`: the caller zero-extends the
  colour bytes (mov.b + extu.b); with `char`/`unsigned char` params (functions.h, verified from
  obj_color_init) sc_screen_tint is NEAR 21. Worth re-checking obj_color_init's declaration.
* `Task *model_create(float scale, int a, Vec3f pos)` (struct passed by value, sc_bg_load_show).
* `void sound_06ee54(short, int, int)` takes 3 args (Ghidra shows 4).
* Ghidra's names are swapped for the Ninja trig pair: `nj_sin` = njCos (0x8C0D4A44), `nj_sincos`
  = njSin (0x8C0D4A54) -- symbols.txt has the right names in column 2.

## Globals that only match as struct members

* Pad pointer `B_8C2EF608` as `{PadState *cur}` (script_msg_show reloads the pool address).
* `B_8C386564..70` as one `Rect` (item message box): with four scalars script_item_message has a
  register-rotation diff; `B_8C386580..8C` likewise (choice box).
* `g_mode_bits` (0x8C2EF3E4) = g_story_flags + 0x360 and `g_bitflags16` = + 0x36C: used as members
  of GdFlags (the gamedata file names 0x360 `f360`; it is the mode-bit word).
* `g_tex_slots[]` (0x8C17A600, 40 bytes): +0x0C is a sprite-parameter pointer and +0x18 an int count
  in sc_portrait_fx (master_create.c types +0x0C as `TexRect *rect[6]`).

## Hidden functions / symbols

* none found.
