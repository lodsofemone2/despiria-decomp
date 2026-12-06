# Converting a translation unit (worker workflow)

A **TU** is one original source file: an ordered run of game functions in `config/tu.csv`
(`tools/tu_map.py`; evidence per join in `config/tu_joins.csv`). SHC's output for a function
depends on the functions before it in its file (register choice, shared literal pools, `bsr`),
so C is written, judged and linked **per TU, in original order**.

## Setup (once per worker)

    cd /path/to/despiria-decomp
    git worktree add -b tu/<module>-<tu> ../wt-despiria-<module> main
    cd ../wt-despiria-<module>
    mkdir -p baserom && ln -s /path/to/despiria-decomp/baserom/1ST_READ.BIN baserom/
    make split && make            # asm/ + byte-identical build (sha1 OK), ~5 s

## Pick a TU

`config/tu.csv`: `tu, module, start, end, size, nfuncs, confidence, low_joins, head_evidence,
functions`. Prefer small TUs and high/medium confidence. `python3 tools/tu.py info <tu|function>`
lists its functions, sizes and the joins where a C file may stop (`cut ok`).

    python3 tools/tu.py new <tu>      # writes src/<module>/<tu>.c: every function as a one-line STUB
                                      # then add /* link: islands */ to it (see Done)
    python3 tools/tu.py sync <tu>     # after a map change: adds STUBs for functions the file lacks

Every function, including ones hidden inside another's old extent (found by `tools/split.py`
find_hidden, named `<module>_<hex>`), is in `symbols.txt` and `config/tu.csv`. If you still find
code that the split does not list as a function, propose it (address + evidence) for
`config/hidden_functions.csv` instead of working around it.

## Sources to read

