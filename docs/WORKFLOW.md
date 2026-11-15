# Converting a translation unit (worker workflow)

A **TU** is one original source file: an ordered run of game functions in `config/tu.csv`
(`tools/tu_map.py`; evidence per join in `config/tu_joins.csv`). SHC's output for a function
depends on the functions before it in its file (register choice, shared literal pools, `bsr`),
so C is written, judged and linked **per TU, in original order**.

## Setup (once per worker)

    cd ~/Work/despiria-decomp
    git worktree add -b tu/<module>-<tu> ~/Work/wt-despiria-<module> main
    cd ~/Work/wt-despiria-<module>
    mkdir -p baserom && ln -s ~/Work/despiria-decomp/baserom/1ST_READ.BIN baserom/
    make split && make            # asm/ + byte-identical build (sha1 OK), ~5 s

## Pick a TU

`config/tu.csv`: `tu, module, start, end, size, nfuncs, confidence, low_joins, head_evidence,
functions`. Prefer small TUs and high/medium confidence. `python3 tools/tu.py info <tu|function>`
lists its functions, sizes and the joins where a C file may stop (`cut ok`).

    python3 tools/tu.py new <tu>      # writes src/<module>/<tu>.c: every function as a one-line STUB
    python3 tools/tu.py sync <tu>     # after a map change: adds STUBs for functions the file lacks

Every function, including ones hidden inside another's old extent (found by `tools/split.py`
find_hidden, named `<module>_<hex>`), is in `symbols.txt` and `config/tu.csv`. If you still find
code that the split does not list as a function, propose it (address + evidence) for
`config/hidden_functions.csv` instead of working around it.

## Sources to read

* asm: `asm/<module>/<function>.s` (pools, `xbsr` = call into the same TU, `.word ... /* insn */`
  = load from a neighbour's pool).
* Ghidra pseudo-C: `/mnt/tforce/despiria/despiria/decomp/despiria-decomp/game/<module>.c`
  (argument lists are often wrong: struct arguments passed by value show up as several params).
* `docs/compiler.md` (idioms), `docs/structs.md`, `docs/library.md` (SDK names).

## Headers

* `#include "types.h"` always; `"task.h"`, `"globals.h"` (all game structs + named globals) as needed.
* SDK headers work: `#include <ninja.h>` / `<shinobi.h>` / `<kamui2.h>` (NJS_POINT2COL, NJS_COLOR,
  njDrawPolygon2D, ...). Do **not** include SHC's `<string.h>`: its strcpy/strcmp/... are macros
  for builtins, the original declared them itself (`char *strcpy(char *, const char *);` etc. in
  the TU file).
* Do not include `functions.h` in a TU file whose own prototypes differ from it (its signatures
  are Ghidra guesses); declare what the TU calls locally and propose the fix (below).
* Globals: `extern` only, under any name `symbols.txt` knows (primary name or alias column).
  Never define globals or `static` variables; string literals and `const` tables are fine (they
  are placed where their bytes are in the original).
* **Struct-member globals**: when the ROM re-fetches a global's pool word at each access (an
  `else if` test, two consecutive statements), the original declared it as a member of a struct;
  a plain `extern T *g` keeps the address in a register. The pad pointer is `g_pad_work.cur`
  (include/pad.h), never `g_pad`. Other known structs: include/gvars.h (master globals, player
  status, menu line colours, frame counter / flash; map pass 3) and docs/compiler.md.
* No `static` functions (SHC drops their symbols; the tools need every function).

## Inner loop

Compiler flags are SHC_FLAGS (docs/compiler.md) for every file. A file built differently states
its flags once, in a directive comment: `/* shc: -optimize=1 */` (util_073e6c, the LZSS decoder);
match.py, the link and objdiff use them.

    python3 tools/match.py <function>    # one function in TU context; prints a diff when it differs
    python3 tools/match.py <tu>          # every function of the TU + what is linkable

Verdicts: **MATCH** (bytes identical), **EQUIV** (instructions and every loaded constant identical, layout differs: usually a
stub before it, a pool shared with a stubbed neighbour, or a `bsr` whose distance differs because a
function between caller and callee has another size), **NEAR n** (n differing halfwords),
**STUB**. The linkable prefix is judged the way the link compiles it (file cut after the prefix),
so a function that is EQUIV in the whole file but MATCHes as the end of the prefix is reported
MATCH `(as the linked prefix ...)`. `(after stub)`: an earlier function is still a stub, so register state and pools are not
the original's -- work **from the TU head forward**. One run takes ~0.7 s; 5 workers can run it in
parallel (shared Wine prefix, tested 5 x 10 concurrent runs; the tool retries Wine server races).
Diagnostics: `--asm` (SHC listing), `--prefix 'C text'` (stand-in predecessor), `-d` (all diffs),
`--src FILE` (try a variant without touching the TU file). objdiff: `make objdiff`, then
`objdiff-cli diff -p . -u <module>/<tu> <function>` (one unit per TU; `match.py` is the judge).

