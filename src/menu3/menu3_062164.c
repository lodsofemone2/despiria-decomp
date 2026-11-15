/* menu3_062164.c -- translation unit menu3_062164 (menu3), 0x8C062164-0x8C065208, 44 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */
/* link: menu3_062884 */

#include "types.h"
#include "globals.h"
#include "task.h"

typedef struct M3Uv {
    float u0, v0, u1, v1;
} M3Uv;

/* M3Work: 0x40 bytes, task work of menu3_062164 (the map screen); pointer at 8C2EF540 */
typedef struct M3Work {
    int f00;                     /* 0x00 */
    int load;                    /* 0x04: tex_slot_load_afs handle */
    int f08;                     /* 0x08 */
    float zoom;                  /* 0x0C */
    M3Uv uv;                     /* 0x10: shown */
    M3Uv uv_to;                  /* 0x20: target */
    float t;                     /* 0x30 */
    float speed;                 /* 0x34: t per frame */
    Task *cursor;                /* 0x38 */
    float time;                  /* 0x3C */
} M3Work;

typedef struct M3Arrow {
    int x, y;                    /* 0x00 */
    int id;                      /* 0x08: sprite */
    u32 flags;                   /* 0x0C */
} M3Arrow;                       /* D_8C08B914[4]: the map scroll arrows */

typedef struct SpriteObj {
    u8 pad00[0x4C];
    float alpha;                 /* 0x4C */
    u8 pad50[0x5C - 0x50];
    int show;                    /* 0x5C */
    u32 flags;                   /* 0x60 */
    u8 pad64[0xA0 - 0x64];
    float scale;                 /* 0xA0 */
    short fa4;                   /* 0xA4 */
} SpriteObj;

/* LvWork: 0x18 bytes, task work of levelup_create (the level-up screen) */
typedef struct LvWork {
    int load;                    /* 0x00: tex_slot_load_afs handle */
    Task *text[4];               /* 0x04: levelup_051594 */
    int f14;                     /* 0x14 */
} LvWork;

extern int B_8C2EDFC4;

/* LvText: argument of levelup_051594 (one line of the level-up stats) */
typedef struct LvText {
    char text[44];               /* 0x00 */
    float x0;                    /* 0x2C */
    float x1;                    /* 0x30 */
    float y0;                    /* 0x34 */
    float y1;                    /* 0x38 */
    float y;                     /* 0x3C */
    float z;                     /* 0x40 */
    int f6c;                     /* 0x44 */
    int f70;                     /* 0x48 */
    int f74;                     /* 0x4C */
    int f78;                     /* 0x50 */
    int f7c;                     /* 0x54 */
    u32 color;                   /* 0x58 */
    float scale;                 /* 0x5C */
} LvText;                        /* 0x60 */

extern char *D_8C08B954[];

/* from src/menu2/menu2_060750.c */
typedef struct MenuPos {
    short x, y;
    int pad[3];
} MenuPos;                       /* 16 bytes */

extern MenuPos D_8C08B4E4[];

/* PmWork: 0x10 bytes, task work of menu3_0632e0 (party menu); pointer at 8C2EF548 */
typedef struct PmWork {
    int cursor;
    int f04;
    int f08;
    int f0c;
} PmWork;

extern PmWork *B_8C2EF548;

/* PtWork: 0x58 bytes, task work of party_menu_create; pointer at 8C2EF54C */
typedef struct PtEntry {
    int id;                      /* g_minds index */
    int f04;
} PtEntry;

typedef struct PtWork {
    PtEntry ent[7];              /* 0x00 */
    int sel[3];                  /* 0x38: cursors: main menu, mind list, yes/no */
    int f44;                     /* 0x44 */
    float f48;                   /* 0x48 */
    float f4c;                   /* 0x4C */
    TaskFunc prev;               /* 0x50: update to run while fading out */
    TaskFunc next;               /* 0x54: update to run while fading in, then the task's update */
} PtWork;

extern PtWork *B_8C2EF54C;

typedef struct TextDesc {
    float x, y, z;
    int flags;                   /* 0x0C */
    int color;                   /* 0x10 */
} TextDesc;

extern char *D_8C08B964[];       /* option menu title + item help lines */
extern char *D_8C08B980[];       /* option menu items */
extern char D_8C07A044[];
extern char D_8C07A04C[];
extern char *D_8C08B98C[];       /* key names of the button config */
extern char D_8C07A078[];
extern char *D_8C08B978[];       /* reset dialog lines */
extern char D_8C07A07C[];
extern char *D_8C08B9B0[];
extern char *D_8C08B9B8[];
extern char *D_8C08B9BC[];
extern char D_8C07A1A0[];
extern char *D_8C08B9C0[];
extern char D_8C07A1A8[];
extern short B_8C2EDFBE;
extern int B_8C2EDFB0;
extern int D_8C08B9C8[];

/* Shinobi PDS_PERIPHERAL */
typedef struct PadInfo {
    u32 id;                      /* 0x00 */
    u32 support;                 /* 0x04 */
    u32 on;                      /* 0x08 */
    u32 off;                     /* 0x0C */
    u32 press;                   /* 0x10 */
    u32 release;                 /* 0x14 */
    u16 r, l;                    /* 0x18 */
    s16 x1, y1, x2, y2;          /* 0x1C */
    char *name;                  /* 0x24 */
    void *info;                  /* 0x28 */
    s32 f2c;                     /* 0x2C */
    s32 f30;                     /* 0x30 */
} PadInfo;         /* PDD_PORT_A0, PDD_PORT_B0 */
extern u8 B_8C2EDF90;            /* button config: one byte per action, 9 bytes */
extern u8 B_8C2EDF91;
extern u8 B_8C2EDF92;
extern u8 B_8C2EDF93;
extern u8 B_8C2EDF94;
extern u8 B_8C2EDF95;
extern u8 B_8C2EDF96;
extern u8 B_8C2EDF97;
extern u8 B_8C2EDF98;

typedef struct M3Rect {
    int x0, y0, x1, y1;
} M3Rect;
extern char D_8C07A020[];

