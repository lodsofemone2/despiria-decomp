# Proposals from branch tu/pad-batch2

## TU split: pad_065208 is (at least) three files
bsr graph of the 88 functions (index in tu.csv order): 0..32 only call into 0..32, 33..57 only
into 33..57, 58..87 only into 58..87; no edge crosses 32|33 or 57|58.

- **Split before sys_0664b4 (0x8C0664B4)** -- experiment: `/tmp` copy of the TU file cut into
  A = pad_065208..sys_066494 and B = sys_0664b4..sys_067168 (same headers), run with
  `match.py <fn> --src A|B`:
  - in the combined file sys_066494 is EQUIV (its pool is deferred into sys_0664b4) and
    sys_0664b4, sys_0664d6, sys_066500, sys_06651c are EQUIV / NEAR 13 (pools one function late);
  - A alone: sys_066494 MATCH (file end dumps its pool where the original has it);
  - B alone: sys_0664b4, sys_0664d6, sys_066500, sys_06651c MATCH (sys_0664b4's pool lands after
    sys_0664d6 as in the original).
  So pad_065208 ends at sys_066494 (file loader: pad input reset, file ring, AFS partitions,
  directory list, texture upload) and a new TU (VMU / backup: buInit, buLoadFile, buSaveFile,
  buMountDisk ...) starts at sys_0664b4.
- **Script VM file**: 58..87 (script_system_create .. script_06806c) never call 33..57, but
  sys_067168's literal pool (B_8C386538, B_8C38653C) sits inside script_system_create
  (0x8C0671B8), so sys_067168 and script_system_create share a file: the boundary is before
  sys_067168 (it writes script globals next to B_8C386520/534), not before
  script_system_create. Not yet confirmed by a MATCH experiment (the VMU file still has NEAR
  functions that shift the pools).

## Prototypes (from matched C)
- `int file_load_name(int afs, char *name, void *dest, int size, int param)`, `int file_load_afs(int afs, int entry, void *dest, int size, int param)`, `int file_open(int afs, char *name, void *dest, int size)`: return the request bit `1 << ring index`.
- `void *file_065ad8(char *name, int *psize)` (load a whole GD file into sys_malloc memory).
- `void file_065b5c/file_065b90/file_065bc4/func_8c065bf8/file_065c90(int req, int v)`: set is_afs / packed / f_068 / entry / param of the request whose bit is `req` (`movie_072e0e(req, 0, 1)` = bit -> index).
- `void *file_load_get_ptr(int req)`, `int file_065c5c(int req)` (size), `void file_load_set_slot(int req, int a, int b)` (fields 0x50/0x54).
- `int file_load_done(unsigned int bits)`, `int file_065d5c(void)` (no request in flight).
- `void file_065dac(char *path)` (gdFsChangeDir per '/' component), `char **func_8c065e32(char *dir)` (file name list into B_8C385020).
- `int sys_0660c8(char *p)`-style PVR chunk skip: matched as `char *sys_0660c8(char *p)`.
- `void tex_upload_from_file(char *buf, int type, int slot, int b)`; `void sys_0660fa(NJS_PVRHEADERDATA *, int gidx)`.
- `int afs_find_by_name(int id)` is an id -> id map (13 pairs), not a name lookup: rename suggestion `afs_map_id`.
- `VmuDrive *sys_066500(int drive)`; `int sys_06651c(drive, fname, buf)` = buLoadFile; `int sys_06654c(drive, fname, buf, nblock)` = buSaveFile with the RTC date; `int func_8c0665b4(drive, fname)` = buDeleteFile; `void sys_0665dc(int drive)` = mount.

## Struct fields
- include/file.h FileRequest: 0x04 is the ADXF handle (int, `f_004`), 0x00 the GDFS handle (file_open), 0x5C is an int frame counter (timeout 240, header has `void *f_05C`), 0x6C an int retry counter (`void *f_06C`), 0x50/0x54 ints (file_load_set_slot), 0x68 int flag (copy palette before upload).
- Texture memory list is the SDK's 68-byte NJS_TEXMEMLIST (sys_0660fa indexes `_nj_texmemlist[i]` with stride 68).
- B_8C386228: 8 VMU drive records of 0x5C bytes (work ptr 0x50, work size 0x54, flags 0x08/0x0C).
- D_8C07A208: 24 ADX partition records {ptid, fname, dir, ptinfo} (pad_065208 loads them).
- g_file_ring_head / B_8C2EF624 behave as `volatile` (reloaded after `++`); see the file's NEAR notes.

## Symbols
- `njPrintColor` = 0x8C0DCA5A (inside njPrintSize's extent; the game's pool word is
  `njPrintSize+0xC`). func_8c06685c is MATCH except for that relocation.

## Idioms found (for docs/compiler.md)
- `for (;;)` and `while (1)` differ: `for (;;)` emits the entry `bra` to a bottom `bra top`
  (file_065dac, tex_upload_from_file MATCH only with `for (;;)`).
- `while (c) ;` emits `bra cond; nop` (an empty pool-dump point) before the loop, `do {} while (c);`
  does not (sys_0664d6 = do-while, save_vmu_info's buStat wait = while).
- `long`/`Sint32` locals are not narrowed for a char store: `buf[11] = i + '0'` loads `int i`
  with `mov.b` but `Sint32 i` with `mov.l` (save_vmu_info).
- An empty then-branch `if (f & 1) { } else { ... }` gives `bt else; bra end` + a pool dump
  (script_op_command).
- `return; call();`: an unreachable call after `return` still makes SHC save pr
  (file_065f88, a disabled body).
- Uint32 (unsigned long) loop counters compare unsigned against Sint32 fields (`cmp/hs`), where
  `unsigned int` gives `cmp/ge` (func_8c065e32).

## Open-problem candidate: value reuse across a conditional branch
func_8c0669c8 (NEAR 97), sys_066c78 (15), script_task_update (15), script_run (6),
script_op_command (8): at an else-if / after a `tst; bt`, the original never reuses a register
that holds a tracked value (pool address or loaded pointer); it reloads into the next free
register. Ours reuses it. Many other else-if chains in the same file match, so it depends on
something not yet identified (all five involve a value loaded in the condition itself).
