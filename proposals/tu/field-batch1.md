# Proposals from branch tu/field-batch1

## TU split: field_046334 is not a TU head
- `field_046334` alone: NEAR 10 (r2/r3 swapped in the first 5 stores). With
  `--prefix 'extern short zz[]; void zdummy(int n){ int i; for (i = 0; i < n; i++) { zz[i] = zz[i] * i; } }'`
  (a stand-in ending like `popup_text_create`, whose tail is a `for` loop) it is MATCH; with
  `--prefix 'void zdummy(void){ }'` still NEAR 10. Both `popup_text_create` and `field_046334` are
  used by the script label-box code (`script_label_show` / `sc_label_box`). Proposal: move the
  boundary back so `popup_text_create` (at least) heads the field TU (join
  popup_text_create,field_046334 = same). Until then nothing in field_046334 can be linked.
  Everything after field_046334 MATCHes without a prefix (26/27), so the whole TU links as soon
  as its head is fixed.

## Prototypes (field_046334 TU)
- `Task *task_create(int prio, int work_size, TaskFunc update, int d, int layer, int f, int g, int h)` -- all calls in this TU.
- `void draw_sprite_uv(SprQuad *q, int tex, float z, int attr, int c0, int c1, int c2, int c3)`: field_046e04 / field_04723c pass the quad in r4, tex in r5, z in fr4, 1 in r6, four colours (r7 + stack). functions.h has `(f32, s32 *, ...)`.
- `void sys_071a34(Task *task, float a, float r, float g, float b)`: field_047924 passes fr4=1.0, fr5..fr7 = level.
- `void movie_0726b4(int id, int a)`, `void movie_0725d2(int id)`: field_047b56 (r4 = id, r5 = 0).
- `void sound_06efb0(int handle, int a, int b)`: field_04785c `sound_06efb0(se_play(22), 0x200, 0)`.

## Struct fields
- Task.obj (0x4C) points to a sprite object with r,g,b,a floats at 0x40/0x44/0x48/0x4C (field_047620 fills the fade start from them, field_04773a lerps them), visible flag s32 at 0x5C, s32 at 0x60, f32 at 0xA0 (func_8c047c68 scrolls it with the d-pad).
- Field effect work (0xD0 bytes, task_create size 0xD0): `f32 v[...]` at 0x80 must be an ARRAY (compound `v[3] += v[2]` reloads the destination offset, which named fields do not), step s32 at 0xCC.
- field table `field_d_8C08A3CC[]`: 0x24-byte records {s32 type; f32 r,g,b; f32 x,y,z; f32 f_1C, f_20} (field_046370 copies the light work head into slot n).
- PadState.pressed (0x0C) & 0x60E = "any confirm/cancel button" (field_047924, field_047b56).

## Names
- field_046370 / field_04655a: light-source tasks (orbiting light, fading flash) writing field_d_8C08A3CC[slot].
- field_047620 = sprite colour fade setup, field_04773a = its update; field_047924 = fade-in/hold/fade-out update, field_047a94 / field_047b24 its setup; field_047b56 = movie wait task (skippable), field_047c10 its setup.

## encounter_check
- Still NEAR 2 after 6 more forms (&&/|| inversions, nested if with goto, if/else, cast).
