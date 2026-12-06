/* dennou_create.c -- translation unit dennou_create (dennou), 0x8C057DC0-0x8C05E880, 87 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */
/* link: all */

#include "types.h"
#include "task.h"
#include "pad.h"

typedef struct TextDesc {
    float x, y, z;
    int flags;               /* 0x0C */
    int color;               /* 0x10 */
} TextDesc;

/* text descriptor with a scale (print_text_wrapped_desc) */
typedef struct TextDescS {
    float x, y, z;
    int flags;               /* 0x0C */
    int color;               /* 0x10 */
    float scale;             /* 0x14 */
} TextDescS;

/* sort entry used by the Mind lists: id + sort key */
typedef struct MindSort {
    int id;
    float key;
} MindSort;

/* dennou work: 12 bytes, pointer at 8C2EF520 */
typedef struct DennouWork {
    int tex;                 /* 0x00: texture load mask */
    Task *task;              /* 0x04: current effect task */
    int f_08;
} DennouWork;

/* effect object hung on Task.obj by the field_047xxx effects */
typedef struct DennouFx {
    char pad00[0x40];
    float sx, sy, sz;        /* 0x40 */
    float f_4C;              /* 0x4C */
    char pad50[0x5C - 0x50];
    int busy;                /* 0x5C */
    int f_60;                /* 0x60 */
} DennouFx;

/* menu work: 0xBF0 bytes, task work of menu_create; pointer at 8C2EF524 */
typedef struct MenuSlot {
    int id;
    float num;
} MenuSlot;

/* item data record: 80 bytes, table at *g_itemdata (144 items) */
typedef struct ItemData {
    short id;                /* 0x00 */
    short f_02[9];
    short type;              /* 0x14: kind 0..20 */
    short f_16[19];
    unsigned short flags;    /* 0x3C */
    short f_3E[8];
    short f_4E;              /* 0x4E */
} ItemData;

extern ItemData *g_itemdata;

typedef struct MenuWork {
    MenuSlot items[280];     /* 0x000: item list (id, count) */
    MindSort use[68];        /* 0x8C0: (mind, amount) */
    int cursor[18];          /* 0xAE0: per-panel cursor */
    int scroll[18];          /* 0xB28: per-panel scroll */
    int f_B70[18];           /* 0xB70 */
    int state;               /* 0xBB8 */
    Task *model;             /* 0xBBC: preview model task */
    int f_BC0;
    int f_BC4;
    int f_BC8;
    int f_BCC;
    int f_BD0;
    int f_BD4;
    int f_BD8;
    int f_BDC;
    short f_BE0;
    short f_BE2;
    TaskFunc cur_fn;         /* 0xBE4 */
    TaskFunc next_fn;        /* 0xBE8 */
    Task *fx;                /* 0xBEC */
} MenuWork;

/* B_8C17AAD8: field effect state */
typedef struct FieldFxState {
    int f_00, f_04, f_08;
    int f_0C;
} FieldFxState;

/* menu panel layout: 16 bytes, table at 8C08B4E4 (52 entries) */
typedef struct MenuPanel {
    short x, y;              /* 0x00: final position */
    short w, h;              /* 0x04 */
    short x0, y0;            /* 0x08: slide-in start */
    int corner;              /* 0x0C: frame corner style 0..3 */
} MenuPanel;

typedef struct MRect {
    int x0, y0, x1, y1;
} MRect;

/* textured quad for draw_sprite_uv_c */
typedef struct SpriteUV {
    float x0, y0, x1, y1;
    float u0, v0, u1, v1;
} SpriteUV;

/* VMU file info (buGetFileInfo): 20 bytes */
typedef struct VmuFileInfo {
    int f_00;
    unsigned short blocks;   /* 0x04 */
    short f_06;
    char f_08[12];
} VmuFileInfo;

typedef struct MBox {
    int x, y, w, h;
} MBox;

/* gauge layout table at 8C08B828: 16 bytes per entry */
typedef struct GaugeDef {
    int f_00, f_04, f_08, f_0C;
} GaugeDef;

/* draw_gauge request, 0x28 bytes */
typedef struct GaugeDesc {
    int x, y, z;             /* 0x00 */
    int f_0C;
    int f_10;
    float val;               /* 0x14 */
    int f_18;
    int color;               /* 0x1C */
    int bg;                  /* 0x20 */
    int f_24;
} GaugeDesc;

/* owned Mind record: 0x3E bytes, 66 at 8C2EE086 (gamedata.h MindRecord, but rank is signed char) */
typedef struct Mind {
    short id;                /* 0x00 */
    short atk;               /* 0x02 */
    short def;               /* 0x04 */
    short spd;               /* 0x06 */
    short hp_max;            /* 0x08 */
    short hp;                /* 0x0A */
    short mp_max;            /* 0x0C */
    short mp;                /* 0x0E */
    short resist[2];         /* 0x10 */
    short abilities[5];      /* 0x14 */
    short genes[12];         /* 0x1E */
    short m46;               /* 0x36 */
    short element;           /* 0x38 */
    short dead;              /* 0x3A */
    char rank;               /* 0x3C */
    char pad3D;
} Mind;

/* Mind species data (menu_draw_mind_base_card): short fields */
typedef struct MindDef {
    short id;                /* 0x00 */
    short f_02[9];
    short atk;               /* 0x14 */
    short def;               /* 0x16 */
    short spd;               /* 0x18 */
    short f_1A;              /* 0x1A */
    short f_1C;              /* 0x1C */
    short f_1E[21];
    short element;           /* 0x48 */
} MindDef;


extern Mind g_minds[66];
/* player status at 8C2EDFB0 */
typedef struct PlayerStatus {
    int flags;               /* 0x00: 0x200 = ... */
    short lv;                /* 0x04 */
    short hp;                /* 0x06 */
    short f_08;
    short f_0A;
    short f_0C;
    short exp;               /* 0x0E */
    int f_10;
    int f_14;                /* 0x14 */
    int f_18;                /* 0x18 */
    short equip[4];          /* 0x1C */
    char pad24[0x2E - 0x24];
    unsigned short mem_size; /* 0x2E 8C2EDFDE g_memory_size */
    short roster[6];         /* 0x30 8C2EDFE0 g_memory_roster */
    short field_minds[2];    /* 0x3C 8C2EDFEC g_field_minds */
    char pad40[0xD6 - 0x40];
    Mind minds[66];          /* 0xD6 8C2EE086 g_minds */
} PlayerStatus;

typedef struct StatPair {
    short f_00;
    short a;                 /* 0x02 */
    short b;                 /* 0x04 */
    short f_06[5];
} StatPair;

extern PlayerStatus menu_b_8C2EDFB0;
extern char *D_8C08B494[];
extern char D_8C0798A4[], D_8C0798B4[], D_8C0798BC[], D_8C0798C4[], D_8C0798C8[], D_8C0798D8[];
extern char D_8C079920[], D_8C079928[], D_8C079948[], D_8C079950[], D_8C079958[], D_8C079960[];
extern char D_8C079970[], D_8C079978[];
extern char D_8C0798E8[], D_8C0798F8[], D_8C079900[], D_8C079908[], D_8C07990C[], D_8C079914[];
extern char *D_8C08B4C4[];
extern char *D_8C08B868[];
extern int B_8C2EF530;          /* model load handle */
extern int D_8C08B890[];       /* item kind per category */     /* item category names */
extern char *D_8C08B480[];
extern GaugeDef D_8C08B828[];
/* menu line colours at 8C2EDF90 (reloaded per access: struct members) */
typedef struct MenuLineColors {
    int light;               /* 8C2EDF90 */
    int dark;                /* 8C2EDF94 */
} MenuLineColors;
extern MenuLineColors menu_b_8C2EDF90;
extern int g_play_time;
extern MenuPanel menu_d_8C08B4E4[];
extern MenuWork *g_menu_work;
/* pad globals: g_pad is the first member of a struct (address reloaded per access) */
typedef struct PadGlobals {
    PadState *cur;           /* 0x00 8C2EF608 g_pad */
    int port_init;           /* 0x04 */
} PadGlobals;
extern PadGlobals B_8C2EF608;
extern FieldFxState B_8C17AAD8[];
extern char *_nj_texture_buffer_st;
extern char D_8C08D510[];

