/* menu3_062164.c -- translation unit menu3_062164 (menu3), 0x8C062164-0x8C065208, 44 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

#include "types.h"
#include "globals.h"
#include "task.h"

/* M3Work: 0x40 bytes, task work of menu3_062164 (the map screen); pointer at 8C2EF540 */
typedef struct M3Work {
    int f00;                     /* 0x00 */
    int load;                    /* 0x04: tex_slot_load_afs handle */
    int f08;                     /* 0x08 */
    float zoom;                  /* 0x0C */
    float uv[4];                 /* 0x10: shown u0, v0, u1, v1 */
    float uv_to[4];              /* 0x20: target */
    float t;                     /* 0x30 */
    float f34;                   /* 0x34 */
    Task *cursor;                /* 0x38 */
    float time;                  /* 0x3C */
} M3Work;

extern M3Work *B_8C2EF540;
extern char D_8C07A010[];

Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);
void task_kill(Task *task);
void *memset(void *p, int c, unsigned long n);
int script_067538(void);
int tex_slot_load_afs(int a, int file, int slot);
void tex_slot_free(int slot);
void sprite_anim_loop_update(Task *task);
void menu3_062270(Task *task);
void menu3_062810(Task *task);
void menu3_0628dc(Task *task);
int file_load_done(int handle);

typedef struct SprQuad {
    float x0, y0, x1, y1;
    float u0, v0, u1, v1;
} SprQuad;

void draw_sprite_uv_c(SprQuad *q, int tex, float z, int attr);

Task *menu3_062164(int *done)
{
    Task *task;

    task = task_create(0, sizeof(M3Work), menu3_062810, menu3_062270, 9, 0, 3, 0);
    if (task == 0) {
        return 0;
    }
    task->user_ptr = done;
    *done = 0;
    B_8C2EF540 = task->work;
    memset(B_8C2EF540, 0, sizeof(M3Work));
    B_8C2EF540->load = tex_slot_load_afs(7, D_8C07A010[script_067538()], 32);
    B_8C2EF540->cursor = task_create(4, 0, sprite_anim_loop_update, 0, 1, 19, 3, 0);
    B_8C2EF540->uv[0] = B_8C2EF540->uv[1] = 0.0f;
    B_8C2EF540->uv[2] = 1.0f;
    B_8C2EF540->uv[3] = 0.75f;
    return task;
}

void menu3_062270(Task *task)
{
    int i;

    if (task->user_ptr) {
        *(int *)task->user_ptr = 1;
    }
    task_kill(B_8C2EF540->cursor);
    tex_slot_free(32);
}
void menu3_0622b4(void) { } /* STUB 0x8C0622B4 1164 bytes */
void menu3_062740(void)
{
    SprQuad q;
    float w;
    float h;

    if (B_8C2EF540->zoom == 0.0f) {
        return;
    }
    w = B_8C2EF540->zoom * 512.0f;
    h = B_8C2EF540->zoom * 384.0f;
    q.x0 = 320.0f - w / 2.0f;
    q.y0 = 240.0f - h / 2.0f;
    q.x1 = q.x0 + w;
    q.y1 = q.y0 + h;
    q.u0 = q.v0 = 0.0f;
    q.u1 = 1.0f;
    q.v1 = 0.75f;
    draw_sprite_uv_c(&q, 32, -50.0f, -1);
}

void menu3_062810(Task *task)
{
    if (file_load_done(B_8C2EF540->load) != 1) {
        return;
    }
    if (B_8C2EF540->zoom < 1.0f) {
        B_8C2EF540->zoom += 0.125f;
    }
    if (B_8C2EF540->zoom >= 1.0f) {
        B_8C2EF540->zoom = 1.0f;
        task->update = menu3_0628dc;
    }
    menu3_062740();
}

void menu3_062884(Task *task)
{
    if (B_8C2EF540->zoom > 0.0f) {
        B_8C2EF540->zoom -= 0.2f;
    }
    if (B_8C2EF540->zoom <= 0.0f) {
        B_8C2EF540->zoom = 0.0f;
        task_kill(task);
    }
    menu3_062740();
}
void menu3_0628dc(Task *p0) { } /* STUB 0x8C0628DC 1052 bytes */
s32 ** levelup_create(s32 * p0) { return 0; } /* STUB 0x8C062CF8 232 bytes */
void menu3_062de0(void) { } /* STUB 0x8C062DE0 48 bytes */
void menu3_062e10(void) { } /* STUB 0x8C062E10 200 bytes */
void menu3_062ed8(void) { } /* STUB 0x8C062ED8 200 bytes */
void menu3_062fa0(void) { } /* STUB 0x8C062FA0 412 bytes */
void menu3_06313c(void) { } /* STUB 0x8C06313C 200 bytes */
void menu3_063204(void) { } /* STUB 0x8C063204 220 bytes */
void menu3_0632e0(void) { } /* STUB 0x8C0632E0 144 bytes */
void menu3_063370(void) { } /* STUB 0x8C063370 20 bytes */
void menu3_063384(void) { } /* STUB 0x8C063384 48 bytes */
void menu3_0633b4(void) { } /* STUB 0x8C0633B4 36 bytes */
void menu3_0633d8(void) { } /* STUB 0x8C0633D8 496 bytes */
void menu3_0635c8(void) { } /* STUB 0x8C0635C8 208 bytes */
void menu3_063698(void) { } /* STUB 0x8C063698 324 bytes */
void menu3_0637dc(void) { } /* STUB 0x8C0637DC 256 bytes */
void menu3_0638dc(void) { } /* STUB 0x8C0638DC 548 bytes */
void menu3_063b00(void) { } /* STUB 0x8C063B00 384 bytes */
void menu3_063c80(void) { } /* STUB 0x8C063C80 140 bytes */
s32 party_menu_create(s32 * p0) { return 0; } /* STUB 0x8C063D0C 168 bytes */
void menu3_063db4(void) { } /* STUB 0x8C063DB4 64 bytes */
void menu3_063df4(void) { } /* STUB 0x8C063DF4 72 bytes */
void menu3_063e3c(void) { } /* STUB 0x8C063E3C 184 bytes */
void menu3_063ef4(void) { } /* STUB 0x8C063EF4 104 bytes */
void menu3_063f5c(void) { } /* STUB 0x8C063F5C 48 bytes */
void menu3_063f8c(void) { } /* STUB 0x8C063F8C 664 bytes */
void pad_064224(void) { } /* STUB 0x8C064224 346 bytes */
void pad_06437e(void) { } /* STUB 0x8C06437E 426 bytes */
void pad_064528(void) { } /* STUB 0x8C064528 208 bytes */
void pad_0645f8(void) { } /* STUB 0x8C0645F8 520 bytes */
void pad_064800(void) { } /* STUB 0x8C064800 312 bytes */
void pad_064938(void) { } /* STUB 0x8C064938 312 bytes */
void pad_064a70(void) { } /* STUB 0x8C064A70 436 bytes */
void pad_064c24(void) { } /* STUB 0x8C064C24 512 bytes */
void pad_read(void) { } /* STUB 0x8C064E24 160 bytes */
void pad_064ec4(void) { } /* STUB 0x8C064EC4 72 bytes */
void pad_064f0c(void) { } /* STUB 0x8C064F0C 122 bytes */
void pad_read_port(s32 p0) { } /* STUB 0x8C064F86 642 bytes */
