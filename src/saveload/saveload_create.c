/* saveload_create.c -- translation unit saveload_create (saveload), 0x8C05E880-0x8C060750, 29 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

#include "types.h"
#include "task.h"
#include <ninja.h>

typedef struct SlRect {
    int x0, y0, x1, y1;
} SlRect;

/* SaveLoadWork: 0xC4 bytes, task work of saveload_create; pointer at 8C2EF534 */
typedef struct SlState {
    int result;              /* 0x00 */
    int f_04;                /* 0x04 */
    int base;                /* 0x08 */
    int page;                /* 0x0C */
    int col;                 /* 0x10 */
    int row;                 /* 0x14 */
    int cursor;              /* 0x18 */
    char pad1c[0x28 - 0x1C];
    void *buf;               /* 0x28 */
    char entry[4][0x14];     /* 0x2C */
    int status[4];           /* 0x7C */
    char pad8c[0xB0 - 0x8C];
    int msg;                 /* 0xB0 */
    Task *fade;              /* 0xB4 */
    TaskFunc prev;           /* 0xB8 */
    TaskFunc next;           /* 0xBC */
    int f_c0;                /* 0xC0 */
} SlState;

extern SlState *B_8C2EF534;
extern unsigned int B_8C555CE8;   /* frame counter */
extern NJS_POINT3 D_8C079CDC;
extern NJS_POINT3 D_8C079CE8;

Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);
void task_kill(Task *task);
void *sys_malloc(int size);
void sys_free(void *p);
void *memset(void *p, int c, unsigned int n);
int master_0481b8(void);
int gamedata_04deb2(void);
Task *fade_create(int frames, char r, char g, char b, char a, char to_r, char to_g, char to_b, char to_a,
                  NJS_POINT3 pos, NJS_POINT3 size);
void fade_retarget(Task *task, int frames, char r, char g, char b, char a);
void dennou_058230(float a, float b);
float dennou_058264(void);
float dennou_058270(void);
void pad_064f0c(void);

float dennou_05824e(void);
void saveload_05ef9a(int x, int y, int slot);
float nj_sin(int angle);
void draw_sprite_rect(SlRect *rect, float z, int color);
void saveload_05ea6c(Task *task, TaskFunc next);
void saveload_05eab8(Task *task);
void saveload_05f97c(Task *task);
void saveload_destroy(Task *task);
void saveload_update(Task *task);