## Code-generation idioms that matter most (details: docs/compiler.md)

1. Locals: first declared = highest stack address; unused locals still take a slot.
2. Each `return` has its own epilogue; a trailing dead epilogue (`7Fxx 4F26 000B 0009`) means the
   source ended with an explicit `return ...;`.
3. Evaluation order follows complexity, not source order: `obj->sy * size.y + pos.y` and
   `size.y * obj->sy + pos.y` differ. Try operand orders, `if (x)` vs `if (x != 0.0f)`.
4. `x->a.z += x->a.x` with named fields and with array elements (`a[2] += a[0]`) compile
   differently: field structs beat arrays when the asm sets the destination offset first.
5. A callee in the same file within ~4 KB is called with `bsr`; otherwise `jsr` through the pool.
   A `jsr` to a neighbour in range means it is in another file.
6. Return type: `extu.b/extu.w` before `rts` in the callee = it returns `int` from a u8/u16 value.
7. `char` parameters/fields: signed; `mov #-96` for a colour byte means `char`, not `Uint8`.
8. A function that only matches as the first function of a file starts a TU: propose the split.
9. Before more tries on a NEAR function, check docs/compiler.md "Source forms that decide a match"
   (batch 1 and 2) and "Open problems" (the `local != pointer-global` register order in the
   mem/task files is known and unsolved: do not spend tries on it).
10. Hidden empty functions: an unreached `rts; nop` that is not a dead epilogue is a function of
   its own (`void f(void) {}`); tools/split.py finds them (find_hidden, tier `empty`).

## Done

* Every function of the TU MATCHes (`tools/match.py <tu>` ends `linkable: /* link: all */`), then
  add `/* link: all */` to the file. A finished prefix may be linked earlier with
  `/* link: <last function> */` when that join is `cut ok`. `make progress` lists, per TU file,
  the first non-MATCH function and whether a longer directive is possible.
* `const` tables and initialised local arrays (also arrays of pointers) are fine in C: the link
  places them where their bytes are in the original data region.
* `make` prints `build/1ST_READ.BIN: OK` (the link ASSERTs every function's address and the C
  extent; the sha1 proves the bytes). `make progress` counts matched (TU context) and linked.
* Functions that stay NEAR after ~3 tries for small / ~8 for large: leave the best C in place,
  add a comment `/* NEAR n: <what differs> */` above it, move on.

## Commits and shared files

* Branch `tu/<module>-<tu>` in `~/Work/wt-despiria-<module>`; one commit per TU or per matched
  function, message `<module>/<tu>: <what>`. No push (the weekly job does that).
* Do **not** edit: `symbols.txt`, `tools/`, `Makefile`, `include/`, `config/` (tu.csv, tu_joins.csv,
  tu_overrides.csv, symbol tables). Append proposed changes instead to
  `proposals/tu/<module>-<tu>.md` (one file per branch): header fixes (prototype, struct field
  type/name with the evidence), symbol names, TU splits/merges with the experiment that shows it.
  Where these land: TU joins in `config/tu_overrides.csv` (experiment as evidence), hidden
  functions in `config/hidden_functions.csv`, names in `config/name_aliases.csv` (aliases: C may
  use them for references, definitions keep the primary name), prototypes in
  `include/functions.h` via `tools/verified_protos.py` (from linked C only: lines marked
  `verified`; the other lines are still Ghidra guesses). A re-cut that would move the boundary of
  a TU someone is rewriting goes to `config/tu_pending.csv` (with its evidence) until that merges.
* After a re-cut: `tools/tu_map.py`, then split the C file (one file per new TU, the functions
  of the other TUs removed, prototypes for what they still call) and prove it with a link.
* TU experiments worth proposing: a head that only matches as the first function of a file (or
  only after its real predecessor's C); a function whose final pool the combined file defers
  into the next function (EQUIV) but that MATCHes when the file ends after it. Run them with
  `match.py <fn> --src <file with exactly those functions>`; `tu_joins.csv` shows `endpool` where
  the asm hints at the second case (a hint only: as common inside files as at file ends).
* Only your own `src/<module>/<tu>.c` (+ the proposals file) should appear in your diff.

## How linking works (for reference)

`make` compiles each TU file that has a link directive with `tools/tu.py cc` (SHC 5.1 + elfcnv,
file cut after the last linked function), places its `.text` at the TU start, drops the asm
objects of those functions, and generates `name = _name` / `_X = X` aliases (SHC prefixes C
symbols with `_`). `#pragma inline_asm` placeholders are not used: SHC accepts them only with
`-code=asmcode`, and even then wraps them in its own frame, `BRA` pool dump, `.ALIGN 4` and
`RTS/NOP` (docs/compiler.md, *Partially decompiled TUs*), so a TU is linked as a matched prefix.