extern DennouWork *dennou_b_8C2EF520;
extern char D_8C079898[];
extern float g_dennou_slide;
extern float g_dennou_slide_speed;

Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);
void task_kill(Task *task);
int sys_get_boot_flags(void);
void title_create(void);
void *memset(void *p, int c, unsigned int n);
int tex_slot_load_afs(int a, int b, int slot);
void file_load_set_packed(int id, int b);
void tex_slot_free(int slot);
int file_load_done(int id);
void field_fx_splash_fade_start(Task *t, int a, int b, int c);
void field_fx_splash_fade_noskip(Task *t, int a, int b, int c);
void field_fx_movie_wait_start(Task *t, int a, int b);
void movie_play_afs(int a, int b, int c, char *name);
void movie_set_loop(int a, int b);
void movie_set_video_sw(int a, int b);
void movie_set_no_skip(int a, int b);
void dennou_destroy(Task *task);
void dennou_update(Task *task);
void dennou_slide_set(float slide, float speed);
void draw_rect_4color(MRect *rect, float z, int c0, int c1, int c2, int c3);
void menu_panel_lerp_pos(MenuPanel *p, int *x, int *y, float t);
void bgm_pause(int ch, int b);
void bgm_play(int no, int ch);
void bgm_set_volume(int ch, int vol);
void menu_panels_init_slide(void);
void print_number(int code, int x, int y, int digits, int color);
void se_play(int id);
Task *model_create(float scale, int a, Vec3f pos);
void model_slot_free(int slot);
void menu_draw_release_effect(int item, int id);
void menu_draw_slot_ability_cards(int item, int idx);
void menu_draw_slot_name_panel(int item, int idx);
int buFindFirstFile(int drive, char *name);
int buFindNextFile(int drive, char *name);
int buGetFileInfo(int drive, char *name, VmuFileInfo *info);
void njPrint(int loc, const char *fmt, ...);
void database_create(s32 *result);
int menu_get_selected_mind(void);
void menu_draw_field_minds(int item);
void menu_draw_memory_list(int item);
void menu_draw_mind_caption(int item);
void menu_draw_mind_card(int item, Mind *mind, int flags);
void menu_draw_ability_list(int item, short *list);
int gd_field_pair_first_free(void);
int model_slot_load0(int id, int b);
void menu_st_mind_detail(Task *task);
int gd_equip_toggle(int id);
int item_type_se(int id);
void menu_draw_equip_list(int item);
void menu_draw_equipped_slots(int item);
void menu_draw_equip_specs(int item);
void menu_draw_equip_preview(int item);
void menu_apply_item_effect(int item, int mind);
void gd_unit_add_hp(int id, int amt);
int gd_unit_is_hp_full(int id);
void gd_mind_add_mp(int id, int amt);
int gd_mind_is_mp_full(int id);
void gd_item_consume(int item);
void menu_cursor_step_back(int *a, int *b);
int party_get_member(MenuSlot *list, int kind);
int menu_build_item_targets(MindSort *list, int item);
void menu_st_item_target(Task *task);
void menu_st_top(Task *task);
void menu_load_preview_tex(int *tex, int *cur, int id, int kind);
void menu_draw_item_desc(int item);
void menu_draw_item_list(int item, int active);
void menu_draw_item_picture(int item, int id);
void menu_draw_item_targets(int item, int active);
int menu_item_has_target(int item);
int menu_scroll_cursor_move(int *top, int *cur, unsigned int incmask, unsigned int decmask, int tmin, int tmax, int cmin, int cmax);
void draw_dialog_box(int a, int b);
void sys_msg_show(int id);
int gd_mind_owned_count(void);
void map_create(s32 *result);
void menu_change_state(Task *task, TaskFunc next);
void menu_st_close(Task *task);
void menu_st_items(Task *task);
void menu_st_equip(Task *task);
void menu_st_minds(Task *task);
void menu_st_map_wait(Task *task);
void menu_st_database_wait(Task *task);
void menu_draw_top_commands(int item);
void menu_status_page(int item);
void menu_draw_roster_panel(int item);
void menu_draw_playtime_panel(int item);
int menu_cursor_move(int *val, int flags, int min, int max);
void menu_reset_cursor_slot(int i);
void pad_suspend(void);
float dennou_slide_get_speed(void);
float dennou_slide_step(void);
char *mind_get_release_desc(int id);
void menu_draw_ability_cards(int item, Mind *mind);
char *ability_get_desc(int id);
short ability_get_scope(int id);
short ability_get_mp_cost(int id);
void print_text_wrapped_desc(char *text, TextDescS *desc, int lines);
void gd_equip_preview_set(char *a, int item);
void stat7_clamp(short *v);
void menu_draw_stat_diff(int a, int x, int y, int oldv, int newv);
void draw_ascii_char1(int ch, int x, int y, int z, int color);
int tex_slot_ready(int slot);
char *item_get_desc(int id);
void print_text_wrapped0(char *text, int x, int y, int flags, int color, int lines);
int battle_target_scope_text(int scope, char *buf);
void print_text_ex(char *text, int x, int y, int z, int flags, int n);
int item_get_scope(int item);
int item_get_power(int item);
int item_get_effect_kind(int item);
int gd_mind_needs_hp_heal(int id);
int gd_mind_needs_mp_heal(int id);
int gd_mind_is_dead(int id);
void draw_sprite_rect(MRect *rect, float z, int color);
int gd_mind_get_dead(int id);
float gd_mind_hp_ratio(int id);
float gd_mind_mp_ratio(int id);
void draw_string_small(char *text, TextDesc *desc);
int battle_ability_tab_color(int id);
char *ability_get_name(int id);
void menu_draw_color_swatch(float x, float y, float z, int color);
int gd_found_test(int id);
int mind_get_rank(int id);
char *gene_get_name(int element);
int gd_mind_overall_grade(Mind *mind);
void draw_sprite_uv_c(SpriteUV *uv, int id, float z, int color);
void draw_hgradient(MRect *rect, float z, int c0, int c1);
void menu_draw_mp_gauge(float x, float y, float z, float val, int idx);
void menu_draw_framed_quad(int x, int y, int w, int h, int style, int c0, int c1, int c2, int c3);
void menu_draw_cursor_bar(int x, int y, int w, int h);
void print_text_c(char *text, int x, int y, int flags, int color);
int text_center_x24(char *text, int w);
float dennou_slide_get(void);
char *mind_get_name(int id);
int gd_field_pair_find_slot(int id);
void text_render_desc(char *text, TextDesc *desc, float scale);
void menu_draw_framed_rect_tint(MRect *rect, float z, int style, int color, int frame);
void gd_player_get_base_stats(char *buf);
void gd_equip_get_all(char *buf);
void gd_equip_stats(char *a, char *b, StatPair *out);
void gd_equip_bonuses(char *a, short *out);
int gd_hp_max(void);
void print_text(char *text, int x, int y, int flags);
void draw_ascii_string_desc(char *text, TextDesc *desc);
void sprite_create_child_a(int a, int b, float x, float y, float z, int color);
char *battle_level_exp_req(int lv);
int strlen(char *s);
char *strcpy(char *d, char *s);
void menu_draw_vp_gauge(float x, float y, float z, float val, int idx);
void draw_line(int x0, int y0, int x1, int y1, float z, int c0, int c1);
void format_playtime(char *buf, int t);
void draw_ascii_string(char *s, int x, int y, int z, int color);
void draw_window_frame_inset(MRect *rect, int style, float z, int color);
void menu_draw_framed_rect(MRect *rect, int style, int color);
void menu_draw_framed_rect_z(MRect *rect, float z, int style, int color);
void menu_draw_scaled_box_z(MBox *box, float z, int style, int color, float scale);
int item_get_type(int id);
int item_get_flags(int id);
void bgm_stop(int ch);
void sort_items(int a, int n, void *list);
void draw_gauge(GaugeDesc *g);
void menu_draw_gauge(float x, float y, float z, float val, int idx, int color);
void menu_draw_cursor_rect(int x, int y, int z, int w, int h);
int menu_cursor_move_ex(int *val, int flags, int min, int max, int mode, int se, int step);
void lzss_init(void *src, int size, void *dst, int work);
void pos_parse(void);
void tex_upload_from_file(char *buf, int type, int slot, int b);
void field_fx_color_fade_update(Task *task);
void field_fx_color_fade_start(Task *task, int a, int color);
void menu_destroy(Task *task);
void menu_st_transition(Task *task);
void menu_st_top(Task *task);

/* from src/menu/menu_draw_top_commands.c */


extern char *D_8C08B480[];

void menu_draw_corner_lines(int item);
void menu_get_panel_pos(int item, int *x, int *y);
void print_text_desc(char *text, TextDesc *desc);
void menu_draw_cursor_bar(int x, int y, int w, int h);
int gd_has_area_map(void);
/* from src/menu/menu_draw_equip_list.c */



extern unsigned int B_8C555CE8;   /* frame counter */
extern char *D_8C08B87C[];
extern char *D_8C08B480[];        /* menu strings */
extern char D_8C0799AC[];         /* "%d"-style count format */

void menu_get_panel_pos(int item, int *x, int *y);
float nj_sin(int angle);
void sprite_create_c(int id, float x, float y, float z);
void print_text_c(char *text, int x, int y, int flags, int color);
void menu_draw_cursor_bar(int x, int y, int w, int h);
void menu_draw_scroll_arrows(int x, int y, int w, int top, int count, int rows);
int menu_item_icon_frame(int id);
int gd_is_item_equipped(int id);
char *item_get_name(int id);
void print_text_desc(char *text, TextDesc *desc);
int gd_item_get(int id);
int sprintf(char *buf, const char *fmt, ...);
void draw_ascii_string(char *s, int x, int y, int z, int color);
void menu_draw_corner_lines(int item);

void dennou_create(void)
{
    Task *task;
    int unused0;
    int unused1;
    int id;

    if (sys_get_boot_flags() & 1) {
        title_create();
        return;
    }
    task = task_create(0, 12, dennou_update, dennou_destroy, 9, 0, 3, 0);
    dennou_b_8C2EF520 = task->work;
    memset(dennou_b_8C2EF520, 0, 12);
    task->user_int = 0;
    dennou_b_8C2EF520->tex = id = tex_slot_load_afs(8, 4, 28);
    file_load_set_packed(id, 1);
    dennou_b_8C2EF520->tex |= id = tex_slot_load_afs(8, 5, 29);
    file_load_set_packed(id, 1);
    dennou_b_8C2EF520->tex |= id = tex_slot_load_afs(8, 6, 30);
    file_load_set_packed(id, 1);
}

void dennou_destroy(Task *task)
{
    tex_slot_free(28);
    tex_slot_free(29);
    tex_slot_free(30);
    title_create();
}

void dennou_update(Task *task)
{
    int unused0;
    int unused1;

    if (file_load_done(dennou_b_8C2EF520->tex) != 1) {
        return;
    }
    switch (task->user_int) {
    case 8:
        task_kill(task);
        break;
    case 0:
        dennou_b_8C2EF520->task = task_create(0, 208, 0, 0, 1, 30, 3, 0);
        dennou_b_8C2EF520->task->scale.x = 1.25f;
        dennou_b_8C2EF520->task->scale.y = 1.875f;
        dennou_b_8C2EF520->task->scale.z = 0.0f;
        field_fx_splash_fade_start(dennou_b_8C2EF520->task, 15, 150, 15);
        task->user_int = 1;
        break;
    case 1:
        if (((DennouFx *)dennou_b_8C2EF520->task->obj)->busy == 0) {
            task_kill(dennou_b_8C2EF520->task);
            task->user_int = 2;
        }
        break;
    case 2:
        dennou_b_8C2EF520->task = task_create(0, 208, 0, 0, 1, 29, 3, 0);
        dennou_b_8C2EF520->task->scale.x = 2.0f;
        dennou_b_8C2EF520->task->scale.y = 2.0f;
        dennou_b_8C2EF520->task->scale.z = 0.0f;
        ((DennouFx *)dennou_b_8C2EF520->task->obj)->f_60 = 1;
        field_fx_splash_fade_noskip(dennou_b_8C2EF520->task, 15, 60, 15);
        task->user_int = 3;
        break;
    case 3:
        if (((DennouFx *)dennou_b_8C2EF520->task->obj)->busy == 0) {
            task_kill(dennou_b_8C2EF520->task);
            task->user_int = 4;
        }
        break;
    case 4:
        dennou_b_8C2EF520->task = task_create(0, 208, 0, 0, 1, 28, 3, 0);
        dennou_b_8C2EF520->task->scale.x = 2.0f;
        dennou_b_8C2EF520->task->scale.y = 2.0f;
        dennou_b_8C2EF520->task->scale.z = 0.0f;
        ((DennouFx *)dennou_b_8C2EF520->task->obj)->f_60 = 1;
        field_fx_splash_fade_start(dennou_b_8C2EF520->task, 15, 90, 15);
        task->user_int = 5;
        break;
    case 5:
        if (((DennouFx *)dennou_b_8C2EF520->task->obj)->busy == 0) {
            task_kill(dennou_b_8C2EF520->task);
            task->user_int = 6;
        }
        break;
    case 6:
        movie_play_afs(0, 14, 5, "dennou.sfd");
        movie_set_loop(0, 0);
        movie_set_video_sw(0, 1);
        movie_set_no_skip(0, 1);
        dennou_b_8C2EF520->task = task_create(0, 208, 0, 0, 9, 0, 3, 0);
        field_fx_movie_wait_start(dennou_b_8C2EF520->task, 0, 15);
        task->user_int = 7;
        break;
    case 7:
        if (dennou_b_8C2EF520->task->user_int == 1) {
            task_kill(dennou_b_8C2EF520->task);
            task->user_int = 8;
        }
        break;
    }
}
void dennou_slide_set(float slide, float speed)
{
    g_dennou_slide = slide;
    g_dennou_slide_speed = speed;
}

float dennou_slide_get(void)
{
    return g_dennou_slide;
}

float dennou_slide_get_speed(void)
{
    return g_dennou_slide_speed;
}

float dennou_slide_step(void)
{
    g_dennou_slide += g_dennou_slide_speed;
    if (g_dennou_slide < 0.0f) {
        g_dennou_slide = 0.0f;
    } else if (g_dennou_slide > 1.0f) {
        g_dennou_slide = 1.0f;
    }
    return g_dennou_slide;
}
Task *menu_create(void *arg)
{
    Task *task;
    Task *fx;
    int unused0;
    int unused1;

    task = task_create(0, 0xBF0, menu_st_transition, menu_destroy, 9, 0, 3, 0);
    if (task == 0) {
        return 0;
    }
    task->user_ptr = arg;
    g_menu_work = task->work;
    memset(g_menu_work, 0, 0xBF0);
    g_menu_work->next_fn = menu_st_top;
    dennou_slide_set(0.0f, 1.0f / 9.0f);
    bgm_pause(0, 1);
    bgm_pause(1, 1);
    bgm_play(27, 2);
    bgm_set_volume(2, 150);
    menu_panels_init_slide();
    lzss_init(D_8C08D510, 0, _nj_texture_buffer_st, 0x7FFFFFFF);
    pos_parse();
    tex_upload_from_file(_nj_texture_buffer_st, 1, 31, 0);
    B_8C17AAD8[0].f_0C = 0;
    fx = task_create(0, 208, field_fx_color_fade_update, 0, 1, 31, 3, 0);
    g_menu_work->fx = fx;
    ((DennouFx *)fx->obj)->busy = 1;
    ((DennouFx *)fx->obj)->f_4C = 0.0f;
    ((DennouFx *)fx->obj)->sx = ((DennouFx *)fx->obj)->sy = ((DennouFx *)fx->obj)->sz = 0.5f;
    fx->pos.z = -90.0f;
    fx->scale.x = 2.5f;
    fx->scale.y = 2.5f;
    fx->scale.z = 0.0f;
    field_fx_color_fade_start(fx, 9, 0xFFA0A0A0);
    return task;
}
void menu_draw_screen_dim(void)
{
    MRect rect;

    rect.x0 = 0;
    rect.y0 = 0;
    rect.x1 = 640;
    rect.y1 = 480;
    draw_rect_4color(&rect, -90.0f, 0xC0010101, 0xC0010101, 0xC0010101, 0xC0010101);
}

