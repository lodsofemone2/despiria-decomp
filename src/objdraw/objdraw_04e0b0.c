/* objdraw_04e0b0.c -- translation unit objdraw_04e0b0 (objdraw), 0x8C04E0B0-0x8C050EC4, 36 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

#include "types.h"
#include "task.h"

/* from src/shop/shop_04fa8c.c */
void shop_04f994(int arg);
/* from src/shop/shop_04faa0.c */
typedef struct ShopItem {
    int id;
    int price;
} ShopItem;

typedef struct ShopState {
    ShopItem list[280];      /* 0x000 */
    int f8c0[6];             /* 0x8C0 */
    int count;               /* 0x8D8 */
    int sel;                 /* 0x8DC */
    u8 pad8e0[0x28];
    int f908;                /* 0x908 */
    int f90c;                /* 0x90C */
    int f910;                /* 0x910 */
    int f914;                /* 0x914 */
    int f918;                /* 0x918 */
    int shop;                /* 0x91C */
    int f920;                /* 0x920 */
    int f924;                /* 0x924 */
    int f928;                /* 0x928 */
    int f92c;                /* 0x92C */
    int tex;                 /* 0x930 */
    TaskFunc prev;           /* 0x934 */
    TaskFunc next;           /* 0x938 */
} ShopState;                 /* 0x93C */

/* shop table (B_8C2EF510), 10-byte records */
typedef struct ShopDef {
    short f00[4];
    short f08;               /* 0x08 */
} ShopDef;

typedef struct ShopRect {
    short x, y, w, h;
    short f08[4];
} ShopRect;                  /* 0x10, shop_d_8C08B2A4[] */

typedef struct ObjDrawWork {
    u8 pad00[0x64];
    int f64;                 /* 0x64 */
    int f68;                 /* 0x68 */
    int f6c;                 /* 0x6C */
    int f70;                 /* 0x70 */
} ObjDrawWork;

extern int D_8C08B27C;
extern ShopDef *B_8C2EF510;
extern ShopRect shop_d_8C08B2A4[];

Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);
void *memset(void *p, int c, unsigned int n);
int tex_slot_load_afs(int a, int b, int c);
void file_065b90(int tex, int b);
void dennou_058230(float, float);
float dennou_058264(void);
float dennou_05824e(void);
float dennou_058270(void);
void pad_064f0c(void);
int se_play(short);
void sound_06efb0(short, int, int);
void menu_059518(void *, int, int, float);
void objdraw_04e800(int a, int b, int c, int d);
void shop_04e99a(Task *task, TaskFunc next);
void shop_04e9e4(Task *task);
void shop_load(Task *task);

extern ShopState *B_8C2EF514;
extern char D_8C079474[];    /* row labels */
extern char D_8C079478[];
extern char D_8C07947C[];
extern char D_8C079480[];

void shop_04ece4(int shop);
void shop_04eafc(int shop, int *x, int *y);
void gamedata_04d1be(char *buf);
void gamedata_04d10a(char *buf);
void gamedata_04d45a(char *buf, short *stats);
void gamedata_04d232(char *buf, int item);
void util_074bf6(short *stats);
void draw_ascii_string(char *s, int x, int y, int z, int color);
void menu_05ca18(int kind, int x, int y, int now, int after);

