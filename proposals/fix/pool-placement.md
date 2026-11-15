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
