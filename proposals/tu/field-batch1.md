# Proposals from branch tu/field-batch1

## TU split: field_046334 is not a TU head
- `field_046334` alone: NEAR 10 (r2/r3 swapped in the first 5 stores). With
  `--prefix 'extern short zz[]; void zdummy(int n){ int i; for (i = 0; i < n; i++) { zz[i] = zz[i] * i; } }'`
  (a stand-in ending like `popup_text_create`, whose tail is a `for` loop) it is MATCH; with
  `--prefix 'void zdummy(void){ }'` still NEAR 10. Both `popup_text_create` and `field_046334` are
  used by the script label-box code (`script_label_show` / `sc_label_box`). Proposal: move the
  boundary back so `popup_text_create` (at least) heads the field TU (join
  popup_text_create,field_046334 = same). Until then nothing in field_046334 can be linked.

## encounter_check
- Still NEAR 2 after 6 more forms (&&/|| inversions, nested if with goto, if/else, cast).
