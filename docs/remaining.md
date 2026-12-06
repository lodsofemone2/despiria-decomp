# Remaining non-matching functions (handoff)

State: 2026-11-15, `main`. `make progress`: 1,289 of 1,372 game functions MATCH and are linked from C (96.66 %).
STAND-IN: battle_alua_flee is linked from C since 2026-11-15 with one tagged non-original line (owner decision); the entry below is kept as the record of the search for the original form. The only asm left is the startup stub and the ambiguous atan2.
battle_alua_flee: the only game function left. The
83 functions without a TU file are not game C: 81 of the 82 C runtime (`crt`) functions are linked
from the SDK's `sh4nlfzn.lib` members (`make progress` column *library*, docs/library.md *Runtime
link*); still asm: `crt_075114` (atan2 or atan2f: byte-identical members, undecidable) and
`rom_entry_start` (startup stub from strt1.obj + shinobi ov_main_ sections; no whole-member link). Both
are documented there, not here.

Round 4 solved saveload_st_save_select (`if (0) { } else { switch }`: docs/compiler.md *round 4*; the
file links whole, 30/30). Round 3 solved six: battle_st_exp_wait + battle_st_exp (real s16 prototype of battle_draw_reward_exp in
scope), battle_menu_abilities (real s16 battle_draw_bar prototype + `p.y + i * 24`), script_run +
script_decode_operand (nested if + struct-member global in case 62), pos_parse (-optimize=1
register priority: use pattern per statement, globals direct, `int i` first). vmu_init (55/55) and
lzss_init (4/4) now link whole. Idioms: docs/compiler.md. Round 2 solved the list-head family and
the unfolded constant; map fixes sys_071984 (dropped) and util_073ff6 (added).

**Compiler release ruled out** (docs/compiler-versions.md, 2026-11-15): none of these functions (25 at the time)
improves with any of 10 other SHC releases (5.0 r10-r32, 5.1 r01-r13); 5.1 r04/r08 give the same
bytes as our r11 for every file, the others are worse. Do not spend tries on per-file compilers.

**Class** = the first differing halfword (`python3 tools/nonmatch_classes.py` re-derives it from
`build/progress_cache.json` after `make progress`): **i** entry-block register difference (state
carried in from the previous function), **ii** pool / layout (displacement, pool word or branch
target), **iii** register-only difference later in the function, **iv** EQUIV by bsr displacement.

| file | function | address | size | verdict | class | cause (first real difference) |
|---|---|---|---|---|---|---|
| src/battle/battle_03c480.c | battle_alua_flee | 0x8C03F848 | 884 | NEAR 3 | iii | `B_8C2EBA30 = 0;` in case 1 takes r2/r3 where the ROM has r0/r2: break state before `case 1:` + r0 preference on the zero. |

## Tried and best hypothesis, per function

* **battle_alua_flee** (NEAR 3, iii): first difference `8C03F9C0: mov #0,r0 \|\| mov #0,r2`.
  * **ROM, case 1 then-part:** `mov #0,r0; mov.l pool,r2; mov.l r0,@r2; mov #100,r1; mov.l pool,r0;
    mov.l r1,@r0` (value, address | value, address = 0,2 | 1,0). Plain `mov.l` stores, nothing that
    forces r0; pool words are the exact addresses 0x8C2EBA30 / 0x8C2EDD64. The flag D_8C08A85B is the
    top byte of the 0x38-byte object battle_d_8C08A824; r0 last held it, dead after `tst #32`.
  * **Proven cause:** the registers follow what precedes `case 1:` (docs/compiler.md *round 4*):
    `}` / label / `return` / `goto` / fall-through give 2,3 | 1,0 (the current file); a statement +
    `break;` (unbraced case 0) gives the break state 1,2 | 0,1. The ROM is the break state plus an
    **r0 preference on the zero value**.
  * **Known byte-exact but implausible form (NOT committed):** case 0 unbraced and
    `battle_b_8C2EDD64 = 100 | (B_8C2EBA30 = 0);` gives MATCH (file 57/57); `(B = 0) | 100` and
    `100 ^ (B = 0)` too (`or`/`xor #imm` need r0; the operation folds away). Wanted: a plausible
    form (macro?) whose zero feeds an r0-only immediate (`or`/`xor`/`and`/`tst`/`cmp/eq #imm`) and
    folds away.
  * **Tried, rounds 1-4 (NEAR in brackets; no gain unless noted):**
    * Flag: s8 array read for D_8C08A85B (fixed the pool, kept); struct member, 2D array, cast,
      base+55 forms; 17 condition forms incl. `(x & 32) != 0`.
    * Case 0: braced/unbraced, `else` around the counter, `if (1) break;`, early `break` (4),
      goto/return/loops/nested switch/`if (1)`/`if (0)` breaks/dead code after break/do-while with
      inner break at its end, block-local `x` (26), double braces; 25+ shapes give only the two
      states above. A do-while label before case 1 gives 3,2 | 1,0 (NEAR 2).
    * Case 1: 10+ forms (expression statements, `&&` (NEAR 2), `?:`, comma, chained), `++` / `+= 1`,
      zero-literal and cast forms, `(&B)[0]`, `*&B`, `&= 0`, `*= 0`, `^=`, constant-expression zeros
      (fold before allocation); `G2 = G1 | 100` after `G1 = 0` (reloads G1); bitfield, float,
      pointer, volatile declarations (volatile cast swaps the store order); unused block-local;
      `100 - (B = 0)`, `(B = 0) + 100`, `100 * (B = 0 + 1)`, comma `D = (B = 0, 100)` (5); 100 in a
      function / block / `do`-local (stack code, 156-235); reversed store order (11);
      `if (0) { } else { stores }` (157, extra `bra`); case-1 `do { ... } while (0);` (2).
    * Elsewhere: `s32 *work` / s32 / char* / u32 / removed, pre-switch forms of the `work` load,
      switch operand casts, a struct for the escape globals (worse), `f_11C != 0`, text_center_x's
      real s16 prototype, dead `if (0)` probes. Permuter 15.5 + 12 min: NEAR 2 via implausible forms.
    * 100 appears four times in the ROM function (rand argument, case 0 clamp and `f_11C` override,
      this store): no evidence of a shared local.
  * Fast experiments: `tools/experiments/f848/` (small test compiles, under a second each).

