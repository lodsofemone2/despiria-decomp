# Permuter (tools/permute.py)

Random source mutations of one function, each compiled as the whole TU file with SHC and scored
against the ROM bytes. Standard library only: `tools/cmut.py` is the tokenizer, statement/expression
matcher and mutation set; `tools/permute.py` the search, scoring and minimisation.

## Run

    python3 tools/permute.py <function> --minutes 20 [--jobs 12]
    python3 tools/permute.py <function> --minimize build/permute/<function>/score-000-<id>.c

Useful options:

* `--also-mutate F[,G]`: also mutate earlier functions of the file (entry-register cases). A
  function that MATCHes in the baseline must keep matching, so only byte-neutral rewrites of it
  survive.
* `--score F,G`: score several functions (sum), e.g. a function and the one that inherits its exit
  register state (`script_run --score script_run,script_decode_operand`).
* `--src FILE`: start from another copy of the TU file (validation: a scratch copy with a known fix
  reverted).
* `--focus REGEX [--focus-lines N]`: 85 % of mutations land on tokens within N lines of body lines
  matching REGEX (one expression, e.g. menu_draw_item_list's `240 + x - wob + 12`).
* `--weights cast=1,literal=2,register=1`: per-mutation weights (names: `DEFAULT_WEIGHTS` in
  tools/cmut.py; `register` and `literal` are 0 by default). `--narrow` adds short/char types to the
  local retyping, `--temp-types` / `--cast-types` set the types tried for temporaries and casts.
* `--stall M`: stop after M minutes without improvement. `--after-zero M` (default 1.5): keep
  collecting other 0-score variants for M minutes after the first.
* `--seed`, `--slack` (parents kept up to best+slack), `--target-weight`, `--nice` (default 10).

## Scoring

* Score = per scored function: MATCH 0, EQUIV 1, NEAR n (match.py's differing halfwords) + the size
  difference in halfwords.
* Hard reject: any function of the file that MATCHes in the baseline compile stops matching (every
  candidate checks all of them by bytes, not just the next few).
* Compile failures are rejected; every SHC/elfcnv call runs under a 90 s timeout that kills its
  process group.

## Search

Hill climbing over a candidate pool: parents are drawn from the current best plateau (50 %), the
top 40 within best+slack (30 %), the best (10 %) or the original (10 %, restart); 1-4 mutations per
child; equal-score children join the plateau (plateau walk). Duplicates (same token stream) are
never compiled twice. Throughput with 7-12 jobs: ~15-90 candidates/s depending on file size (the
wineserver stays up while compiles run back to back, so a compile costs far less than match.py's
0.7 s cold start).

## Output

`build/permute/<tag>/` (tag defaults to the function):

* `log.txt`: every run's settings, seed, baseline, each new best with its mutation list, a status line
  per minute, the end summary.
* `score-<n>-<id>.c` (+ `.txt`): the whole TU file of each new best, loadable with
  `tools/match.py <function> --src <file>`; the `.txt` lists the mutations from the original in
  order. `zero-*.c`: further 0-score variants.
* `minimal-<file>.c`: the result of `--minimize`: token-diff hunks against the original reverted one
  at a time (then in pairs) while the score stays at most the candidate's; the log prints the
  remaining unified diff and the whole-file verdict change of every function.

## Mutation set (tools/cmut.py)

`and_split`/`and_merge` (`if (a && b)` <-> nested ifs), `cmp_zero` (`x == 0` <-> `!x`, `x != 0`
<-> `x`), `retype` (int/s32/long/unsigned/u32 on local declarations; `--narrow` adds short/char),
`split_decl`/`merge_decl`, `else_jump`/`jump_else` (else after a jump), `dead_break` (break after a
jump in a switch), `for_while` (`for (;;)` <-> `while (1)`), `for_to_while`, `while_do` (`while (c)`
<-> `if (c) do ... while (c)`), `swap_comm` (commutative operands, mirrored relations), `reassoc`
(`(a + b) + c` <-> `a + (b + c)`), `merge_assign`/`split_assign` (`d = e; if (d ...)` <->
`if ((d = e) ...)`), `compound` (`x += c` <-> `x = x + c` / `x = c + x`), `incdec`, `comma`, `wrap`
(`{ }`, `do { } while (0);`, `if (1) { }` around 1+ statements) / `unwrap`, `empty_else`,
`if_invert`, `default_break` (`default: break;`, trailing break), `case_brace`, `decl_order`,
`decl_scope` (into the innermost block of all uses / back to the top), `temp`/`untemp`, `addr0`
(`&a[0]` <-> `a`), `arrow` (`p->f` <-> `(*p).f`), `cast`, `register`, `stmt_swap`, `literal`
(`240` -> `240U`, `0xF0`, `(short)240`, ...).

Validation (2026-11-15, known fixes reverted in scratch copies): battle_str_char_count (`int i, n` instead
of the unsigned pair) solved in 92 s (`unsigned long i, n;`), battle_st_main (outer nested if merged)
in 11 s, master_st_field (`if (1) { break; } break;` reduced to `break;`) in 150 s
(`break; do { break; } while (0);`: the same "bound label between two breaks").
