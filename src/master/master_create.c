/* master_create.c -- translation unit master_create (master), 0x8C047CE0-0x8C04B4B4, 42 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

#include "types.h"
#include "globals.h"
#include "task.h"
#include <string.h>

typedef struct MasterWork {
    int active;                 /* 0x00: 0 -> back to master_st_field_init */
    int f04;                    /* 0x04 */
    Task *battle;               /* 0x08: battle_start() */
} MasterWork;                   /* 0x0C */

extern int B_8C2EDF70;
extern int B_8C2EDF7C;
extern int B_8C2EDF80;
extern int B_8C2EDF8C;
extern unsigned int B_8C2EDF90;   /* ARGB colours */
extern unsigned int B_8C2EDF94;
extern char B_8C2EDF98;
extern char D_8C07930C[];
extern char D_8C079314[];

Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);
int tex_slot_load_afs(int a, int b, int c);
int file_load_done(int mask);
void tex_slot_set_flag(int slot, int flag);
void sprite_anim_bind(void *a, void *b, int c);
void sprite_anims_bind_a(int c);
void sys_066000(void);
void nop_13ecc(void);
void gamedata_04b4b4(void);
void field_046534(void);
void sys_066bf8(void);
void master_st_boot(Task *task);
void master_st_field_init(Task *task);
void master_st_field_load(Task *task);
void master_st_field(Task *task);

Task *master_create(void)
{
    Task *task;
    MasterWork *work;
    int i;
    int j;

    task = task_create(2, 12, master_st_boot, 0, 9, 0, 3, 0);
    if (task == 0) {
        return 0;
    }
    task->layer = 999;
    work = task->work;
    work->active = 1;
    memset(&g_master_state, 0, 40);
    g_master_state = 0;
    g_field_task = 0;
    B_8C2EDF70 = 0;
    task->user_int = 0;
    B_8C2EDF8C = tex_slot_load_afs(8, 17, 1);
    B_8C2EDF8C |= tex_slot_load_afs(8, 18, 4);
    B_8C2EDF8C |= tex_slot_load_afs(8, 22, 7);
    B_8C2EDF8C |= tex_slot_load_afs(8, 21, 5);
    return task;
}

void master_st_boot(Task *task)
{
    if (file_load_done(B_8C2EDF8C) == 1) {
        task->update = master_st_field_init;
        sys_066000();
        nop_13ecc();
        gamedata_04b4b4();
    }
    return;
}

void master_st_field_init(Task *task)
{
    MasterWork *work;

    work = task->work;
    field_046534();
    B_8C2EDF90 = 0xC04545D0;
    B_8C2EDF94 = 0xC0202020;
    B_8C2EDF98 = 1;
    g_options = 0;
    sys_066bf8();
    work->active = 1;
    work->f04 = 0;
    task->update = master_st_field_load;
    work->battle = 0;
}

void master_st_field_load(Task *task)
{
    switch (g_master_state) {
    case 4:
        B_8C2EDF8C = tex_slot_load_afs(8, 16, 0);
        B_8C2EDF8C |= tex_slot_load_afs(8, 19, 2);
        B_8C2EDF8C |= tex_slot_load_afs(8, 20, 3);
        B_8C2EDF8C |= tex_slot_load_afs(8, 23, 6);
        B_8C2EDF8C |= tex_slot_load_afs(8, 24, 21);
        g_master_state = 5;
        break;
    case 5:
        if (file_load_done(B_8C2EDF8C) == 1) {
            tex_slot_set_flag(6, 1);
            tex_slot_set_flag(21, 1);
            sprite_anim_bind(D_8C07930C, D_8C079314, 6);
            sprite_anims_bind_a(6);
            task->update = master_st_field;
            g_master_state = 0;
        }
        break;
    }
    return;
}

void master_047f9c(int state)
{
    g_master_state = state;
}

int master_047fac(void)
{
    return g_master_state;
}

void master_st_field(Task * p0) { } /* STUB 0x8C047FBC 450 bytes */
void master_04817e(int v)
{
    B_8C2EDF7C = v;
}

void master_048194(int v)
{
    B_8C2EDF80 = v;
}

int master_0481a4(void)
{
    return B_8C2EDF7C;
}

int master_0481b8(void)
{
    return B_8C2EDF80;
}

s32 field_set_view_range(s32 p0, s32 p1, s32 p2) { return 0; } /* STUB 0x8C0481CC 80 bytes */
s32 field_create(void) { return 0; } /* STUB 0x8C04821C 156 bytes */
void field_destroy(Task * p0) { } /* STUB 0x8C0482B8 60 bytes */
void field_turn_to(f32 p0, s32 p1, s32 p2) { } /* STUB 0x8C0482F4 156 bytes */
void field_st_load_panorama(Task * p0) { } /* STUB 0x8C048390 460 bytes */
void field_st_fade_in_setup(Task * p0) { } /* STUB 0x8C04855C 312 bytes */
void field_st_fade_in(Task * p0) { } /* STUB 0x8C048694 168 bytes */
void field_find_hotspot(s32 p0) { } /* STUB 0x8C04873C 220 bytes */
void field_draw_hotspot(Task * p0) { } /* STUB 0x8C048818 808 bytes */
void field_st_turning(Task * p0) { } /* STUB 0x8C048B40 152 bytes */
void field_draw_cursor(u32 p0, s32 p1) { } /* STUB 0x8C048BD8 568 bytes */
void field_st_zoom(Task * p0) { } /* STUB 0x8C048E10 402 bytes */
void field_st_idle(Task * p0) { } /* STUB 0x8C048FA2 870 bytes */
void field_st_main(Task * p0) { } /* STUB 0x8C049308 1308 bytes */
void field_draw(u32 p0, u8 p1, f32 p2, f32 p3, s32 p4, f32 p5, f32 p6) { } /* STUB 0x8C049824 1356 bytes */
void field_hotspot_test(u16 * p0, f32 * p1, u32 p2) { } /* STUB 0x8C049D70 294 bytes */
void field_049e96(void) { } /* STUB 0x8C049E96 48 bytes */
void field_049ec6(void) { } /* STUB 0x8C049EC6 70 bytes */
void field_049f0c(void) { } /* STUB 0x8C049F0C 44 bytes */
void func_8c049f38(void) { } /* STUB 0x8C049F38 76 bytes */
s32 title_create(void) { return 0; } /* STUB 0x8C049F84 216 bytes */
void field_04a05c(void) { } /* STUB 0x8C04A05C 188 bytes */
void field_04a118(void) { } /* STUB 0x8C04A118 52 bytes */
void field_04a14c(void) { } /* STUB 0x8C04A14C 92 bytes */
void field_04a1a8(void) { } /* STUB 0x8C04A1A8 248 bytes */
void title_update(Task * p0) { } /* STUB 0x8C04A2A0 2596 bytes */
void title_04acc4(void) { } /* STUB 0x8C04ACC4 704 bytes */
void title_04af84(void) { } /* STUB 0x8C04AF84 324 bytes */
void title_04b0c8(void) { } /* STUB 0x8C04B0C8 372 bytes */
void title_04b23c(void) { } /* STUB 0x8C04B23C 240 bytes */
void title_04b32c(void) { } /* STUB 0x8C04B32C 392 bytes */