void menu_draw_color_swatch(float x, float y, float z, int color)
{
    MRect rect;

    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = x + 10.0f;
    rect.y1 = y + 16.0f;
    draw_rect_4color(&rect, z, color, color, color, color);
}

void menu_panels_init_slide(void)
{
    int i;
    int n;
    MenuPanel *p;

    n = 52;
    p = menu_d_8C08B4E4;
    for (i = 0; i < n; i++) {
        if (p->x + p->w / 2 < 320) {
            p->x0 = -p->w;
        } else {
            p->x0 = 640;
        }
        p->y0 = p->y;
        p++;
    }
}

void menu_panel_lerp_pos(MenuPanel *p, int *x, int *y, float t)
{
    *x = ((float)p->x - p->x0) * t + p->x0;
    *y = ((float)p->y - p->y0) * t + p->y0;
}

void menu_get_panel_pos(int item, int *x, int *y)
{
    menu_panel_lerp_pos(&menu_d_8C08B4E4[item], x, y, g_dennou_slide);
}

void menu_get_panel_base_pos(int item, int *x, int *y)
{
    *x = menu_d_8C08B4E4[item].x;
    *y = menu_d_8C08B4E4[item].y;
}

void menu_draw_scroll_arrows(int x, int y, int h, int top, int count, int rows)
{
    int wob;

    wob = nj_sin(B_8C555CE8 * 12 * 65536.0f / 360.0f) * 3.0f;
    if (top) {
        print_number(0x9481, x, y + wob, 3, -1);
    }
    if (top + rows < count) {
        print_number(0x9581, x, y + h - wob - 16, 3, -1);
    }
}

void menu_cursor_step_back(int *a, int *b)
{
    if (*a > 0) {
        (*a)--;
    }
    if (*b > 0) {
        (*b)--;
    }
}

int menu_cursor_move_ex(int *val, int flags, int min, int max, int mode, int se, int step)
{
    int v;
    int ret;
    int inc;
    int dec;
    int wrap;
    int dir;

    if (B_8C2EF608.cur->held & PAD_LTRIG) {
        mode = 0;
        se = -1;
    }
    if (flags & 1) {
        wrap = 1;
    } else {
        wrap = 0;
    }
    switch (dir = flags & 0x1E) {
    case 2:
        inc = 32;
        dec = 16;
        break;
    case 4:
        inc = 128;
        dec = 64;
        break;
    case 8:
        inc = 16;
        dec = 32;
        break;
    case 16:
        inc = 64;
        dec = 128;
        break;
    }
    v = *val;
    if (mode == 1) {
        if (B_8C2EF608.cur->pressed & inc) {
            v++;
        }
        if (B_8C2EF608.cur->pressed & dec) {
            v--;
        }
        if (v == *val) {
            if (B_8C2EF608.cur->repeat & inc) {
                v += step;
            }
            if (B_8C2EF608.cur->repeat & dec) {
                v -= step;
            }
        }
    } else {
        if (B_8C2EF608.cur->held & inc) {
            v += step;
        }
        if (B_8C2EF608.cur->held & dec) {
            v -= step;
        }
    }
    if (wrap == 1) {
        if (v < min) {
            v = max;
        } else if (v > max) {
            v = min;
        }
    } else {
        if (v < min) {
            v = min;
        } else if (v > max) {
            v = max;
        }
    }
    if (*val != v) {
        ret = 1;
        if (se >= 0) {
            se_play(se);
        }
    } else {
        ret = 0;
    }
    *val = v;
    return ret;
}

int menu_cursor_move(int *val, int flags, int min, int max)
{
    return menu_cursor_move_ex(val, flags, min, max, 1, 0x80, 1);
}

int menu_cursor_move_se(int *val, int flags, int min, int max, int se)
{
    return menu_cursor_move_ex(val, flags, min, max, 1, se, 1);
}

int menu_cursor_move_step(int *val, int flags, int min, int max, int step)
{
    return menu_cursor_move_ex(val, flags, min, max, 1, 0x80, step);
}

int menu_cursor_move_held(int *val, int flags, int min, int max)
{
    return menu_cursor_move_ex(val, flags, min, max, 0, -1, 1);
}

int menu_scroll_cursor_move(int *top, int *cur, unsigned int incmask, unsigned int decmask, int tmin, int tmax, int cmin, int cmax)
{
    int t;
    int c;
    int delta;
    int se;
    int unused;
    int inc;
    int dec;

    t = *top;
    c = *cur;
    if (B_8C2EF608.cur->held & PAD_LTRIG) {
        se = -1;
        inc = B_8C2EF608.cur->held & incmask;
        dec = B_8C2EF608.cur->held & decmask;
    } else {
        se = 0x80;
        inc = B_8C2EF608.cur->repeat & incmask;
        dec = B_8C2EF608.cur->repeat & decmask;
    }
    if (inc) {
        c++;
        if (c > cmax) {
            c = cmax;
        }
        delta = 1;
    } else if (dec) {
        c--;
        if (c < cmin) {
            c = cmin;
        }
        delta = -1;
    }
    if (*cur == c) {
        return 0;
    }
    if (se >= 0) {
        se_play(se);
    }
    *cur = c;
    t += delta;
    if (t > tmax) {
        t = tmax;
    } else if (t < tmin) {
        t = tmin;
    }
    *top = t;
    return 1;
}

void menu_reset_cursor_slot(int i)
{
    g_menu_work->cursor[i] = 0;
    g_menu_work->scroll[i] = 0;
    g_menu_work->f_B70[i] = 0;
}

/* The rect is filled by ONE comma expression (a SET_RECT-style macro in the original): as four
 * statements, h lands in r2 instead of r3 before the pool dump (was NEAR 8; map pass 3). */
void menu_draw_cursor_rect(int x, int y, int z, int w, int h)
{
    MRect rect;
    int c0;
    int c1;

    c0 = 0xE020A020;
    c0 += (int)(nj_sin(B_8C555CE8 * 4 * 65536.0f / 360.0f) * 30.0f) << 8;
    c1 = c0 & 0xFFFFFF | 0x10000000;
    y += 2;
    rect.x0 = x, rect.y0 = y, rect.x1 = x + w, rect.y1 = y + h;
    draw_rect_4color(&rect, z, c0, c0, c1, c1);
}

void menu_draw_cursor_bar(int x, int y, int w, int h)
{
    menu_draw_cursor_rect(x, y, -25, w, h);
}

void menu_draw_cursor_bar_z(int x, int y, int z, int w, int h)
{
    menu_draw_cursor_rect(x, y, z, w, h);
}

void menu_load_preview_tex(int *tex, int *cur, int id, int kind)
{
    int unused;
    int type;

    switch (kind) {
    case 0:
        type = 2;
        break;
    case 1:
        type = 1;
        break;
    }
    if (id >= 0 && *tex == 0 && id != *cur) {
        *tex = tex_slot_load_afs(type, id, 32);
        *cur = id;
    }
}

void menu_draw_gauge(float x, float y, float z, float val, int idx, int color)
{
    GaugeDesc g;
    GaugeDef *p;

    p = &D_8C08B828[idx];
    g.x = x;
    g.y = y;
    g.z = z;
    g.f_0C = p->f_00;
    g.f_10 = p->f_04;
    g.f_24 = p->f_08;
    g.val = val;
    g.color = color;
    g.bg = 0xFF701030;
    g.f_18 = p->f_0C;
    draw_gauge(&g);
}

void menu_draw_vp_gauge(float x, float y, float z, float val, int idx)
{
    menu_draw_gauge(x, y, z, val, idx, 0xFF30A030);
}

void menu_draw_mp_gauge(float x, float y, float z, float val, int idx)
{
    menu_draw_gauge(x, y, z, val, idx, 0xFF3030A0);
}

int menu_build_mind_list(MindSort *list, int mode)
{
    int i;
    int n;
    int val;
    Mind *p;
    char used[66];

    p = g_minds;
    memset(used, 0, 66);
    if (mode & 0x1000) {
        mode ^= 0x1000;
        for (i = 0; i < menu_b_8C2EDFB0.mem_size; i++) {
            if ((n = menu_b_8C2EDFB0.roster[i]) >= 0) {
                used[n] = 1;
            }
        }
    }
    n = 0;
    for (i = 0; i < 66; i++) {
        if (p->id >= 0 && used[i] == 0) {
            list[n].id = i;
            switch (mode) {
            case 0:
                val = p->id;
                break;
            case 1:
                val = (13 - p->rank) * 10000 + p->element * 100 + p->id;
                break;
            case 2:
                val = p->element * 10000 + (13 - p->rank) * 100 + p->id;
                break;
            case 3:
                val = (255 - p->atk) * 10000 + p->element * 100 + p->id;
                break;
            case 4:
                val = (255 - p->def) * 10000 + p->element * 100 + p->id;
                break;
            case 5:
                val = (255 - p->spd) * 10000 + p->element * 100 + p->id;
                break;
            case 6:
                val = (999 - p->hp_max) * 10000 + p->element * 100 + p->id;
                break;
            case 7:
                val = (999 - p->mp_max) * 10000 + p->element * 100 + p->id;
                break;
            }
            list[n++].key = val;
        }
        p++;
    }
    list[n].id = list[n].key = -1.0f;
    p = g_minds;
    if (mode == 0) {
        return n;
    }
    sort_items(0, n, list);
    for (i = 0; i < n; i++) {
        list[i].key = p[list[i].id].id;
    }
    return n;
}

int menu_poll_yesno(int one)
{
    int ret;

    ret = 0;
    if (B_8C2EF608.cur->pressed & PAD_A) {
        if (one == 0) {
            ret = 1;
        } else {
            ret = 2;
        }
    }
    if (B_8C2EF608.cur->pressed & PAD_B) {
        ret = 2;
    }
    return ret;
}

int menu_item_icon_frame(int id)
{
    int kind;

    switch (kind = item_get_type(id)) {
    case 10:
        return 12;
    case 11:
        return 13;
    case 12:
        return 14;
    case 13:
        return 15;
    case 6:
        return 20;
    case 0:
        return 18;
    case 1:
        return 16;
    }
    if ((item_get_flags(id) & 1 | 2) == 2) {
        return 17;
    }
    return 18;
}

void menu_destroy(Task *task)
{
    bgm_pause(0, 0);
    bgm_pause(1, 0);
    bgm_stop(2);
    tex_slot_free(32);
    tex_slot_free(31);
    *(int *)task->user_ptr = 1;
    if (g_menu_work->fx != 0) {
        task_kill(g_menu_work->fx);
        ((DennouFx *)g_menu_work->fx->obj)->busy = 0;
    }
}

void menu_draw_framed_rect(MRect *rect, int style, int color)
{
    draw_rect_4color(rect, -40.0f, color, color, color, color);
    draw_window_frame_inset(rect, style, -30.0f, -1);
}

void menu_draw_framed_rect_z(MRect *rect, float z, int style, int color)
{
    draw_rect_4color(rect, z, color, color, color, color);
    draw_window_frame_inset(rect, style, z + 1.0f, -1);
}

void menu_draw_framed_rect_tint(MRect *rect, float z, int style, int color, int frame)
{
    draw_rect_4color(rect, z, color, color, color, color);
    draw_window_frame_inset(rect, style, z + 1.0f, frame);
}

void menu_draw_framed_box(MBox *box, int style, int color)
{
    MRect rect;

    rect.x0 = box->x;
    rect.y0 = box->y;
    rect.x1 = box->x + box->w;
    rect.y1 = box->y + box->h;
    menu_draw_framed_rect(&rect, style, color);
}

/* The rect is filled by one comma expression (map pass 3; four statements were NEAR). */
void menu_draw_scaled_box_z(MBox *box, float z, int style, int color, float scale)
{
    MRect rect;
    int cx;
    int cy;
    float w;
    float h;

    w = box->w;
    h = box->h;
    cx = box->x + w / 2.0f;
    cy = box->y + h / 2.0f;
    w *= scale;
    h *= scale;
    if (w < 16.0f) {
        w = 16.0f;
    }
    if (h < 16.0f) {
        h = 16.0f;
    }
    w /= 2.0f;
    h /= 2.0f;
    rect.x0 = cx - w, rect.y0 = cy - h, rect.x1 = cx + w, rect.y1 = cy + h;
    menu_draw_framed_rect_z(&rect, z, style, color);
}

