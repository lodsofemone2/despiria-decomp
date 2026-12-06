# Other SHC releases (compiler-version sweep, 2026-11-15)

Question: was deSPIRIA (or some of its source files) built with another Hitachi SHC release than
the Katana SDK R10.1 one we use (`SH SERIES C/C++ Compiler Ver. 5.1 (Release11)`)?

**Verdict: no.** No release gains a single function anywhere, for the whole game or for any file.
5.1 Release 04, 08 and 11 produce byte-identical objects for all 46 TU files (they cannot be told
apart on this code); every other release loses MATCHes. None of the 25 functions in
docs/remaining.md moves towards MATCH under any release. The game is consistent with one 5.1
release between Release 04 and Release 11 for every file (05-07, 09, 10, 12 were not available to
test), and the remaining differences are not a compiler-version problem. Per-file compilers were
therefore not introduced (no `shc-version` directive).

## Releases

Tested from local release directories under `$SHC_VERSIONS_DIR` (`shc-v<release>/`). Every release
keeps its executables in `bin/` (file names in mixed case: SHC.EXE / shc.exe); none ships a usable
C include directory (5.1r13's `bin/include` has C++ headers only), so all use the SDK's
`Include/SHC`. sha1 prefixes:

| release | files | shc.exe | shcmdl | shcgen | shcpep | elfcnv | runs |
|---|---|---|---|---|---|---|---|
| 5.0r10 | 21 | d9615b0e | 3495d89d | 91c10946 | c20b4a26 | ca5d2ba4 | no: rejects `-fpu` and `-round` (3305 Invalid command parameter): predates the SH-4 FPU options |
| 5.0r26 | 25 | 0549eec2 | 7960edd4 | f06fb735 | 98d687f4 | ca5d2ba4 | yes (subcommand file); 5 files fail (below) |
| 5.0r28 | 25 | 57c85a3d | 22c2dd48 | 821becde | 920c065b | ca5d2ba4 | as 5.0r26 |
| 5.0r31 | 26 | da64773a | 1c7deec5 | 538d5ec3 | 24e74a38 | ca5d2ba4 | as 5.0r26 |
| 5.0r32 | 28 | 9a42f44e | 877d8f1d | 3ce79bcc | e582699c | ca5d2ba4 | as 5.0r26 |
| 5.1r01 | 28 | 00261613 | 8e98946a | 8c953334 | e7c66556 | ca5d2ba4 | yes |
| 5.1r03 | 29 | 79dfe47a | bcedda7a | 34e9d45a | 156e8050 | 70eb6e88 | yes |
| 5.1r04 | 21 | d56dc91d | 496211cc | c7b49b43 | e2c6c688 | ca5d2ba4 | yes |
| 5.1r08 | 30 | 4209193b | 021374b7 | 0fec4268 | 58d083c9 | ca5d2ba4 | yes |
| 5.1r11 | 14 | a621276a | 0f53698d | 92519d0b | ef53e558 | 70eb6e88 | yes |
| 5.1r13 | 36 | c47824af | af9ce591 | 42c7d1aa | 36c90785 | 70eb6e88 | yes |

* The standalone 5.1r11 archive is the SDK's compiler: all 11 executables it ships (shc, shcmdl, shcgen,
  shcprm, shcfrt, shcpep, shctil, shcasm, shcprep, elfcnv, asmsh) have the same sha1 as the SDK's
  `Utl/Dev/Hitachi` copies, and its whole-game verdicts equal the default's exactly (46 files,
  1,289 verdicts incl. NEAR counts).
* SHC 5.0 stops at a short command line (`3320 (F) Command parameter buffer overflow` with our
  defines + include dirs): with `SHC_DIR` set, the wrapper passes the compiler options through a
  `-subcommand=` file (5.1 reads it the same way; 5.1r11 that way = default, verified).
* SHC 5.0 (r26-r32) cannot compile the SDK R10.1 header `sg_pdkbd.h` (`//` comments with SJIS
  text: `2500 (E) Illegal token "@"`, lines 131-137 / 250-252), so the 5 TU files that include
  Shinobi's keyboard header fail: gd_init, text_draw_string, file_load_partitions, obj_model_init,
  vmu_init. Not fixed (the header is SDK data; 5.0 loses everywhere else anyway).

## Whole-game table (every TU file compiled with the release)

| release | MATCH | gained | lost |
|---|---|---|---|
| default (SDK 5.1r11) | 1264 | | |
| 5.0r10 | 0 | 0 | 1264 |
| 5.0r26 | 129 | 0 | 1135 |
| 5.0r28 | 129 | 0 | 1135 |
| 5.0r31 | 299 | 0 | 965 |
| 5.0r32 | 299 | 0 | 965 |
| 5.1r01 | 964 | 0 | 300 |
| 5.1r03 | 1246 | 0 | 18 |
| 5.1r04 | 1264 | 0 | 0 |
| 5.1r08 | 1264 | 0 | 0 |
| 5.1r11 | 1264 | 0 | 0 |
| 5.1r13 | 1262 | 0 | 2 |