Task *saveload_create(int *result, int mode)
{
    Task *task;
    NJS_POINT3 unused;
    NJS_POINT3 pos;
    NJS_POINT3 size;

    task = task_create(0, sizeof(SlState), saveload_update, saveload_destroy, 9, 0, 3, 0);
    if (task == NULL) {
        return NULL;
    }
    task->user_ptr = result;
    *result = 0;
    B_8C2EF534 = task->work;
    memset(B_8C2EF534, 0, sizeof(SlState));
    B_8C2EF534->result = mode;
    B_8C2EF534->base = master_0481b8();
    B_8C2EF534->page = 0;
    pos = D_8C079CDC;
    size = D_8C079CE8;
    B_8C2EF534->fade = fade_create(1, 0, 0, 0, 0, 0, 0, 0, 0, pos, size);
    fade_retarget(B_8C2EF534->fade, 8, 0, 0, 0, 120);
    B_8C2EF534->buf = sys_malloc(gamedata_04deb2() << 9);
    saveload_05ea6c(task, saveload_05f97c);
    dennou_058230(0.0f, 1.0f / 9.0f);
    return task;
}
void saveload_destroy(Task *task)
{
    int unused;

    task_kill(B_8C2EF534->fade);
    sys_free(B_8C2EF534->buf);
    if (task->user_ptr != NULL) {
        *(int *)task->user_ptr = task->user_int;
    }
}
void saveload_update(Task *task)
{
    task->update = saveload_05f97c;
}
void saveload_05ea6c(Task *task, TaskFunc next)
{
    B_8C2EF534->prev = task->update;
    B_8C2EF534->next = next;
    task->update = saveload_05eab8;
    dennou_058230(1.0f, -1.0f / 6.0f);
}
void saveload_05eab8(Task *task)
{
    float f;

    pad_064f0c();
    if (dennou_058264() < 0.0f) {
        f = dennou_058270();
        if (B_8C2EF534->prev != NULL) {
            B_8C2EF534->prev(task);
        }
        if (f <= 0.0f) {
            dennou_058230(0.0f, 1.0f / 9.0f);
        }
    } else {
        if (B_8C2EF534->next != NULL) {
            B_8C2EF534->next(task);
        }
        if (dennou_058270() >= 1.0f) {
            dennou_058230(1.0f, 0.0f);
            task->update = B_8C2EF534->next;
        }
    }
}
void saveload_05eb74(void) { } /* STUB 0x8C05EB74 60 bytes */
void saveload_05ebb0(void) { } /* STUB 0x8C05EBB0 132 bytes */
void save_write(s32 p0) { } /* STUB 0x8C05EC34 170 bytes */
void saveload_05ecde(void) { } /* STUB 0x8C05ECDE 38 bytes */
void saveload_05ed04(void) { } /* STUB 0x8C05ED04 22 bytes */
void saveload_05ed1a(void) { } /* STUB 0x8C05ED1A 58 bytes */
void func_8c05ed54(void) { } /* STUB 0x8C05ED54 74 bytes */
void saveload_05ed9e(void) { } /* STUB 0x8C05ED9E 126 bytes */
void saveload_05ee1c(void) { } /* STUB 0x8C05EE1C 382 bytes */
void saveload_05ef9a(int x, int y, int slot) { } /* STUB 0x8C05EF9A 1226 bytes */
void saveload_05f464(int px, int py)
{
    SlRect rect;
    int i;
    int x;
    int y;
    int w;
    int h;
    float fade;
    int color;

    fade = dennou_05824e();
    for (i = 0; i < 4; i++) {
        saveload_05ef9a(px + i % 2 * 272, i / 2 * 152 + py, i);
    }
    if (fade != 1.0f) {
        return;
    }
    w = 240;
    h = 120;
    x = B_8C2EF534->cursor % 2 * 272 + px;
    y = B_8C2EF534->cursor / 2 * 152 + py;
    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = x + w;
    rect.y1 = y + h;
    color = ((int)(nj_sin((int)(B_8C555CE8 * 6 * 65536.0f / 360.0f)) * 64.0f) + 191) << 24 | 0x00FF5050;
    draw_sprite_rect(&rect, -30.0f, color);
}
void saveload_draw_header(s32 p0, s32 p1, s32 p2) { } /* STUB 0x8C05F5E0 444 bytes */
s32 save_load_file(void) { return 0; } /* STUB 0x8C05F79C 480 bytes */
void saveload_05f97c(Task * p0) { } /* STUB 0x8C05F97C 528 bytes */
void saveload_05fb8c(void) { } /* STUB 0x8C05FB8C 152 bytes */
void saveload_05fc24(void) { } /* STUB 0x8C05FC24 432 bytes */
void saveload_05fdd4(void) { } /* STUB 0x8C05FDD4 132 bytes */
void save_overwrite_prompt(void * p0) { } /* STUB 0x8C05FE58 500 bytes */
void saveload_06004c(void) { } /* STUB 0x8C06004C 484 bytes */
void saveload_060230(void) { } /* STUB 0x8C060230 114 bytes */
void saveload_0602a2(void) { } /* STUB 0x8C0602A2 198 bytes */
void saveload_060368(void) { } /* STUB 0x8C060368 340 bytes */
void save_check_file(void * p0) { } /* STUB 0x8C0604BC 488 bytes */
void saveload_0606a4(void) { } /* STUB 0x8C0606A4 172 bytes */
