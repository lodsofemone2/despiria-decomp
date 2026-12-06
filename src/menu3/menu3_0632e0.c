/* menu3_0632e0.c -- translation unit menu3_0632e0 (menu3), 0x8C0632E0-0x8C063D0C, 11 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */
/* link: all */


#include "types.h"
#include "globals.h"
#include "task.h"
#include "gvars.h"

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
extern u8 B_8C2EDF90;            /* = menu_b_8C2EDF90 (gvars.h LineColors), read as bytes */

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








/* Heads its own file (NEAR 16 after its predecessor levelup_st_wait, entry registers). */
Task *sysmenu_create(int *done)
{
    Task *task;
    int i;

    task = task_create(0, sizeof(PmWork), sysmenu_st_init, sysmenu_destroy, 1, 32, 3, 0);
    if (task == 0) {
        return 0;
    }
    task->user_ptr = done;
    B_8C2EF548 = task->work;
    memset(B_8C2EF548, 0, sizeof(PmWork));
    dennou_slide_set(1.0f, 0.0f);
    *done = 0;
    return task;
}

void sysmenu_st_init(Task *task)
{
    task->update = sysmenu_st_main;
}

void sysmenu_destroy(Task *task)
{
    int i;

    tex_slot_free(31);
    if (task->user_ptr) {
        *(int *)task->user_ptr = 1;
    }
}

void sysmenu_draw_corner_lines(int item)
{
    menu_draw_corner_lines_ex(item, D_8C08B4E4, 1);
}
void sysmenu_draw_options(int item)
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
    sysmenu_draw_corner_lines(item);
    menu_draw_cursor_bar_z(x, B_8C2EF548->cursor * 24 + y, -40, 216, 24);
}
void sysmenu_draw_help_bar(void)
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

void sysmenu_draw_debug_colors(int item)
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
    menu_draw_cursor_bar(x, y + B_8C2EF548->f04 * 24, 168, 24);
    n = 9;
    base = &B_8C2EDF90;
    for (i = 0; i < n; i++) {
        draw_ascii_string(D_8C08B98C[i], x, i * 24 + y, -20, -1);
        sprintf(buf, D_8C07A078, base[offs[i]]);
        draw_ascii_string(buf, x + 128, i * 24 + y, -20, -1);
    }
    sysmenu_draw_corner_lines(item);
}
void sysmenu_st_main(Task *task)
{
    int n;

    n = 3;
    menu_cursor_move(&B_8C2EF548->cursor, 3, 0, n - 1);
    sysmenu_draw_options(23);
    sysmenu_draw_help_bar();
    menu_draw_screen_dim();
    if (g_pad_work.cur->pressed & 4) {
        switch (B_8C2EF548->cursor) {
        case 4:
            task->update = sysmenu_st_debug_colors;
            break;
        case 0:
            g_options ^= 1;
            break;
        case 1:
            g_options ^= 4;
            break;
        case 2:
            B_8C2EF548->f08 = 2;
            task->update = sysmenu_st_reset_prompt;
            return;
        case 3:
            se_play(0x82);
            task_kill(task);
            return;
        }
        se_play(0x81);
    } else if (g_pad_work.cur->pressed & 10) {
        se_play(0x82);
        task_kill(task);
    }
}
/* The debug colour editor: the menu line colours at 8C2EDF90 byte by byte, as struct members
 * (include/gvars.h LineColors; as nine u8 globals the write-back registers rotate, map pass 3). */
void sysmenu_st_debug_colors(Task *task)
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
    menu_cursor_move(&B_8C2EF548->f04, 3, 0, n - 1);
    k1 = menu_b_8C2EDF90.light.argb.a;
    k2 = menu_b_8C2EDF90.light.argb.r;
    k3 = menu_b_8C2EDF90.light.argb.g;
    k4 = menu_b_8C2EDF90.light.argb.b;
    k5 = menu_b_8C2EDF90.dark.argb.a;
    k6 = menu_b_8C2EDF90.dark.argb.r;
    k7 = menu_b_8C2EDF90.dark.argb.g;
    k8 = menu_b_8C2EDF90.dark.argb.b;
    k0 = menu_b_8C2EDF90.mode;
    switch (B_8C2EF548->f04) {
    case 0:
        menu_cursor_move(&k0, 5, 0, 2);
        break;
    case 1:
        menu_cursor_move_held(&k1, 5, 0, 255);
        break;
    case 2:
        menu_cursor_move_held(&k2, 5, 0, 255);
        break;
    case 3:
        menu_cursor_move_held(&k3, 5, 0, 255);
        break;
    case 4:
        menu_cursor_move_held(&k4, 5, 0, 255);
        break;
    case 5:
        menu_cursor_move_held(&k5, 5, 0, 255);
        break;
    case 6:
        menu_cursor_move_held(&k6, 5, 0, 255);
        break;
    case 7:
        menu_cursor_move_held(&k7, 5, 0, 255);
        break;
    case 8:
        menu_cursor_move_held(&k8, 5, 0, 255);
        break;
    }
    menu_b_8C2EDF90.light.argb.a = k1;
    menu_b_8C2EDF90.light.argb.r = k2;
    menu_b_8C2EDF90.light.argb.g = k3;
    menu_b_8C2EDF90.light.argb.b = k4;
    menu_b_8C2EDF90.dark.argb.a = k5;
    menu_b_8C2EDF90.dark.argb.r = k6;
    menu_b_8C2EDF90.dark.argb.g = k7;
    menu_b_8C2EDF90.dark.argb.b = k8;
    menu_b_8C2EDF90.mode = k0;
    menu_draw_screen_dim();
    sysmenu_draw_debug_colors(24);
    if (g_pad_work.cur->pressed & 2) {
        se_play(0x82);
        task->update = sysmenu_st_main;
    }
}
/* The rect is filled by one comma expression (map pass 3; four statements were NEAR). */
void sysmenu_draw_reset_prompt(int item)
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
    rect.x0 = x, rect.y0 = y, rect.x1 = x + w, rect.y1 = y + h;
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
    menu_draw_cursor_bar_z(desc.x + sel * 56, desc.y, z - 1, 48, 24);
}

void sysmenu_st_reset_prompt(Task *task)
{
    int r;

    sysmenu_draw_options(23);
    sysmenu_draw_help_bar();
    menu_cursor_move(&B_8C2EF548->f08, 4, 0, 1);
    sysmenu_draw_reset_prompt(38);
    menu_draw_screen_dim();
    r = menu_poll_yesno(B_8C2EF548->f08);
    switch (r) {
    case 1:
        g_soft_reset = 1;
        break;
    case 2:
        se_play(0x82);
        task->update = sysmenu_st_main;
    }
}









