# Remaining non-matching functions (handoff)

State: map pass 5 (2026-11-15), `main`. `make progress`: 1,264 of 1,372 game functions MATCH and are
linked from C (93.06 % of bytes). This file lists the 25 functions in TU files that do not MATCH. The
83 functions without a TU file are not game C: 81 of the 82 C runtime (`crt`) functions are now linked
from the SDK's `sh4nlfzn.lib` members (`make progress` column *library*, docs/library.md *Runtime
link*); still asm: `crt_075114` (atan2 or atan2f: byte-identical members, undecidable) and
`gfx_010000` (startup stub from strt1.obj + shinobi ov_main_ sections; no whole-member link). Both
are documented there, not here.

**Compiler release ruled out** (docs/compiler-versions.md, 2026-11-15): none of these 25 functions
improves with any of 10 other SHC releases (5.0 r10-r32, 5.1 r01-r13); 5.1 r04/r08 give the same
bytes as our r11 for every file, the others are worse. Do not spend tries on per-file compilers.

**Class** = the first differing halfword (`python3 tools/nonmatch_classes.py` re-derives it from
`build/progress_cache.json` after `make progress`):

* **i** register-only difference in the entry block: the allocator state carried in from the previous
  function (SHC starts a function at the last register the previous one allocated; a file head at r3).
* **ii** pool / layout: a PC-relative displacement, pool word or branch target differs first (often
  the knock-on of a later size difference), or an EQUIV whose own size differs.
* **iii** register-only difference later in the function.
* **iv** other: EQUIV by bsr displacement only (another function changes size).

Counts: i 4, ii 7, iii 12, iv 2 (23 NEAR, 2 EQUIV, 15,388 bytes). The **cause** column says what really differs when the first
difference is only a knock-on. Open problems referenced: docs/compiler.md *Open problems*.

| file | function | address | size | verdict | class | cause (first real difference) |
|---|---|---|---|---|---|---|
| src/battle/battle_03c480.c | battle_03f848 | 0x8C03F848 | 884 | NEAR 3 | iii | `B_8C2EBA30 = 0;` in case 1 takes r2/r3 where the ROM has r0/r2 (switch case entry state). |
| src/battle/battle_03c480.c | battle_0402d6 | 0x8C0402D6 | 486 | NEAR 24 | iii | `status & 0x11E` in case 12: ROM address r1 / mask r3 / value r2, ours r3/r2/r1. |
| src/battle/battle_03c480.c | battle_menu_abilities | 0x8C0404BC | 4328 | NEAR 66 | ii | Five battle_draw_bar calls: ROM copies the cursor rect y (`mov r0,r2; add r2,r5`), ours adds r0 directly; first diff is the pool shift this causes. |
| src/battle/battle_03c480.c | battle_st_exp_wait | 0x8C0430DC | 32 | NEAR 5 | i | r1/r2 swapped from the second allocation: carried-in state. |
| src/battle/battle_03c480.c | battle_st_exp | 0x8C0430FC | 64 | NEAR 6 | i | Same state as battle_st_exp_wait (follows it). |
| src/dennou/dennou_create.c | menu_05ba20 | 0x8C05BA20 | 900 | NEAR 24 | ii | `240 + x - wob + 12` folds to `x - wob + 252`; first diff is the branch shift. |
| src/dennou/dennou_create.c | menu_05c600 | 0x8C05C600 | 880 | NEAR 22 | ii | Same constant fold as menu_05ba20. |
| src/dennou/dennou_create.c | menu_05da10 | 0x8C05DA10 | 1020 | NEAR 54 | ii | At `case 2:` the ROM reloads the g_menu_work pool address, ours reuses r3 from the dispatch. |
| src/dennou/dennou_create.c | menu_05de0c | 0x8C05DE0C | 484 | EQUIV | iv | bsr displacement only (a function between caller and callee differs in size). |
| src/dennou/dennou_create.c | menu_05dff0 | 0x8C05DFF0 | 664 | EQUIV | iv | bsr displacement only. |
| src/saveload/saveload_create.c | saveload_06004c | 0x8C06004C | 484 | NEAR 2 | ii | The ROM keeps r0 = &B_8C2EF534 across its `bra next; nop`; ours reloads. |
| src/sys/sys_0664b4.c | script_run | 0x8C067860 | 444 | NEAR 5 | iii | g_field_task reload in case 62 restarts at r3, the ROM continues to r1. |
| src/sys/sys_0664b4.c | script_decode_operand | 0x8C067A1C | 98 | NEAR 6 | i | r2/r3 swapped from the first scratch use: carried-in state from script_run. |
| src/script/script_get_string.c | script_msg_show | 0x8C068132 | 710 | NEAR 7 | iii | case 2 `sc->work[0]--`: ROM keeps sc in r0 (offset r2, value r3), ours sc in r3, offset in r0. |
| src/script/script_get_string.c | sc_msg_close | 0x8C068B2C | 338 | NEAR 11 | iii | Open problem 1: `t != g_task_list` loop condition (ROM pool r1 ... local r3). |
| src/mem/mem_alloc.c | mem_alloc | 0x8C06FFF8 | 162 | NEAR 8 | iii | Loop condition `blk != D_8C08C29C` and the test after the loop: ROM (pool,value,local) = (1,2,3)/(2,1,3), ours (3,2,1)/(1,3,2). |
| src/mem/mem_alloc.c | func_8c070184 | 0x8C070184 | 102 | NEAR 4 | iii | Loop condition registers only (problem 1). |
| src/mem/mem_alloc.c | mem_0701ea | 0x8C0701EA | 118 | NEAR 23 | iii | Loop condition registers (problem 1), both sites (1,3,2) vs ours (2,3,1). |
| src/sys/sys_070ea8.c | sys_070ed0 | 0x8C070ED0 | 104 | NEAR 4 | iii | Loop condition registers only (problem 1). |
| src/sys/sys_070ea8.c | task_run_all | 0x8C070F38 | 1536 | NEAR 32 | i | Entry r2/r3 (first scratch use), then four list-head loop conditions (problem 1) and two pool dumps. |
| src/sys/sys_070ea8.c | task_create | 0x8C07154E | 914 | NEAR 36 | iii | `x == g_task_list` compares: ROM loads the pool address into r1 and reloads g_task_list after the test. |
| src/sys/sys_070ea8.c | func_8c0718e0 | 0x8C0718E0 | 114 | NEAR 4 | iii | Loop condition registers (problem 1) and the first pool dumped after `return t` here, after the `break` in the ROM. |
| src/sys/sys_070ea8.c | sys_071952 | 0x8C071952 | 50 | NEAR 2 | ii | Pool/rts layout (2 halfwords), knock-on of func_8c0718e0. |
| src/sys/sys_070ea8.c | sys_071988 | 0x8C071988 | 120 | NEAR 12 | ii | Loop condition registers only (problem 1); first diff is a pool displacement. |
| src/util/util_073e6c.c | pos_parse | 0x8C073EA4 | 352 | NEAR 94 | iii | -optimize=1 register assignment: s gets a scratch register (ROM r13), left a callee-saved one (ROM r5). |

