/* exp_popup_update.c -- translation unit exp_popup_update (levelup), 0x8C0510D0-0x8C051884, 6 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

#include "types.h"
#include "globals.h"
#include "task.h"

/* Work of the "+N Exp." popup task (0x60 bytes). */
typedef struct ExpPopup {
    char text[32];      /* 0x00 */
    int value;          /* 0x20 */
    int wait;           /* 0x24 */
    int unk28;          /* 0x28 */
    float t;            /* 0x2C: 0..1 slide position */
    float x0, y0;       /* 0x30 */
    float x1, y1;       /* 0x38 */
    int unk40;          /* 0x40 */
    int in_frames;      /* 0x44 */
    int wait_frames;    /* 0x48 */
    int out_frames;     /* 0x4C */
    int kind;           /* 0x50 */
    int width;          /* 0x54 */
    unsigned int color; /* 0x58 */
    float alpha;        /* 0x5C */
} ExpPopup;

typedef struct PopRect {
    int x0, y0, x1, y1;
} PopRect;

extern char D_8C07958C[];   /* "Exp." */
extern char D_8C079594[];   /* "UP" */
extern char D_8C079598[];   /* "%3d" */

int se_play(int id);
void task_kill(Task *task);
void menu_059338(PopRect *rect, float z, int style, unsigned int col);
void draw_ascii_string(char *s, int x, int y, int z, unsigned int col);
void draw_ascii_string_scaled(char *s, int x, int y, int z, float scale, unsigned int col);
Task *task_create(int prio, int work_size, TaskFunc update, int d, int layer, int f, int g, int h);
int sprintf(char *buf, const char *fmt, ...);

void exp_popup_update(Task *task)
{
    PopRect rect;
    ExpPopup *w;
    unsigned int col;
    int x;
    int y;
    int z;
    int a;

    w = task->work;
    switch (task->user_int) {
    case 0:
        w->t += 1.0f / w->in_frames;
        if (w->t >= 1.0f) {
            w->t = 1.0f;
            w->wait = w->wait_frames;
            task->user_int++;
            switch (w->kind) {
            case 1:
                se_play(23);
                break;
            case 3:
                se_play(0);
                break;
            }
        }
        break;
    case 1:
        if (w->wait > 0) {
            w->wait--;
        } else if (w->kind != 3) {
            task->user_int++;
        }
        break;
    case 2:
        task->pos.z -= 5.0f;
        task->user_int++;
        break;
    case 3:
        w->t -= 1.0f / w->out_frames;
        if (w->t <= 0.0f) {
            w->t = 0.0f;
            task_kill(task);
        }
        break;
    }
    x = (w->x1 - w->x0) * w->t + w->x0;
    y = (w->y1 - w->y0) * w->t + w->y0;
    z = task->pos.z;
    col = w->color;
    a = ((col >> 24) & 0xFF) * w->alpha;
    col = (a << 24) | (col & 0x00FFFFFF);
    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = x + w->width;
    rect.y1 = y + 36;
    menu_059338(&rect, z, 1, col);
    col = ((unsigned int)(w->alpha * 255.0f) << 24) | 0x00FFFFFF;
    draw_ascii_string(w->text, x + 12, y + 6, z + 1, col);
    switch (w->kind) {
    case 0:
        break;
    case 1:
        draw_ascii_string(D_8C07958C, x + 68, y + 12, z + 1, col);
        break;
    case 3:
        draw_ascii_string_scaled(D_8C079594, x + 100, y + 12, z + 1, 0.8f, col);
        break;
    }
}
void exp_popup_show(s32 exp)
{
    Task *task;
    ExpPopup *w;

    task = task_create(0, 96, exp_popup_update, 0, 9, 0, 3, 0);
    task->pos.x = 480.0f;
    task->pos.y = 64.0f;
    task->pos.z = -70.0f;
    w = task->work;
    sprintf(w->text, D_8C079598, exp);
    w->x0 = 640.0f;
    w->y0 = 64.0f;
    w->x1 = 480.0f;
    w->y1 = w->y0;
    w->t = 0.0f;
    w->in_frames = 10;
    w->wait_frames = 30;
    w->out_frames = 6;
    w->value = exp;
    w->kind = 1;
    w->width = 128;
    w->color = 0xA0202020;
    w->alpha = 1.0f;
}
void levelup_051488(void) { } /* STUB 0x8C051488 268 bytes */
void levelup_051594(void) { } /* STUB 0x8C051594 124 bytes */
void levelup_051610(void) { } /* STUB 0x8C051610 368 bytes */
void levelup_051780(void) { } /* STUB 0x8C051780 260 bytes */
