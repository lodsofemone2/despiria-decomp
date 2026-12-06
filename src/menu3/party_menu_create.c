/* party_menu_create.c -- translation unit party_menu_create (menu3), 0x8C063D0C-0x8C064C24, 15 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */
/* link: islands */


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













/* Heads its own file (NEAR 10 after its predecessor sysmenu_st_reset_prompt, entry registers). */
Task *party_menu_create(int *done)
{
    Task *task;
    int i;

    task = task_create(0, sizeof(PtWork), party_menu_st_top, 0, 9, 0, 3, 0);
    task->user_ptr = done;
    B_8C2EF54C = task->work;
    memset(B_8C2EF54C, 0, sizeof(PtWork));
    *done = 0;
    party_menu_change_state(task, party_menu_st_top);
    dennou_slide_set(0.0f, 0.125f);
    B_8C2EF54C->f48 = 0.0f;
    B_8C2EF54C->f4c = 0.125f;
    menu_panels_init_slide();
    return task;
}

void party_menu_st_close(Task *task)
{
    int i;

    objdraw_panorama_set_color(-1);
    task_kill(task);
    if (task->user_ptr) {
        *(int *)task->user_ptr = 1;
    }
}
void menu3_063df0(void)
{
}

void party_menu_change_state(Task *task, TaskFunc next)
{
    B_8C2EF54C->prev = task->update;
    B_8C2EF54C->next = next;
    task->update = party_menu_st_transition;
    dennou_slide_set(1.0f, -0.2f);
}

/* the diff in TU context is only the stubbed pad_suspend (same file, so bsr while it is a stub;
 * the original is out of bsr range and uses jsr). */
void party_menu_st_transition(Task *task)
{
    float f;

    pad_suspend();
    if (dennou_slide_get_speed() < 0.0f) {
        f = dennou_slide_step();
        if (B_8C2EF54C->prev) {
            B_8C2EF54C->prev(task);
        }
        if (f <= 0.0f) {
            dennou_slide_set(0.0f, 0.125f);
        }
    } else {
        if (B_8C2EF54C->next) {
            B_8C2EF54C->next(task);
        }
        if (dennou_slide_step() >= 1.0f) {
            dennou_slide_set(1.0f, 0.0f);
            task->update = B_8C2EF54C->next;
        }
    }
}
int party_menu_revive_cost(int id)
{
    int v;

    v = mind_get_rank(id);
    v = (v + 1) * 7500 * (float)g_alua_level / 99.0f;
    return ((v - 1) / 100 + 1) * 100;
}

int party_menu_heal_cost(void)
{
    int v;

    v = g_alua_level * 300;
    if (v > 15000) {
        v = 15000;
    }
    return v;
}
void party_menu_draw_confirm(void)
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
        val = party_menu_heal_cost();
        i = 0;
    } else {
        i = B_8C2EF54C->ent[B_8C2EF54C->sel[1]].id;
        val = party_menu_revive_cost(g_minds[i].id);
        i = 1;
    }
    format_sjis_int(buf, val, 7);
    strcat(buf, D_8C08B9B8[0]);
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.flags = 1;
    desc.color = -1;
    desc.x = text_center_x24(D_8C08B9B0[i], w) + x;
    print_text_desc(D_8C08B9B0[i], &desc);
    desc.y += 24.0f;
    desc.x = text_center_x24(buf, w) + x;
    print_text_desc(buf, &desc);
    desc.y += 24.0f;
    desc.x = text_center_x24(D_8C08B9BC[0], w) + x;
    print_text_desc(D_8C08B9BC[0], &desc);
    desc.y += 24.0f;
    draw_ascii_string(D_8C07A1A0, 272, desc.y, z, -1);
    cur = B_8C2EF54C->sel[2];
    menu_draw_cursor_bar_z(cur * 56 + 272, desc.y, z - 1, 48, 24);
    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = x + w;
    rect.y1 = y + h;
    menu_draw_framed_rect_z(&rect, z - 2, 1, 0xC0020202);
}
/* The rect is filled by one comma expression (map pass 3; four statements were NEAR). */
void party_menu_draw_options(void)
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
    f = dennou_slide_get();
    rect.x0 = x - b, rect.y0 = y - b, rect.x1 = b * 2 + w, rect.y1 = b * 2 + h;
    menu_draw_scaled_box(&rect, style, 0xC0020202, f);
    if (f != 1.0f) {
        return;
    }
    menu_draw_cursor_bar_z(x, B_8C2EF54C->sel[0] * 24 + y, z - 2, 144, 24);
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
void party_menu_draw_mind_list(void)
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
    f = dennou_slide_get();
    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = w;
    rect.y1 = (n + 1) * 24;
    menu_draw_scaled_box(&rect, 1, 0xC0020202, f);
    if (n == 0 || f != 1.0f) {
        return;
    }
    x += 12;
    y += 12;
    menu_draw_cursor_bar_z(x, y + B_8C2EF54C->sel[1] * 24, z - 1, 168, 24);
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
        print_text_desc(mind_get_name(g_minds[id].id), &desc);
    }
}
/* The rect is filled by one comma expression (map pass 3; four statements were NEAR). */
void party_menu_draw_money(int item)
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
    rect.x0 = x, rect.y0 = y, rect.x1 = x + w, rect.y1 = y + 24;
    menu_draw_framed_rect_z(&rect, z - 2, 1, 0xC0020202);
    desc.x = x + 8;
    desc.y = y;
    desc.z = z;
    desc.flags = 1;
    desc.color = -1;
    sprintf(buf, D_8C07A1A8, g_money);
    draw_ascii_string_desc(buf, &desc);
}

