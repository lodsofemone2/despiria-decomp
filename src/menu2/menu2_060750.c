/* menu2_060750.c -- translation unit menu2_060750 (menu2), 0x8C060750-0x8C062164, 16 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

#include "types.h"
#include "task.h"

/* from src/menu2/menu2_0614cc.c */
typedef struct MenuPos {
    short x, y;
    int pad[3];
} MenuPos;                       /* 16 bytes */

/* Menu2Work: 0x9E8 bytes, task work of menu2_060750; pointer at 8C2EF53C */
typedef struct M2Work {
    char pad000[0x968];
    int cursor;                  /* 0x968 */
    char pad96c[0x9BC - 0x96C];
    int msg_font;                /* 0x9BC */
    char pad9c0[0x9DC - 0x9C0];
    TaskFunc prev;               /* 0x9DC */
    TaskFunc next;               /* 0x9E0 */
    void *f_9e4;                 /* 0x9E4 */
} M2Work;

extern int B_8C2EDFB0;
extern MenuPos D_8C08B4E4[];
extern M2Work *g_menu2_work;

char *util_0743ca(int font);
void print_text_c(char *text, int x, int y, int flags, int color);
void menu_059724(int item);
Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);
void task_kill(Task *task);
void dennou_058230(float a, float b);
float dennou_058264(void);
float dennou_058270(void);
void pad_064f0c(void);
void menu2_0615b8(Task *task);
void menu2_0607e0(Task *task);
void menu2_060848(Task *task);
void menu_05861c(int item, int *x, int *y);
void menu_058c00(int x, int y, int w, int h);
extern char *D_8C08B904[];
extern char *D_8C08B908[];

Task *menu2_060750(int *result)
{
    Task *task;
    int unused;

    task = task_create(0, sizeof(M2Work), menu2_0615b8, menu2_0607e0, 9, 0, 3, 0);
    if (task == NULL) {
        return NULL;
    }
    task->user_ptr = result;
    *result = 0;
    g_menu2_work = task->work;
    return task;
}
void menu2_0607c4(Task *task)
{
    task_kill(task);
}
void menu2_0607e0(Task *task)
{
    int unused;

    if (task->user_ptr != NULL) {
        *(int *)task->user_ptr = 1;
    }
}
void menu2_0607fe(Task *task, TaskFunc next)
{
    g_menu2_work->prev = task->update;
    g_menu2_work->next = next;
    task->update = menu2_060848;
    dennou_058230(1.0f, -1.0f / 6.0f);
}
void menu2_060848(Task *task)
{
    float f;

    pad_064f0c();
    if (dennou_058264() < 0.0f) {
        f = dennou_058270();
        if (g_menu2_work->prev != NULL) {
            g_menu2_work->prev(task);
        }
        if (f <= 0.0f) {
            dennou_058230(0.0f, 1.0f / 9.0f);
        }
    } else {
        if (g_menu2_work->next != NULL) {
            g_menu2_work->next(task);
        }
        if (dennou_058270() >= 1.0f) {
            dennou_058230(1.0f, 0.0f);
            task->update = g_menu2_work->next;
        }
    }
}
void menu2_060904(int item)
{
    int i;
    int n;
    int unused1;
    int unused2;
    int x;
    int y;

    n = 3;
    menu_059724(item);
    menu_05861c(item, &x, &y);
    x += 12;
    y += 12;
    print_text_c(D_8C08B904[0], x, y, 0, -1);
    y += 24;
    menu_058c00(x, y + g_menu2_work->cursor * 24, 144, 24);
    for (i = 0; i < n; i++) {
        print_text_c(D_8C08B908[i], x, i * 24 + y, 1, -1);
    }
}
void menu2_0609d8(void) { } /* STUB 0x8C0609D8 736 bytes */
void menu2_060cb8(void) { } /* STUB 0x8C060CB8 632 bytes */
void menu2_060f30(void) { } /* STUB 0x8C060F30 492 bytes */
void menu2_06111c(void) { } /* STUB 0x8C06111C 944 bytes */
void menu2_0614cc(int item)
{
    int *gd;
    int x;
    int y;
    int unused;

    gd = &B_8C2EDFB0;
    x = D_8C08B4E4[item].x;
    y = D_8C08B4E4[item].y;
    x += 12;
    y += 12;
    print_text_c(util_0743ca(g_menu2_work->msg_font), x, y, 0, -1);
    y += 24;
    menu_059724(item);
}
void menu2_061554(void) { } /* STUB 0x8C061554 100 bytes */
void menu2_0615b8(Task *p0) { } /* STUB 0x8C0615B8 676 bytes */
void menu2_06185c(void) { } /* STUB 0x8C06185C 744 bytes */
void menu2_061b44(void) { } /* STUB 0x8C061B44 436 bytes */
void menu2_061cf8(void) { } /* STUB 0x8C061CF8 1132 bytes */
