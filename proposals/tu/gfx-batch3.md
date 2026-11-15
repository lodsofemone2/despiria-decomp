# gfx batch 3 (text_draw_string) proposals

## TU splits

* **New file at obj_model_init (0x8C0182D0).** obj_model_init is NEAR 4 after load_pos_file's real C
  (the `slot` range check gets r2/r3 swapped: `mov.l @(4,r15),r3; cmp/pz r3` in the original) and
  MATCHes as the first function of a file. Experiment: `/tmp/tools_gfx/headcut.py` turns every function
  body before obj_model_init into a prototype; `match.py obj_model_init --src <that file>` -> MATCH,
  and model_draw then MATCHes in the same head context. So text_draw_string ends with load_pos_file
  (0x8C0182D0) and a model file (obj_model_init .. at least model_draw) starts there.
