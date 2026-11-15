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

## Sources to read

* asm: `asm/<module>/<function>.s` (pools, `xbsr` = call into the same TU, `.word ... /* insn */`
  = load from a neighbour's pool).
* Ghidra pseudo-C: `/mnt/tforce/despiria/despiria/decomp/despiria-decomp/game/<module>.c`
  (argument lists are often wrong: struct arguments passed by value show up as several params).
* `docs/compiler.md` (idioms), `docs/structs.md`, `docs/library.md` (SDK names).

## Headers

* `#include "types.h"` always; `"task.h"`, `"globals.h"` (all game structs + named globals) as needed.
* SDK headers work: `#include <ninja.h>` / `<shinobi.h>` / `<kamui2.h>` (NJS_POINT2COL, NJS_COLOR,
  njDrawPolygon2D, ...). SHC's own `<string.h>`, `<stdlib.h>` for the crt functions.
* Do not include `functions.h` in a TU file whose own prototypes differ from it (its signatures
  are Ghidra guesses); declare what the TU calls locally and propose the fix (below).
* Globals: `extern` only, under any name `symbols.txt` knows (primary name or alias column, e.g.
  `g_pad` or `B_8C2EF608`). Never define globals or `static` variables; string literals and
  `const` tables are fine (they are placed where their bytes are in the original).
* No `static` functions (SHC drops their symbols; the tools need every function).

## Inner loop

    python3 tools/match.py <function>    # one function in TU context; prints a diff when it differs
    python3 tools/match.py <tu>          # every function of the TU + what is linkable

Verdicts: **MATCH** (bytes identical), **EQUIV** (instructions identical, layout differs: usually a
stub before it or a pool shared with a stubbed neighbour), **NEAR n** (n differing halfwords),
**STUB**. `(after stub)`: an earlier function is still a stub, so register state and pools are not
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

## Done

* Every function of the TU MATCHes (`tools/match.py <tu>` ends `linkable: /* link: all */`), then
  add `/* link: all */` to the file. A finished prefix may be linked earlier with
  `/* link: <last function> */` when that join is `cut ok`.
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
* Only your own `src/<module>/<tu>.c` (+ the proposals file) should appear in your diff.

## How linking works (for reference)

`make` compiles each TU file that has a link directive with `tools/tu.py cc` (SHC 5.1 + elfcnv,
file cut after the last linked function), places its `.text` at the TU start, drops the asm
objects of those functions, and generates `name = _name` / `_X = X` aliases (SHC prefixes C
symbols with `_`). `#pragma inline_asm` placeholders are not used: SHC accepts them only with
`-code=asmcode`, and even then wraps them in its own frame, `BRA` pool dump, `.ALIGN 4` and
`RTS/NOP` (docs/compiler.md, *Partially decompiled TUs*), so a TU is linked as a matched prefix.
