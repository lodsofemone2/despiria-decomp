# gfx batch 3 (text_draw_string) proposals

State: all 128 functions in C, 124 MATCH in TU context, linked through msgwin_is_done (26).
The 4 NEAR: msgwin_update (5) and overlay_draw (1) = the switch-default open problem (below);
obj_model_init (4) and model_draw (50) only because the file does not end where the original did.

## TU splits (experiments: /tmp/tools_gfx/headcut.py SRC FIRST [LAST] turns every function body
## before FIRST / after LAST into a prototype; `match.py <fn> --src <that file>`)

* **text_draw_string ends with load_pos_file (0x8C0182D0).** obj_model_init is NEAR 4 after
  load_pos_file's real C (the `slot` range check has r2/r3 swapped: the original starts with
  `mov.l @(4,r15),r3; cmp/pz r3`) and MATCHes as the first function of a file.
* **A model file obj_model_init .. model_apply_transform (0x8C0182D0-0x8C019210).** With
  obj_model_init as head, every function through model_apply_transform MATCHes. model_draw calls
  battle_lights_setup (0x8C019210, 0xEA8 bytes ahead) with `jsr`: with everything real C and
  battle_lights_setup in the same file SHC emits `bsr` (model_draw NEAR 50); with the file ending
  after model_apply_transform, model_draw MATCHes. Inside the file model_task_update / model_create /
  model_apply_transform reach model_set_motion / model_slot_motion / model_set_transform by `bsr`.
* **A third file from battle_lights_setup (0x8C019210): battle_lights_setup, battle_vars_reset**
  (both MATCH as a file head; battle_vars_reset is the last function of the current TU, the file may
  continue into the next TU).
* The module column says `sprite` from sprite_create_a (0x8C016810) on, but there is no file
  boundary there: draw_digit (0x8C016CC8) still reaches draw_sprite_uv_c with `bsr`, the ASCII and
  window-frame functions reach draw_sprite_uv_c / draw_window_frame / draw_sprite_rect with `bsr`,
  and everything up to load_pos_file MATCHes in one file.

## Prototypes / types (from matched C)

* `int text_draw_char(char *s, Font *font, Vec3 pos, Vec3 scale)`: a second Vec3 by value (text_draw_string
  copies two 12-byte structs). With it the old phase-2 C of text_draw_char MATCHes (was NEAR 115).
* `int text_draw_string(Font *font, Vec3 pos, Vec3 scale)`, `int text_draw_char_ex(char *s, SprFont *f,
  int angle, Vec3 pos, Vec3 scale)`, `int text_draw_char_scaled(SprFont *f, float angle, Vec3 pos, Vec3 scale)`.
* `void text_render(char *s, TextDesc *d, float scale, int flags)`; TextDesc = {float x, y, z;
  int font; int color; float scale} (24 bytes); text_render_desc(s, d, scale), text_render_at(s, x, y, z,
  scale, color, f10), print_text(s, x, y, color), print_text_c/ex, print_text_wrapped*(.., int n).
* `int sprite_draw(SprDrawObj *o, float ang, Vec3 pos, Vec3 scale)` (also sprite_draw_simple,
  sprite_draw_3d): two Vec3 by value, not one 20-byte struct.
* `void draw_sprite_uv(SprQuad *q, int tex, float z, int filter, Uint32 c0, c1, c2, c3)`;
  `draw_sprite_uv_c(q, tex, z, Uint32 col)`; `draw_window_frame(Rect *r, int style, float z, int col)`;
  `draw_ascii_string(char *s, int x, int y, int z, int col)`; `draw_ascii_char(char c, int x, int y, int z,
  float scale, int col)`; `tex_release(NJS_TEXLIST *tl, int n)`; `tex_slot_upload(int slot, int w, int h)`.
* `Task *model_create(float speed, int type, Vec3 pos)` (float first: fr4 is spilled before r4);
  `model_set_transform(NJS_MATRIX *m, Vec3 scale, Vec3 rot, Vec3 pos)`;
  `battle_lights_setup(Vec3 *ambient)` (njCnkSetEasyMultiAmbient(x, y, z)); ModelObj +0x7C is that
  ambient colour (obj_model_init sets 0.2), so `model_set_pos` is really "set ambient".
* `B_8C2EB594` is an `NJS_TEXNAME[59]` (filename / attr 0x800000 / texaddr = slot), initialised from
  `D_8C078530` (26 entries); `g_tex_slots` (8C17A600) is a 40-byte record {int w, h, f08;
  NJS_TEXANIM *anims[3]; int counts[3]; short loaded, f26}: B_8C17A604..B_8C17A626 are its fields.
* `sprite_d_8C0810A4` is an NJS_TEXLIST (D_8C0810A8 = its nbTexture); `D_8C0894CC` an NJS_TEXANIM;
  `_nj_texerr_` (NJS_TEXERRSTAT) members B_8C71F494..B_8C71F4A0.
* `model_d_8C0898FC[15]`: 0xB8-byte ModelSlot {.. void *bufs[11] @0x60; NJS_CNK_OBJECT *object @0x8C;
  NJS_TEXLIST *texlist @0x90; NJS_MOTION *motions[7] @0x94; NJS_MOTION *shape @0xB0; int loaded @0xB4}.

## Data

* overlay_draw's two Vec3 constants (D_8C078688 {0,0,0}, D_8C078694 {1,1,1}) are written as struct
  copies from extern consts: as initialised locals the file's C section has a gap (D_8C0784DC ..
  D_8C078688, i.e. the tex-slot table D_8C078530 and the "m %d/f %d MEM/TEX" formats are not defined in
  C) and cannot be placed. Same code either way. Defining the whole range in C would allow initialisers.

## Idioms found

* `for (...; k += step, n++)`: comma operands are emitted left to right; a body-final `n++` before the
  increment gives the other order (sprite_draw_3d).
* `x = c - y` with c already in a register can come out as `fneg; fadd` (draw_gauge) - no change needed.
* `ok |= req = f(...);` keeps a different register state from `req = f(...); ok |= req;` (the next
  call's function address lands in r2 instead of r3) (model_slot_load_afs and siblings).
* `if (a) { return x; } else if (b) { if (c) ... }`: the nested if in the else branch (not `b && c`)
  keeps the pool address register live (tex_cache_find); likewise `if (a && b) { if (c) f(); }`
  reuses the compared value as the argument (model_task_update).
* A one-case `switch (g) { case 1: ... break; default: break; }` reproduces `cmp/eq #1; bt; bra end`
  with the then-register state where `if (g == 1)` does not (overlay_draw).
* `goto end; end:` right before a `return` gives the original's `bra` to the next instruction
  (func_8c016f62).
* `&tbl[(int)f + 1]` compiles to `f*20 + base + 20` (index then +1 element folded after), matching
  sprite_draw_3d; `tbl + (int)f + 1` does not.