extern M3Work *B_8C2EF540;
extern M3Arrow D_8C08B914[];
Task *sprite_create_c(int id, float x, float y, float z);
typedef struct M3Pos { short x, y; } M3Pos;
M3Pos *script_0674d0(void);
void menu3_062884(Task *task);
void draw_dialog_box(int a, int b);
int se_play(short id);
int battle_03a218(int a, int level, short *stats);
void file_065b90(int handle, int a);
void bgm_volume_fade(int a, int b, int c);
void menu3_062de0(Task *task);
void menu3_062e10(Task *task);
void menu3_062ed8(Task *task);
void menu3_062fa0(Task *task);
void bgm_play(int id, int a);
void menu3_063204(Task *task);
void gamedata_04ca10(short *stats);
void gamedata_04b688(short *stats);
int sprintf(char *buf, const char *fmt, ...);
char *strcpy(char *dst, const char *src);
Task *levelup_051594(LvText *desc);
void bgm_stop(int a);
void dennou_058230(float a, float b);
void menu3_063370(Task *task);
void menu3_063384(Task *task);
void menu3_0637dc(Task *task);
void menu3_06313c(Task *task);
void menu_0595a8(int item, MenuPos *pos, int a);
void menu3_0633b4(int item);
void print_text_desc(char *text, TextDesc *desc);
unsigned long strlen(const char *s);
void menu_058c26(int x, int y, int z, int w, int h);
void draw_rect_4color(M3Rect *rect, float z, u32 c0, u32 c1, u32 c2, u32 c3);
void menu_058c00(int x, int y, int w, int h);
void draw_ascii_string(char *s, int x, int y, int z, int color);
int menu_05890c(int *p, int a, int b, int c);
void menu_058490(void);
int menu_0589ae(int *p, int a, int b, int c);
void menu3_063698(int item);
void draw_window_frame_inset(M3Rect *rect, int style, float z, u32 color);
void draw_ascii_string_desc(char *text, TextDesc *desc);
int menu_059176(int sel);
void menu3_063b00(int item);
void pad_0645f8(Task *task);
void menu3_063df4(Task *task, TaskFunc next);
void menu3_063e3c(Task *task);
void menu_05854c(void);
void objdraw_04e0f4(int a);
float dennou_058264(void);
float dennou_058270(void);
void pad_064f0c(void);
int util_074498(int id);
int menu3_063ef4(int id);
int menu3_063f5c(void);
void util_07330c(char *buf, int val, int digits);
char *strcat(char *dst, const char *src);
int util_073432(char *text, int w);
void menu_059338(M3Rect *rect, float z, int style, u32 color);
float dennou_05824e(void);
char *util_0743ca(int id);
int gamedata_04b6ec(void);
int gamedata_04c370(void);
void sound_06ff2a(int id);
void pad_064800(Task *task);
void pad_064938(Task *task);
void pad_064224(void);
void menu3_063db4(Task *task);
void pad_064a70(Task *task);
void pad_06437e(void);
void pad_064528(int item);
void menu3_063f8c(void);
void menu_draw_mind_card(int a, MindRecord *mind, int b);
void menu_05ae08(int a, s16 *abil);
int gamedata_04d200(void);
void gd_money_add(int n);
int *pdGetPeripheralInfo(int port);
void pad_read_port(int port);
PadInfo *pdGetPeripheral(int port);
int abs(int n);
void menu_059518(M3Rect *rect, int style, u32 color, float alpha);
void menu3_0633d8(int item);
void menu3_0635c8(void);
void menu3_0638dc(Task *task);
void menu3_063c80(Task *task);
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
    B_8C2EF540->uv.u0 = B_8C2EF540->uv.v0 = 0.0f;
    B_8C2EF540->uv.u1 = 1.0f;
    B_8C2EF540->uv.v1 = 0.75f;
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
void menu3_0622b4(void)
{
    int x;
    int y;
    M3Pos *pos;
    SprQuad q;
    float f;
    int pad1c;
    int pad20;
    Task *cur;

    B_8C2EF540->time += 0.083333336f;
    x = 64;
    y = 48;
    f = B_8C2EF540->zoom;
    q.x0 = x;
    q.y0 = y;
    q.x1 = x + 512;
    q.y1 = y + 384;
    q.u0 = (B_8C2EF540->uv_to.u0 - B_8C2EF540->uv.u0) * B_8C2EF540->t + B_8C2EF540->uv.u0;
    q.v0 = (B_8C2EF540->uv_to.v0 - B_8C2EF540->uv.v0) * B_8C2EF540->t + B_8C2EF540->uv.v0;
    q.u1 = (B_8C2EF540->uv_to.u1 - B_8C2EF540->uv.u1) * B_8C2EF540->t + B_8C2EF540->uv.u1;
    q.v1 = (B_8C2EF540->uv_to.v1 - B_8C2EF540->uv.v1) * B_8C2EF540->t + B_8C2EF540->uv.v1;
    draw_sprite_uv_c(&q, 32, -50.0f, -1);
    if (f == 2.0f) {
        M3Arrow *d;
        float z;

        z = -30.0f;
        d = D_8C08B914;
        if (B_8C2EF540->uv_to.u0 < 0.5f) {
            ((SpriteObj *)sprite_create_c(d->id, d->x, d->y, z)->obj)->flags |= d->flags;
        }
        d++;
        if (B_8C2EF540->uv_to.v0 > 0.0f) {
            ((SpriteObj *)sprite_create_c(d->id, d->x, d->y, z)->obj)->flags |= d->flags;
        }
        d++;
        if (B_8C2EF540->uv_to.u0 > 0.0f) {
            ((SpriteObj *)sprite_create_c(d->id, d->x, d->y, z)->obj)->flags |= d->flags;
        }
        d++;
        if (B_8C2EF540->uv_to.v0 < 0.375f) {
            ((SpriteObj *)sprite_create_c(d->id, d->x, d->y, z)->obj)->flags |= d->flags;
        }
    }
    {
        float sx;
        float sy;
        float px;
        float py;

        pos = script_0674d0();
        cur = B_8C2EF540->cursor;
        if (1) {     /* a debug switch: the else branch (hide the cursor) is dead code in the ROM */
            ((SpriteObj *)cur->obj)->show = 1;
            x = 64;
            y = 48;
            px = pos->x / 256.0f;
            py = pos->y / 256.0f;
            sx = 512.0f / (q.u1 - q.u0) * (px - q.u0);
            sy = 384.0f / (q.v1 - q.v0) * (py - q.v0);
            cur->pos.x = x + sx;
            cur->pos.y = y + sy;
            cur->pos.z = -20.0f;
            f = B_8C2EF540->t * 1.0f + 1.0f;
            cur->scale.x = f;
            cur->scale.y = f;
            cur->scale.z = 0.0f;
            if (f > 1.0f) {
                int dx;
                int dy;

                dx = dy = 30;
                if (q.x0 + 60.0f > cur->pos.x) {
                    dx = cur->pos.x - q.x0;
                } else if (q.x1 + -60.0f < cur->pos.x) {
                    dx = q.x1 - cur->pos.x;
                }
                if (q.y0 + 60.0f > cur->pos.y) {
                    dy = cur->pos.y - q.y0;
                } else if (q.y1 + -60.0f < cur->pos.y) {
                    dy = q.y1 - cur->pos.y;
                }
                if (dx > dy) {
                    dx = dy;
                }
                if (dx > 30) {
                    dx = 30;
                }
                ((SpriteObj *)cur->obj)->alpha = dx / 30.0f;
            } else {
                ((SpriteObj *)cur->obj)->alpha = 1.0f;
            }
        } else {
            ((SpriteObj *)cur->obj)->show = 0;
        }
    }
}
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
/* NEAR 63: open problem 1 (game_frame variant): in the `else if (g_pad->pressed & 2)` branch the
 * ROM reloads &g_pad from a new pool word and B_8C2EF540 into r0 after `task->update = ...`; ours
 * keeps both tracked (r3/r2). Tried: else { if }. Everything before matches. */
