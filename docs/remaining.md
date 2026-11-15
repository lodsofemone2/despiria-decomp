# Remaining non-matching functions (handoff)

State: round 2 (2026-11-15), `main`. `make progress`: 1,281 of 1,372 game functions MATCH and
are linked from C (95.10 % of bytes). This file lists the 8 functions in TU files that do not MATCH. The
83 functions without a TU file are not game C: 81 of the 82 C runtime (`crt`) functions are now linked
from the SDK's `sh4nlfzn.lib` members (`make progress` column *library*, docs/library.md *Runtime
link*); still asm: `crt_075114` (atan2 or atan2f: byte-identical members, undecidable) and
`gfx_010000` (startup stub from strt1.obj + shinobi ov_main_ sections; no whole-member link). Both
are documented there, not here.

Round 2 solved open problems 1 and 2 (docs/compiler.md): the list-head family (mem_alloc,
func_8c070184, mem_0701ea, sys_070ed0, task_run_all, task_create, func_8c0718e0, sys_071988,
sc_msg_close) and the unfolded constant (menu_05ba20, menu_05c600) all MATCH. Two map fixes:
sys_071984 dropped (sys_071952's dead epilogue; sys_071952 MATCH), util_073ff6 added at 0x8C073FF6
(hidden empty function after pos_parse; MATCH).

**Compiler release ruled out** (docs/compiler-versions.md, 2026-11-15): none of these functions (25 at the time)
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

Counts: i 3, ii 2, iii 3 (8 NEAR, 6,672 bytes). The **cause** column says what really differs when the first
difference is only a knock-on. Open problems referenced: docs/compiler.md *Open problems*.

| file | function | address | size | verdict | class | cause (first real difference) |
|---|---|---|---|---|---|---|
| src/battle/battle_03c480.c | battle_03f848 | 0x8C03F848 | 884 | NEAR 3 | iii | `B_8C2EBA30 = 0;` in case 1 takes r2/r3 where the ROM has r0/r2 (switch case entry state). |
| src/battle/battle_03c480.c | battle_menu_abilities | 0x8C0404BC | 4328 | NEAR 66 | ii | Five battle_draw_bar calls: ROM copies the cursor rect y (`mov r0,r2; add r2,r5`), ours adds r0 directly; first diff is the pool shift this causes. |
| src/battle/battle_03c480.c | battle_st_exp_wait | 0x8C0430DC | 32 | NEAR 5 | i | r1/r2 swapped from the second allocation: carried-in state. |
| src/battle/battle_03c480.c | battle_st_exp | 0x8C0430FC | 64 | NEAR 6 | i | Same state as battle_st_exp_wait (follows it). |
| src/saveload/saveload_create.c | saveload_06004c | 0x8C06004C | 484 | NEAR 2 | ii | The ROM keeps r0 = &B_8C2EF534 across its `bra next; nop`; ours reloads. |
| src/sys/sys_0664b4.c | script_run | 0x8C067860 | 444 | NEAR 5 | iii | g_field_task reload in case 62 restarts at r3, the ROM continues to r1. |
| src/sys/sys_0664b4.c | script_decode_operand | 0x8C067A1C | 98 | NEAR 6 | i | r2/r3 swapped from the first scratch use: carried-in state from script_run. |
| src/util/util_073e6c.c | pos_parse | 0x8C073EA4 | 338 | NEAR 90 | iii | -optimize=1 register assignment: s gets a scratch register (ROM r13), left a callee-saved one (ROM r5). |

## Tried and best hypothesis, per function

### src/battle/battle_03c480.c

* **battle_03f848** (NEAR 3, iii): first difference `8C03F9C0: mov #0,r0 \|\| mov #0,r2`.
  Tried: s8 array read for D_8C08A85B (fixed the pool), braced case 0, `else` around the counter, case 0 unbraced + case 1 braced, `if (1) break;`, goto/break at case 0 ends, `s32 *work`, `(x & 32) != 0`.
  Round 2: the case-1 entry state depends only on whether a block `}` closes after case 0's `break;`: braced gives (r2,r3), unbraced or `{...} break;` (r1,r2), a do-while label (r3,r2). The ROM's (r0,r2) fits the unbraced state with r1 busy during the first store. No effect: the form of case 0's last statement (`++`, `+= 1`), double braces, dead `if (0){...}` probes, zero-literal and cast forms, `(&B)[0]`, `*&B`, `&= 0`, condition forms (`*D`, `!= 0`, `(s32)`, struct `{s8 f[1]}`), block-local `x` in both cases (26), an early `break` in case 0's then-branch (4). Permuter 15.5 + 12 min: NEAR 2 only via implausible forms (case 0 unbraced + `do { B_8C2EBA30 = 0; battle_b_8C2EDD64 = 100; } while (0);`: address register right, value r3 where the ROM has r0).
  Hypothesis: The registers SHC treats as busy at a case label follow the previous case's structure; the ROM needs r1 busy during case 1's first store. Look for a case-0 shape (macro?) that leaves it busy.
* **battle_menu_abilities** (NEAR 66, ii): first difference `8C040CEC: mov.w 0x8c040dda,r2 \|\| mov.w 0x8c040dd8,r2`.
  Tried: `y + i * 24`, `(s32)` cast, `->y`, plain struct global, s16 params; colour pushes fixed with 16 scalar u8 globals (529 -> 66). Round 2, no effect: y-first order (172), casts on y, `24 * i`, `i*3*8`, unsigned forms, a nested point struct, ARGB casts and parens, draw_bar prototype variants. Permuter 39, but only by re-aligning pools (`y + (i+1)*24`, `if (1) {...} else {}`); the y copy stays wrong at all 5 sites: not a lead.
  Hypothesis: The y operand is a separate temporary in the original (a local or a macro argument evaluated into a variable).
* **battle_st_exp_wait** (NEAR 5, i): first difference `8C0430E2: mov.l @r3,r1 \|\| mov.l @r3,r2`.
  Tried: File head (NEAR 5); 6 stand-ins: MATCH after `a = b + c;`; dead `if (0)`/`while (0)` with two assignments at rewards_items' end -> both MATCH but rewards_items NEAR 41 (+4-byte bra); code-free `0 && (...)`, `?:` do nothing (map pass 5).
  Round 2: any local store at the end of rewards_items (`x = 0;`, `i = x;`, `x = x + 1;`) makes both MATCH but costs rewards_items bytes. No effect: `x = x;`, `(void)x;`, `return;`, `do{}while(0)`, block wraps, braced case 5, block-local x/i, `return` of the call, a K&R prototype, B_8C2EDB80 volatile/u32/void*/array, label forms in exp_wait; unused static functions (also `#pragma inline`) are dropped and change nothing (a non-static stand-in does: exp_wait EQUIV, exp MATCH). Pair permuter 12 min: 10 (exp MATCH, exp_wait NEAR 8 + 4 bytes, the `if (B == 0) {} else ...` form).
  Hypothesis: The original battle_st_rewards_items ends two rotation steps further than ours with the same bytes; or something code-less between them.
* **battle_st_exp** (NEAR 6, i): first difference `8C043102: mov #0,r1 \|\| mov #0,r2`.
  Tried: see battle_st_exp_wait
  Hypothesis: Matches as soon as battle_st_exp_wait does (proven by the stand-in tests).
### src/saveload/saveload_create.c

* **saveload_06004c** (NEAR 2, ii): first difference `8C06013C: mov.l @r0,r0 \|\| `.
  Tried: `while (0) { }` / `if (1) {} else {}` / `goto sw; sw:` for the bra (102 -> 2), braced cases 1/2, unreferenced label, `{ }`, `;`, `do { } while (0);`.
  Round 2 (NEAR in brackets): `for(;;){break;}` / `while(1){break;}` 51, `do{break;}while(1)` 2, `switch(0){}` 54, `switch(1){case 1: store; break;}` 53, `do{store; break;}while(0)` 35, `if(0){return;}` 2, `while(0){break;}` 49, `if(1){}else{return;}` 51, the store in a comma expression in the switch head 106; permuter 10 min on store/residue/switch head: no gain.
  Hypothesis: The empty dump may be SHC-internal (not a source construct); a form that binds no label but forces a dump.
### src/sys/sys_0664b4.c

* **script_run** (NEAR 5, iii): first difference `8C0679F0: mov.l 0x8c067a18,r1 \|\| mov.l 0x8c067a18,r3`.
  Tried: case 62 falls into `default: break;` (6 -> 5), nested if, `!= 0`, `||`/empty-then, early breaks, FieldWork member forms.
  Round 2: braced case 62 (5), block-local `Task *t` / `int *w` (172), break before default (172), early `break` when `id == 999 || !task` (29; decode MATCHes, others regress), `&&` expression or ternary statement (27-29), casts on the test or store (5), struct `{Task *task;}` alias at 8C2EDF6C (5 / 7). Permuter ~20 min with decode: best 9, only by deleting the g_field_task test.
  Lead (implausible, not committed): `*(int *)(*(Task * volatile *)&g_field_task)->work = 1;` in the then-part gives script_run NEAR 4 and script_decode_operand MATCH: the ROM does not tie the then-part's reload to the test's pool register.
  Hypothesis: Same family as problem 4: a construct that keeps the rotation going across the test.
* **script_decode_operand** (NEAR 6, i): first difference `8C067A24: mov #0,r2 \|\| mov #0,r3`.
  Tried: File head NEAR 11; 5 stand-ins (best NEAR 5, map pass 5). Round 2: MATCHes whenever script_run's case 62 ends with the constant 1 in r3 (every such form found is junk or changes script_run's size).
  Hypothesis: Fix script_run first (its last allocation decides this entry).