void menu_draw_scaled_box(MBox *box, int style, int color, float scale)
{
    menu_draw_scaled_box_z(box, -40.0f, style, color, scale);
}

void menu_draw_framed_quad(int x, int y, int w, int h, int style, int c0, int c1, int c2, int c3)
{
    MRect rect;

    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = x + w;
    rect.y1 = y + h;
    draw_rect_4color(&rect, -40.0f, c0, c1, c2, c3);
    draw_window_frame_inset(&rect, style, -30.0f, -1);
}

void menu_draw_corner_lines_ex(int item, MenuPanel *tab, float z)
{
    int unused0;
    int unused1;
    int unused2;
    int unused3;
    MenuPanel *p;
    int c_a;
    int c_b;
    int c_c;
    int c_d;
    int x;
    int y;
    int unused4;
    int unused5;
    int vx;
    int hy;
    int inset;
    float lz;

    lz = -30.0f;
    p = &tab[item];
    inset = 8;
    menu_get_panel_pos(item, &x, &y);
    switch (p->corner) {
    case 0:
        vx = inset;
        c_a = menu_b_8C2EDF90.light;
        c_b = menu_b_8C2EDF90.dark;
        hy = inset + 24;
        c_c = menu_b_8C2EDF90.light;
        c_d = menu_b_8C2EDF90.dark;
        break;
    case 1:
        vx = p->w - inset;
        c_a = menu_b_8C2EDF90.dark;
        c_b = menu_b_8C2EDF90.light;
        hy = inset + 24;
        c_c = menu_b_8C2EDF90.light;
        c_d = menu_b_8C2EDF90.dark;
        break;
    case 2:
        vx = inset;
        c_a = menu_b_8C2EDF90.light;
        c_b = menu_b_8C2EDF90.dark;
        hy = p->h - inset;
        c_c = menu_b_8C2EDF90.dark;
        c_d = menu_b_8C2EDF90.light;
        break;
    case 3:
        vx = p->w - inset;
        c_a = menu_b_8C2EDF90.dark;
        c_b = menu_b_8C2EDF90.light;
        hy = p->h - inset;
        c_c = menu_b_8C2EDF90.dark;
        c_d = menu_b_8C2EDF90.light;
        break;
    }
    draw_line(x, y + hy, x + p->w, y + hy, lz, c_a, c_b);
    draw_line(x + vx, y, x + vx, y + p->h, lz, c_c, c_d);
}

void menu_draw_corner_lines(int item)
{
    menu_draw_corner_lines_ex(item, menu_d_8C08B4E4, g_dennou_slide);
}

void menu_draw_playtime_panel(int item)
{
    char buf[32];
    int x;
    int y;

    menu_get_panel_pos(item, &x, &y);
    x += 12;
    y += 12;
    format_playtime(buf, g_play_time);
    draw_ascii_string(buf, x, y, -20, -1);
    menu_draw_corner_lines(item);
}

void menu_status_page(int item)
{
    int unused0;
    int unused1;
    int unused2;
    int unused3;
    PlayerStatus *st;
    char b24[8];
    char b34[16];
    StatPair b44;
    short b54[8];
    char text[32];
    int x;
    int y;
    int z;
    int w;
    int unused4;
    int line;
    int gap;
    int ca;
    int cb;
    int maxexp;
    int unused5;
    TextDesc desc;
    float fscale;
    int ix;
    int iy;
    int icon;

    st = &menu_b_8C2EDFB0;
    menu_draw_corner_lines(item);
    menu_get_panel_pos(item, &x, &y);
    w = menu_d_8C08B4E4[item].w - 24;
    x += 12;
    y += 12;
    gd_player_get_base_stats(b34);
    gd_equip_get_all(b24);
    gd_equip_stats(b24, b34, &b44);
    gd_equip_bonuses(b24, b54);
    line = 24;
    gap = 20;
    z = -20;
    fscale = gap / 24.0f;
    print_text(D_8C08B494[0], x + w - 96, y, 1);
    y += line;
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.flags = 1;
    desc.color = -1;
    ca = 0xFFFFFF;
    cb = 0x60FFFFFF;
    sprintf(text, "Level      %2d", st->lv);
    draw_ascii_string_desc(text, &desc);
    desc.y += line;
    sprintf(text, "Power");
    draw_ascii_string_desc(text, &desc);
    sprintf(text, "%d %d", st->hp, b54[0]);
    desc.x = x - strlen(text) * 16 + 200;
    sprintf(text, "%d", st->hp);
    draw_ascii_string_desc(text, &desc);
    sprintf(text, "%d", b54[0]);
    desc.x = x - strlen(text) * 16 + 208;
    draw_ascii_string_desc(text, &desc);
    desc.x -= 24.0f;
    sprite_create_c(2, desc.x, desc.y, desc.z);
    desc.x = x;
    desc.y += line;
    sprintf(text, "Defense   %3d", b44.a);
    draw_ascii_string_desc(text, &desc);
    desc.y += line;
    sprintf(text, "Speed     %3d", b44.b);
    draw_ascii_string_desc(text, &desc);
    desc.y += line;
    maxexp = gd_hp_max();
    sprintf(text, "VP    %3d/%3d", st->exp, maxexp);
    draw_ascii_string_desc(text, &desc);
    desc.y += line;
    if (st->flags != 0) {
        ix = desc.x + 32.0f;
        iy = desc.y + 10.0f;
        sprite_create_child_a(6, 31, ix, iy, desc.z, 0x60FFFFFF);
        if ((B_8C555CE8 & 63) > 31) {
            if (st->flags == 0x200) {
                icon = 32;
            } else {
                icon = 33;
            }
            sprite_create_child_a(6, icon, ix, iy, desc.z + 1.0f, 0xFFA0A0A0);
        }
    }
    desc.color = -1;
    menu_draw_vp_gauge(x + 96, desc.y, z, (float)st->exp / maxexp, 0);
    desc.y += gap;
    draw_ascii_string_desc("Exp.", &desc);
    desc.y += gap;
    sprintf(text, "%5d/", st->f_14);
    if (st->lv < 99) {
        sprintf(&text[6], "%5d", battle_level_exp_req(st->lv));
    } else {
        strcpy(&text[6], "-----");
    }
    draw_ascii_string(text, x + 32, desc.y, z, -1);
    desc.y += gap;
    sprintf(text, "$     %7d", st->f_18);
    draw_ascii_string_desc(text, &desc);
    desc.y += line;
}

int menu_get_selected_mind(void)
{
    PlayerStatus *st;
    int n;

    st = &menu_b_8C2EDFB0;
    if ((n = g_menu_work->cursor[6]) < 1) {
        return menu_b_8C2EDFB0.field_minds[g_menu_work->cursor[7]];
    } else {
        return menu_b_8C2EDFB0.roster[n - 1];
    }
}

int menu_memory_find_slot(int id)
{
    PlayerStatus *st;
    int i;

    st = &menu_b_8C2EDFB0;
    if (id < 0) {
        return -1;
    }
    for (i = 0; i < st->mem_size; i++) {
        if (st->roster[i] == id) {
            return i;
        }
    }
    return -1;
}

int menu_059e02(int a, int b)
{
    int unused[9];

    if (g_menu_work->f_BC0 == a && b == g_menu_work->f_BC8) {
        return 1;
    }
    return 0;
}

void menu_draw_memory_list(int item)
{
    PlayerStatus *st;
    MRect rect;
    int x;
    int y;
    int unused0;
    int id;
    int i;
    int unused1;
    float scale;
    int unused2;
    TextDesc desc;
    int gap;
    char *text;

    st = &menu_b_8C2EDFB0;
    menu_d_8C08B4E4[item].h = st->mem_size * 24;
    menu_get_panel_pos(item, &x, &y);
    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = menu_d_8C08B4E4[item].w + x;
    rect.y1 = st->mem_size * 20 + y + 24;
    menu_draw_framed_rect_tint(&rect, -30.0f, 6, 0xC0020202, 0xFFC07010);
    sprite_create_child_a(6, 35, x, y - 20, -20.0f, 0xFFC07010);
    x += 12;
    y += 12;
    gap = 20;
    scale = gap / 24.0f;
    if ((i = g_menu_work->cursor[6]) >= 1) {
        menu_draw_cursor_bar(x, (i - 1) * gap + y, gap * 7, gap);
    }
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    for (i = 0; i < st->mem_size; i++) {
        id = st->roster[i];
        desc.y = i * 20 + y;
        if (id < 0) {
            text = D_8C08B4C4[0];
            desc.color = -1;
        } else {
            text = mind_get_name(st->minds[id].id);
            if (gd_field_pair_find_slot(id) < 0) {
                if (st->minds[id].dead != 0) {
                    desc.color = 0xFFFF6666;
                } else {
                    desc.color = -1;
                }
            } else {
                desc.color = 0xFF808080;
            }
        }
        text_render_desc(text, &desc, scale);
    }
}

void menu_draw_mind_caption(int item)
{
    int x;
    int y;
    int z;
    int w;
    int unused0;
    float slide;
    int unused1;
    TextDesc desc;

    x = 40;
    y = 360;
    w = 264;
    z = -30;
    slide = dennou_slide_get();
    if (slide != 1.0f) {
        return;
    }
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.flags = 1;
    desc.color = -1;
    desc.x = text_center_x24(D_8C08B480[23], w) + x;
    print_text_desc(D_8C08B480[23], &desc);
    desc.y += 24.0f;
    desc.x = text_center_x24(D_8C08B480[24], w) + x;
    print_text_desc(D_8C08B480[24], &desc);
}

void menu_draw_field_minds(int item)
{
    PlayerStatus *st;
    int unused0;
    int unused1;
    int unused2;
    int unused3;
    int x;
    int y;
    int id;
    int i;
    int color;
    int c0;
    int c1;
    float scale;
    int gap;
    int unused4;
    TextDesc desc;
    int unused5;
    char *text;

    st = &menu_b_8C2EDFB0;
    menu_get_panel_pos(item, &x, &y);
    print_text_c(D_8C08B480[15], x, y - 24, 1, -1);
    c0 = c1 = 0xC0020202;
    x += 12;
    y += 12;
    y += 2;
    gap = 20;
    scale = gap / 24.0f;
    if (g_menu_work->cursor[6] < 1) {
        menu_draw_cursor_bar(g_menu_work->cursor[7] * gap * 8 + x, y, gap * 7, gap);
    }
    color = -1;
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = color;
    c0 = c1 = 0xC0020202;
    for (i = 0; i < 2; i++) {
        id = st->field_minds[i];
        menu_draw_framed_quad(i * gap * 8 + x - 4, y - 4, gap * 7 + 8, gap + 8, 1, c0, c0, c1, c1);
        if (id < 0) {
            text = D_8C08B4C4[0];
            desc.color = -1;
        } else {
            text = mind_get_name(st->minds[id].id);
            if (st->minds[id].dead != 0) {
                desc.color = 0xFFFF6666;
            } else {
                desc.color = -1;
            }
        }
        desc.x = i * gap * 8 + x + (7 - strlen(text) / 2) * gap / 2;
        text_render_desc(text, &desc, scale);
    }
}