Per-file breakdown of gains: none (no release gains a function in any file).
Losses, per file:
* 5.1r13: script_get_string -2 (script_msgwin_slide_update NEAR 7, script_fx_fade_out_update EQUIV as a knock-on).
* 5.1r03: battle_target_cursor_reset -6, text_draw_string -8, vmu_init -4.
* 5.1r01: 300 functions in 26 files. 5.0r31/r32: 965 in 39 files. 5.0r26/r28: 1,135 in 45 files.
  (5.0r26 = 5.0r28 and 5.0r31 = 5.0r32 in every verdict.)

## The 25 non-matching functions, per release

FAIL = the file does not compile with that release (5.0r10: options; 5.0 r26-r32 on vmu_init:
sg_pdkbd.h). Lower NEAR is better; nothing improves anywhere.

| function | default | 5.0r10 | 5.0r26 | 5.0r28 | 5.0r31 | 5.0r32 | 5.1r01 | 5.1r03 | 5.1r04 | 5.1r08 | 5.1r11 | 5.1r13 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| battle_alua_flee | NEAR 3 | FAIL 0 | NEAR 218 | NEAR 218 | NEAR 220 | NEAR 220 | NEAR 3 | NEAR 3 | NEAR 3 | NEAR 3 | NEAR 3 | NEAR 3 |
| battle_check_mind_abils | NEAR 24 | FAIL 0 | NEAR 133 | NEAR 133 | NEAR 131 | NEAR 131 | NEAR 104 | NEAR 24 | NEAR 24 | NEAR 24 | NEAR 24 | NEAR 24 |
| battle_menu_abilities | NEAR 66 | FAIL 0 | NEAR 935 | NEAR 935 | NEAR 959 | NEAR 959 | NEAR 529 | NEAR 66 | NEAR 66 | NEAR 66 | NEAR 66 | NEAR 66 |
| battle_st_exp | NEAR 6 | FAIL 0 | NEAR 11 | NEAR 11 | NEAR 6 | NEAR 6 | NEAR 6 | NEAR 6 | NEAR 6 | NEAR 6 | NEAR 6 | NEAR 6 |
| battle_st_exp_wait | NEAR 5 | FAIL 0 | NEAR 10 | NEAR 10 | NEAR 5 | NEAR 5 | NEAR 5 | NEAR 5 | NEAR 5 | NEAR 5 | NEAR 5 | NEAR 5 |
| menu_draw_item_list | NEAR 24 | FAIL 0 | NEAR 203 | NEAR 203 | NEAR 180 | NEAR 180 | NEAR 24 | NEAR 24 | NEAR 24 | NEAR 24 | NEAR 24 | NEAR 24 |
| menu_draw_equip_list | NEAR 22 | FAIL 0 | NEAR 216 | NEAR 216 | NEAR 183 | NEAR 183 | NEAR 22 | NEAR 22 | NEAR 22 | NEAR 22 | NEAR 22 | NEAR 22 |
| menu_st_item_target | NEAR 54 | FAIL 0 | NEAR 322 | NEAR 322 | NEAR 298 | NEAR 298 | NEAR 54 | NEAR 54 | NEAR 54 | NEAR 54 | NEAR 54 | NEAR 54 |
| menu_st_equip | EQUIV | FAIL 0 | NEAR 100 | NEAR 100 | NEAR 112 | NEAR 112 | EQUIV | EQUIV | EQUIV | EQUIV | EQUIV | EQUIV |
| menu_st_minds | EQUIV | FAIL 0 | NEAR 176 | NEAR 176 | NEAR 165 | NEAR 165 | NEAR 73 | EQUIV | EQUIV | EQUIV | EQUIV | EQUIV |
| mem_check_coalesced | NEAR 4 | FAIL 0 | NEAR 13 | NEAR 13 | NEAR 16 | NEAR 16 | NEAR 4 | NEAR 4 | NEAR 4 | NEAR 4 | NEAR 4 | NEAR 4 |
| mem_check_links | NEAR 23 | FAIL 0 | NEAR 28 | NEAR 28 | NEAR 47 | NEAR 47 | NEAR 23 | NEAR 23 | NEAR 23 | NEAR 23 | NEAR 23 | NEAR 23 |
| mem_alloc | NEAR 8 | FAIL 0 | NEAR 20 | NEAR 20 | NEAR 21 | NEAR 21 | NEAR 8 | NEAR 8 | NEAR 8 | NEAR 8 | NEAR 8 | NEAR 8 |
| saveload_st_save_select | NEAR 2 | FAIL 0 | NEAR 107 | NEAR 107 | NEAR 107 | NEAR 107 | NEAR 15 | NEAR 2 | NEAR 2 | NEAR 2 | NEAR 2 | NEAR 2 |
| sc_msg_close | NEAR 11 | FAIL 0 | NEAR 66 | NEAR 66 | NEAR 87 | NEAR 87 | NEAR 11 | NEAR 11 | NEAR 11 | NEAR 11 | NEAR 11 | NEAR 11 |
| script_msg_show | NEAR 7 | FAIL 0 | NEAR 90 | NEAR 90 | NEAR 98 | NEAR 98 | NEAR 7 | NEAR 7 | NEAR 7 | NEAR 7 | NEAR 7 | NEAR 7 |
| script_decode_operand | NEAR 6 | FAIL 0 | FAIL 0 | FAIL 0 | FAIL 0 | FAIL 0 | NEAR 6 | NEAR 6 | NEAR 6 | NEAR 6 | NEAR 6 | NEAR 6 |
| script_run | NEAR 5 | FAIL 0 | FAIL 0 | FAIL 0 | FAIL 0 | FAIL 0 | NEAR 5 | NEAR 12 | NEAR 5 | NEAR 5 | NEAR 5 | NEAR 5 |
| task_iter_first | NEAR 4 | FAIL 0 | NEAR 12 | NEAR 12 | NEAR 22 | NEAR 22 | NEAR 4 | NEAR 4 | NEAR 4 | NEAR 4 | NEAR 4 | NEAR 4 |
| task_reap_killed | NEAR 4 | FAIL 0 | NEAR 9 | NEAR 9 | NEAR 9 | NEAR 9 | NEAR 4 | NEAR 4 | NEAR 4 | NEAR 4 | NEAR 4 | NEAR 4 |
| task_iter_next | NEAR 2 | FAIL 0 | NEAR 6 | NEAR 6 | NEAR 4 | NEAR 4 | NEAR 2 | NEAR 2 | NEAR 2 | NEAR 2 | NEAR 2 | NEAR 2 |
| task_count_or_kill_type | NEAR 12 | FAIL 0 | NEAR 14 | NEAR 14 | NEAR 12 | NEAR 12 | NEAR 12 | NEAR 12 | NEAR 12 | NEAR 12 | NEAR 12 | NEAR 12 |
| task_create | NEAR 36 | FAIL 0 | NEAR 212 | NEAR 212 | NEAR 175 | NEAR 175 | NEAR 67 | NEAR 36 | NEAR 36 | NEAR 36 | NEAR 36 | NEAR 36 |
| task_run_all | NEAR 32 | FAIL 0 | NEAR 368 | NEAR 368 | NEAR 377 | NEAR 377 | NEAR 41 | NEAR 32 | NEAR 32 | NEAR 32 | NEAR 32 | NEAR 32 |
| pos_parse | NEAR 94 | FAIL 0 | NEAR 110 | NEAR 110 | NEAR 104 | NEAR 104 | NEAR 104 | NEAR 94 | NEAR 94 | NEAR 94 | NEAR 94 | NEAR 94 |