int objdraw_04e0b0(ObjDrawWork *w, int arg)
{
    w->f64 = 300;
    w->f68 = 1;
    w->f6c = 256;
    w->f70 = 256;
    D_8C08B27C = -1;
    return 1;
}
void objdraw_04e0f4(int v)
{
    D_8C08B27C = v;
}
void objdraw_04e104(void) { } /* STUB 0x8C04E104 1788 bytes */
void objdraw_04e800(int a, int b, int c, int d)
{
    B_8C2EF514->f90c = a;
    B_8C2EF514->f910 = b;
    B_8C2EF514->f914 = c;
    B_8C2EF514->f918 = d;
}
Task *shop_create(int shop, int arg)
{
    Task *task;
    int unused;
    int i;

    task = task_create(0, sizeof(ShopState), shop_04e9e4, 0, 9, 0, 3, 0);
    B_8C2EF514 = task->work;
    task->user_ptr = 0;
    memset(B_8C2EF514, 0, sizeof(ShopState));
    for (i = 0; i < 6; i++) {
        B_8C2EF514->f8c0[i] = 0;
    }
    B_8C2EF514->f908 = 0;
    B_8C2EF514->shop = shop;
    B_8C2EF514->f920 = B_8C2EF510[shop].f08;
    B_8C2EF514->f928 = arg;
    B_8C2EF514->tex = tex_slot_load_afs(8, 11, 31);
    file_065b90(B_8C2EF514->tex, 1);
    shop_04e99a(task, shop_load);
    dennou_058230(0.0f, 0.1f);
    objdraw_04e800(0, 0, 0, 0);
    sound_06efb0(se_play(22), -1024, 0);
    return task;
}
void shop_04e99a(Task *task, TaskFunc next)
{
    B_8C2EF514->prev = task->update;
    B_8C2EF514->next = next;
    task->update = shop_04e9e4;
    dennou_058230(1.0f, -1.0f / 6.0f);
}
void shop_04e9e4(Task *task)
{
    float f;

    pad_064f0c();
    if (dennou_058264() < 0.0f) {
        f = dennou_058270();
        if (B_8C2EF514->prev != 0) {
            B_8C2EF514->prev(task);
        }
        if (f <= 0.0f) {
            dennou_058230(0.0f, 0.1f);
        }
    } else {
        if (B_8C2EF514->next != 0) {
            B_8C2EF514->next(task);
        }
        if (dennou_058270() >= 1.0f) {
            dennou_058230(1.0f, 0.0f);
            task->update = B_8C2EF514->next;
        }
    }
}
void shop_04eaa0(int i)
{
    int v[4];
    ShopRect *p;
    int n;

    p = &shop_d_8C08B2A4[i];
    n = 3;
    v[0] = p->x;
    v[1] = p->y;
    v[2] = p->w;
    v[3] = p->h;
    menu_059518(v, n, 0xC0020202, dennou_05824e());
}
void shop_04eafc(int shop, int *x, int *y) { } /* STUB 0x8C04EAFC 160 bytes */
void shop_04eb9c(void) { } /* STUB 0x8C04EB9C 328 bytes */
void shop_04ece4(int shop) { } /* STUB 0x8C04ECE4 1196 bytes */
void shop_04f190(void) { } /* STUB 0x8C04F190 132 bytes */
void shop_04f214(void) { } /* STUB 0x8C04F214 112 bytes */
void shop_04f284(void) { } /* STUB 0x8C04F284 408 bytes */
void shop_04f41c(void) { } /* STUB 0x8C04F41C 240 bytes */
void shop_04f50c(void) { } /* STUB 0x8C04F50C 264 bytes */
void shop_04f614(void) { } /* STUB 0x8C04F614 104 bytes */
void shop_04f67c(void) { } /* STUB 0x8C04F67C 252 bytes */
void shop_04f778(void) { } /* STUB 0x8C04F778 296 bytes */
void shop_04f8a0(void) { } /* STUB 0x8C04F8A0 220 bytes */
void shop_04f97c(void) { } /* STUB 0x8C04F97C 24 bytes */
void shop_04f994(int arg) { } /* STUB 0x8C04F994 248 bytes */
void shop_04fa8c(int arg)
{
    shop_04f994(arg);
}
void shop_04faa0(int shop)
{
    char equip[8];
    int x;
    int y;
    int dx;
    int dy;
    char party[16];
    short now[8];
    short after[8];
    int color;

    shop_04ece4(shop);
    shop_04eafc(shop, &x, &y);
    gamedata_04d1be(party);
    gamedata_04d10a(equip);
    gamedata_04d45a(equip, now);
    gamedata_04d232(equip, B_8C2EF514->list[B_8C2EF514->sel].id);
    gamedata_04d45a(equip, after);
    util_074bf6(now);
    util_074bf6(after);
    x += 16;
    y += 16;
    dy = 24;
    dx = 52;
    color = -1;
    draw_ascii_string(D_8C079474, x, y, -20, color);
    menu_05ca18(3, x + dx, y, now[0], after[0]);
    y += dy;
    draw_ascii_string(D_8C079478, x, y, -20, color);
    menu_05ca18(3, x + dx, y, now[1], after[1]);
    y += dy;
    draw_ascii_string(D_8C07947C, x, y, -20, color);
    menu_05ca18(3, x + dx, y, now[2], after[2]);
    y += dy;
    draw_ascii_string(D_8C079480, x, y, -20, color);
    menu_05ca18(103, x + dx, y, now[3], after[3]);
    y += dy;
}
void shop_04fc7c(void) { } /* STUB 0x8C04FC7C 24 bytes */
void shop_04fc94(void) { } /* STUB 0x8C04FC94 236 bytes */
void shop_04fd80(void) { } /* STUB 0x8C04FD80 492 bytes */
void shop_load(Task *task) { } /* STUB 0x8C04FF6C 488 bytes */
void shop_050154(void) { } /* STUB 0x8C050154 480 bytes */
void shop_050334(void) { } /* STUB 0x8C050334 388 bytes */
void shop_0504b8(void) { } /* STUB 0x8C0504B8 280 bytes */
void shop_0505d0(void) { } /* STUB 0x8C0505D0 464 bytes */
void shop_0507a0(void) { } /* STUB 0x8C0507A0 616 bytes */
void shop_050a08(void) { } /* STUB 0x8C050A08 428 bytes */
void shop_050bb4(void) { } /* STUB 0x8C050BB4 344 bytes */
void shop_050d0c(void) { } /* STUB 0x8C050D0C 440 bytes */
