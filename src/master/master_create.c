/* master_create.c -- translation unit master_create (master), 0x8C047CE0-0x8C04B4B4, 42 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

/* link: master_st_field_init */

#include "types.h"
#include "globals.h"
#include "task.h"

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
/* field task work (FieldWork in field.h), 0x6C bytes */
typedef struct FieldState {
    int state;                  /* 0x00 */
    float f04;                  /* 0x04 */
    void *pos_data;             /* 0x08: POS hotspot table */
    float f0C;                  /* 0x0C */
    int f10;                    /* 0x10 */
    short f14;                  /* 0x14 */
    short f16;                  /* 0x16 */
    short f18;                  /* 0x18 */
    unsigned short f1A;         /* 0x1A */
    int f1C;                    /* 0x1C */
    float f20;                  /* 0x20 */
    char *pano_name;            /* 0x24 */
    char *archive;              /* 0x28 */
    int afs_index;              /* 0x2C */
    int f30;                    /* 0x30 */
    int turn_t;                 /* 0x34 */
    int turn_frames;            /* 0x38 */
    float turn_step;            /* 0x3C */
    float view_h;               /* 0x40 */
    float view_w;               /* 0x44 */
    int f48;                    /* 0x48 */
    int f4C;                    /* 0x4C */
    short f50;                  /* 0x50 */
    short f52[3];               /* 0x52 */
    short f58;                  /* 0x58 */
    short f5A[3];               /* 0x5A */
    int f60;                    /* 0x60 */
    unsigned short pos_index;   /* 0x64 */
    short f66;                  /* 0x66 */
    int f68;                    /* 0x68 */
} FieldState;

typedef struct FieldObj {
    char pad00[0x5C];
    int f5C;                    /* 0x5C */
} FieldObj;

extern int B_8C2EDFA8;
extern char D_8C079324[];
extern char **B_8C2F0428[];
extern int B_8C2F049C[];

extern volatile unsigned int B_8C2EF3E8;   /* g_play_time: compared unsigned */
extern int B_8C2EBA24;
extern int B_8C2EBA28;
extern int B_8C2EBA30;
extern int B_8C2EBA34;
extern int B_8C2EB9E0;
extern int B_8C2EDFA0;
extern int B_8C2EDFA4;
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
int movie_0724f0(int a);
int movie_072550(int a);
int encounter_check(void);
int encounter_pick(int a);
void script_0674b0(void);
void script_068040(void);
void bgm_stop(int a);
void sound_06f22c(int a);
int sound_06f342(int a);
Task *battle_start(void);
int se_play(short id);
void sys_free(void *p);
void field_destroy(Task *task);
void field_st_load_panorama(Task *task);
void field_st_turning(Task *task);
/* no <string.h>: its strcpy/strcmp macros expand to SHC builtins; the original calls the
 * library functions */
void *memset(void *p, int c, unsigned int n);
char *strcpy(char *d, const char *s);
int strcmp(const char *a, const char *b);
int afs_find_by_name(char *name);
int tex_slot_load_file(char *archive, char *name, int slot);
void file_065c90(int mask, int a);
void util_073504(char *s, int a);
void util_07354e(char *s, char *ext);
int script_06754e(void);
void script_067498(void);
void field_st_fade_in_setup(Task *task);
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

/* NEAR 2: case 5 loads &B_8C2EDF8C into r0 in the original, r2 here. Tried: default before
 * case 5, early break, unsigned mask. */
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

/* NEAR 59: two diffs. (1) at 0x8C048078 the original reloads &g_master_state from a new pool
 * word for the `== 3` test, ours keeps it in r0 (shifts registers in the rest of the chain);
 * (2) the closing switch's default goes straight to the epilogue in the original, but the
 * dead `bra` over the pool (0x8C04813E) only appears with an explicit default here. Tried:
 * ++ / += 1 / = +1, cast vs unsigned alias, volatile master state, default ;, trailing return. */