void menu3_0628dc(Task *task)
{
    int box;

    if (file_load_done(B_8C2EF540->load) == 1) {
        /* empty then-branch (code removed?): the ROM has bf return; bra body */
    } else {
        return;
    }
    menu3_0622b4();
    if (B_8C2EF540->speed == 0.0f) {
        if (B_8C2EF540->zoom == 2.0f) {
            box = 17;
        } else {
            box = 16;
        }
        draw_dialog_box(box, 0);
        if (B_8C2EF540->zoom == 2.0f) {
            float step;
            float lim;

            step = 0.01f;
            lim = 0.5f;
            if (g_pad->held & 0x10000) {
                step *= 2.0f;
            }
            if (g_pad->held & 0x40) {
                B_8C2EF540->uv_to.u0 -= step;
            }
            if (g_pad->held & 0x80) {
                B_8C2EF540->uv_to.u0 += step;
            }
            if (g_pad->held & 0x10) {
                B_8C2EF540->uv_to.v0 -= step;
            }
            if (g_pad->held & 0x20) {
                B_8C2EF540->uv_to.v0 += step;
            }
            if (B_8C2EF540->uv_to.u0 < 0.0f) {
                B_8C2EF540->uv_to.u0 = 0.0f;
            }
            if (B_8C2EF540->uv_to.u0 > lim) {
                B_8C2EF540->uv_to.u0 = lim;
            }
            if (B_8C2EF540->uv_to.v0 < 0.0f) {
                B_8C2EF540->uv_to.v0 = 0.0f;
            }
            lim = 0.375f;
            if (B_8C2EF540->uv_to.v0 > lim) {
                B_8C2EF540->uv_to.v0 = lim;
            }
            B_8C2EF540->uv_to.u1 = B_8C2EF540->uv_to.u0 + 0.5f;
            B_8C2EF540->uv_to.v1 = B_8C2EF540->uv_to.v0 + 0.375f;
        }
        if (g_pad->pressed & 4) {
            se_play(0x81);
            if (B_8C2EF540->zoom == 1.0f) {
                M3Pos pos;
                float lim;

                B_8C2EF540->speed = 0.125f;
                pos = *script_0674d0();
                pos.x -= 64.0f;
                pos.y -= 48.0f;
                if (pos.x < 0) {
                    pos.x = 0;
                }
                if (pos.y < 0) {
                    pos.y = 0;
                }
                if (pos.x + 128.0f > 256.0f) {
                    pos.x = 128;
                }
                if (pos.y + 96.0f > 192.0f) {
                    pos.y = 96;
                }
                B_8C2EF540->zoom = 2.0f;
                B_8C2EF540->uv_to.u0 = pos.x / 256.0f;
                B_8C2EF540->uv_to.v0 = pos.y / 256.0f;
                lim = 0.375f;
                if (B_8C2EF540->uv_to.v0 > lim) {
                    B_8C2EF540->uv_to.v0 = lim;
                }
                B_8C2EF540->uv_to.u1 = B_8C2EF540->uv_to.u0 + 0.5f;
                B_8C2EF540->uv_to.v1 = B_8C2EF540->uv_to.v0 + 0.375f;
            } else {
                B_8C2EF540->speed = -0.125f;
            }
        } else if (g_pad->pressed & 2) {
            if (B_8C2EF540->zoom == 1.0f) {
                task->update = menu3_062884;
                ((SpriteObj *)B_8C2EF540->cursor->obj)->show = 0;
                se_play(0x82);
            } else {
                B_8C2EF540->speed = -0.125f;
                B_8C2EF540->zoom = 1.0f;
                se_play(0x81);
            }
        }
    } else if (B_8C2EF540->speed) {
        B_8C2EF540->t += B_8C2EF540->speed;
        if (B_8C2EF540->t > 1.0f) {
            B_8C2EF540->t = 1.0f;
            B_8C2EF540->speed = 0.0f;
        } else if (B_8C2EF540->t < 0.0f) {
            B_8C2EF540->t = 0.0f;
            B_8C2EF540->speed = 0.0f;
        }
    }
    B_8C2EF540->zoom = B_8C2EF540->t * 1.0f + 1.0f;
}
Task *levelup_create(int *done)
{
    Task *task;
    LvWork *work;
    short stats[8];

    if (battle_03a218(B_8C2EDFC4, g_alua_level, stats) == 0) {
        *done = 1;
        return 0;
    }
    tex_slot_free(32);
    task = task_create(0, sizeof(LvWork), menu3_062e10, menu3_062de0, 1, 32, 3, 0);
    if (task == 0) {
        return 0;
    }
    task->user_ptr = done;
    work = task->work;
    *done = 0;
    work->load = tex_slot_load_afs(8, 13, 32);
    file_065b90(work->load, 1);
    bgm_volume_fade(2, 0, 500);
    return task;
}

void menu3_062de0(Task *task)
{
    int i;

    if (task->user_ptr) {
        *(int *)task->user_ptr = 1;
    }
    tex_slot_free(32);
}