### src/util/util_073e6c.c

* **pos_parse** (NEAR 90, iii): first difference `8C073EBE: mov.l 0x8c073f84,r13 \|\| mov.l 0x8c073f84,r7`.
  Tried: declaration order, parameter use, `-speed`, `register` (demotes), mask/bit locals (120 -> 94).
  Round 2: map fix B (util_073ff6 at 0x8C073FF6, its pool deferred past the empty function) makes the extent right: 338 bytes, NEAR 94 -> 90 with the tree's C. Best hand form: drop the `s` pointer, every `s->x` becomes `B_8C6F4858.x`: NEAR 67 under the fixed map (71 before), kept as docs/leads/pos_parse_near71.c (not in the tree). Permuter 12.8 min from it: 41, but that version changes semantics (s in r13, n/left and ring/r still swapped). No effect: 22 declaration / header-statement shuffles (allocation follows the use pattern only), `ring` as the direct global (87), flags `-rtnext`, `-loop`, `-speed`, `-goptimize`, `-macsave=1`, `-debug`, `-case=table`.
  Hypothesis: SHC -optimize=1 priority order (use counts / first use); try reordering statements that first use s and left, starting from the NEAR 67 form.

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

## Permuter results (tools/permute.py, 2026-11-15; docs/permuter.md)