* asm: `asm/<module>/<function>.s` (pools, `xbsr` = call into the same TU, `.word ... /* insn */`
  = load from a neighbour's pool).
* Ghidra pseudo-C (optional): `$DESPIRIA_GHIDRA/<module>.c`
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
    make                                  # links every MATCH function from C; sha1 OK

Verdicts: **MATCH** (bytes identical), **EQUIV** (instructions and every loaded constant identical, layout differs: usually a
stub before it, a pool shared with a stubbed neighbour, or a `bsr` whose distance differs because a
function between caller and callee has another size), **NEAR n** (n differing halfwords),
**STUB**. With `/* link: islands */` every function that is MATCH in the whole file is linked
from C, wherever it sits: no matching prefix is needed, and NEAR/EQUIV/STUB functions before or
between keep their asm. A function counts when it is MATCH and linked (`make progress`).
`(as the linked prefix ...)`: a function that is EQUIV in the whole file but MATCHes as the end of
a cut prefix (file cut after it); only a prefix directive links that one. `(after stub)`: an earlier function is still a stub, so register state and pools are not
the original's -- work **from the TU head forward**. One run takes ~0.7 s; 5 workers can run it in
parallel (shared Wine prefix, tested 5 x 10 concurrent runs; the tool retries Wine server races).
Diagnostics: `--asm` (SHC listing), `--prefix 'C text'` (stand-in predecessor), `-d` (all diffs),
`--src FILE` (try a variant without touching the TU file). objdiff: `make objdiff`, then
`objdiff-cli diff -p . -u <module>/<tu> <function>` (one unit per TU; `match.py` is the judge).
Small test compiles (a 15-line snippet with `extern` stand-ins) through `tools/tu.py`
`compile_text(..., listing=True)` reproduce a file's register patterns in under a second; examples
in `tools/experiments/f848/` (`python3 tools/experiments/f848/micro.py tools/experiments/f848/m1.c`).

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
   Entry register rule: a function's first scratch register is the last one the previous function
   allocated (a file head starts at r3); a wrong entry register points to a wrong boundary or
   predecessor (docs/compiler.md). `python3 tools/nonmatch_classes.py` classifies what is left.
9. Before more tries on a NEAR function, check docs/compiler.md "Source forms that decide a match"
   (every batch) and "Open problems" (a circular list's end test compares with the address of the
   head's first member, `blk != &heap->top`, not with the head pointer). A NEAR function no longer
   holds back the MATCHes after it (islands), so move on sooner.
10. Hidden empty functions: an unreached `rts; nop` that is not a dead epilogue is a function of
   its own (`void f(void) {}`); tools/split.py finds them (find_hidden, tier `empty`).

## Done

* Every TU file carries `/* link: islands */` from its first MATCH on (one per file): `make`
  compiles the whole file once, links each run of MATCH functions from C at its original address
  and takes the other functions ("islands") from their asm objects. No matching prefix and no cut
  point are needed; a NEAR head no longer holds back the matched functions after it. When every
  function MATCHes, `islands` already links the whole TU (`/* link: all */` does the same).
  `make` fails loudly if a function it links from C is not byte-identical after the link.
* Prefix directives (`/* link: <last function> */`, cut ok) still work; they are only worth it
  for a function that MATCHes as the end of a cut file but not in the whole file. `make progress`
  lists, per TU file not linked whole, how it is linked and anything matched but not linked.
* `const` tables and initialised local arrays (also arrays of pointers) are fine in C: the link
  places them where their bytes are in the original data region.
* `make` prints `verify: N functions linked from C are byte-identical` and
  `build/1ST_READ.BIN: OK` (the link ASSERTs every function's address and each C run's extent;
  the verify step and the sha1 prove the bytes). `make progress` counts matched (TU context) and
  linked (bytes from C in the final link).
* Functions that stay NEAR after ~3 tries for small / ~8 for large: leave the best C in place,
  add a comment `/* NEAR n: <what differs> */` above it, move on.

## Commits and shared files

* Branch `tu/<module>-<tu>`; one commit per TU or per matched function, message
  `<module>/<tu>: <what>`.
* Shared files (`symbols.txt`, `tools/`, `Makefile`, `include/`, `config/`): keep edits to
  `src/<module>/<tu>.c` separate from shared metadata changes. Where shared updates land: TU joins
  in `config/tu_overrides.csv` (experiment as evidence), hidden functions in
  `config/hidden_functions.csv`, names in `config/name_aliases.csv` (aliases: C may use them for
  references, definitions keep the primary name), prototypes in `include/functions.h` via
  `tools/verified_protos.py` (from linked C only: lines marked `verified`; the other lines are
  still Ghidra guesses). A re-cut that would move the boundary of a TU someone is rewriting goes to
  `config/tu_pending.csv` (with its evidence) until that merges.
* After a re-cut: `tools/tu_map.py`, then split the C file (one file per new TU, the functions
  of the other TUs removed, prototypes for what they still call) and prove it with a link.
* TU experiments worth proposing: a head that only matches as the first function of a file (or
  only after its real predecessor's C); a function whose final pool the combined file defers
  into the next function (EQUIV) but that MATCHes when the file ends after it. Run them with
  `match.py <fn> --src <file with exactly those functions>`; `tu_joins.csv` shows `endpool` where
  the asm hints at the second case (a hint only: as common inside files as at file ends).
* Keep TU commits scoped to `src/<module>/<tu>.c`.

## Renaming functions

Placeholder names (`menu_059e02` = module + address) are replaced from rename tables
`config/renames/*.csv` with the header `address,old_name,new_name,confidence,evidence` (an empty
`new_name` keeps the placeholder):

    python3 tools/rename.py --dry-run config/renames/*.csv   # problems + replacements per file
    python3 tools/rename.py config/renames/*.csv             # apply, then make split + make tumap
    make                                                     # must still print build/1ST_READ.BIN: OK

`--allow NAME` accepts a new name that `src/` or `include/` already mention, after checking by hand
that the mention is a comment about this very function (the 2026-12-06 pass needed
`--allow pad_init`); the output lists the files it overrides. It never covers a name that is in the
SDK headers; when `KATANA_SDK` is unknown the output says that the SDK headers were not searched.
The tables themselves are never rewritten: they stay the record of old name and evidence. Names
in `tools/*.py` comments are outside the tool and are updated by hand.

* Validation comes first and is all-or-nothing: `address`/`old_name` must be a game function of
  `config/functions.csv`, or for a function the split found itself (`func_8c......`,
  `<module>_<hex>`: in `symbols.txt`, not in `functions.csv`) its primary name in `symbols.txt`
  (split.py takes such a function's new name from `config/renamed.csv`); `new_name` must be a C
  identifier of at most 40 characters, not a keyword, not starting with `_`, not
  placeholder-shaped (`tools/split.py` `GENERIC_NAME`, which an SDK guess would overwrite), not a
  name or alias of another address anywhere in `symbols.txt` or the `config/` name tables, not an
  identifier already used in `src/`, `include/` or the SDK headers, and given only once across the
  tables. An old name that is also a struct field or variable in C is refused too (the
  replacement is textual). Any problem: exit 1, nothing written.
* What it rewrites: the old name as a whole identifier in `config/` tables, `src/`, `include/`,
  `tools/experiments/`, `docs/` and `README.md`. Generated files are regenerated instead:
  `symbols.txt` and `asm/` by `make split`, `config/tu.csv` and `tu_joins.csv` by `make tumap`
  (the tool runs both; `--no-make` skips them). Other `tools/*.py` are not touched; the dry run
  lists old names left there.
* Old names stay findable: each rename is recorded in `config/renamed.csv`, and `tools/split.py`
  writes the old name as an alias of the new primary name in `symbols.txt`, so C (for example an
  unmerged branch) may still reference it and `grep` finds it. A new name that already was an
  alias of the same address (`config/name_aliases.csv`) is promoted and its alias row dropped.
* TU ids and file names do not change when a TU's head function is renamed: `tools/tu_map.py`
  keeps the name of a TU whose start address is unchanged, so `src/sys/sys_0664b4.c` (TU
  `sys_0664b4`) may begin with a function of another name.
* Code and prose are told apart. In code (C outside comments, CSV name columns) every occurrence
  is renamed. In prose (docs, comments, the `evidence`/`note` columns) the tool leaves paths and
  file names (`name.c`, `src/<module>/name`), TU mentions (`TU <id>`, `` `<id>` TU ``,
  `translation unit <id>`, also across backticks and line breaks) and, once a rename is applied,
  any prose mention of an old name that is a TU id (the dry run counts these per file). C string
  literals, the TU-id columns (`tu`, `blocked_by`) and doc regions between
  `<!-- rename.py: keep -->` and `<!-- rename.py: end -->` (verbatim program output) are never
  touched. Still read the diff of the prose: whether a name means the function or its file is
  not always visible from the text.
* A second run with the same tables is a no-op, also after a later table renames a function
  again (A -> B, then B -> C); after merging a branch that still uses old names, re-running the
  tables rewrites the leftovers to the current name. Two limits: prose mentions of the 28 old names
  that are also TU ids are left alone on such a re-run (they are reported per file; fix by hand
  the ones that meant the function), and a leftover of A is rewritten to B, not C, when the B -> C
  table is applied in the same run, so run the tables once more afterwards.
* `tools/split.py` reserves the old names of `config/renamed.csv` for their address before it
  applies SDK and data names, and stops if one cannot become an alias.

## How linking works (for reference)

`make` compiles each TU file that has a link directive with `tools/tu.py cc` (SHC 5.1 + elfcnv)
and generates `name = _name` / `_X = X` aliases (SHC prefixes C symbols with `_`).

* `/* link: islands */` (tools/islands.py): the whole file is compiled once and every function is
  judged on that object exactly as `tools/match.py` does in whole-file context. Each maximal run
  of consecutive MATCH functions becomes its own section of `build/src/<module>/<tu>.o`
  (`.text.c.<first function>`), placed at the run's original address; the other functions are
  linked from `build/asm/<module>/<fn>.o` at theirs (`build/game_link.rsp` lists the objects ld
  really links). Why this is byte-identical: MATCH means the function's compiled extent has the
  original length and, after relocation, the original bytes over its whole extent (instructions,
  pool words, padding); the asm islands are the original bytes. Pools are owned by address range,
  so a run loading from a pool inside an island (or the reverse) reads the original word. Only the
  relocations inside runs are kept; a reference to the compiled `.text` is re-based on the
  function owning the target (`_owner` + offset, the rule match.py resolves it with), so a
  reference into an island resolves to the asm function. `.rodata`/`.data` are placed where
  match.py placed them (all bytes and pointer words equal to the original) and not linked when
  they do not place. Checks: ld ASSERTs per run (end address) and per function (address), then
  `tools/objects.py verify` compares every C function with the original before the sha1.
  `build/src/<module>/<tu>.islands.json` records verdicts and runs; `build/game_link.json` what the
  final link takes from C (read by `make progress` and `make objdiff`).
* `/* link: all */`, `/* link: <function> */`: the file cut after the last linked function, its
  `.text` placed at the TU start in place of the asm objects of those functions.

* SHC runtime (module `crt`): linked from the members of the SDK's `Lib/sh4nlfzn.lib` (needs
  `KATANA_SDK`, like the compiler), placed by `config/crt_lib.csv` (`tools/crtlib.py scan`; docs/library.md
  *Runtime link*). The aliases are `symbols.txt name = sh4nlfzn.<object symbol>`; C imports such as
  `_memset` resolve through the usual `_X = X` to them. Not decompiled: `make progress` counts them as
  *library*.

`#pragma inline_asm` placeholders are not used: SHC accepts them only with `-code=asmcode`, and
even then wraps them in its own frame, `BRA` pool dump, `.ALIGN 4` and `RTS/NOP`
(docs/compiler.md, *Partially decompiled TUs*); islands take the asm from separate objects instead.
