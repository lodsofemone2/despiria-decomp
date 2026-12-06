/* menu3_062164.c -- translation unit menu3_062164 (menu3), 0x8C062164-0x8C0632E0, 14 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */
/* link: all */


#include "types.h"
#include "globals.h"
#include "task.h"

typedef struct M3Uv {
    float u0, v0, u1, v1;
} M3Uv;

/* M3Work: 0x40 bytes, task work of map_create (the map screen); pointer at 8C2EF540 */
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
    Task *text[4];               /* 0x04: levelup_stat_popup_create */
    int f14;                     /* 0x14 */
} LvWork;

extern int B_8C2EDFC4;

/* LvText: argument of levelup_stat_popup_create (one line of the level-up stats) */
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

/* PmWork: 0x10 bytes, task work of sysmenu_create (the System menu; the Pm prefix is from an earlier "party menu" reading); pointer at 8C2EF548 */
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
M3Pos *script_get_map_cursor_pos(void);
void map_st_close(Task *task);
void draw_dialog_box(int a, int b);
int se_play(short id);
int battle_check_levelup(int a, int level, short *stats);
void file_load_set_packed(int handle, int a);
void bgm_volume_fade(int a, int b, int c);
void levelup_destroy(Task *task);
void levelup_st_load(Task *task);
void levelup_st_fade_in(Task *task);
void levelup_st_apply(Task *task);
void bgm_play(int id, int a);
void levelup_st_wait(Task *task);
void gd_clamp_player_stat_deltas(short *stats);
void gd_add_player_stats(short *stats);
int sprintf(char *buf, const char *fmt, ...);
char *strcpy(char *dst, const char *src);
Task *levelup_stat_popup_create(LvText *desc);
void bgm_stop(int a);
void dennou_slide_set(float a, float b);
void sysmenu_st_init(Task *task);
void sysmenu_destroy(Task *task);
void sysmenu_st_main(Task *task);
void levelup_st_fade_out(Task *task);
void menu_draw_corner_lines_ex(int item, MenuPos *pos, int a);
void sysmenu_draw_corner_lines(int item);
void print_text_desc(char *text, TextDesc *desc);
unsigned long strlen(const char *s);
void menu_draw_cursor_bar_z(int x, int y, int z, int w, int h);
void draw_rect_4color(M3Rect *rect, float z, u32 c0, u32 c1, u32 c2, u32 c3);
void menu_draw_cursor_bar(int x, int y, int w, int h);
void draw_ascii_string(char *s, int x, int y, int z, int color);
int menu_cursor_move(int *p, int a, int b, int c);
void menu_draw_screen_dim(void);
int menu_cursor_move_held(int *p, int a, int b, int c);
void sysmenu_draw_debug_colors(int item);
void draw_window_frame_inset(M3Rect *rect, int style, float z, u32 color);
void draw_ascii_string_desc(char *text, TextDesc *desc);
int menu_poll_yesno(int sel);
void sysmenu_draw_reset_prompt(int item);
void party_menu_st_top(Task *task);
void party_menu_change_state(Task *task, TaskFunc next);
void party_menu_st_transition(Task *task);
void menu_panels_init_slide(void);
void objdraw_panorama_set_color(int a);
float dennou_slide_get_speed(void);
float dennou_slide_step(void);
void pad_suspend(void);
int mind_get_rank(int id);
int party_menu_revive_cost(int id);
int party_menu_heal_cost(void);
void format_sjis_int(char *buf, int val, int digits);
char *strcat(char *dst, const char *src);
int text_center_x24(char *text, int w);
void menu_draw_framed_rect_z(M3Rect *rect, float z, int style, u32 color);
float dennou_slide_get(void);
char *mind_get_name(int id);
int gd_is_party_full_health(void);
int gd_roster_dead_count(void);
void sys_msg_show(int id);
void party_menu_st_revive_pick(Task *task);
void party_menu_st_heal_confirm(Task *task);
void party_menu_draw_options(void);
void party_menu_st_close(Task *task);
void party_menu_st_revive_confirm(Task *task);
void party_menu_draw_mind_list(void);
void party_menu_draw_money(int item);
void party_menu_draw_confirm(void);
void menu_draw_mind_card(int a, MindRecord *mind, int b);
void menu_draw_ability_list(int a, s16 *abil);
int gd_hp_max(void);
void gd_money_add(int n);
int *pdGetPeripheralInfo(int port);
void pad_read_port(int port);
PadInfo *pdGetPeripheral(int port);
int abs(int n);
void menu_draw_scaled_box(M3Rect *rect, int style, u32 color, float alpha);
void sysmenu_draw_options(int item);
void sysmenu_draw_help_bar(void);
void sysmenu_st_debug_colors(Task *task);
void sysmenu_st_reset_prompt(Task *task);
extern char D_8C07A010[];

Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);
void task_kill(Task *task);
void *memset(void *p, int c, unsigned long n);
int script_get_ctx_param(void);
int tex_slot_load_afs(int a, int file, int slot);
void tex_slot_free(int slot);
void sprite_anim_loop_update(Task *task);
void map_destroy(Task *task);
void map_st_open(Task *task);
void map_st_main(Task *task);
int file_load_done(int handle);

typedef struct SprQuad {
    float x0, y0, x1, y1;
    float u0, v0, u1, v1;
} SprQuad;

void draw_sprite_uv_c(SprQuad *q, int tex, float z, int attr);

