/* script: fragment at 0x8C069154 (sample-20: sc_choice_begin, with its predecessor). */

typedef struct Task {
    char pad00[0x40];
    void *work;                  /* 0x40 */
} Task;

typedef struct ChoiceWork {
    short sel;                   /* 0x00 */
    short count;                 /* 0x02 */
    int pad04;
    int items[10];               /* 0x08 */
    short a, b, c;               /* 0x30 */
} ChoiceWork;

typedef struct Script {
    char pad000[0x3F0];
    Task *choice;                /* 0x3F0 */
} Script;

void task_kill(Task *task);
Task *task_create(int prio, int size, int a, int b, int c, int d, int e, int f);

void sc_nop5e(Script *sc)
{
}

void sc_choice_begin(Script *sc)
{
    Task *task;
    ChoiceWork *w;
    int i;

    task = sc->choice;
    if (task != 0) {
        task_kill(task);
    }
    task = task_create(1, 64, 0, 0, 9, 0, 3, 0);
    sc->choice = task;
    w = task->work;
    w->sel = 0;
    w->count = 0;
    for (i = 0; i < 10; i++) {
        w->items[i] = 0;
    }
    w->a = 0;
    w->b = 0;
    w->c = 0;
}