## Tried and best hypothesis, per function

### src/battle/battle_03c480.c

* **battle_03f848** (NEAR 3, iii): first difference `8C03F9C0: mov #0,r0 \|\| mov #0,r2`.
  Tried: s8 array read for D_8C08A85B (fixed the pool), braced case 0, `else` around the counter, case 0 unbraced + case 1 braced, `if (1) break;`, goto/break at case 0 ends, `s32 *work`, `(x & 32) != 0`.
  Hypothesis: The registers SHC treats as busy at a case label follow the previous case's structure; the ROM needs r3 AND r1 live at case 1. Look for a case-0 shape (macro?) that leaves both busy.
* **battle_0402d6** (NEAR 24, iii): first difference `8C0403C0: mov.l 0x8c04044c,r1 \|\| mov.l 0x8c04044c,r3`.
  Tried: `a && (b && c)`, nested ifs both ways, `!= 0`, `(s & 0x11E) != 0`, operand swaps (fix2/battle).
  Hypothesis: Same reversed-order family as open problem 1 (allocation runs the other way); possibly a macro for the status test.
* **battle_menu_abilities** (NEAR 66, ii): first difference `8C040CEC: mov.w 0x8c040dda,r2 \|\| mov.w 0x8c040dd8,r2`.
  Tried: `y + i * 24`, `(s32)` cast, `->y`, plain struct global, s16 params; colour pushes fixed with 16 scalar u8 globals (529 -> 66).
  Hypothesis: The y operand is a separate temporary in the original (a local or a macro argument evaluated into a variable).
* **battle_st_exp_wait** (NEAR 5, i): first difference `8C0430E2: mov.l @r3,r1 \|\| mov.l @r3,r2`.
  Tried: File head (NEAR 5); 6 stand-ins: MATCH after `a = b + c;`; dead `if (0)`/`while (0)` with two assignments at rewards_items' end -> both MATCH but rewards_items NEAR 41 (+4-byte bra); code-free `0 && (...)`, `?:` do nothing (map pass 5).
  Hypothesis: The original battle_st_rewards_items ends two rotation steps further than ours with the same bytes; or something code-less between them.
