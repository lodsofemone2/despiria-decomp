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
