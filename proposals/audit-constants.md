# match.py strictness audit (map pass 4): constants to fix in worker-owned files

`tools/match.py` before the audit: MATCH was already byte-strict on every pool word (float/int
constants included); relocated words were resolved through symbols.txt and compared as
addresses. Two blind spots:

* **EQUIV compared a `mova` target by its offset, not its value.** SHC loads float constants with
  `mova L,r0; fmov @r0,frN`, so a wrong float was reported EQUIV (battle_status_panel_update
  20.0f/22.0f, already fixed on main). Fixed: the mova target word is compared by value.
* **MATCH tolerated bsr displacements** (callee compared by name). Now EQUIV
  ("bsr displacement only"): the caller's C is right, a function between caller and callee has
  another size, so it cannot link before that one is fixed.

Data sections: place_data compared every byte and every named pointer, but masked pointers into
the file's own sections (`char *tbl[] = {"..", ..}`); match.py now checks those too
(Unit.verify_data). No verdict changed through it.

## Wrong constants (C differs from the ROM; owner file in brackets)

| function | file | offset (address) | ROM | ours | suggested fix |
|---|---|---|---|---|---|
| battle_st_victory | src/battle/battle_03c480.c line 2474 [fix/battle-menus or battle3 owner] | +0x188 (0x8C042194, `mova` + `fmov @r0`) | 0x3D23D70A = 0.04f | 0x3C23D70A = 0.01f | `if ((B_8C2EDB74 -= 0.04f) > 0.0f) return;` |

It was reported EQUIV (not MATCH), so it was never counted as matched; it is NEAR 1 now.

## MATCH -> EQUIV by the strict bsr rule (no source error in these functions)

The fix is in the function between caller and callee (size differs), not here:
menu_05de0c, menu_05dff0 (dennou_create); crt_074caa (func_8c074004); pad_065260,
tex_upload_from_file (pad_065208); pad_064a70 (party_menu_create); save_check_file
(saveload_create); sc_ai_get_unit_a..e, sc_ai_select_target (script_get_string); sys_06710a,
sys_067128 (sys_0664b4).

## NEAR -> EQUIV (the old mova offset compare was layout-dependent)

saveload_0602a2 (was NEAR 83), script_06ca88 (NEAR 4), movie_072ca0 (NEAR 20): instruction stream
and every loaded constant equal; only layout differs.