* **battle_st_exp** (NEAR 6, i): first difference `8C043102: mov #0,r1 \|\| mov #0,r2`.
  Tried: see battle_st_exp_wait
  Hypothesis: Matches as soon as battle_st_exp_wait does (proven by the stand-in tests).
### src/dennou/dennou_create.c

* **menu_05ba20** (NEAR 24, ii): first difference `8C05BA5C: bf 0x8c05bb14 \|\| bf 0x8c05bb12`.
  Tried: ~35 forms: parens, casts, long/Sint32, unsigned (keeps the constants apart but loads 240 first, NEAR 3).
  Hypothesis: Open problem 2; maybe a macro with its own temporaries (`240 + x` computed into a local).
* **menu_05c600** (NEAR 22, ii): first difference `-:  \|\| mov.l @r15,r3`.
  Tried: as menu_05ba20
  Hypothesis: as menu_05ba20
* **menu_05da10** (NEAR 54, ii): first difference `8C05DB2C: bra 0x8c05ddf8 \|\| bra 0x8c05ddfc`.
  Tried: g_menu_work as struct member (whole fn NEAR 240, case 2 only 61), braces on cases 1/2, `(&g)[0]`, `g[0].`.
  Hypothesis: A label-binding construct at `case 2:` that ends register tracking (`do { } while (0)` idiom, fix2) is untried here.
* **menu_05de0c** (EQUIV, iv): first difference `bsr displacement only (1 bsr): a function between caller and callee differs in size`.
  Tried: -
  Hypothesis: MATCHes once menu_05ba20/05c600/05da10 have their sizes.
* **menu_05dff0** (EQUIV, iv): first difference `bsr displacement only (1 bsr): a function between caller and callee differs in size`.
  Tried: -
  Hypothesis: as menu_05de0c
### src/saveload/saveload_create.c

* **saveload_06004c** (NEAR 2, ii): first difference `8C06013C: mov.l @r0,r0 \|\| `.
  Tried: `while (0) { }` / `if (1) {} else {}` / `goto sw; sw:` for the bra (102 -> 2), braced cases 1/2, unreferenced label, `{ }`, `;`, `do { } while (0);`.
  Hypothesis: The empty dump may be SHC-internal (not a source construct); a form that binds no label but forces a dump.
### src/sys/sys_0664b4.c

* **script_run** (NEAR 5, iii): first difference `8C0679F0: mov.l 0x8c067a18,r1 \|\| mov.l 0x8c067a18,r3`.
  Tried: case 62 falls into `default: break;` (6 -> 5), nested if, `!= 0`, `||`/empty-then, early breaks, FieldWork member forms.
  Hypothesis: Same family as problem 1/4: a construct that keeps the rotation going across the test.
* **script_decode_operand** (NEAR 6, i): first difference `8C067A24: mov #0,r2 \|\| mov #0,r3`.
  Tried: File head NEAR 11; 5 stand-ins (best NEAR 5, map pass 5).
  Hypothesis: Fix script_run first (its last allocation decides this entry).
### src/script/script_get_string.c

* **script_msg_show** (NEAR 7, iii): first difference `8C06834E: mov.l @(r0,r15),r0 \|\| mov.l @(r0,r15),r3`.
  Tried: ~35 forms: `(&x[0])[0]--`, `(*sc).work[0]--`, `work[(int)0]`, `-= 1U`, casts, temporaries.
  Hypothesis: A macro for the counter decrement, or a differently typed work array.
* **sc_msg_close** (NEAR 11, iii): first difference `8C068C10: mov.l 0x8c068c4c,r1 \|\| mov.l 0x8c068c4c,r3`.
  Tried: struct-member g_task_list, block-scoped t/next (11), do-while-in-if (32); map pass 5: file head and +1/+3 predecessors leave (3,2,1).
  Hypothesis: Open problem 1.
### src/mem/mem_alloc.c

* **mem_alloc** (NEAR 8, iii): first difference `8C070062: mov.l 0x8c0700b0,r1 \|\| mov.l 0x8c0700b0,r3`.
  Tried: ~35 forms (open problem 1); map pass 5: sound_06ff60..06ffe0 C before it, sound_06ffe0 alone, 7 stand-ins (entry register moves as predicted, triple never), dead assignments in the loop body (-> (2,3,1), +4 bytes).
  Hypothesis: Open problem 1: state set at the loop-condition label inside the function; the entry-register lens does not explain it. mem_alloc's r3 entry fits a head (or the real sound file before it).
* **func_8c070184** (NEAR 4, iii): first difference `8C0701CC: mov.l 0x8c0701e0,r1 \|\| mov.l 0x8c0701e0,r3`.
  Tried: as mem_alloc; file cut at func_8c070184 / mem_free: unchanged.
  Hypothesis: Open problem 1.