void menu_draw_mind_card(int item, Mind *mind, int flags)
{
    int unused0;
    int unused1;
    int x;
    int y;
    int z;
    char buf[44];
    int col;
    int line;
    int color;
    int unused2;
    TextDesc desc;

    menu_get_panel_pos(item, &x, &y);
    x += 12;
    y += 12;
    z = -20;
    line = 24;
    desc.x = x + 96;
    desc.y = y;
    desc.z = z;
    desc.flags = 0;
    desc.color = -1;
    print_text_desc(D_8C08B480[9], &desc);
    menu_draw_corner_lines(item);
    if (mind == 0) {
        desc.x = x + 48;
        desc.y = y + 96;
        desc.flags = 1;
        print_text_desc(D_8C08B480[16], &desc);
        return;
    }
    y += line;
    col = 96;
    sprintf(buf, "Lv %2d", mind_get_rank(mind->id) + 1);
    draw_ascii_string(buf, x, y, z, -1);
    draw_ascii_string("EL", x + col, y, z, -1);
    print_text_c(gene_get_name(mind->element), x + col + 88, y, 1, -1);
    y += line;
    {
        SpriteUV uv;
        MRect rect;
        int cols[7] = {
            0xFFFF00FF, 0xFF0000FF, 0xFF00A064, 0xFFE8A000, 0xFFE00028, 0xFFA0A6A6, 0xFFFFE438
        };
        int grade;

        grade = gd_mind_overall_grade(mind);
        uv.x0 = x + 24;
        uv.y0 = y;
        uv.x1 = uv.x0 + 32.0f;
        uv.y1 = uv.y0 + 32.0f;
        uv.u0 = grade * 32.0f / 256.0f;
        uv.v0 = 0.78125f;
        uv.u1 = uv.u0 + 0.125f;
        uv.v1 = 0.90625f;
        draw_sprite_uv_c(&uv, 5, z, -1);
        rect.x0 = uv.x0 - 24.0f;
        rect.y0 = uv.y0 + 10.0f;
        rect.x1 = uv.x1 + 24.0f;
        rect.y1 = uv.y1 - 10.0f;
        draw_hgradient(&rect, z - 1, 0x20222222, cols[grade]);
    }
    sprintf(buf, "Pow %3d", mind->atk);
    if (flags & 1) {
        color = 0xFFF08080;
    } else {
        color = -1;
    }
    draw_ascii_string(buf, x + col, y, z, color);
    y += line;
    sprintf(buf, "Def %3d", mind->def);
    if (flags & 2) {
        color = 0xFFF08080;
    } else {
        color = -1;
    }
    draw_ascii_string(buf, x + col, y, z, color);
    y += line;
    if (mind->dead == 1) {
        int ix;
        int iy;

        ix = x + 36;
        iy = y + 10;
        sprite_create_child_a(6, 31, ix, iy, z + 1, 0x60FFFFFF);
        if ((B_8C555CE8 & 63) > 31) {
            sprite_create_child_a(6, 34, ix, iy, z + 1, 0xFFA0A0A0);
        }
    }
    sprintf(buf, "Spd %3d", mind->spd);
    if (flags & 4) {
        color = 0xFFF08080;
    } else {
        color = -1;
    }
    draw_ascii_string(buf, x + col, y, z, color);
    y += line;
    sprintf(buf, "VP    %3d/%3d", mind->hp, mind->hp_max);
    if (flags & 8) {
        color = 0xFFF08080;
    } else {
        color = -1;
    }
    draw_ascii_string(buf, x, y, z, color);
    y += 16;
    menu_draw_vp_gauge(x + 112, y + 8, z, (float)mind->hp / mind->hp_max, 2);
    y += 16;
    sprintf(buf, "MP    %3d/%3d", mind->mp, mind->mp_max);
    if (flags & 16) {
        color = 0xFFF08080;
    } else {
        color = -1;
    }
    draw_ascii_string(buf, x, y, z, color);
    y += 16;
    menu_draw_mp_gauge(x + 112, y + 8, z, (float)mind->mp / mind->mp_max, 2);
    y += 16;
}

void menu_draw_mind_base_card(int item, MindDef *def)
{
    PlayerStatus *st;
    int x;
    int y;
    int z;
    int col;
    int line;
    char buf[36];
    int color;
    int unused;
    TextDesc desc;

    st = &menu_b_8C2EDFB0;
    menu_get_panel_pos(item, &x, &y);
    color = -1;
    x += 12;
    y += 12;
    line = 24;
    z = -10;
    col = 96;
    desc.x = x + 48;
    desc.y = y;
    desc.z = z;
    desc.flags = 0;
    desc.color = -1;
    print_text_desc(D_8C08B480[19], &desc);
    y += line;
    menu_draw_corner_lines(item);
    desc.flags = 1;
    if (def == 0) {
        desc.x = x + 48;
        desc.y = y + 72;
        print_text_desc(D_8C08B480[16], &desc);
        return;
    }
    if (gd_found_test(def->id) == 0) {
        desc.x = x + 24;
        desc.y = y + 72;
        print_text_desc(D_8C08B480[20], &desc);
        return;
    }
    sprintf(buf, "Lv %2d", mind_get_rank(def->id) + 1);
    draw_ascii_string(buf, x, y, -10, -1);
    draw_ascii_string("EL", x + col, y, -10, -1);
    print_text_c(gene_get_name(def->element), x + col + 80, y, 1, -1);
    y += line;
    sprintf(buf, "Pow %3d", def->atk);
    draw_ascii_string(buf, x + col, y, z, color);
    y += line;
    sprintf(buf, "Def %3d", def->def);
    draw_ascii_string(buf, x + col, y, z, color);
    y += line;
    sprintf(buf, "Spd %3d", def->spd);
    draw_ascii_string(buf, x + col, y, z, color);
    y += line;
    sprintf(buf, "VP  %3d", def->f_1A);
    draw_ascii_string(buf, x + col, y, z, color);
    y += line;
    sprintf(buf, "MP  %3d", def->f_1C);
    draw_ascii_string(buf, x + col, y, z, color);
    y += line;
}

void menu_draw_ability_list(int item, short *list)
{
    int unused0;
    int unused1;
    PlayerStatus *st;
    int x;
    int y;
    int z;
    int i;
    int id;
    int unused2;
    int line;
    int unused3;
    int unused4;
    TextDesc desc;
    MenuPanel *p;
    char *text;

    st = &menu_b_8C2EDFB0;
    p = &menu_d_8C08B4E4[item];
    menu_get_panel_pos(item, &x, &y);
    x += 12;
    y += 12;
    line = 24;
    z = -10;
    desc.x = x + 48;
    desc.y = y;
    desc.z = z;
    desc.flags = 0;
    desc.color = -1;
    print_text_desc(D_8C08B480[11], &desc);
    y += line;
    draw_line(x - 12, y, x + p->w - 12, y, z, menu_b_8C2EDF90.dark, menu_b_8C2EDF90.light);
    menu_draw_corner_lines(item);
    desc.flags = 1;
    desc.y = y + 48;
    if (list == 0) {
        desc.x = x;
        print_text_desc(D_8C08B480[16], &desc);
        return;
    }
    if (list == (short *)2) {
        desc.x = x - 24;
        print_text_desc(D_8C08B480[20], &desc);
        return;
    }
    desc.x = x + 12;
    desc.y = y;
    desc.z = z;
    desc.flags = 1;
    desc.color = -1;
    for (i = 0; i < 5; i++) {
        desc.y = i * 24 + y;
        id = list[i];
        if (id >= 0) {
            menu_draw_color_swatch(x, desc.y + 4.0f, z, battle_ability_tab_color(id));
            text = ability_get_name(id);
            print_text_desc(ability_get_name(id), &desc);
        }
    }
}

void menu_draw_equipped_slots(int item)
{
    int line;
    PlayerStatus *st;
    int unused;
    int i;
    int x;
    int y;
    int icons[4] = { 12, 13, 14, 15 };
    char *texts[4] = { 0, 0, 0, 0 };

    st = &menu_b_8C2EDFB0;
    menu_draw_corner_lines(item);
    menu_get_panel_pos(item, &x, &y);
    x += 12;
    y += 12;
    line = 24;
    if (st->equip[0] == -1) {
        texts[0] = D_8C08B480[18];
    } else {
        texts[0] = item_get_name(st->equip[0]);
    }
    if (st->equip[1] == -1) {
        texts[1] = D_8C08B480[18];
    } else {
        texts[1] = item_get_name(st->equip[1]);
    }
    if (st->equip[2] == -1) {
        texts[2] = D_8C08B480[18];
    } else {
        texts[2] = item_get_name(st->equip[2]);
    }
    if (st->equip[3] == -1) {
        texts[3] = D_8C08B480[18];
    } else {
        texts[3] = item_get_name(st->equip[3]);
    }
    for (i = 0; i < 4; i++) {
        sprite_create_c(icons[i], x, y, -20.0f);
        print_text(texts[i], x + 24, y, 1);
        y += line;
    }
}

void menu_draw_roster_panel(int item)
{
    int i;
    int id;
    int line;
    int valx;
    PlayerStatus *st;
    char buf[32];
    int x;
    int y;
    int color;
    float scale;
    int zero;
    int gap;
    int unused0;
    TextDesc desc1;
    int unused1;
    TextDesc desc2;
    MRect rect;

    st = &menu_b_8C2EDFB0;
    menu_get_panel_pos(item, &x, &y);
    menu_draw_corner_lines(item);
    x += 12;
    y += 12;
    line = 24;
    color = -1;
    gap = 20;
    scale = gap / 24.0f;
    valx = gap * 7 + 68;
    zero = 0;
    y += (6 - st->mem_size) * 24;
    desc1.x = x;
    desc1.y = y;
    desc1.z = -20.0f;
    desc1.flags = 1;
    desc1.color = color;
    desc2.x = valx + x;
    desc2.y = y;
    desc2.z = -20.0f;
    desc2.flags = 5;
    desc2.color = color;
    for (i = 0; i < st->mem_size; i++) {
        id = st->roster[i];
        if (id >= 0) {
            if (gd_field_pair_find_slot(id) >= 0) {
                rect.x0 = desc1.x;
                rect.y0 = desc1.y;
                rect.x1 = desc1.x + gap * 7;
                rect.y1 = desc1.y + gap;
                draw_sprite_rect(&rect, desc1.z, 0xFF505050);
            }
            if (gd_mind_get_dead(id) == 1) {
                desc1.color = 0xFFFF6666;
            } else {
                desc1.color = -1;
            }
            text_render_desc(mind_get_name(st->minds[id].id), &desc1, scale);
            menu_draw_vp_gauge(gap * 7 + x + 4, y, -20.0f, gd_mind_hp_ratio(id), 1);
            sprintf(buf, "%3d", st->minds[id].hp);
            desc2.x = valx + x;
            desc2.y = y - 2;
            draw_string_small(buf, &desc2);
            menu_draw_mp_gauge(gap * 7 + x + 4, y + 12, -20.0f, gd_mind_mp_ratio(id), 1);
            sprintf(buf, "%3d", st->minds[id].mp);
            desc2.x = valx + x;
            desc2.y = y + 10;
            draw_string_small(buf, &desc2);
        } else {
            desc1.color = -1;
            text_render_desc(D_8C08B480[17], &desc1, scale);
        }
        desc1.y += line;
        y += line;
    }
}

void menu_draw_top_commands(int item)
{
    int i;
    int n;
    int unused0;
    int unused1;
    int x;
    int y;
    int unused2;
    TextDesc desc;

    n = 5;
    menu_draw_corner_lines(item);
    menu_get_panel_pos(item, &x, &y);
    x += 12;
    y += 12;
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 0;
    desc.color = -1;
    print_text_desc(D_8C08B480[12], &desc);
    desc.y += 24.0f;
    desc.flags = 1;
    menu_draw_cursor_bar(x, desc.y + g_menu_work->cursor[0] * 24, 96, 24);
    for (i = 0; i < n; i++) {
        desc.color = -1;
        if (i == 3 && gd_has_area_map() == 0) {
            desc.color = 0xFF808080;
        }
        print_text_desc(D_8C08B480[i], &desc);
        desc.y += 24.0f;
    }
}
int menu_item_has_target(int item)
{
    int i;
    int n;
    int id;

    n = menu_b_8C2EDFB0.mem_size;
    g_menu_work->f_BD8 = item_get_effect_kind(item);
    switch (g_menu_work->f_BD8) {
    case 10:
        if (gd_hp_max() != menu_b_8C2EDFB0.exp) {
            return 1;
        }
        for (i = 0; i < n; i++) {
            if ((id = menu_b_8C2EDFB0.roster[i]) >= 0 && gd_mind_needs_hp_heal(id) == 1) {
                return 1;
            }
        }
        break;
    case 11:
        for (i = 0; i < n; i++) {
            if ((id = menu_b_8C2EDFB0.roster[i]) >= 0 && gd_mind_needs_mp_heal(id) == 1) {
                return 1;
            }
        }
        break;
    case 15:
        if (menu_b_8C2EDFB0.flags != 0) {
            return 1;
        }
        break;
    case 14:
        for (i = 0; i < n; i++) {
            if ((id = menu_b_8C2EDFB0.roster[i]) >= 0 && gd_mind_is_dead(id) == 1) {
                return 1;
            }
        }
        break;
    }
    return 0;
}

