# proposals: tu/menu3-batch2 (menu3_062164, menu2_060750)

## TU split: menu3_0632e0 starts a file (0x8C0632E0)

`menu3_0632e0` (the party-menu create function, called by field_st_main) is NEAR 16 in TU context
(after the real, matching C of menu3_062164..menu3_063204): register choice at entry
(`mov #0,r2` / `mov #32,r1` swapped, the `0` for r4 reused from a register). Compiled as the first
function of a file (`match.py menu3_0632e0 --src <file holding the same C from menu3_0632e0 on>`)
it MATCHES; with a one-line stand-in predecessor (`--prefix 'void x(void){}'`) it stays NEAR 16.
Proposed: split TU menu3_062164 at 0x8C0632E0 (join menu3_063204|menu3_0632e0 is `cut ok`).
The first part (menu3_062164..menu3_063204, the map screen and the level-up screen) then ends
after 063204.

## Open problem 1, g_pad variant: a second symbol reproduces the extra pool word

Two functions here have `if (g_pad->pressed & A) { ... } else if (g_pad->pressed & B) { ... }`
(menu3_0637dc 0x8C0638A8, menu3_0628dc 0x8C062BF0). The ROM reloads &g_pad in the else-if from a
NEW pool word (`mov.l .Lnew,r2; mov.l @r2,r0`); ours reuses the register that still holds &g_pad.
Tried: `g_pad[0].pressed`, `!= 0`, `(2 | 8)`, split `||`, `else { if }`. Writing the second test
through the alias name (`extern PadState *B_8C2EF608;` ... `B_8C2EF608->pressed & 10`) gives
the original instructions (menu3_0637dc EQUIV, only the pool deferral to the stubbed successor
left). So SHC treated the two accesses as different symbols: the original may have reached the
pad pointer through two different declarations/macros (e.g. one `extern` in a header plus a
second one, or a macro over another object at the same address). Not kept in the C (two names
for one variable is not plausible source without knowing the real declarations), but it may be
the key to the mem/task form of open problem 1 too.

## TU split: party_menu_create starts a file (0x8C063D0C)

`party_menu_create` is NEAR 10 in TU context after its real, matching predecessor menu3_063c80
(entry registers: the constant 0 in r1 instead of r2 for the task_create args). Compiled as the
first function of a file (`--src` holding the same C from party_menu_create on) it MATCHES; with
a stand-in predecessor it stays NEAR 10. The functions after it (menu3_063db4.. pad_*) are the
party menu; 0x8C0632E0..0x8C063D0C (menu3_0632e0..menu3_063c80) is the option menu. Proposed:
split at 0x8C063D0C too. Note tu_joins.csv marks this join not `cut ok`; nothing in the asm of
menu3_063c80 or earlier reaches past it (063b00 loads from 063c80's pool only).

## Hidden function: 0x8C063DF0 (4 bytes, `rts; nop`)

Inside menu3_063db4's extent, after its literal pool (0x8C063DE8 objdraw_04e0f4, 0x8C063DEC
task_kill), sit `000B 0009` = `rts; nop`: an empty `void f(void) {}` (SHC -optimize=0 emits exactly
that). menu3_063db4's C matches up to its pool; match.py reports NEAR 2 only for these 4 bytes.
Proposed for config/hidden_functions.csv: 0x8C063DF0, size 4, name menu3_063df0.
Third case: pad_0645f8 (0x8C0647A2, `else if (g_pad->pressed & 2)` after a switch) is NEAR 29
with g_pad and a full MATCH with the alias name in the else-if test.

## TU split: pad_064c24 starts a file (0x8C064C24, the pad file)

In TU context pad_064a70's last literal pool (se_play 0x82, pad_064800) is deferred past the
`bra` into pad_064c24, so pad_064a70 is EQUIV and pad_064c24 NEAR 39 (pool shift only). With the
file cut after pad_064a70 (`--src` holding the TU up to pad_064a70) pad_064a70 MATCHES, and with a
file starting at pad_064c24 pad_064c24 (= pad init: both PadStates, g_pad, g_pad_port_init)
MATCHES. Proposed: split at 0x8C064C24. With the two splits above, the original files would be
0x8C062164 map + level-up, 0x8C0632E0 option menu, 0x8C063D0C party menu (heal/revive),
0x8C064C24 pad.

## Hidden function: 0x8C064EC0 (4 bytes, `rts; nop`)

Same as 0x8C063DF0: after pad_read's `rts; nop` (pad_read has no literal pool after it here)
sit `000B 0009`; pad_read's C matches up to them (NEAR 2 = these 4 bytes). Proposed for
config/hidden_functions.csv: 0x8C064EC0, size 4, name pad_064ec0.

## Header: PadState.saved should be named fields

pad_064f0c copies held/f_008/pressed/f_010/repeat into +0x48..+0x58. The ROM stores with
`mov #72,r0; mov.l r1,@(r0,r2)` (offset into r0, base kept), the named-field form; with
`u32 saved[5]` our SHC computes `p + 72` first (array form) and pad_064f0c stays NEAR 8.
Proposed: `struct { u32 held, f_008, pressed, f_010, repeat; } saved;` (or five named fields)
at 0x48 in include/pad.h (generator).
Same evidence in pad_read_port (0x8C06501E: `p->held = p->saved[0]` .. loads `mov #72,r0;
mov.l @(r0,r3),r1`, ours `mov r3,r1; add #72,r1; mov.l @r1,r3`): NEAR 36, all of it this block.

## Header: PadState.f_032 is u16

pad_read_port compares `p->f_030 > p->f_032` as `mov.w; mov.w; cmp/hi` with no extu: SHC's
unsigned short vs unsigned short compare. With f_032 s16 (pad.h) our SHC emits extu.w for f_030
and a signed compare; with `(u16)p->f_032` it matches. f_030 and f_034 are already u16.

## Open problem 1, g_pad variant: what the alias test really shows

menu2_061cf8 has the same effect without any else: `x = g_pad->f_020; y = g_pad->f_022;` reloads
&g_pad from the SAME pool word for the second statement (0x8C061E6A), and menu2_06185c's
`else if (g_pad->repeat & 0x40)` also reloads from the same word. So the original compiler (or
declaration) drops the tracked &g_pad between statements/branches where ours keeps it; the
"new pool word" in the other cases is only because the old pool had already been dumped. The
B_8C2EF608 alias works because a second symbol forces the reload, not because the source had
two names. `volatile` on g_pad changes nothing. Affected here: menu3 0628dc, 0637dc, pad_0645f8,
pad_064800; menu2 0615b8, 06185c, 061cf8.

## menu2 M2Work: sel[4] / top[4] arrays

menu2_06185c passes `W + 0x968 + 4` and `W + 0x978 + 4` and menu2_061b44 `W + 0x968 + 8/12`
(two adds = array member with a constant index), so the cursor fields at 0x968 are `int sel[4]`
and 0x978 `int top[4]` (top[1] = first visible row). Changed in src/menu2/menu2_060750.c; all
previously matching functions still match.