void master_st_field(Task *task)
{
    MasterWork *work;
    int i;
    int j;

    work = task->work;
    B_8C2EF3E8++;
    if (B_8C2EF3E8 >= 10800000) {
        B_8C2EF3E8 = 10799999;
    }
    if (g_master_state == 0) {
        if ((g_mode_bits & 5) == 0 && movie_0724f0(0) == 1 && movie_072550(0) == 0
            && encounter_check() == 1) {
            B_8C2EBA28 = 0;
            g_master_state = 1;
            B_8C2EBA30 = 0;
            B_8C2EB9E0 = encounter_pick(B_8C2EBA24);
            B_8C2EBA34 = 1;
        }
    } else if (g_master_state == 3) {
        script_0674b0();
        work->battle = 0;
        g_master_state = 0;
        bgm_stop(2);
        if (B_8C2EDFA0 >= 0) {
            sound_06f22c(0);
        }
        if (B_8C2EDFA4 >= 0) {
            sound_06f22c(1);
        }
    } else if (g_master_state == 1) {
        script_068040();
        g_master_state = 2;
        work->battle = battle_start();
        if (B_8C2EBA34 == 1) {
            se_play(0x85);
        }
        B_8C2EDFA0 = -1;
        B_8C2EDFA4 = -1;
        if (sound_06f342(0) == 2) {
            B_8C2EDFA0 = 1;
        }
        if (sound_06f342(1) == 2) {
            B_8C2EDFA4 = 1;
        }
    }
    switch (work->active) {
    case 0:
        task->update = master_st_field_init;
        break;
    case 1:
        break;
    default:
        break;
    }
}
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

int field_set_view_range(Task *task, int w, int h)
{
    FieldState *work;

    work = task->work;
    work->view_w = w * 1680.0f / 1344.0f;
    work->view_h = h * 1680.0f / 1344.0f;
    return 1;
}
Task *field_create(void)
{
    Task *task;
    FieldState *work;

    g_field_task = task = task_create(0, 108, field_st_load_panorama, field_destroy, 4, 0, 3, 0);
    if (task == 0) {
        return 0;
    }
    work = task->work;
    memset(work, 0, 108);
    work->state = 4;
    work->pos_data = 0;
    work->view_w = 0.0f;
    work->view_h = 1680.0f;
    work->f30 = 3;
    return task;
}
void field_destroy(Task *task)
{
    FieldState *work;

    work = task->work;
    g_field_task = 0;
    if (work->pos_data != 0) {
        sys_free(work->pos_data);
    }
    work->pos_data = 0;
}
void field_turn_to(Task *task, float angle, int frames)
{
    FieldState *work;
    float d;

    work = task->work;
    work->state = 6;
    work->turn_frames = frames;
    work->turn_t = 0;
    work->f48 = 1;
    d = angle * 1680.0f / 1344.0f - task->rot.y;
    if (d > 840.0f) {
        d -= 1680.0f;
    } else if (d < -840.0f) {
        d += 1680.0f;
    }
    work->turn_step = d / frames;
    task->update = field_st_turning;
}
void field_st_load_panorama(Task *task)
{
    FieldState *work;
    char name[16];
    char *archive;
    int i;
    int k;
    int afs;

    work = task->work;
    if (work->pano_name == 0) {
        return;
    }
    strcpy(name, work->pano_name);
    archive = work->archive;
    work->state = 2;
    B_8C2EDFA8 = 0;
    if ((work->f68 & 1) == 0) {
        if (work->f30 == 0) {
            util_073504(name, 90);
        }
        afs = afs_find_by_name(archive);
        if (afs < 0) {
            B_8C2EDFA8 = tex_slot_load_file(archive, name, 22);
        } else {
            B_8C2EDFA8 = tex_slot_load_afs(afs, work->afs_index, 22);
        }
        if (work->f30 == 0) {
            file_065c90(B_8C2EDFA8, 5);
        }
    }
    util_073504(name, 80);
    util_07354e(name, D_8C079324);
    k = script_06754e() + 15;
    for (i = 0; i < B_8C2F049C[k]; i++) {
        if (strcmp(B_8C2F0428[k][i], name) == 0) {
            break;
        }
    }
    if (i == B_8C2F049C[k]) {
        work->pos_index = 0xFFFF;
    } else {
        work->pos_index = i;
    }
    k = script_06754e() + 22;
    work->pos_data = B_8C2F0428[k][work->pos_index];
    script_067498();
    ((FieldObj *)task->obj)->f5C = 0;
    task->update = field_st_fade_in_setup;
}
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