void menu_apply_item_effect(int item, int mind)
{
    int unused;
    int i;
    int kind;
    int sub;
    int amount;
    int cur;

    kind = item_get_effect_kind(item);
    sub = item_get_scope(item);
    amount = item_get_power(item) * 0.5f;
    g_menu_work->f_BE0 = amount / 10;
    if (g_menu_work->f_BE0 > 30) {
        g_menu_work->f_BE0 = 30;
    }
    cur = g_menu_work->cursor[9];
    i = 0;
    switch (kind) {
    case 10:
        if (sub == 3) {
            for (i = 0; i < menu_b_8C2EDFB0.mem_size + 1; i++) {
                if (g_menu_work->use[i].id >= 0) {
                    g_menu_work->use[i].key = amount;
                }
            }
        } else {
            g_menu_work->use[cur].key = amount;
        }
        break;
    case 11:
        if (sub == 3 || sub == 2) {
            for (i = 1; i < menu_b_8C2EDFB0.mem_size + 1; i++) {
                if (g_menu_work->use[i].id >= 0) {
                    g_menu_work->use[i].key = amount;
                }
            }
        } else {
            g_menu_work->use[cur].key = amount;
        }
        break;
    case 15:
        menu_b_8C2EDFB0.flags = 0;
        break;
    case 14:
        menu_b_8C2EDFB0.minds[mind].dead = 0;
        menu_b_8C2EDFB0.minds[mind].hp = menu_b_8C2EDFB0.minds[mind].hp_max;
        break;
    }
    se_play(170);
}

/* `+240`: the unary plus keeps the constant from being re-associated with `+ 12` (plain
 * `240 + x - wob + 12` folds to x - wob + 252) and keeps 240 as the left operand. */
void menu_draw_item_list(int item, int active)
{
    PlayerStatus *st;
    int x;
    int y;
    int unused0;
    int i;
    int top;
    int unused1;
    int unused2;
    int id;
    char buf[32];
    int flags;
    int unused3;
    TextDesc desc;
    int wob;

    st = &menu_b_8C2EDFB0;
    menu_get_panel_pos(item, &x, &y);
    y += 12;
    flags = 0;
    if (active == 1) {
        wob = nj_sin(B_8C555CE8 * 12 * 65536.0f / 360.0f) * 3.0f;
        sprite_create_c(6, wob + x + 36, y, -20.0f);
        sprite_create_c(7, +240 + x - wob + 12, y, -20.0f);
    }
    print_text_c(D_8C08B868[g_menu_work->cursor[2]], x + 60, y, flags, -1);
    x += 36;
    y += 24;
    if (active == 1) {
        menu_draw_cursor_bar(x - 24, y + g_menu_work->cursor[1] * 24, 264, 24);
    }
    top = g_menu_work->scroll[1] - g_menu_work->cursor[1];
    if (active == 1) {
        menu_draw_scroll_arrows(x + 240, y, 288, top, g_menu_work->f_B70[1], 12);
    }
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    if (g_menu_work->items[0].id != -1) {
        for (i = 0; i < 12; i++) {
            if (i + top >= g_menu_work->f_B70[1]) {
                break;
            }
            id = g_menu_work->items[i + top].id;
            if (item_get_flags(id) & 1) {
                desc.color = -1;
            } else {
                desc.color = 0xFF808080;
            }
            sprite_create_c(menu_item_icon_frame(id), x - 24, desc.y, -20.0f);
            print_text_desc(item_get_name(id), &desc);
            sprintf(buf, "%3d", gd_item_get(id));
            draw_ascii_string(buf, x + 192, desc.y, -20, desc.color);
            desc.y += 24.0f;
        }
    } else {
        desc.x = x + 24;
        desc.y = y + 144;
        print_text_desc(D_8C08B480[22], &desc);
    }
    menu_draw_corner_lines(item);
}

void menu_draw_item_desc(int item)
{
    PlayerStatus *st;
    int x;
    int y;
    int kind;
    int id;
    char buf[16];
    int n;

    st = &menu_b_8C2EDFB0;
    menu_get_panel_pos(item, &x, &y);
    if ((id = g_menu_work->items[g_menu_work->scroll[1]].id) < 0) {
        return;
    }
    x += 24;
    y += 12;
    print_text_c(D_8C08B480[13], x + 144, y, 0, -1);
    y += 24;
    print_text_wrapped0(item_get_desc(id), x, y, 1, -1, 8);
    kind = menu_item_icon_frame(id);
    if (kind == 16 || kind == 17) {
        n = battle_target_scope_text(item_get_scope(id), buf);
        print_text_ex(buf, x + 96, y + 24, -10, 1, n);
    }
    menu_draw_corner_lines(item);
}

void menu_draw_item_targets(int item, int active)
{
    PlayerStatus *st;
    int x;
    int y;
    int i;
    int itemid;
    int unused0;
    int kind;
    int id;
    int w;
    int zero;
    int unused1;
    float scale;
    char buf[8];
    int unused2;
    TextDesc desc1;
    int unused3;
    TextDesc desc2;
    MRect rect;

    st = &menu_b_8C2EDFB0;
    itemid = g_menu_work->items[g_menu_work->scroll[1]].id;
    kind = item_get_scope(itemid);
    menu_get_panel_pos(item, &x, &y);
    x += 12;
    y += 12;
    y += (6 - st->mem_size) * 24;
    scale = 0.8f;
    zero = 0;
    w = scale * 168.0f;
    if (active) {
        if (kind == 2 || kind == 3) {
            if (kind == 3) {
                menu_draw_cursor_bar(x, y, w, 24);
            }
            for (i = 0; i < menu_b_8C2EDFB0.mem_size; i++) {
                menu_draw_cursor_bar(x, (i + 1) * 24 + y, w, 24);
            }
        } else {
            menu_draw_cursor_bar(x, g_menu_work->cursor[9] * 24 + y, w, 24);
        }
    }
    desc1.x = x;
    desc1.y = y;
    desc1.z = -20.0f;
    desc1.flags = 1;
    desc1.color = -1;
    desc2.x = x + w + 64;
    desc2.y = y;
    desc2.z = -20.0f;
    desc2.flags = 5;
    desc2.color = -1;
    if (active) {
        for (i = 0; i < menu_b_8C2EDFB0.mem_size + 1; i++) {
            if (g_menu_work->use[i].id >= 0) {
                rect.x0 = desc1.x;
                rect.y0 = desc1.y + i * 24;
                rect.x1 = desc1.x + scale * 168.0f;
                rect.y1 = desc1.y + (i + 1) * 24;
                draw_sprite_rect(&rect, desc1.z, 0xFF505050);
            }
        }
    }
    if (menu_b_8C2EDFB0.flags) {
        desc1.color = 0xFFFF6666;
    } else {
        desc1.color = -1;
    }
    text_render_desc(D_8C08B480[5], &desc1, scale);
    menu_draw_vp_gauge(x + w, y + 8, -20.0f, (float)st->exp / gd_hp_max(), 3);
    sprintf(buf, "%3d", st->exp);
    desc2.x = x + w + 72;
    desc2.y = y;
    draw_string_small(buf, &desc2);
    sprintf(buf, "%3d", gd_hp_max());
    desc2.x = x + w + 96;
    desc2.y = y + 12;
    draw_string_small(buf, &desc2);
    y += 24;
    desc1.y = y;
    for (i = 0; i < menu_b_8C2EDFB0.mem_size; i++) {
        id = menu_b_8C2EDFB0.roster[i];
        if (id >= 0) {
            if (gd_mind_get_dead(id) == 1) {
                desc1.color = 0xFFFF6666;
            } else {
                desc1.color = -1;
            }
            text_render_desc(mind_get_name(st->minds[id].id), &desc1, scale);
            menu_draw_vp_gauge(x + w, y + 2, -20.0f, gd_mind_hp_ratio(id), 1);
            sprintf(buf, "%3d/%3d", st->minds[id].hp, st->minds[id].hp_max);
            desc2.x = x + w + 48;
            desc2.y = y - 2;
            draw_string_small(buf, &desc2);
            menu_draw_mp_gauge(x + w, y + 14, -20.0f, gd_mind_mp_ratio(id), 1);
            sprintf(buf, "%3d/%3d", st->minds[id].mp, st->minds[id].mp_max);
            desc2.x = x + w + 48;
            desc2.y = y + 10;
            draw_string_small(buf, &desc2);
        } else {
            desc1.color = -1;
            text_render_desc(D_8C08B480[17], &desc1, scale);
        }
        y += 24;
        desc1.y = y;
    }
    menu_draw_corner_lines(item);
}

void menu_draw_item_picture(int item, int id)
{
    int slot;
    int x;
    int y;
    int w;
    int h;
    SpriteUV uv;

    menu_get_panel_pos(item, &x, &y);
    w = menu_d_8C08B4E4[item].w;
    h = menu_d_8C08B4E4[item].h;
    if (g_menu_work->f_BCC) {
        if (file_load_done(g_menu_work->f_BCC) == 1) {
            g_menu_work->f_BCC = 0;
        }
        return;
    }
    if (id < 0) {
        return;
    }
    slot = 32;
    if (tex_slot_ready(slot) == 1) {
        uv.x0 = x;
        uv.y0 = y;
        uv.x1 = x + w;
        uv.y1 = y + h;
        uv.u0 = uv.v0 = 0.0f;
        uv.u1 = uv.v1 = 1.0f;
        draw_sprite_uv_c(&uv, slot, -20.0f, -1);
    }
}

/* `+240`: as menu_draw_item_list. */
void menu_draw_equip_list(int item)
{
    PlayerStatus *gd;
    int x;
    int y;
    int unused0;
    int i;
    int top;
    int unused1;
    int color;
    int id;
    char buf[12];
    int flags;
    int unused2;
    TextDesc desc;
    int wob;

    gd = &menu_b_8C2EDFB0;
    menu_get_panel_pos(item, &x, &y);
    y += 12;
    flags = 0;
    wob = nj_sin(B_8C555CE8 * 12 * 65536.0f / 360.0f) * 3.0f;
    sprite_create_c(6, wob + x + 36, y, -20.0f);
    sprite_create_c(7, +240 + x - wob + 12, y, -20.0f);
    print_text_c(D_8C08B87C[g_menu_work->cursor[4]], x + 60, y, flags, -1);
    x += 36;
    y += 24;
    menu_draw_cursor_bar(x - 24, y + g_menu_work->cursor[3] * 24, 272, 24);
    top = g_menu_work->scroll[3] - g_menu_work->cursor[3];
    color = -1;
    menu_draw_scroll_arrows(x + 264, y, 240, top, g_menu_work->f_B70[3], 10);
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    if (g_menu_work->items[0].id != -1) {
        for (i = 0; i < 10; i++) {
            if (i + top >= g_menu_work->f_B70[3]) {
                break;
            }
            id = g_menu_work->items[i + top].id;
            sprite_create_c(menu_item_icon_frame(id), x - 24, desc.y, -20.0f);
            if (gd_is_item_equipped(id) == 1) {
                sprite_create_c(19, x - 24, desc.y, -19.5f);
            }
            print_text_desc(item_get_name(id), &desc);
            sprintf(buf, "%2d", gd_item_get(id));
            draw_ascii_string(buf, x + 216, desc.y, -20, color);
            desc.y += 24.0f;
        }
    } else {
        desc.x = x + 24;
        desc.y = y + 144;
        print_text_desc(D_8C08B480[22], &desc);
    }
    menu_draw_corner_lines(item);
}
void menu_draw_equip_specs(int item)
{
    PlayerStatus *st;
    int x;
    int y;

    st = &menu_b_8C2EDFB0;
    menu_get_panel_pos(item, &x, &y);
    x += 24;
    y += 12;
    print_text_c(D_8C08B480[14], x + 144, y, 0, -1);
    y += 24;
    print_text_wrapped0(item_get_desc(g_menu_work->items[g_menu_work->scroll[3]].id), x, y, 1, -1, 8);
    menu_draw_corner_lines(item);
}

