# synth/synth_create (batch 3) -- proposals

TU `synth_create` (0x8C051884-0x8C057DC0, 50 functions): every function MATCHes, linked as
`/* link: all */`, `make` = OK. No split, no hidden functions. synth_052624 matched as the
file's 18th function (tried as a file head with --src: no change), so the TU is one file.

## Header / struct fixes (include/menu.h SynthWork, evidence = matched C in src/synth/synth_create.c)

* 0x900..0x91F is `s32 cursor_aux[8]` (synth_051eb0 clears cursor[n], cursor_target[n],
  cursor_aux[n]); 0x904 = cursor_aux[1] (Memory/Bank count written by synth_054782),
  0x91C = cursor_aux[7] (bank count, synth_0523d8 / synth_054e24). `bank_count` and `f_91C`
  are the same array.
* 0x920 / 0x924 / 0x928 must be three scalar fields (load_handle, tex_handle, model_handle):
  `x->arr[2] |= f()` gives `mov.w off,r8` where the original has `mov.w off,r0; mov r0,r8`
  (synth_create).
* `bank` is `struct { s32 slot; f32 key; } bank[67]` (synth_0523d8 returns `bank[i].slot`,
  synth_054e24 reads `(int)bank[i].key`).
* 0x938 `return_state` is a `TaskFunc` (stored from task->update, passed to synth_051da8).
* 0x934 `mind_model_task` is a `Task *` (->obj->visible = 0, task_kill).
* 0x9EC and 0x9FA are both a 14-byte struct of 7 s16 (`stat_delta`, `new_stats`): copied with
  `_slow_mvn` (r0 = 14) in synth_05616c.
* 0x9C8 is read with mov.w in synth_0566a4 only because the store is to an s16 roster entry
  (no type change needed).

## Globals that only match as struct members (data_symbols / headers)

* `menu_b_8C2EDFB0` (game data): `g_memory_roster` (+0x30, s16[6]) and `g_field_minds`
  (+0x3C, s16[2]) must be accessed as `menu_b_8C2EDFB0.party[i]` / `.field[i]` in
  synth_055274, synth_0566a4, synth_057680 (plain s16 arrays give an extra `exts.w` and a
  different store order: NEAR 149 -> MATCH). Proposal: alias g_memory_roster/g_field_minds as
  members of the GameData struct in globals.h.
* `menu_b_8C555CE8` (frame counter) + `g_flash_color` (+4) + `g_flash_alpha` (+8) form one
  struct: the original reloads the pool word of g_flash_alpha at every access
  (synth_056340, mind_special_show).
* `g_movie_flags` = `B_8C2EDF68.movie_flags` (+0x0C of the 40-byte master globals; same as
  src/master/master_create.c MasterGlobals) -- synth_056076 NEAR 8 -> MATCH.
* `g_pad` = `B_8C2EF608.cur` (synth_054782 reloads the pool word after a pool dump).

## Prototypes (from matched C; Ghidra guesses in functions.h are wrong)

* `menu_059414(Rect *r, float z, s32 style, u32 color, float t)` (float z is the 2nd arg).
* `menu_059384(s32 *rect, float z, s32 style, s32 color, u32 color2)`;
  `menu_059338(Rect *r, float z, s32 style, u32 color)`; `menu_059518(Rect *r, s32 style, u32 color, float t)`.
* `menu_0584d8(float x, float y, float z, u32 icon)` (icon last).
* `sprite_create_a(s32 slot, s32 id, float x, float y, float z)`;
  `sprite_create_child_a(s32 slot, s32 id, float x, float y, float z, u32 color)` returns Task *.
* `model_create(Vec3f pos /* by value */, float scale, s32 flags)` returns Task *.
* `menu_058c26(s32 x, s32 y, s32 z, s32 w, s32 h)`; `menu_058680(x, y, h, top, count, rows)`.
* `util_0742ea`, `util_0742c8` return s16 (caller `exts.w`).
* `synth_052394(s32 id)` returns D_8C08B3D0[util_074498(id)] (s32 table).
* `menu_05ae08(s32 rect, s16 *abilities)` is also called with the literal `(s16 *)2`
  (synth_057278, synth_057680): probably a mode flag, the parameter may really be an int.

## Data names

* D_8C08B3B0 s32[4] family score bias; D_8C08B3C0 s32[] movie lengths; D_8C08B3D0 s32[] cost
  table; D_8C08B404 char*[4] top-menu labels; D_8C08B428 char*[8] top-menu descriptions;
  D_8C08B448 char*[4] confirm prompts (D_8C08B458 / D_8C08B45C follow it);
  D_8C08B460 char*[] sort labels; D_8C08B714 MenuRect (enhance progress bar);
  D_8C08B414 float gene-orb ring radius; util_b_8C6F4884 MindDef * (80-byte records,
  abilities at 0x24, kind at 0x48 == 13 -> can mutate).
* Strings placed from C: "$%7d", "%4d", "%3d", "%2d", "MP%3d", "YES NO", "sprite", "synthe",
  "SPECIAL MIND", the SJIS "EMPTY" and dash strings; the float table thr[6] (0x8C0795F4) as
  an initialised local array.

## New idioms (for docs/compiler.md)

1. A bare `{ locals; ... return x; }` block after an early `if (!t) return 0;` moves the final
   pool dump before the trailing dead epilogue and gives the original register order
   (synth_create). Block-scoped locals sharing stack slots also explain synth_056800 /
   synth_053230 / synth_055274 frames.
2. Signedness of a local changes register rotation: `s32 col` vs `u32 col` (synth_053230 NEAR
   12 -> MATCH); and a comma statement `x += 96, y += 0xD0;` differs from two statements
   (synth_052624 NEAR 9 -> MATCH).
3. `if (f)` on a float loads the value first (`fmov @..,fr3; fldi0 fr2`), `if (f != 0.0f)`
   loads 0 first. Folded constant divisions (`1.0f / 20.0f`) are loaded through an integer
   pool word (`mov.l; lds; fsts`), a literal `0.05f` through `mova`.
   Also: `Rect r` fields vs `s32 r[4]` decide register choice (synth_054b10 needs the array,
   synth_054e24 the struct); `x -= expr` evaluates expr before x where `x = x - expr` does not;
   a `case` that ends in `break;` inside an `if` with no else reproduces `bra end` directly.