Task *map_create(int *done)
{
    Task *task;

    task = task_create(0, sizeof(M3Work), map_st_open, map_destroy, 9, 0, 3, 0);
    if (task == 0) {
        return 0;
    }
    task->user_ptr = done;
    *done = 0;
    B_8C2EF540 = task->work;
    memset(B_8C2EF540, 0, sizeof(M3Work));
    B_8C2EF540->load = tex_slot_load_afs(7, D_8C07A010[script_get_ctx_param()], 32);
    B_8C2EF540->cursor = task_create(4, 0, sprite_anim_loop_update, 0, 1, 19, 3, 0);
    B_8C2EF540->uv.u0 = B_8C2EF540->uv.v0 = 0.0f;
    B_8C2EF540->uv.u1 = 1.0f;
    B_8C2EF540->uv.v1 = 0.75f;
    return task;
}

void map_destroy(Task *task)
{
    int i;

    if (task->user_ptr) {
        *(int *)task->user_ptr = 1;
    }
    task_kill(B_8C2EF540->cursor);
    tex_slot_free(32);
}
void map_draw(void)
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

        pos = script_get_map_cursor_pos();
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
void map_draw_zoom_quad(void)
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

void map_st_open(Task *task)
{
    if (file_load_done(B_8C2EF540->load) != 1) {
        return;
    }
    if (B_8C2EF540->zoom < 1.0f) {
        B_8C2EF540->zoom += 0.125f;
    }
    if (B_8C2EF540->zoom >= 1.0f) {
        B_8C2EF540->zoom = 1.0f;
        task->update = map_st_main;
    }
    map_draw_zoom_quad();
}

void map_st_close(Task *task)
{
    if (B_8C2EF540->zoom > 0.0f) {
        B_8C2EF540->zoom -= 0.2f;
    }
    if (B_8C2EF540->zoom <= 0.0f) {
        B_8C2EF540->zoom = 0.0f;
        task_kill(task);
    }
    map_draw_zoom_quad();
}
void map_st_main(Task *task)
{
    int box;

    if (file_load_done(B_8C2EF540->load) == 1) {
        /* empty then-branch (code removed?): the ROM has bf return; bra body */
    } else {
        return;
    }
    map_draw();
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
            if (g_pad_work.cur->held & 0x10000) {
                step *= 2.0f;
            }
            if (g_pad_work.cur->held & 0x40) {
                B_8C2EF540->uv_to.u0 -= step;
            }
            if (g_pad_work.cur->held & 0x80) {
                B_8C2EF540->uv_to.u0 += step;
            }
            if (g_pad_work.cur->held & 0x10) {
                B_8C2EF540->uv_to.v0 -= step;
            }
            if (g_pad_work.cur->held & 0x20) {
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
        if (g_pad_work.cur->pressed & 4) {
            se_play(0x81);
            if (B_8C2EF540->zoom == 1.0f) {
                M3Pos pos;
                float lim;

                B_8C2EF540->speed = 0.125f;
                pos = *script_get_map_cursor_pos();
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
        } else if (g_pad_work.cur->pressed & 2) {
            if (B_8C2EF540->zoom == 1.0f) {
                task->update = map_st_close;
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

    if (battle_check_levelup(B_8C2EDFC4, g_alua_level, stats) == 0) {
        *done = 1;
        return 0;
    }
    tex_slot_free(32);
    task = task_create(0, sizeof(LvWork), levelup_st_load, levelup_destroy, 1, 32, 3, 0);
    if (task == 0) {
        return 0;
    }
    task->user_ptr = done;
    work = task->work;
    *done = 0;
    work->load = tex_slot_load_afs(8, 13, 32);
    file_load_set_packed(work->load, 1);
    bgm_volume_fade(2, 0, 500);
    return task;
}

void levelup_destroy(Task *task)
{
    int i;

    if (task->user_ptr) {
        *(int *)task->user_ptr = 1;
    }
    tex_slot_free(32);
}

void levelup_st_load(Task *task)
{
    SpriteObj *obj;
    LvWork *work;

    work = task->work;
    if (file_load_done(work->load) == 1) {
        task->update = levelup_st_fade_in;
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
void levelup_st_fade_in(Task *task)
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
        task->update = levelup_st_apply;
        bgm_play(21, 2);
    }
}
void levelup_st_apply(Task *task)
{
    LvWork *work;
    LvText desc;
    int i;
    short stats[10];
    int v[4];

    work = task->work;
    battle_check_levelup(B_8C2EDFC4, g_alua_level, stats);
    g_alua_level++;
    gd_clamp_player_stat_deltas(stats);
    gd_add_player_stats(stats);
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
        work->text[i] = levelup_stat_popup_create(&desc);
    }
    work->f14 = desc.f6c;
    task->update = levelup_st_wait;
}
void levelup_st_fade_out(Task *task)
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

void levelup_st_wait(Task *task)
{
    LvWork *work;
    SpriteObj *obj;
    int i;
    short stats[8];

    work = task->work;
    obj = task->obj;
    ((SpriteObj *)task->obj)->show = 1;
    if (work->f14 == 0) {
        if (g_pad_work.cur->pressed & 6) {
            for (i = 0; i < 4; i++) {
                if (work->text[i]) {
                    work->text[i]->user_int = 2;
                }
            }
            if (battle_check_levelup(B_8C2EDFC4, g_alua_level, stats)) {
                task->update = levelup_st_apply;
            } else {
                bgm_volume_fade(2, 0, 200);
                task->update = levelup_st_fade_out;
            }
        }
    } else {
        work->f14--;
    }
}