Best score per function (0 = MATCH; candidates in `build/permute/<fn>/`, not committed unless MATCH).
Score = NEAR halfwords + size difference, summed over the scored functions.

| function | baseline | best | minutes | result |
|---|---|---|---|---|
| script_msg_show | 7 | 0 | 1.6 | MATCH, committed: braced case 1 body |
| battle_0402d6 | 24 | 0 | 2.7 | MATCH, committed: case 12 `f_0BA != 0` + nested `if (status & 0x11E)` (each alone: 24) |
| menu_05da10 | 58 | 0 | 1.6 | MATCH, committed: `int cnt` block-local in braced case 1 + no `break;` after the last case (each alone: 54 / 14); menu_05de0c, menu_05dff0 MATCH with it |
| battle_03f848 | 3 | 2 | 15.6 | not committed |
| sc_msg_close | 11 | 4 | 12.8 | not committed; lead below |
| func_8c0718e0 | 4 | 3 | 13.7 | not committed; lead below |
| menu_05c600 | 22 | 10 | 14.4 | not committed |
| menu_05ba20 | 24 | 13 | 21.2 | not committed |
| battle_st_exp_wait (+ battle_st_exp) | 11 | 10 | 12.0 | not committed (exp MATCH but exp_wait NEAR 8 + 4 bytes) |
| pos_parse | 96 | 41 | 18.2 | not committed (NEAR 39, 4 bytes short) |
| saveload_06004c | 2 | 2 | 12.0 | no gain |
| script_run (+ script_decode_operand) | 11 | 11 | 12.0 | no gain |
| mem_alloc | 8 | 8 | 12.0 | no gain |
| func_8c070184 | 4 | 4 | 12.0 | no gain |
| sys_070ed0 | 4 | 4 | 12.0 | no gain |
| battle_menu_abilities | 68 | 68 | 12.0 | no gain |

Not run: mem_0701ea, task_run_all, task_create, sys_071952, sys_071988.

Hand transfers of the two new fixes (one try each, all unchanged or worse): menu_05ba20 / menu_05c600
with wob block-local (24 / 22); battle_03f848 `f_11C != 0` (3); battle_menu_abilities explicit
`!= 0` on the four flag tests (66 -> 252); battle_st_exp_wait `B_8C2EDB80 != 0` (5).

List-head family (open problem 1): SOLVED by hand in round 2 (sentinel compared by the address of the
head's first member; docs/compiler.md), all nine MATCH. The permuter leads that stood here
(`g_task_list != (int)t`, NEAR 4) are obsolete.