* **mem_0701ea** (NEAR 23, iii): first difference `8C070208: mov.l 0x8c070224,r1 \|\| mov.l 0x8c070224,r2`.
  Tried: file cut at mem_0701ea: unchanged.
  Hypothesis: Open problem 1.
### src/sys/sys_070ea8.c

* **sys_070ed0** (NEAR 4, iii): first difference `8C070F1E: mov.l 0x8c070f34,r1 \|\| mov.l 0x8c070f34,r3`.
  Tried: file cut at sys_070ed0 (no sys_070ea8): unchanged; sys_070ea8 is a proven file head (override).
  Hypothesis: Open problem 1.
* **task_run_all** (NEAR 32, i): first difference `8C070F3E: mov.l 0x8c070f68,r2 \|\| mov.l 0x8c070f68,r3`.
  Tried: file head NEAR 165; 5 stand-ins worse (map pass 5).
  Hypothesis: Its entry follows sys_070ed0 (NEAR, problem 1); the loop conditions are problem 1.
* **task_create** (NEAR 36, iii): first difference `8C071568: mov.l @(28,r15),r1 \|\| mov.l @(28,r15),r3`.
  Tried: file cut at task_create: NEAR 147; problem 1 forms.
  Hypothesis: Open problem 1.
* **func_8c0718e0** (NEAR 4, iii): first difference `8C07193A: mov.l 0x8c07197c,r1 \|\| mov.l 0x8c07197c,r2`.
  Tried: for/while, else-if; file cut at func_8c0718e0: unchanged.
  Hypothesis: Open problem 1.
* **sys_071952** (NEAR 2, ii): first difference `-:  \|\| rts`.
  Tried: -
  Hypothesis: Follows func_8c0718e0.
* **sys_071988** (NEAR 12, ii): first difference `8C071994: mov.l 0x8c0719b4,r1 \|\| mov.l 0x8c0719a0,r1`.
  Tried: file cut at sys_071988: NEAR 13, triple unchanged.
  Hypothesis: Open problem 1.
### src/util/util_073e6c.c

* **pos_parse** (NEAR 94, iii): first difference `8C073EBE: mov.l 0x8c073f84,r13 \|\| mov.l 0x8c073f84,r7`.
  Tried: declaration order, parameter use, `-speed`, `register` (demotes), mask/bit locals (120 -> 94).
  Hypothesis: SHC -optimize=1 priority order (use counts / first use); try reordering statements that first use s and left.

## Map pass 5 experiments (entry-register lens)

* mem_alloc after the real C of sound_06ff60..sound_06ffe0 (one file), after sound_06ffe0 alone, after
  sound_06ffd0+06ffe0 and after 7 stand-ins: the ENTRY register follows the predecessor exactly as the
  rule predicts (r3 after `a = 0;`/the sound file, r2 after `a = b + 1;`, r1 after `a = b + c * d;`), but
  the loop-condition triple stays (3,2,1)/(1,3,2) in every case (ROM (1,2,3)/(2,1,3)).
* Files cut at func_8c070184, mem_0701ea, mem_free, sys_070ed0, task_run_all, task_create,
  func_8c0718e0, sys_071988, sc_msg_close (head, +1 and +3 predecessors): triples unchanged.
* Dead assignments in mem_alloc's loop body (1-4) or before the loop: at most (2,3,1), +4 bytes.
* Verdict: the lens explains entry registers and file heads (movie_072ab4 split) but not the
  list-head family; its state is set at the loop-condition label inside the function.
* Class-i functions: battle_st_exp_wait/battle_st_exp MATCH only two rotation steps past
  battle_st_rewards_items (stand-in or a dead two-assignment block that costs 4 bytes); no file
  boundary fits (head: NEAR 5). script_decode_operand and task_run_all: no head or stand-in
  matches; both follow a NEAR predecessor. No boundary change was proven for class i.
* Map changes made in pass 5: movie_072ab4 and movie_072db8 split off sys_071bdc (movie_072ac0's
  r3 entry = a file head; movie_072ca0's end pool), battle_ai_06d3d4 split off script_get_string
  (battle_ai_post_cmd's second pool after its rts = a file end; 9 EQUIV -> MATCH).
* Cut sweep over all 25 functions left (file ending right after the function / starting at it,
  everything else in the TU unchanged): no cut gains a MATCH anywhere. Caveat: a file cut before
  a same-file callee turns its `bsr` into `jsr`, so "end-after" is meaningless for functions that
  call later functions of their file (task_run_all, mem_alloc, script_run, ...).