void menu_draw_stat_diff(int a, int x, int y, int oldv, int newv)
{
    char buf[16];
    int color;
    int w;
    float z;
    char ch;
    int pct;

    if (a >= 100) {
        a -= 100;
        pct = 1;
    } else {
        pct = 0;
    }
    color = -1;
    w = 16;
    z = -20.0f;
    if (pct) {
        sprintf(buf, "%3d%%", oldv);
    } else {
        sprintf(buf, "%3d", oldv);
    }
    draw_ascii_string(buf, x, y, z, color);
    if (pct) {
        sprintf(buf, "%3d%%", newv);
    } else {
        sprintf(buf, "%3d", newv);
    }
    if (oldv != newv) {
        if (oldv < newv) {
            ch = '{';
            color = 0xFF6060FF;
        } else {
            ch = '}';
            color = 0xFFFF6060;
        }
        draw_ascii_char1(ch, w * 4 + x, y, z, color);
    }
    draw_ascii_string(buf, w * 5 + x, y, z, color);
}

void menu_draw_equip_preview(int item)
{
    char b8[8];
    int x;
    int y;
    int w;
    int gap;
    char b16[16];
    short cur[8];
    short nxt[8];
    int unused0;
    int unused1;
    TextDesc desc;

    menu_get_panel_pos(item, &x, &y);
    x += 12;
    y += 12;
    gd_player_get_base_stats(b16);
    gd_equip_get_all(b8);
    gd_equip_bonuses(b8, cur);
    gd_equip_preview_set(b8, g_menu_work->items[g_menu_work->scroll[3]].id);
    gd_equip_bonuses(b8, nxt);
    stat7_clamp(cur);
    stat7_clamp(nxt);
    w = 48;
    gap = 24;
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    draw_ascii_string_desc("Atk", &desc);
    menu_draw_stat_diff(1, desc.x + w, desc.y, cur[0], nxt[0]);
    desc.y += gap;
    draw_ascii_string_desc("Def", &desc);
    menu_draw_stat_diff(1, desc.x + w, desc.y, cur[1], nxt[1]);
    desc.y += gap;
    draw_ascii_string_desc("Spd", &desc);
    menu_draw_stat_diff(1, desc.x + w, desc.y, cur[2], nxt[2]);
    desc.y += gap;
    draw_ascii_string_desc("VP", &desc);
    menu_draw_stat_diff(101, x + w, desc.y, cur[3], nxt[3]);
    menu_draw_corner_lines(item);
}

void menu_draw_ability_cards(int item, Mind *mind)
{
    int x;
    int y;
    int w;
    int h;
    int i;
    int unused0;
    int id;
    int line;
    char buf[16];
    int color;
    int unused1;
    TextDescS desc;
    int unused2;

    menu_d_8C08B4E4[item + 1] = menu_d_8C08B4E4[item];
    x = menu_d_8C08B4E4[item].x;
    y = menu_d_8C08B4E4[item].y;
    w = menu_d_8C08B4E4[item].w;
    h = menu_d_8C08B4E4[item].h;
    item += 1;
    menu_get_panel_pos(item, &x, &y);
    x += 12;
    y += 12;
    line = 24;
    color = -1;
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    desc.scale = 1.0f;
    for (i = 0; i < 5; i++) {
        id = mind->abilities[i];
        if (id < 0) {
            break;
        }
        menu_draw_color_swatch(x, y + 4, -20.0f, battle_ability_tab_color(id));
        desc.x = x + 12;
        desc.y = y;
        print_text_desc(ability_get_name(id), (TextDesc *)&desc);
        desc.x = x;
        desc.y = y + line;
        print_text_wrapped_desc(ability_get_desc(id), &desc, 8);
        desc.color = battle_target_scope_text(ability_get_scope(id), buf);
        desc.x = x + 204;
        desc.y = y + line;
        print_text_desc(buf, (TextDesc *)&desc);
        desc.color = -1;
        sprintf(buf, "MP%3d", ability_get_mp_cost(id));
        desc.x = x + 216;
        desc.y = line * 2 + y;
        draw_ascii_string_desc(buf, (TextDesc *)&desc);
        menu_draw_corner_lines(item);
        y += 78;
        menu_d_8C08B4E4[item].y += 78;
        menu_d_8C08B4E4[item].y0 += 78;
    }
}

void menu_draw_slot_ability_cards(int item, int idx)
{
    menu_draw_ability_cards(item, &g_minds[idx]);
}

void menu_draw_release_effect(int item, int id)
{
    int unused0;
    int x;
    int y;
    int z;
    int unused1;
    TextDescS desc;
    MenuPanel *p;

    p = &menu_d_8C08B4E4[item];
    menu_get_panel_pos(item, &x, &y);
    x += 12;
    y += 12;
    z = -20;
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.flags = 0;
    desc.color = -1;
    print_text_desc(D_8C08B480[21], (TextDesc *)&desc);
    desc.y += 24.0f;
    draw_line(x - 12, desc.y, x + p->w, desc.y, z, menu_b_8C2EDF90.light, menu_b_8C2EDF90.dark);
    desc.scale = 1.0f;
    desc.flags = 1;
    print_text_wrapped_desc(mind_get_release_desc(id), &desc, 8);
    menu_draw_corner_lines(item);
}

void menu_draw_mind_name_panel(int item, int mindid)
{
    PlayerStatus *st;
    int x;
    int y;
    int unused;

    st = &menu_b_8C2EDFB0;
    menu_get_panel_pos(item, &x, &y);
    x += 24;
    y += 12;
    print_text_c(mind_get_name(mindid), x, y, 0, -1);
    menu_draw_corner_lines(item);
}

void menu_draw_slot_name_panel(int item, int idx)
{
    menu_draw_mind_name_panel(item, g_minds[idx].id);
}

void menu_change_state(Task *task, TaskFunc next)
{
    g_menu_work->cur_fn = task->update;
    g_menu_work->next_fn = next;
    task->update = menu_st_transition;
    dennou_slide_set(1.0f, -1.0f / 6.0f);
}

void menu_st_transition(Task *task)
{
    float slide;

    pad_suspend();
    if (dennou_slide_get_speed() < 0.0f) {
        slide = dennou_slide_step();
        if (g_menu_work->cur_fn) {
            g_menu_work->cur_fn(task);
        }
        if (slide <= 0.0f) {
            dennou_slide_set(0.0f, 1.0f / 9.0f);
        }
    } else {
        if (g_menu_work->next_fn) {
            g_menu_work->next_fn(task);
        }
        if (dennou_slide_step() >= 1.0f) {
            dennou_slide_set(1.0f, 0.0f);
            task->update = g_menu_work->next_fn;
        }
    }
}

void menu_st_close(Task *task)
{
    task_kill(task);
}

void menu_st_top(Task *task)
{
    int unused;
    int n;

    draw_dialog_box(0, 0);
    n = 5;
    menu_cursor_move(&g_menu_work->cursor[0], 3, 0, n - 1);
    menu_draw_top_commands(0);
    menu_status_page(1);
    menu_draw_roster_panel(3);
    menu_draw_playtime_panel(22);
    if ((B_8C2EF608.cur->pressed & PAD_Y) | (B_8C2EF608.cur->pressed & PAD_B)) {
        se_play(0x82);
        menu_change_state(task, menu_st_close);
        field_fx_color_fade_start(g_menu_work->fx, 11, 0x606060);
        return;
    }
    if (B_8C2EF608.cur->pressed & PAD_A) {
        switch (g_menu_work->cursor[0]) {
        case 0:
            menu_change_state(task, menu_st_items);
            g_menu_work->f_BD0 = -1;
            menu_reset_cursor_slot(2);
            menu_reset_cursor_slot(1);
            break;
        case 1:
            menu_change_state(task, menu_st_equip);
            g_menu_work->f_BD0 = -1;
            menu_reset_cursor_slot(4);
            menu_reset_cursor_slot(3);
            break;
        case 2:
            if (gd_mind_owned_count()) {
                menu_reset_cursor_slot(5);
                menu_reset_cursor_slot(6);
                menu_reset_cursor_slot(7);
                menu_reset_cursor_slot(8);
                menu_change_state(task, menu_st_minds);
                g_menu_work->f_BDC = 0;
                g_menu_work->f_BC0 = -1;
            } else {
                sys_msg_show(8);
                se_play(0x83);
                return;
            }
            break;
        case 3:
            if (gd_has_area_map() == 1) {
                menu_change_state(task, menu_st_map_wait);
                map_create(&task->user_int);
            } else {
                sys_msg_show(9);
                se_play(0x83);
                return;
            }
            break;
        case 4:
            task->user_int = -1;
            menu_change_state(task, menu_st_database_wait);
            break;
        }
        se_play(0x81);
        return;
    }
}

void menu_st_items(Task *task)
{
    int n;
    int sel;
    short kinds[5] = { 16, 1, 19, 0, 6 };
    int i;

    draw_dialog_box(4, 0);
    sel = 0;
    if (menu_cursor_move(&g_menu_work->cursor[2], 5, 0, 4)) {
        menu_reset_cursor_slot(1);
        sel = 1;
    }
    n = party_get_member(g_menu_work->items, kinds[g_menu_work->cursor[2]]);
    sort_items(0, n, g_menu_work->items);
    g_menu_work->f_B70[1] = n;
    if (n != 0 && sel == 0) {
        menu_scroll_cursor_move(&g_menu_work->cursor[1], &g_menu_work->scroll[1], 32, 16, 0, 11, 0, n - 1);
    }
    sel = g_menu_work->items[g_menu_work->scroll[1]].id;
    menu_load_preview_tex(&g_menu_work->f_BCC, &g_menu_work->f_BD0, sel, 0);
    menu_draw_item_desc(5);
    menu_draw_item_list(4, 1);
    menu_draw_item_picture(8, sel);
    menu_draw_item_targets(7, 0);
    if (n != 0) {
        if (B_8C2EF608.cur->pressed & PAD_A) {
            if (item_get_flags(sel) & 1) {
                if (menu_item_has_target(sel) == 0) {
                    sys_msg_show(10);
                    se_play(0x83);
                    return;
                } else {
                    se_play(0x81);
                    menu_build_item_targets(g_menu_work->use, sel);
                    menu_reset_cursor_slot(9);
                    for (i = 0; i < menu_b_8C2EDFB0.mem_size + 1; i++) {
                        if (g_menu_work->use[i].id >= 0) {
                            g_menu_work->cursor[9] = i;
                            break;
                        }
                    }
                    task->update = menu_st_item_target;
                    return;
                }
            } else {
                se_play(0x83);
                return;
            }
        }
    }
    if (g_menu_work->f_BCC == 0 && (B_8C2EF608.cur->pressed & PAD_B)) {
        se_play(0x82);
        menu_change_state(task, menu_st_top);
    }
}

int menu_build_item_targets(MindSort *list, int item)
{
    int i;
    int cnt;
    int kind;
    int sub;
    int n;
    int id;

    n = menu_b_8C2EDFB0.mem_size;
    for (i = 0; i < 7; i++) {
        list[i].id = -1;
        list[i].key = 0.0f;
    }
    kind = item_get_effect_kind(item);
    sub = item_get_scope(item);
    cnt = 0;
    switch (kind) {
    case 10:
        if (menu_b_8C2EDFB0.exp < gd_hp_max()) {
            list->id = 999;
            cnt++;
        }
        for (i = 0; i < n; i++) {
            if ((id = menu_b_8C2EDFB0.roster[i]) >= 0 && gd_mind_needs_hp_heal(id) == 1) {
                list[(int)(i + 1)].id = id;
                cnt++;
            }
        }
        break;
    case 11:
        for (i = 0; i < n; i++) {
            if ((id = menu_b_8C2EDFB0.roster[i]) >= 0 && gd_mind_needs_mp_heal(id) == 1) {
                list[(int)(i + 1)].id = id;
                cnt++;
            }
        }
        break;
    case 15:
        if (menu_b_8C2EDFB0.flags) {
            list->id = 999;
            cnt++;
        }
        break;
    case 14:
        for (i = 0; i < n; i++) {
            if ((id = menu_b_8C2EDFB0.roster[i]) >= 0 && gd_mind_is_dead(id) == 1) {
                list[(int)(i + 1)].id = id;
                cnt++;
            }
        }
        break;
    }
    return cnt;
}