void menu3_062e10(Task *task)
{
    SpriteObj *obj;
    LvWork *work;

    work = task->work;
    if (file_load_done(work->load) == 1) {
        task->update = menu3_062ed8;
        task->scale.x = 2.7f;
        task->scale.y = 2.7f;
        task->scale.z = 0.0f;
        task->pos.x = -20.0f;
        task->pos.y = -20.0f;
        task->pos.z = -50.0f;
        ((SpriteObj *)task->obj)->show = 1;
        ((SpriteObj *)task->obj)->alpha = 0.0f;
        ((SpriteObj *)task->obj)->flags |= 0x20;
        obj = task->obj;
        obj->scale = 16.0f;
        obj->fa4 = 4;
    }
}
void menu3_062ed8(Task *task)
{
    LvWork *work;
    SpriteObj *obj;
    float k;

    work = task->work;
    obj = task->obj;
    ((SpriteObj *)task->obj)->alpha += 0.01f;
    k = ((SpriteObj *)task->obj)->alpha / 0.4f;
    if (k > 1.0f) {
        k = 1.0f;
    }
    obj->scale = 16.0f - k * 12.0f;
    obj->fa4 = 120.0f - k * 108.0f;
    if (((SpriteObj *)task->obj)->alpha > 0.4f) {
        task->update = menu3_062fa0;
        bgm_play(21, 2);
    }
}
void menu3_062fa0(Task *task)
{
    LvWork *work;
    LvText desc;
    int i;
    short stats[10];
    int v[4];

    work = task->work;
    battle_03a218(B_8C2EDFC4, g_alua_level, stats);
    g_alua_level++;
    gamedata_04ca10(stats);
    gamedata_04b688(stats);
    v[0] = stats[0];
    v[1] = stats[1];
    v[2] = stats[2];
    v[3] = stats[3];
    for (i = 0; i < 4; i++) {
        sprintf(D_8C08B954[i] + 3, D_8C07A020, v[i]);
        strcpy(desc.text, D_8C08B954[i]);
        desc.x1 = 640.0f;
        desc.y1 = 480.0f;
        desc.y0 = desc.y = i * 48 + 128;
        desc.z = -10.0f;
        desc.x0 = 0.0f;
        desc.f6c = i * 10 + 20;
        desc.f70 = 20;
        desc.f74 = 10;
        desc.f78 = 3;
        desc.f7c = 128;
        desc.color = 0x90404040;
        desc.scale = 1.0f;
        work->text[i] = levelup_051594(&desc);
    }
    work->f14 = desc.f6c;
    task->update = menu3_063204;
}
void menu3_06313c(Task *task)
{
    LvWork *work;
    SpriteObj *obj;
    float k;

    work = task->work;
    obj = task->obj;
    ((SpriteObj *)task->obj)->alpha -= 0.026666667f;
    k = ((SpriteObj *)task->obj)->alpha / 0.4f;
    if (k < 0.0f) {
        k = 0.0f;
    }
    obj->scale = 16.0f - k * 12.0f;
    obj->fa4 = 120.0f - k * 108.0f;
    if (((SpriteObj *)task->obj)->alpha < 0.0f) {
        ((SpriteObj *)task->obj)->show = 0;
        task_kill(task);
        bgm_stop(2);
    }
}

void menu3_063204(Task *task)
{
    LvWork *work;
    SpriteObj *obj;
    int i;
    short stats[8];

    work = task->work;
    obj = task->obj;
    ((SpriteObj *)task->obj)->show = 1;
    if (work->f14 == 0) {
        if (g_pad->pressed & 6) {
            for (i = 0; i < 4; i++) {
                if (work->text[i]) {
                    work->text[i]->user_int = 2;
                }
            }
            if (battle_03a218(B_8C2EDFC4, g_alua_level, stats)) {
                task->update = menu3_062fa0;
            } else {
                bgm_volume_fade(2, 0, 200);
                task->update = menu3_06313c;
            }
        }
    } else {
        work->f14--;
    }
}

/* NEAR 16 here, MATCH as the first function of a file: a TU starts at 0x8C0632E0
 * (proposals/tu/menu3-batch2.md). */
Task *menu3_0632e0(int *done)
{
    Task *task;
    int i;

    task = task_create(0, sizeof(PmWork), menu3_063370, menu3_063384, 1, 32, 3, 0);
    if (task == 0) {
        return 0;
    }
    task->user_ptr = done;
    B_8C2EF548 = task->work;
    memset(B_8C2EF548, 0, sizeof(PmWork));
    dennou_058230(1.0f, 0.0f);
    *done = 0;
    return task;
}

void menu3_063370(Task *task)
{
    task->update = menu3_0637dc;
}

void menu3_063384(Task *task)
{
    int i;

    tex_slot_free(31);
    if (task->user_ptr) {
        *(int *)task->user_ptr = 1;
    }
}

void menu3_0633b4(int item)
{
    menu_0595a8(item, D_8C08B4E4, 1);
}
void menu3_0633d8(int item)
{
    int i;
    int on;
    int x;
    int y;
    int n;
    int pad;
    TextDesc desc;

    x = D_8C08B4E4[item].x;
    y = D_8C08B4E4[item].y;
    x += 12;
    y += 12;
    desc.x = x;
    desc.y = y;
    desc.z = -30.0f;
    desc.flags = 0;
    desc.color = -1;
    print_text_desc(D_8C08B964[0], &desc);
    y += 24;
    desc.x = x;
    desc.y = y;
    desc.z = -30.0f;
    desc.flags = 1;
    desc.color = -1;
    n = 3;
    for (i = 0; i < n; i++) {
        desc.x = (9 - (int)strlen(D_8C08B980[i]) / 2) * 24 / 2 + x;
        desc.y = i * 24 + y;
        print_text_desc(D_8C08B980[i], &desc);
        on = -1;
        if (i == 0) {
            desc.x = x + 144;
            if (g_options & 1) {
                on = 0;
            } else {
                on = 1;
            }
        } else if (i == 1) {
            desc.x = x + 144;
            if (g_options & 4) {
                on = 1;
            } else {
                on = 0;
            }
        }
        if (on >= 0) {
            if (on) {
                print_text_desc(D_8C07A044, &desc);
            } else {
                print_text_desc(D_8C07A04C, &desc);
            }
        }
    }
    menu3_0633b4(item);
    menu_058c26(x, B_8C2EF548->cursor * 24 + y, -40, 216, 24);
}
void menu3_0635c8(void)
{
    int i;
    int w;
    int h;
    int x;
    int y;
    char *s;
    M3Rect rect;
    int pad;
    TextDesc desc;

    y = 360;
    rect.x0 = 0;
    rect.y0 = y - 8;
    rect.x1 = 640;
    rect.y1 = y + 32;
    draw_rect_4color(&rect, -30.0f, 0xC0020202, 0xC0020202, 0xC0020202, 0xC0020202);
    s = D_8C08B964[B_8C2EF548->cursor + 1];
    x = 320 - (int)strlen(s) / 2 * 24 / 2;
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    print_text_desc(s, &desc);
}

