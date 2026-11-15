# fix2/sys: proposals (sys_0664b4, sys_071bdc, saveload, dennou, util/mem leftovers)

## TU splits (config/tu_overrides.csv; experiment = evidence)

* **sys_071bdc: new TU at movie_072ab4 (0x8C072AB4) and another at movie_072db8 (0x8C072DB8).**
  Both joins are `cut ok`, both starts are 0 mod 4.
  - In the combined file movie_072ac0 is NEAR 218 (entry register r2 where the ROM has r3, pool
    dump later) and movie_072ca0 EQUIV (final pool deferred into movie_072db8, so 072db8 NEAR 22).
  - A file holding exactly movie_072ab4..movie_072ca0 (header + those six functions) MATCHes all
    six; a file holding movie_072db8..movie_072fa0 MATCHes all six. A file starting one function
    earlier (movie_072a86..) leaves movie_072a86 NEAR 10 as a head, so the first file ends at
    movie_072a86.
  - Mechanism (for docs/compiler.md): the first scratch register of a function is the LAST one
    allocated in the previous function (movie_072a86's loop increment r2 -> 072ac0 starts r2;
    a file head starts with r3). Replacing 072ab4's body by `int a; a = 1;` (mov #1,r3) turned
    072ac0 EQUIV in the combined file. 072ab4 itself allocates nothing (bsr), so 072ac0's r3 can
    only come from a file start.
  - Split of src/sys/sys_071bdc.c once the cut lands: lines from `typedef struct MvCam` to
    movie_072ca0 -> the new movie_072ab4 TU, movie_072db8.. -> the movie_072db8 TU (each needs the
    file's header: includes, externs, MvPoint3/MvCam types).

## Source forms found (docs/compiler.md)

* **Unsigned globals with int casts in the clamps** (func_8c0669c8): the debug cursor
  D_8C08BAF4/F8 is `Uint32`; `NJM_LOCATION(ox + D_8C08BAF4, oy + D_8C08BAF8)` then gets the ROM's
  y-half register (r2), which `(Uint32)` casts on int globals do not; the `< 0` / `>= 48` clamps
  are `(int)D_8C08BAF4 < 0` (signed cmp/pz, cmp/ge in the ROM).
* **Nested `if` moves a pool dump earlier** (save_vmu_info, EQUIV -> MATCH, and sys_0670e8 after
  it): `if (buGetLastError(drive) == 0) { if (saveload_05ebb0(buf + 128) == 1) return 1; }`
  instead of `&&` in the count == 1 block (the four-file loop keeps `&&`).
* **Script globals as one struct** (script_system_create NEAR 4, script_task_update NEAR 15,
  func_8c06745c NEAR 2 -> MATCH): g_script_ctx (8C38650C, `ScVm *vm[5]`) and B_8C386520
  (`int f_14[5]`) are members of one struct `ScriptSys`; the clearing loop then loads the
  constant 0 before the array address, and the vm reloads after `!= 0` tests appear.
* **Function-pointer table of one-member structs** (script_op_command NEAR 8 -> MATCH):
  `ScCmd { void (*fn)(ScVm *); } D_8C08C0C4[], D_8C08BBA4[]` and `tbl[op - 64].fn(vm)`: SHC
  loads the entry into a fresh register instead of reusing the index register.
* **Case falling into `default: break;`** (script_run NEAR 6 -> 5): the ROM's dispatch default
  targets the last case's trailing `bra`; `case 62: ... if (...) {...} default: break; }` (no
  break in case 62) gives it.
* **Byte-colour struct instead of `unsigned char *`** (movie_072e7e NEAR 6 -> MATCH):
  `out->a = col; col >>= 8; out->b = col; ...` re-reads the low byte of col from the stack after
  each shift (mov.b @(4,r15)); `out[3] = col; ...` reuses the shifted register.
* **Optimised file (util_073e6c, -optimize=1): constants as locals.** pos_parse NEAR 120 -> 94 with
  `mask = N - 1;` assigned before the util_073a2a call (so it lives across it: r14, as the ROM
  loads 0xFFF into r14 before the jsr) and `bit = 256;` after the header loads (the ROM's spilled
  stack slot @(12,r15)); with that, util_073e6c and util_073e9e MATCH (shared pool). Left: s gets
  a scratch register (ROM r13) and left a callee-saved one (ROM r5); assigning s before the call
  gives it r14; declaration order and `register` (worse: `register` demotes) do not reproduce the
  ROM's priority order.

## Still open (tried here; see the comments above each function)

* script_run NEAR 5 (g_field_task reload in case 62 restarts at r3, ROM continues to r1) and
  script_decode_operand NEAR 6 (entry register: the last register allocated in script_run, see
  the movie split mechanism) -- fixing the first should fix the second.
* saveload_06004c NEAR 2 (open problem 2: r0 tracking across the ROM's `bra next`).
* menu_05ba20 NEAR 24 / menu_05c600 NEAR 22: `240 + x - wob + 12` folds to `x - wob + 252` in every
  int form; the ROM evaluates x first and adds it into 240's register (our SHC loads a constant
  operand first unless the other operand is more complex). ~35 forms, listed in the C comment.
* menu_05da10 NEAR 54 (g_menu_work reload at `case 2:`); menu_05de0c / menu_05dff0 stay EQUIV
  (bsr displacement) until it and the two fold functions match.
* Open problem 1 (mem_alloc NEAR 8, sys_070ed0 NEAR 4): the one new idea, the loop pointer as a
  block-scoped local (bare block after the size check), changes nothing.
