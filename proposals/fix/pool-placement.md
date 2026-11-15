# Open problem 0 (literal-pool placement): findings, branch fix/pool-placement

## Verdict on the working model (after master_st_field, msgwin_update, overlay_draw)

**Confirmed for the "switch default" family: it is source structure, not another SHC release.**
SHC dumps a pending pool after the last unconditional `bra` it emits; it never invents a bra-over
at the switch end. The ROM's extra dead `bra end` after the last case is a *source* `break`,
emitted because a **label is bound between two jumps**:

* SHC drops a jump that directly follows an unconditional jump (`break; break;`, `break; goto x;`,
  `goto end;` alone emit only one `bra`), but emits it when any label is bound in between.
* `default: break;` binds the label but the dispatch then targets it (our old NEAR 1/5/1).
  The same compiler keeps that form elsewhere: battle_03c3f4 (MATCH, ROM) has `default: break;`
  and its dispatch targets the default's `bra` -- so there is no jump threading in the ROM's SHC.
* An *unreferenced* label between the two breaks gives exactly the ROM: dispatch default /
  out-of-range -> switch end, dead second `bra` after the last case, pool after it, end label
  after the pool. Forms that do it: `if (1) { break; } break;` (end-of-if label),
  `break; lbl: break;`, `break; do { } while (0); break;`. `if (0) {}`, `while (0) {}`,
  `if (1) {} else {}` emit a different extra bra (NEAR 1).

Rule for other workers: when the ROM has `bra X; nop` immediately followed by another `bra X`
(or `bra next`) with nothing jumping to the second one, look for a construct that binds a label
there without a branch to it: the end of an if with a constant/folded condition, an if whose
then-block ends in break/continue/return, a loop end. The pool placement then follows for free.

## master_st_field (master_create): NEAR 1 -> MATCH, file linked all (6 -> 12)

    -    case 1:
    -        break;
    -    default:
    -        break;
    +    case 1:
    +        if (1) {
    +            break;
    +        }
    +        break;
         }

## msgwin_update (gfx text_draw_string): NEAR 5 -> MATCH; overlay_draw NEAR 1 -> MATCH; file linked all

    case 20/21 body:  w->pos += 2;
    -                    break;
    -                case 8: case 9: case 10: case 11:
    -                default:
    -                    break;
    +                    if (1) {
    +                        break;
    +                    }
    +                    break;
                     }

overlay_draw: the same at the end of `case 1:` (after sprite_draw_3d), `default: break;` removed.

`if (1)` is not natural C; it may stand for a constant-folded debug test or macro in the original.
Nothing more natural was found that binds a label there (no default, `default: ;`, double break,
bare blocks, `goto`/label after the switch: all tried).

## Second mechanism: the forced (bra-over) dump point moves with source nesting

When the pool distance budget runs out, SHC inserts `bra over; pool` mid-statement. The point
where that happens moves by a few instructions with **zero-byte source structure**: extra nesting
(nested `if`s, i.e. more internal labels) makes the forced dump come EARLIER; flattening into
`&&` makes it LATER. Instructions are identical either way, so only the pool position tells.

* menu2_06185c NEAR 43 -> MATCH: ROM dumps 2 instructions later than ours, so flatten:
  `if (a) { if (b) { if (c) ... } }` -> `if (a && b) { if (c) ... }` (gamedata_04df68/04dfc2).
  Fully flat `a && b && c` and `if (a) { if (b && c) }` do not match. File menu2_060750 linked all.
* pad_064800 NEAR 44 -> MATCH: ROM dumps 3 instructions earlier, so nest:
  `if (id >= 0 && g_minds[id].dead == 1)` -> `if (id >= 0) { if (g_minds[id].dead == 1) }`.
  (Same as the battle worker's battle_st_main.)
* Heuristic: ROM dump later than ours -> look for a nested `if` before it to merge with `&&`;
  earlier -> split an `&&` before it. Try the conditions nearest above the dump first.

## Third: the ROM skips a free dump point and dumps behind a `bra` to the next instruction

file_load_service NEAR 48 -> MATCH: the ROM's two extra dumps sit behind a `bra next`, and with
those bras in the source our SHC also stops using the earlier free point after the AFS
`return` (so SHC picks free dump points knowing later ones exist). Forms that emit `bra next`:
`goto l; l:`, `while (0) { }`, `if (1) { } else { }` (all bind a label: register tracking ends
there). saveload_06004c (open problem 2) NEAR 102 -> 2 the same way (+ braced case 2/1 bodies);
its last 2 halfwords are r0 kept across the ROM's bra, which no label-binding form allows,
so its ROM `bra next; nop` may be an SHC-internal empty dump after all.

## Not solved here
* script_msg_show NEAR 7 (`sc->work[0]--`, sc in r0): `--x`, `-= 1`, `+= -1`, `x = x - 1`
  (loads sc twice, NEAR 34), `*sc->work -= 1`, `(*sc->work)--`, long / unsigned element,
  unsigned lvalue cast, `[0u]`, `0 < x` in the test, a union named field (NEAR 33). It cannot
  release the script file anyway: the next function, sc_msg_close, is open problem 1.
* movie_072ac0 NEAR 218: entry register r2 vs r3 is not a pool issue; flattening/nesting the
  ry wrap and a trailing return in movie_072ab4 did not move it.