void menu3_063698(int item)
{
    int x;
    int y;
    char buf[16];
    u8 *base;
    int i;
    int n;
    int offs[9] = { 8, 3, 2, 1, 0, 7, 6, 5, 4 };

    x = D_8C08B4E4[item].x;
    y = D_8C08B4E4[item].y;
    x += 12;
    y += 12;
    menu_058c00(x, y + B_8C2EF548->f04 * 24, 168, 24);
    n = 9;
    base = &B_8C2EDF90;
    for (i = 0; i < n; i++) {
        draw_ascii_string(D_8C08B98C[i], x, i * 24 + y, -20, -1);
        sprintf(buf, D_8C07A078, base[offs[i]]);
        draw_ascii_string(buf, x + 128, i * 24 + y, -20, -1);
    }
    menu3_0633b4(item);
}
/* NEAR 21: open problem 1 (g_pad variant): the `else if (g_pad->pressed & 10)` test reloads &g_pad
 * from a second pool word in the ROM. Reproduced (EQUIV) only by naming g_pad differently in
 * that test (B_8C2EF608), see proposals/tu/menu3-batch2.md; not kept. */
void menu3_0637dc(Task *task)
{
    int n;

    n = 3;
    menu_05890c(&B_8C2EF548->cursor, 3, 0, n - 1);
    menu3_0633d8(23);
    menu3_0635c8();
    menu_058490();
    if (g_pad->pressed & 4) {
        switch (B_8C2EF548->cursor) {
        case 4:
            task->update = menu3_0638dc;
            break;
        case 0:
            g_options ^= 1;
            break;
        case 1:
            g_options ^= 4;
            break;
        case 2:
            B_8C2EF548->f08 = 2;
            task->update = menu3_063c80;
            return;
        case 3:
            se_play(0x82);
            task_kill(task);
            return;
        }
        se_play(0x81);
    } else if (g_pad->pressed & 10) {
        se_play(0x82);
        task_kill(task);
    }
}
/* NEAR 22: only the write-back after the switch: the ROM rotates r0-r3 (value, address) as if
 * each stored value register were freed after its store; ours alternates two pairs. Tried:
 * (u8) casts on the stores, unsigned k, int k[9] (worse). */
void menu3_0638dc(Task *task)
{
    int pad;
    int n;
    int k1;
    int k2;
    int k3;
    int k4;
    int k5;
    int k6;
    int k7;
    int k8;
    int k0;

    n = 9;
    menu_05890c(&B_8C2EF548->f04, 3, 0, n - 1);
    k1 = B_8C2EDF93;
    k2 = B_8C2EDF92;
    k3 = B_8C2EDF91;
    k4 = B_8C2EDF90;
    k5 = B_8C2EDF97;
    k6 = B_8C2EDF96;
    k7 = B_8C2EDF95;
    k8 = B_8C2EDF94;
    k0 = B_8C2EDF98;
    switch (B_8C2EF548->f04) {
    case 0:
        menu_05890c(&k0, 5, 0, 2);
        break;
    case 1:
        menu_0589ae(&k1, 5, 0, 255);
        break;
    case 2:
        menu_0589ae(&k2, 5, 0, 255);
        break;
    case 3:
        menu_0589ae(&k3, 5, 0, 255);
        break;
    case 4:
        menu_0589ae(&k4, 5, 0, 255);
        break;
    case 5:
        menu_0589ae(&k5, 5, 0, 255);
        break;
    case 6:
        menu_0589ae(&k6, 5, 0, 255);
        break;
    case 7:
        menu_0589ae(&k7, 5, 0, 255);
        break;
    case 8:
        menu_0589ae(&k8, 5, 0, 255);
        break;
    }
    B_8C2EDF93 = k1;
    B_8C2EDF92 = k2;
    B_8C2EDF91 = k3;
    B_8C2EDF90 = k4;
    B_8C2EDF97 = k5;
    B_8C2EDF96 = k6;
    B_8C2EDF95 = k7;
    B_8C2EDF94 = k8;
    B_8C2EDF98 = k0;
    menu_058490();
    menu3_063698(24);
    if (g_pad->pressed & 2) {
        se_play(0x82);
        task->update = menu3_0637dc;
    }
}
/* NEAR 14: register choice from `rect.y1 = y + h` on (ROM h->r3, y->r2; ours r2/r1, so ours
 * still holds w in r3 after `x + w`). Tried h + y, w + x, int rect[4]. */
void menu3_063b00(int item)
{
    int sel;
    int x;
    int y;
    int z;
    int w;
    int h;
    int pad;
    TextDesc desc;
    u32 col;
    M3Rect rect;

    z = -20;
    w = 360;
    h = 96;
    x = 320 - w / 2;
    y = 240 - h / 2;
    col = 0xC0020202;
    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = x + w;
    rect.y1 = y + h;
    draw_rect_4color(&rect, z - 3, col, col, col, col);
    draw_window_frame_inset(&rect, 1, z - 1, -1);
    x += 12;
    y += 12;
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    print_text_desc(D_8C08B978[0], &desc);
    desc.y += 24.0f;
    print_text_desc(D_8C08B978[1], &desc);
    desc.y += 24.0f;
    desc.x = x + 120;
    draw_ascii_string_desc(D_8C07A07C, &desc);
    sel = B_8C2EF548->f08;
    menu_058c26(desc.x + sel * 56, desc.y, z - 1, 48, 24);
}