void party_menu_st_top(Task *task)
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
        objdraw_panorama_set_color(v << 16 | v << 8 | v | 0xFF000000);
    }
    menu_cursor_move(&B_8C2EF54C->sel[0], 3, 0, 1);
    cost = party_menu_heal_cost();
    party_menu_draw_options();
    if (g_pad_work.cur->pressed & 4) {
        switch (B_8C2EF54C->sel[0]) {
        case 0:
            if (gd_is_party_full_health() == 1) {
                sys_msg_show(27);
                se_play(0x83);
                return;
            }
            if (g_money < cost) {
                sys_msg_show(22);
                se_play(0x83);
                return;
            }
            task->update = party_menu_st_heal_confirm;
            se_play(0x81);
            break;
        case 1:
            if (gd_roster_dead_count()) {
                party_menu_change_state(task, party_menu_st_revive_pick);
                se_play(0x81);
            } else {
                sys_msg_show(26);
                se_play(0x83);
            }
            break;
        }
    } else if (g_pad_work.cur->pressed & 2) {
        party_menu_change_state(task, party_menu_st_close);
        B_8C2EF54C->f4c = -0.2f;
        se_play(0x82);
    }
}
/* The pool dump after `mov.w #0x81,r4` lands where the ROM has it only with the roster test as
 * two nested ifs (`id >= 0 && dead == 1` dumps it 3 instructions late: the nesting counts toward
 * SHC's pool-distance budget). */
void party_menu_st_revive_pick(Task *task)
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
    for (i = 0; i < menu_b_8C2EDFB0.mem_size; i++) {
        id = menu_b_8C2EDFB0.roster[i];
        if (id >= 0) {
            if (g_minds[id].dead == 1) {
                B_8C2EF54C->ent[n++].id = id;
            }
        }
    }
    B_8C2EF54C->ent[n].id = -1;
    menu_cursor_move(&B_8C2EF54C->sel[1], 3, 0, n - 1);
    sel = B_8C2EF54C->ent[B_8C2EF54C->sel[1]].id;
    party_menu_draw_mind_list();
    mind = &g_minds[sel];
    abil = mind->abilities;
    menu_draw_mind_card(16, mind, 0);
    menu_draw_ability_list(15, abil);
    if (g_pad_work.cur->pressed & 4) {
        se_play(0x81);
        task->update = party_menu_st_revive_confirm;
    } else if (g_pad_work.cur->pressed & 2) {
        party_menu_change_state(task, party_menu_st_top);
        se_play(0x82);
    }
}

/* `id >= 0` and the `dead` test as nested ifs (one `&&` chain rotates r1/r3 and reuses #62). */
void party_menu_st_heal_confirm(Task *task)
{
    int cost;
    int r;
    int pad;
    int i;
    int id;

    menu_cursor_move(&B_8C2EF54C->sel[2], 4, 0, 1);
    party_menu_draw_options();
    party_menu_draw_confirm();
    party_menu_draw_money(0);
    cost = party_menu_heal_cost();
    r = menu_poll_yesno(B_8C2EF54C->sel[2]);
    switch (r) {
    case 1:
        menu_b_8C2EDFB0.exp = gd_hp_max();
        menu_b_8C2EDFB0.flags = 0;
        for (i = 0; i < menu_b_8C2EDFB0.mem_size; i++) {
            id = menu_b_8C2EDFB0.roster[i];
            if (id >= 0) {
                if (g_minds[id].dead == 0) {
                    g_minds[id].hp = g_minds[id].hp_max;
                    g_minds[id].mp = g_minds[id].mp_max;
                }
            }
        }
        gd_money_add(-cost);
        se_play(0xAA);
        task->update = party_menu_st_top;
        break;
    case 2:
        se_play(0x82);
        task->update = party_menu_st_top;
    }
}
void party_menu_st_revive_confirm(Task *task)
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
    menu_cursor_move(&B_8C2EF54C->sel[2], 4, 0, 1);
    party_menu_draw_confirm();
    party_menu_draw_money(0);
    party_menu_draw_mind_list();
    sel = B_8C2EF54C->ent[B_8C2EF54C->sel[1]].id;
    mind = &g_minds[sel];
    abil = mind->abilities;
    menu_draw_mind_card(16, mind, 0);
    menu_draw_ability_list(15, abil);
    sel = B_8C2EF54C->ent[B_8C2EF54C->sel[1]].id;
    cost = party_menu_revive_cost(g_minds[sel].id);
    r = menu_poll_yesno(B_8C2EF54C->sel[2]);
    switch (r) {
    case 1:
        if (g_money < cost) {
            sys_msg_show(22);
            task->update = party_menu_st_revive_pick;
            se_play(0x83);
            return;
        }
        g_minds[sel].dead = 0;
        g_minds[sel].hp = g_minds[sel].hp_max;
        g_minds[sel].mp = g_minds[sel].mp_max;
        gd_money_add(-cost);
        se_play(0xAA);
        if (gd_roster_dead_count() == 0) {
            party_menu_change_state(task, party_menu_st_top);
        } else {
            task->update = party_menu_st_revive_pick;
        }
        break;
    case 2:
        se_play(0x82);
        task->update = party_menu_st_revive_pick;
    }
}



