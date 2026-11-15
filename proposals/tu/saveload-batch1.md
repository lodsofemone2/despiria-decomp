# Proposals from tu/saveload-batch1

## symbols.txt / function table
- Add `0x8C05EBF8 saveload_05ebf8 func saveload` (and end saveload_05ebb0 at 0x8C05EBF8). Evidence: after 05ebb0's trailing dead epilogue (7F04 000B 0009 at 8C05EBF2) a complete function starts at 8C05EBF8 (sts.l pr / add #-16 / spills r4-r7, calls menu_059540 via pool word at 8C05EC30). C for it is in src/saveload/saveload_create.c; with it 05ebb0's bytes match, but match.py/tu.py reject the extra symbol, so the link stops at saveload_05eb74.

## Prototypes (include/functions.h)
- `Task *saveload_create(int *result, int mode)`: returns the task (r0 = task, NULL on failure); r4 stored to task->user_ptr.
- `void saveload_05ea6c(Task *task, TaskFunc next)`: stores task->update to work+0xB8, r5 to work+0xBC.
- `void saveload_05eb74(int i, short *x, short *y)`: mov.w stores through r5/r6.
- `int saveload_05ebb0(SlRecord *rec)`: 8-byte records (callers index with <<3); fields +4 (0..17) and +5 (1..99) are signed char.
- `void save_write(int drive)`, `int saveload_05ed04(void)`, `void saveload_05ed1a(int n)` (n%2 -> +0x10, n/2 -> +0x14), `int func_8c05ed54(void)`, `void saveload_05ed9e(int x, int y, int drive)`.
- `int buGetFileInfo(int drive, char *name, void *info)` (info 0x14 bytes at work+0x2C+i*0x14).
- `void dennou_058230(float, float)`; `float dennou_058264(void)`, `float dennou_058270(void)` (fr4/fr5 args, fr0 results).
- `void *sys_066500(int drive)`: result has an int at +0x4C compared with 1.

## Structs
- SaveLoadWork (0xC4, pointer B_8C2EF534): +0x08 base, +0x0C page, +0x10 col, +0x14 row, +0x28 malloc'd buffer (gamedata_04deb2()*512), +0x2C file info[4] (0x14 each), +0x7C status[4] (save_write), +0xB0 message (D_8C08B8B4[n]), +0xB4 fade task, +0xB8 previous update, +0xBC next update. Evidence: saveload_create / save_write / 05ea6c / 05ecde stores.
- SaveLoadWork more fields: +0x00 mode (1 = save, else load; saveload_create r5), +0x18 cursor (row*2+col, 06004c), +0x1C overwrite yes/no choice (menu_05890c/menu_059176 in save_overwrite_prompt), +0x20 load slot / +0x24 loaded flag (save_load_file), +0x8C SlRecord rec[4] (8 bytes: int playtime, char +4 table index 0..17, char +5 level 1..99), +0xAC retry counter (05fc24, >= 120 gives up), +0xB0 msg is `char *` (D_8C08B8B4[n]), +0xC0 flash/timer (draw_header colour, 05fdd4/0606a4 countdown).
- D_8C08B8B4: `char *[]` saveload message table; D_8C08B8D4/D8/E4/EC are its entries 8/9/12/14 (05ef9a only matches with `D_8C08B8B4[8]` etc.).
- D_8C08B8E8: header position {short x, y; char *, char *} (same 12-byte layout as the D_8C079C04 table); only `D_8C08B8E8[0].x` (array of struct) gives the original `mov.w @(2,rN)`.
- D_8C079C04: 12-byte table {short x, y; char *name; char *desc} indexed by SlRecord +4.
- SlDrive (sys_066500 result): +0x00 short (0 = no card), +0x10 int (11 = busy), +0x4C int ready.
- Prototypes: `void saveload_draw_header(int x, int y)` (2 args, not 3); `void saveload_05f464(int x, int y)`; `void saveload_05ef9a(int x, int y, int slot)`; `void saveload_05ee1c(int x, int y, int w, int h, int page)`; `int menu_05890c(int *value, int n, int a, int b)`; `void menu_059518(SlRect *, int, int color, float alpha)`; `void menu_059338(SlRect *, float z, int, int color)`; `int saveload_060230(void)`.
- B_8C555CFC bit 2 set while writing (save_overwrite_prompt), cleared after.