## What kind of differences the nearby releases make (on files that MATCH with 5.1r11)

* **5.1r04, 5.1r08**: none. All 46 TU files compile to byte-identical objects (whole file, stubs
  included).
* **5.1r13**: one function, script_msgwin_slide_update: an `a = a + b * c` float update compiles to `fmac`
  with other FP registers (two extra `fmov` to shuffle fr0/fr3 into place, +6 bytes); integer
  code is unchanged everywhere. 45 of 46 objects byte-identical.
* **5.1r03**: addressing-mode choice for byte array reads: our r11 C `s[i + 1]` gives
  `add r0,r2; mov.b @(1,r2),r0` (ROM), 5.1r03 computes the index (`add #1,r0; mov.b @(r0,r2),r3;
  exts.b`); plus knock-ons (pool/branch shifts) in the same files. 18 functions.
* **5.1r01**: extra sign extensions on narrow arithmetic (`exts.w` after `shll2` on a short
  index), another scratch register for the `jsr` target (r3 vs ROM r2), pool padding: 300
  functions.
* **5.0 (r26-r32)**: char/short handling (`mov.b` + `exts.b` where 5.1 loads a long), different
  branch layout and stack slot use: most functions differ.

So the code is sensitive to the release (every release outside r04-r11 visibly changes it), which
makes the identical result of r04/r08/r11 and the zero gain everywhere meaningful.

## How to select a release

    SHC_DIR=$SHC_VERSIONS_DIR/shc-v5.0r32 python3 tools/match.py mem_alloc
    SHC_DIR=... make progress           # whole game; cache in build/versions/shc-v<rel>/
    python3 tools/compiler_versions.py [5.1r13 ...] [--md]   # the tables above (all releases by default)

`tools/shc/hitachi` honours `SHC_DIR` (a release dir holding the executables directly or in
`bin/`; tools the release lacks come from the SDK; headers from the SDK unless the release has an
include dir with string.h). Unset, everything is the SDK compiler as before. tools/tu.py,
match.py and progress.py inherit it; progress.py keeps a separate cache per release
(`build/versions/<release>/progress_cache.json`, the default cache is untouched).
`SHC_VERSIONS_DIR` (required by `tools/compiler_versions.py`) is where it looks for
`shc-v<release>` directories.

## Not verified

* Releases 5.1r05-r07, r09, r10, r12 and anything after r13 (not in the tested set).
* Whether the game's own SDK headers were R10.1 (5.0's failure on sg_pdkbd.h is about R10.1's
  header, not evidence about the game).
* `make` / linking with another release (only judging was swept; the link always uses the default).
