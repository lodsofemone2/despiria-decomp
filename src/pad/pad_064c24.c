/* pad_064c24.c -- translation unit pad_064c24 (pad), 0x8C064C24-0x8C065208, 6 functions.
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
    void *f30;                   /* 0x30: PDS_PERIPHERAL.info */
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



















void pad_init(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        g_pad_work.state[i].flags = 2;
        g_pad_work.state[i].held = 0;
        g_pad_work.state[i].f_008 = 0;
        g_pad_work.state[i].pressed = 0;
        g_pad_work.state[i].f_010 = 0;
        g_pad_work.state[i].repeat = 0;
        g_pad_work.state[i].f_018 = 0;
        g_pad_work.state[i].f_01A = 0;
        g_pad_work.state[i].f_01C = 0;
        g_pad_work.state[i].f_01E = 0;
        g_pad_work.state[i].f_020 = 0;
        g_pad_work.state[i].f_022 = 0;
        g_pad_work.state[i].f_024 = 0;
        g_pad_work.state[i].f_026 = 0;
        g_pad_work.state[i].f_028 = 0;
        g_pad_work.state[i].f_02A = 0;
        g_pad_work.state[i].f_02C = 0;
        g_pad_work.state[i].f_02E = 0;
        g_pad_work.state[i].f_030 = 0;
        g_pad_work.state[i].f_032 = 14;
        g_pad_work.state[i].f_034 = 0;
        g_pad_work.state[i].mask = -1;
        g_pad_work.state[i].f_03C = 0;
        g_pad_work.state[i].f_040 = 0;
        g_pad_work.state[i].f_044 = 0;
    }
    g_pad_work.cur = g_pad_work.state;
    g_pad_work.port_init = -1;
}

void pad_read(void)
{
    unsigned int i;
    int init;
    int *info;

    init = g_pad_work.port_init;
    if (init < 0) {
        for (i = 0; i < 2; i++) {
            info = pdGetPeripheralInfo(D_8C08B9C8[i]);
            if (*info == 1) {
                g_pad_work.port_init = i;
                g_pad_work.cur = &g_pad_work.state[i];
                break;
            }
        }
    }
    g_pad_work.port_init = 0;
    g_pad_work.cur = g_pad_work.state;
    for (i = 0; i < 2; i++) {
        pad_read_port(i);
    }
}
void pad_064ec0(void)
{
}

int pad_is_connected(int port)
{
    if (g_pad_work.state[port].f_044 == 0) {
        return 0;
    }
    if (*(int *)g_pad_work.state[port].f_044 != 1) {
        return 0;
    }
    return 1;
}

void pad_suspend(void)
{
    PadState *p;

    p = g_pad_work.cur;
    if (p->flags & 4) {
        return;
    }
    p->saved.held = p->held;
    p->saved.f_008 = p->f_008;
    p->saved.pressed = p->pressed;
    p->saved.f_010 = p->f_010;
    p->saved.repeat = p->repeat;
    p->flags |= 4;
    p->held = 0;
    p->f_008 = 0;
    p->pressed = 0;
    p->f_010 = 0;
    p->repeat = 0;
}
/* saved: named fields (PadSaved) as the ROM stores them, not a u32[5] array: with the array our
 * SHC computes p + 72 first; the ROM's named-field form (proposals/tu/menu3-batch2.md). */
void pad_read_port(int port)
{
    int pad;
    PadInfo *info;
    PadState *p;
    u32 mask;
    u32 rep;

    p = &g_pad_work.state[port];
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
        p->held = p->saved.held;
        p->f_008 = p->saved.f_008;
        p->pressed = p->saved.pressed;
        p->f_010 = p->saved.f_010;
        p->repeat = p->saved.repeat;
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
        } else if (p->f_030 > p->f_032) {
            rep = p->f_040;
            p->f_034 = 1;
        }
    } else {
        p->f_030 = 0;
    }
    rep |= p->pressed;
    p->repeat = mask & rep;
}