void menu3_063c80(Task *task)
{
    int r;

    menu3_0633d8(23);
    menu3_0635c8();
    menu_05890c(&B_8C2EF548->f08, 4, 0, 1);
    menu3_063b00(38);
    menu_058490();
    r = menu_059176(B_8C2EF548->f08);
    switch (r) {
    case 1:
        g_soft_reset = 1;
        break;
    case 2:
        se_play(0x82);
        task->update = menu3_0637dc;
    }
}
/* NEAR 10 here (entry register choice), MATCH as the first function of a file: a TU starts at
 * 0x8C063D0C (proposals/tu/menu3-batch2.md). */
Task *party_menu_create(int *done)
{
    Task *task;
    int i;

    task = task_create(0, sizeof(PtWork), pad_0645f8, 0, 9, 0, 3, 0);
    task->user_ptr = done;
    B_8C2EF54C = task->work;
    memset(B_8C2EF54C, 0, sizeof(PtWork));
    *done = 0;
    menu3_063df4(task, pad_0645f8);
    dennou_058230(0.0f, 0.125f);
    B_8C2EF54C->f48 = 0.0f;
    B_8C2EF54C->f4c = 0.125f;
    menu_05854c();
    return task;
}

/* NEAR 2: the 4 bytes after the pool (0x8C063DF0 rts; nop) are an empty function the split does
 * not list (proposals/tu/menu3-batch2.md); the C of 063db4 itself matches. */
void menu3_063db4(Task *task)
{
    int i;

    objdraw_04e0f4(-1);
    task_kill(task);
    if (task->user_ptr) {
        *(int *)task->user_ptr = 1;
    }
}
void menu3_063df0(void)
{
}

void menu3_063df4(Task *task, TaskFunc next)
{
    B_8C2EF54C->prev = task->update;
    B_8C2EF54C->next = next;
    task->update = menu3_063e3c;
    dennou_058230(1.0f, -0.2f);
}

/* the diff in TU context is only the stubbed pad_064f0c (same file, so bsr while it is a stub;
 * the original is out of bsr range and uses jsr). */
void menu3_063e3c(Task *task)
{
    float f;

    pad_064f0c();
    if (dennou_058264() < 0.0f) {
        f = dennou_058270();
        if (B_8C2EF54C->prev) {
            B_8C2EF54C->prev(task);
        }
        if (f <= 0.0f) {
            dennou_058230(0.0f, 0.125f);
        }
    } else {
        if (B_8C2EF54C->next) {
            B_8C2EF54C->next(task);
        }
        if (dennou_058270() >= 1.0f) {
            dennou_058230(1.0f, 0.0f);
            task->update = B_8C2EF54C->next;
        }
    }
}
int menu3_063ef4(int id)
{
    int v;

    v = util_074498(id);
    v = (v + 1) * 7500 * (float)g_alua_level / 99.0f;
    return ((v - 1) / 100 + 1) * 100;
}

int menu3_063f5c(void)
{
    int v;

    v = g_alua_level * 300;
    if (v > 15000) {
        v = 15000;
    }
    return v;
}
/* NEAR 11: one register at `if (B_8C2EF54C->sel[0] == 0)` (ROM evicts y's r2, ours x's r1; same
 * kind as 063b00), the rest is pool placement. Tried short/long/unsigned w, h; as file head. */
void menu3_063f8c(void)
{
    int pad;
    TextDesc desc;
    int x;
    int y;
    int w;
    int h;
    int z;
    int i;
    int cur;
    int val;
    char buf[64];
    M3Rect rect;

    w = 280;
    h = 96;
    x = 320 - w / 2;
    y = 240 - h / 2;
    z = -10;
    if (B_8C2EF54C->sel[0] == 0) {
        val = menu3_063f5c();
        i = 0;
    } else {
        i = B_8C2EF54C->ent[B_8C2EF54C->sel[1]].id;
        val = menu3_063ef4(g_minds[i].id);
        i = 1;
    }
    util_07330c(buf, val, 7);
    strcat(buf, D_8C08B9B8[0]);
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.flags = 1;
    desc.color = -1;
    desc.x = util_073432(D_8C08B9B0[i], w) + x;
    print_text_desc(D_8C08B9B0[i], &desc);
    desc.y += 24.0f;
    desc.x = util_073432(buf, w) + x;
    print_text_desc(buf, &desc);
    desc.y += 24.0f;
    desc.x = util_073432(D_8C08B9BC[0], w) + x;
    print_text_desc(D_8C08B9BC[0], &desc);
    desc.y += 24.0f;
    draw_ascii_string(D_8C07A1A0, 272, desc.y, z, -1);
    cur = B_8C2EF54C->sel[2];
    menu_058c26(cur * 56 + 272, desc.y, z - 1, 48, 24);
    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = x + w;
    rect.y1 = y + h;
    menu_059338(&rect, z - 2, 1, 0xC0020202);
}
/* NEAR 35: `rect.x1 = b * 2 + w`: the ROM copies b (mov r3,r2; shll r2) and keeps it in r3 for
 * the next line; ours shifts r3 in place and reloads b. Tried w + b * 2, 2 * b, b << 1,
 * unsigned/long/register b. */
void pad_064224(void)
{
    int x;
    int y;
    int w;
    int h;
    int z;
    int i;
    int pad1;
    int pad2;
    TextDesc desc;
    int style;
    int n;
    int b;
    float f;
    M3Rect rect;

    w = 144;
    h = 48;
    x = 320 - w / 2;
    y = 240 - h / 2;
    b = 8;
    z = -30;
    style = 0;
    f = dennou_05824e();
    rect.x0 = x - b;
    rect.y0 = y - b;
    rect.x1 = b * 2 + w;
    rect.y1 = b * 2 + h;
    menu_059518(&rect, style, 0xC0020202, f);
    if (f != 1.0f) {
        return;
    }
    menu_058c26(x, B_8C2EF54C->sel[0] * 24 + y, z - 2, 144, 24);
    n = 2;
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.flags = 1;
    desc.color = -1;
    for (i = 0; i < n; i++) {
        print_text_desc(D_8C08B9C0[i], &desc);
        desc.y += 24.0f;
    }
}
void pad_06437e(void)
{
    int x;
    int y;
    int w;
    int n;
    int z;
    int i;
    int id;
    int pad1;
    int pad2;
    TextDesc desc;
    M3Rect rect;
    float f;

    w = 192;
    x = 64;
    y = 128;
    z = -20;
    for (n = 0; ; n++) {
        if (B_8C2EF54C->ent[n].id == -1) {
            break;
        }
    }
    f = dennou_05824e();
    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = w;
    rect.y1 = (n + 1) * 24;
    menu_059518(&rect, 1, 0xC0020202, f);
    if (n == 0 || f != 1.0f) {
        return;
    }
    x += 12;
    y += 12;
    menu_058c26(x, y + B_8C2EF54C->sel[1] * 24, z - 1, 168, 24);
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.flags = 1;
    desc.color = -1;
    for (i = 0; i < g_memory_size; i++) {
        if ((id = B_8C2EF54C->ent[i].id) == -1) {
            break;
        }
        desc.y = i * 24 + y;
        print_text_desc(util_0743ca(g_minds[id].id), &desc);
    }
}
/* NEAR 15: register choice from `rect.y1 = y + 24` on (ROM reuses w's r3 after `x + w`, ours
 * keeps it; same as menu3_063b00). Tried w + x. */