/* Needs both: cnt declared inside the braced case 1 (a block-local variable) and no `break;` after
 * the last case (found by tools/permute.py). Either alone: NEAR 54 / NEAR 14. */
void menu_st_item_target(Task *task)
{
    int i;
    int unused;
    int it;
    int kind;
    int n;
    int id;
    int sub;
    int amt;

    draw_dialog_box(1, 0);
    it = g_menu_work->items[g_menu_work->scroll[1]].id;
    kind = item_get_effect_kind(it);
    sub = item_get_scope(it);
    n = menu_b_8C2EDFB0.mem_size;
    if (g_menu_work->f_B70[9] == 0) {
        menu_build_item_targets(g_menu_work->use, it);
        g_menu_work->f_B70[9] = 1;
        g_menu_work->state = 0;
    }
    if (sub != 2 && sub != 3 && g_menu_work->state == 0) {
        menu_cursor_move(&g_menu_work->cursor[9], 3, 0, menu_b_8C2EDFB0.mem_size);
    }
    menu_load_preview_tex(&g_menu_work->f_BCC, &g_menu_work->f_BD0, it, 0);
    menu_draw_item_list(4, 0);
    menu_draw_item_picture(8, it);
    menu_draw_item_targets(7, 1);
    menu_draw_item_desc(5);
    switch (g_menu_work->state) {
    case 0:
        if (B_8C2EF608.cur->pressed & PAD_A) {
            if (sub == 2 || sub == 3) {
                menu_apply_item_effect(it, 0);
                g_menu_work->state = 1;
            } else if ((id = g_menu_work->use[g_menu_work->cursor[9]].id) < 0) {
                se_play(0x83);
            } else {
                menu_apply_item_effect(it, id);
                g_menu_work->state = 1;
            }
        } else if (B_8C2EF608.cur->pressed & PAD_B) {
            se_play(0x82);
            task->update = menu_st_items;
        }
        break;
    case 1: {
        int cnt;

        cnt = 0;
        for (i = 0; i < menu_b_8C2EDFB0.mem_size + 1; i++) {
            if ((id = g_menu_work->use[i].id) >= 0) {
                if (g_menu_work->use[i].key > 0.0f) {
                    cnt++;
                    if (g_menu_work->use[i].key >= g_menu_work->f_BE0) {
                        amt = g_menu_work->f_BE0;
                    } else {
                        amt = g_menu_work->use[i].key;
                    }
                    g_menu_work->use[i].key -= amt;
                    switch (kind) {
                    case 10:
                        gd_unit_add_hp(id, amt);
                        if (gd_unit_is_hp_full(id) == 1) {
                            g_menu_work->use[i].key = 0.0f;
                        }
                        break;
                    case 11:
                        gd_mind_add_mp(id, amt);
                        if (gd_mind_is_mp_full(id) == 1) {
                            g_menu_work->use[i].key = 0.0f;
                        }
                        break;
                    }
                }
            }
        }
        if (cnt == 0) {
            g_menu_work->state = 2;
        }
        break;
    }
    case 2:
        g_menu_work->state = 0;
        gd_item_consume(it);
        if (gd_item_get(it) == 0) {
            task->update = menu_st_items;
            if (g_menu_work->items[(int)(g_menu_work->scroll[1] + 1)].id == -1) {
                menu_cursor_step_back(&g_menu_work->cursor[1], &g_menu_work->scroll[1]);
            }
        } else if (menu_build_item_targets(g_menu_work->use, it) == 0) {
            task->update = menu_st_items;
        }
    }
}

void menu_st_equip(Task *task)
{
    int n;
    int moved;
    int id;
    int unused;
    PlayerStatus *st;
    int snd;

    st = &menu_b_8C2EDFB0;
    draw_dialog_box(5, 0);
    n = g_menu_work->cursor[4];
    moved = menu_cursor_move(&g_menu_work->cursor[4], 5, 0, 4);
    if (n != g_menu_work->cursor[4]) {
        menu_reset_cursor_slot(3);
    }
    n = party_get_member(g_menu_work->items, D_8C08B890[g_menu_work->cursor[4]]);
    g_menu_work->f_B70[3] = n;
    if (n != 0 && moved == 0) {
        menu_scroll_cursor_move(&g_menu_work->cursor[3], &g_menu_work->scroll[3], 32, 16, 0, 9, 0, n - 1);
        if (B_8C2EF608.cur->pressed & PAD_A) {
            id = g_menu_work->items[g_menu_work->scroll[3]].id;
            if (gd_equip_toggle(id) == 1) {
                snd = item_type_se(id);
            } else {
                snd = 103;
            }
            se_play(snd);
        }
    }
    id = g_menu_work->items[g_menu_work->scroll[3]].id;
    menu_draw_equip_list(9);
    menu_draw_equipped_slots(2);
    if (n) {
        menu_draw_equip_specs(10);
        menu_draw_equip_preview(11);
        menu_load_preview_tex(&g_menu_work->f_BCC, &g_menu_work->f_BD0, id, 0);
        menu_draw_item_picture(8, id);
    }
    if (g_menu_work->f_BCC == 0 && (B_8C2EF608.cur->pressed & PAD_B)) {
        se_play(0x82);
        menu_change_state(task, menu_st_top);
    }
}

void menu_st_minds(Task *task)
{
    PlayerStatus *st;
    int unused0;
    int cur;
    int sel;
    int unused1;
    int k;
    int moved;
    Mind *card;
    short *abil;

    if (g_menu_work->cursor[6] < 1) {
        draw_dialog_box(2, 0);
    } else {
        draw_dialog_box(3, 0);
    }
    st = &menu_b_8C2EDFB0;
    moved = menu_cursor_move(&g_menu_work->cursor[6], 3, 0, st->mem_size);
    k = g_menu_work->cursor[6];
    if (moved == 0 && k < 1) {
        menu_cursor_move(&g_menu_work->cursor[7], 5, 0, 1);
    }
    menu_draw_field_minds(17);
    menu_draw_memory_list(12);
    menu_draw_mind_caption(17);
    card = 0;
    abil = 0;
    if ((cur = menu_get_selected_mind()) != -1) {
        card = &st->minds[cur];
        abil = card->abilities;
    }
    menu_draw_mind_card(16, card, 0);
    menu_draw_ability_list(15, abil);
    sel = menu_get_selected_mind();
    if (B_8C2EF608.cur->pressed & PAD_A) {
        if ((k = g_menu_work->cursor[6]) < 1) {
            if ((k = menu_b_8C2EDFB0.field_minds[g_menu_work->cursor[7]]) >= 0) {
                menu_b_8C2EDFB0.field_minds[g_menu_work->cursor[7]] = -1;
                se_play(0x81);
            } else {
                se_play(0x83);
            }
        } else if (sel < 0) {
            se_play(0x83);
        } else if ((k = gd_field_pair_find_slot(sel)) >= 0) {
            menu_b_8C2EDFB0.field_minds[k] = -1;
            se_play(0x81);
        } else if ((k = gd_field_pair_first_free()) >= 0) {
            menu_b_8C2EDFB0.field_minds[k] = sel;
            se_play(0x81);
        } else {
            se_play(0x83);
        }
    } else if (B_8C2EF608.cur->pressed & PAD_Y) {
        if (sel < 0) {
            se_play(0x83);
            return;
        }
        se_play(0x81);
        B_8C2EF530 = model_slot_load0(st->minds[sel].id, 0);
        menu_change_state(task, menu_st_mind_detail);
        return;
    } else if (B_8C2EF608.cur->pressed & PAD_B) {
        se_play(0x82);
        menu_change_state(task, menu_st_top);
    }
}

void menu_debug_list_vmu_files(void)
{
    int unused;
    int i;
    char name[16];
    int ret;
    int drive;
    VmuFileInfo info;
    int blocks;

    drive = g_menu_work->cursor[12] * 2 + g_menu_work->cursor[13];
    if ((ret = buFindFirstFile(drive, name)) < 0) {
        return;
    }
    if (buGetFileInfo(drive, name, &info) < 0) {
        return;
    }
    blocks = info.blocks;
    i = 1;
    do {
        njPrint((4 << 16) | (i + 6), "%2d %12s (%3d blks)", i, name, blocks);
        if ((ret = buFindNextFile(drive, name)) < 0) {
            return;
        }
        if (buGetFileInfo(drive, name, &info) < 0) {
            return;
        }
        blocks = info.blocks;
        i++;
    } while (i < 32);
}

void menu_st_wait_sub_done(Task *task)
{
    int unused;

    if (task->user_int) {
        task->update = menu_st_top;
    }
}

void menu_st_database_wait(Task *task)
{
    int unused;

    if (task->user_int == -1) {
        database_create(&task->user_int);
        task->user_int = 0;
    } else if (task->user_int == 1) {
        menu_change_state(task, menu_st_top);
        dennou_slide_set(0.0f, 1.0f / 9.0f);
        task->user_int = 0;
    }
}

void menu_st_map_wait(Task *task)
{
    int unused;

    if (task->user_int == 1) {
        menu_change_state(task, menu_st_top);
        dennou_slide_set(0.0f, 1.0f / 9.0f);
        task->user_int = 0;
    }
}

void menu_st_mind_detail(Task *task)
{
    Vec3f pos;
    Task *m;

    draw_dialog_box(18, 0);
    menu_draw_release_effect(21, g_minds[menu_get_selected_mind()].id);
    menu_draw_slot_ability_cards(18, menu_get_selected_mind());
    menu_draw_slot_name_panel(20, menu_get_selected_mind());
    if (B_8C2EF530) {
        if (file_load_done(B_8C2EF530) == 1) {
            pos.x = -8.5f;
            pos.y = 1.0f;
            pos.z = -5.0f;
            g_menu_work->model = m = model_create(1.0f, 0, pos);
            m->scale.x = 1.0f;
            m->scale.y = 1.0f;
            m->scale.z = 1.0f;
            ((DennouFx *)m->obj)->f_4C = 1.0f;
            B_8C2EF530 = 0;
        } else {
            return;
        }
    }
    if (B_8C2EF608.cur->pressed & (PAD_Y | PAD_B)) {
        se_play(0x82);
        ((DennouFx *)g_menu_work->model->obj)->f_4C = 0.0f;
        model_slot_free(0);
        task_kill(g_menu_work->model);
        menu_change_state(task, menu_st_minds);
    }
}

int party_get_member(MenuSlot *list, int kind)
{
    ItemData *d;
    MenuSlot *out;
    int i;
    int cnt;
    int ok[21];
    unsigned short want;
    unsigned short mask;

    d = g_itemdata;
    out = list;
    cnt = 0;
    want = mask = 0;
    for (i = 0; i < 21; i++) {
        ok[i] = 0;
    }
    switch (kind) {
    case 14:
        for (i = 0; i < 21; i++) {
            ok[i] = 1;
        }
        break;
    case 15:
        ok[10] = ok[11] = ok[12] = ok[13] = 1;
        break;
    case 16:
        for (i = 0; i < 21; i++) {
            ok[i] = 1;
        }
        ok[10] = ok[11] = ok[12] = ok[13] = 0;
        break;
    case 17:
        for (i = 0; i < 21; i++) {
            ok[i] = 1;
        }
        want = mask = 1;
        break;
    case 18:
    case 19:
        for (i = 0; i < 21; i++) {
            ok[i] = 1;
        }
        if (kind == 19) {
            for (i = 10; i < 14; i++) {
                ok[i] = 0;
            }
        }
        ok[1] = 0;
        mask = 3;
        want = 2;
        break;
    case 20:
        for (i = 0; i < 21; i++) {
            ok[i] = 1;
        }
        want = mask = 2;
        break;
    default:
        ok[kind] = 1;
    }
    for (i = 0; i < 144; i++) {
        if (gd_item_get(i) && ok[d->type] == 1 && (d->flags & mask) == want) {
            out->id = d->id;
            out->num = d->f_4E;
            out++;
            cnt++;
        }
        d++;
    }
    out->id = -1;
    return cnt;
}