## Map pass 5 experiments (entry-register lens)

* mem_alloc after the real C of mem_init..sound_06ffe0 (one file), after sound_06ffe0 alone, after
  mem_reset_list+06ffe0 and after 7 stand-ins: the ENTRY register follows the predecessor exactly as the
  rule predicts (r3 after `a = 0;`/the sound file, r2 after `a = b + 1;`, r1 after `a = b + c * d;`), but
  the loop-condition triple stays (3,2,1)/(1,3,2) in every case (ROM (1,2,3)/(2,1,3)).
* Files cut at mem_check_coalesced, mem_check_links, mem_free, task_reap_killed, task_run_all, task_create,
  task_iter_first, task_count_or_kill_type, sc_msg_close (head, +1 and +3 predecessors): triples unchanged.
* Dead assignments in mem_alloc's loop body (1-4) or before the loop: at most (2,3,1), +4 bytes.
* Verdict: the lens explains entry registers and file heads (movie_cam_init split) but not the
  list-head family; its state is set at the loop-condition label inside the function.
* Class-i functions (all MATCH since round 3): battle_st_exp_wait/battle_st_exp needed only the
  real prototype of battle_draw_reward_exp (the caller's exit state changed, not its bytes);
  script_decode_operand matched with script_run. No boundary change was needed for class i.
* Map changes made in pass 5: movie_cam_init and reloc_offsets split off movie_init_sofdec (movie_cam_pad_update's
  r3 entry = a file head; movie_cam_apply's end pool), battle_ai_find_status split off script_get_string
  (battle_ai_post_cmd's second pool after its rts = a file end; 9 EQUIV -> MATCH).
* Cut sweep over all 25 functions left at the time (file ending right after the function / starting at it,
  everything else in the TU unchanged): no cut gains a MATCH anywhere. Caveat: a file cut before
  a same-file callee turns its `bsr` into `jsr`, so "end-after" is meaningless for functions that
  call later functions of their file (task_run_all, mem_alloc, script_run, ...).

## Permuter results (tools/permute.py, 2026-11-15; docs/permuter.md)

Best score per function (0 = MATCH; candidates in `build/permute/<fn>/`, not committed unless MATCH).
Score = NEAR halfwords + size difference, summed over the scored functions.

| function | baseline | best | minutes | result |
|---|---|---|---|---|
| script_msg_show | 7 | 0 | 1.6 | MATCH, committed: braced case 1 body |
| battle_check_mind_abils | 24 | 0 | 2.7 | MATCH, committed: case 12 `f_0BA != 0` + nested `if (status & 0x11E)` (each alone: 24) |
| menu_st_item_target | 58 | 0 | 1.6 | MATCH, committed: `int cnt` block-local in braced case 1 + no `break;` after the last case (each alone: 54 / 14); menu_st_equip, menu_st_minds MATCH with it |
| battle_alua_flee | 3 | 2 | 15.6 | not committed |
| sc_msg_close | 11 | 4 | 12.8 | not committed; lead below |
| task_iter_first | 4 | 3 | 13.7 | not committed; lead below |
| menu_draw_equip_list | 22 | 10 | 14.4 | not committed |
| menu_draw_item_list | 24 | 13 | 21.2 | not committed |
| battle_st_exp_wait (+ battle_st_exp) | 11 | 10 | 12.0 | superseded: MATCH by hand in round 3 (prototype) |
| pos_parse | 96 | 41 | 18.2 | superseded: round 3 permuter from the NEAR 9 hand form found `int i` first: MATCH |
| saveload_st_save_select | 2 | 2 | 12.0 | no gain; MATCH by hand in round 4 |
| script_run (+ script_decode_operand) | 11 | 11 | 12.0 | no gain; MATCH by hand in round 3 |
| mem_alloc | 8 | 8 | 12.0 | no gain |
| mem_check_coalesced | 4 | 4 | 12.0 | no gain |
| task_reap_killed | 4 | 4 | 12.0 | no gain |
| battle_menu_abilities | 68 | 68 | 12.0 | no gain; MATCH by hand in round 3 (prototype) |

Not run: mem_check_links, task_run_all, task_create, task_iter_next, task_count_or_kill_type.

Hand transfers of the two new fixes (one try each, all unchanged or worse): menu_draw_item_list / menu_draw_equip_list
with wob block-local (24 / 22); battle_alua_flee `f_11C != 0` (3); battle_menu_abilities explicit
`!= 0` on the four flag tests (66 -> 252); battle_st_exp_wait `B_8C2EDB80 != 0` (5).

List-head family (open problem 1): SOLVED by hand in round 2 (sentinel compared by the address of the
head's first member; docs/compiler.md), all nine MATCH. The permuter leads that stood here
(`g_task_list != (int)t`, NEAR 4) are obsolete.