void pad_064528(int item)
{
    int x;
    int y;
    int w;
    int z;
    int pad1;
    int pad2;
    int pad3;
    TextDesc desc;
    char buf[16];
    M3Rect rect;

    w = 144;
    x = 320 - w / 2;
    y = 300;
    z = -20;
    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = x + w;
    rect.y1 = y + 24;
    menu_059338(&rect, z - 2, 1, 0xC0020202);
    desc.x = x + 8;
    desc.y = y;
    desc.z = z;
    desc.flags = 1;
    desc.color = -1;
    sprintf(buf, D_8C07A1A8, g_money);
    draw_ascii_string_desc(buf, &desc);
}

/* NEAR 29: open problem 1 (g_pad variant), the `else if (g_pad->pressed & 2)` reload; MATCH
 * when that test names the pointer B_8C2EF608 (proposals/tu/menu3-batch2.md). */
void pad_0645f8(Task *task)
{
    int a;
    int b;
    int c;
    int d;
    int cost;
    int e;
    u32 v;

    if (B_8C2EF54C->f4c) {
        B_8C2EF54C->f48 += B_8C2EF54C->f4c;
        if (B_8C2EF54C->f48 >= 1.0f) {
            B_8C2EF54C->f48 = 1.0f;
            B_8C2EF54C->f4c = 0.0f;
        } else if (B_8C2EF54C->f48 <= 0.0f) {
            B_8C2EF54C->f48 = 0.0f;
            B_8C2EF54C->f4c = 0.0f;
        }
        v = 255.0f - B_8C2EF54C->f48 * 150.0f;
        objdraw_04e0f4(v << 16 | v << 8 | v | 0xFF000000);
    }
    menu_05890c(&B_8C2EF54C->sel[0], 3, 0, 1);
    cost = menu3_063f5c();
    pad_064224();
    if (g_pad->pressed & 4) {
        switch (B_8C2EF54C->sel[0]) {
        case 0:
            if (gamedata_04b6ec() == 1) {
                sound_06ff2a(27);
                se_play(0x83);
                return;
            }
            if (g_money < cost) {
                sound_06ff2a(22);
                se_play(0x83);
                return;
            }
            task->update = pad_064938;
            se_play(0x81);
            break;
        case 1:
            if (gamedata_04c370()) {
                menu3_063df4(task, pad_064800);
                se_play(0x81);
            } else {
                sound_06ff2a(26);
                se_play(0x83);
            }
            break;
        }
    } else if (g_pad->pressed & 2) {
        menu3_063df4(task, menu3_063db4);
        B_8C2EF54C->f4c = -0.2f;
        se_play(0x82);
    }
}
/* NEAR 39: ours sign-extends the roster entry (exts.w after `mov.w @(r0,r1)`) before storing it
 * to id, the ROM does not (the rest is the shift plus open problem 1 in the else-if). Tried
 * (int)/(s16) casts, *(p + i), long/unsigned/short id, assignment in the condition. */
void pad_064800(Task *task)
{
    MindRecord *mind;
    int i;
    int id;
    int n;
    int sel;
    int pad;
    s16 *abil;

    mind = 0;
    n = 0;
    for (i = 0; i < g_memory_size; i++) {
        id = g_memory_roster[i];
        if (id >= 0 && g_minds[id].dead == 1) {
            B_8C2EF54C->ent[n++].id = id;
        }
    }
    B_8C2EF54C->ent[n].id = -1;
    menu_05890c(&B_8C2EF54C->sel[1], 3, 0, n - 1);
    sel = B_8C2EF54C->ent[B_8C2EF54C->sel[1]].id;
    pad_06437e();
    mind = &g_minds[sel];
    abil = mind->abilities;
    menu_draw_mind_card(16, mind, 0);
    menu_05ae08(15, abil);
    if (g_pad->pressed & 4) {
        se_play(0x81);
        task->update = pad_064a70;
    } else if (g_pad->pressed & 2) {
        menu3_063df4(task, pad_0645f8);
        se_play(0x82);
    }
}

/* NEAR 48: the same roster exts.w as pad_064800, and the register choice that follows. */
void pad_064938(Task *task)
{
    int cost;
    int r;
    int pad;
    int i;
    int id;

    menu_05890c(&B_8C2EF54C->sel[2], 4, 0, 1);
    pad_064224();
    menu3_063f8c();
    pad_064528(0);
    cost = menu3_063f5c();
    r = menu_059176(B_8C2EF54C->sel[2]);
    switch (r) {
    case 1:
        B_8C2EDFBE = gamedata_04d200();
        B_8C2EDFB0 = 0;
        for (i = 0; i < g_memory_size; i++) {
            id = g_memory_roster[i];
            if (id >= 0 && g_minds[id].dead == 0) {
                g_minds[id].hp = g_minds[id].hp_max;
                g_minds[id].mp = g_minds[id].mp_max;
            }
        }
        gd_money_add(-cost);
        se_play(0xAA);
        task->update = pad_0645f8;
        break;
    case 2:
        se_play(0x82);
        task->update = pad_0645f8;
    }
}
void pad_064a70(Task *task)
{
    int cost;
    int sel;
    int r;
    int pad1;
    int pad2;
    int pad3;
    MindRecord *mind;
    s16 *abil;

    mind = 0;
    menu_05890c(&B_8C2EF54C->sel[2], 4, 0, 1);
    menu3_063f8c();
    pad_064528(0);
    pad_06437e();
    sel = B_8C2EF54C->ent[B_8C2EF54C->sel[1]].id;
    mind = &g_minds[sel];
    abil = mind->abilities;
    menu_draw_mind_card(16, mind, 0);
    menu_05ae08(15, abil);
    sel = B_8C2EF54C->ent[B_8C2EF54C->sel[1]].id;
    cost = menu3_063ef4(g_minds[sel].id);
    r = menu_059176(B_8C2EF54C->sel[2]);
    switch (r) {
    case 1:
        if (g_money < cost) {
            sound_06ff2a(22);
            task->update = pad_064800;
            se_play(0x83);
            return;
        }
        g_minds[sel].dead = 0;
        g_minds[sel].hp = g_minds[sel].hp_max;
        g_minds[sel].mp = g_minds[sel].mp_max;
        gd_money_add(-cost);
        se_play(0xAA);
        if (gamedata_04c370() == 0) {
            menu3_063df4(task, pad_0645f8);
        } else {
            task->update = pad_064800;
        }
        break;
    case 2:
        se_play(0x82);
        task->update = pad_064800;
    }
}
void pad_064c24(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        g_pad_state[i].flags = 2;
        g_pad_state[i].held = 0;
        g_pad_state[i].f_008 = 0;
        g_pad_state[i].pressed = 0;
        g_pad_state[i].f_010 = 0;
        g_pad_state[i].repeat = 0;
        g_pad_state[i].f_018 = 0;
        g_pad_state[i].f_01A = 0;
        g_pad_state[i].f_01C = 0;
        g_pad_state[i].f_01E = 0;
        g_pad_state[i].f_020 = 0;
        g_pad_state[i].f_022 = 0;
        g_pad_state[i].f_024 = 0;
        g_pad_state[i].f_026 = 0;
        g_pad_state[i].f_028 = 0;
        g_pad_state[i].f_02A = 0;
        g_pad_state[i].f_02C = 0;
        g_pad_state[i].f_02E = 0;
        g_pad_state[i].f_030 = 0;
        g_pad_state[i].f_032 = 14;
        g_pad_state[i].f_034 = 0;
        g_pad_state[i].mask = -1;
        g_pad_state[i].f_03C = 0;
        g_pad_state[i].f_040 = 0;
        g_pad_state[i].f_044 = 0;
    }
    g_pad = g_pad_state;
    g_pad_port_init = -1;
}

/* NEAR 2: the hidden empty function at 0x8C064EC0 (proposals/tu/menu3-batch2.md). */
void pad_read(void)
{
    unsigned int i;
    int init;
    int *info;

    init = g_pad_port_init;
    if (init < 0) {
        for (i = 0; i < 2; i++) {
            info = pdGetPeripheralInfo(D_8C08B9C8[i]);
            if (*info == 1) {
                g_pad_port_init = i;
                g_pad = &g_pad_state[i];
                break;
            }
        }
    }
    g_pad_port_init = 0;
    g_pad = g_pad_state;
    for (i = 0; i < 2; i++) {
        pad_read_port(i);
    }
}
void pad_064ec0(void)
{
}

int pad_064ec4(int port)
{
    if (g_pad_state[port].f_044 == 0) {
        return 0;
    }
    if (*(int *)g_pad_state[port].f_044 != 1) {
        return 0;
    }
    return 1;
}

/* NEAR 8: PadState.saved as an array (pad.h) instead of named fields, see pad_read_port. */
void pad_064f0c(void)
{
    PadState *p;

    p = g_pad;
    if (p->flags & 4) {
        return;
    }
    p->saved[0] = p->held;
    p->saved[1] = p->f_008;
    p->saved[2] = p->pressed;
    p->saved[3] = p->f_010;
    p->saved[4] = p->repeat;
    p->flags |= 4;
    p->held = 0;
    p->f_008 = 0;
    p->pressed = 0;
    p->f_010 = 0;
    p->repeat = 0;
}
/* NEAR 36: only the `p->held = p->saved[0]` .. block: with the u32 saved[5] array of pad.h our
 * SHC computes p + 72 first; the ROM's named-field form (proposals/tu/menu3-batch2.md). */
void pad_read_port(int port)
{
    int pad;
    PadInfo *info;
    PadState *p;
    u32 mask;
    u32 rep;

    p = &g_pad_state[port];
    info = pdGetPeripheral(D_8C08B9C8[port]);
    p->f_044 = info->f30;
    mask = p->mask;
    p->f_01C = p->f_018;
    p->f_01E = p->f_01A;
    p->f_024 = p->f_020;
    p->f_026 = p->f_022;
    p->f_02C = p->f_028;
    p->f_02E = p->f_02A;
    p->f_03C = p->f_040;
    if (p->flags & 4) {
        p->held = p->saved[0];
        p->f_008 = p->saved[1];
        p->pressed = p->saved[2];
        p->f_010 = p->saved[3];
        p->repeat = p->saved[4];
        p->flags ^= 4;
    }
    if (p->flags & 2) {
        if (abs(p->f_020) > 70) {
            if (p->f_020 >= 0) {
                info->on |= 0x80;
            } else {
                info->on |= 0x40;
            }
        }
        if (abs(p->f_022) > 70) {
            if (p->f_022 >= 0) {
                info->on |= 0x20;
            } else {
                info->on |= 0x10;
            }
        }
        info->off = ~info->on;
        info->press = (p->f_03C ^ info->on) & info->on;
        info->release = (p->f_03C ^ info->on) & info->off;
    }
    p->f_040 = info->on;
    p->held = info->on & mask;
    p->f_008 = info->off & mask;
    p->pressed = info->press & mask;
    p->f_010 = info->release & mask;
    p->f_018 = info->r;
    p->f_01A = info->l;
    p->f_020 = info->x1;
    p->f_022 = info->y1;
    p->f_028 = info->x2;
    p->f_02A = info->y2;
    rep = 0;
    if (p->f_03C == p->f_040) {
        if (p->f_030 < 30000) {
            p->f_030++;
        }
        if (p->f_034 > 0) {
            p->f_034--;
        } else if (p->f_030 > (u16)p->f_032) {  /* f_032 is u16, see proposals */
            rep = p->f_040;
            p->f_034 = 1;
        }
    } else {
        p->f_030 = 0;
    }
    rep |= p->pressed;
    p->repeat = mask & rep;
}
