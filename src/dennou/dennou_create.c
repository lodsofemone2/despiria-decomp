/* dennou_create.c -- translation unit dennou_create (dennou), 0x8C057DC0-0x8C05E880, 87 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */
/* link: menu_05b820 */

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

/* Mind species data (menu_05aa7c): short fields */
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
int sys_0707a4(void);
void title_create(void);
void *memset(void *p, int c, unsigned int n);
int tex_slot_load_afs(int a, int b, int slot);
void file_065b90(int id, int b);
void tex_slot_free(int slot);
int file_load_done(int id);
void field_047a94(Task *t, int a, int b, int c);
void field_047b24(Task *t, int a, int b, int c);
void field_047c10(Task *t, int a, int b);
void movie_play_afs(int a, int b, int c, char *name);
void movie_07257e(int a, int b);
void movie_07271c(int a, int b);
void movie_0726b4(int a, int b);
void dennou_057eb4(Task *task);
void dennou_update(Task *task);
void dennou_058230(float slide, float speed);
void draw_rect_4color(MRect *rect, float z, int c0, int c1, int c2, int c3);
void menu_0585b6(MenuPanel *p, int *x, int *y, float t);
void sound_06f278(int ch, int b);
void bgm_play(int no, int ch);
void bgm_set_volume(int ch, int vol);
void menu_05854c(void);
void print_number(int code, int x, int y, int digits, int color);
void se_play(int id);
Task *model_create(float scale, int a, Vec3f pos);
void model_slot_free(int slot);
void menu_05d094(int item, int id);
void menu_05d06c(int item, int idx);
void menu_05d210(int item, int idx);
int buFindFirstFile(int drive, char *name);
int buFindNextFile(int drive, char *name);
int buGetFileInfo(int drive, char *name, VmuFileInfo *info);
void njPrint(int loc, const char *fmt, ...);
void menu2_060750(s32 *result);
int menu_059d4c(void);
void menu_05a150(int item);
void menu_059e40(int item);
void menu_05a084(int item);
void menu_draw_mind_card(int item, Mind *mind, int flags);
void menu_05ae08(int item, short *list);
int gamedata_04c05a(void);
int model_slot_load0(int id, int b);
void menu_05e44c(Task *task);
int gamedata_04d010(int id);
int crt_074caa(int id);
void menu_05c600(int item);
void menu_05b038(int item);
void menu_05c970(int item);
void menu_05cb6c(int item);
void menu_05b820(int item, int mind);
void gamedata_04cd20(int id, int amt);
int gamedata_04cdf8(int id);
void gamedata_04ce86(int id, int amt);
int gamedata_04cf04(int id);
void gamedata_04cc84(int item);
void menu_05873c(int *a, int *b);
int party_get_member(MenuSlot *list, int kind);
int menu_05d83c(MindSort *list, int item);
void menu_05da10(Task *task);
void menu_05d35c(Task *task);
void menu_058c4c(int *tex, int *cur, int id, int kind);
void menu_05bda4(int item);
void menu_05ba20(int item, int active);
void menu_05c504(int item, int id);
void menu_05beb4(int item, int active);
int menu_05b6a4(int item);
int menu_0589e4(int *top, int *cur, unsigned int incmask, unsigned int decmask, int tmin, int tmax, int cmin, int cmax);
void draw_dialog_box(int a, int b);
void sound_06ff2a(int id);
int gamedata_04c3cc(void);
void menu3_062164(s32 *result);
void menu_05d238(Task *task, TaskFunc next);
void menu_05d332(Task *task);
void menu_05d5b0(Task *task);
void menu_05de0c(Task *task);
void menu_05dff0(Task *task);
void menu_05e404(Task *task);
void menu_05e398(Task *task);
void menu_05b580(int item);
void menu_status_page(int item);
void menu_05b1a0(int item);
void menu_059748(int item);
int menu_05890c(int *val, int flags, int min, int max);
void menu_058af0(int i);
void pad_064f0c(void);
float dennou_058264(void);
float dennou_058270(void);
char *util_074404(int id);
void menu_05cd8c(int item, Mind *mind);
char *util_0742a2(int id);
short util_0742c8(int id);
short util_0742ea(int id);
void print_text_wrapped_desc(char *text, TextDescS *desc, int lines);
void gamedata_04d232(char *a, int item);
void util_074bf6(short *v);
void menu_05ca18(int a, int x, int y, int oldv, int newv);
void draw_ascii_char1(int ch, int x, int y, int z, int color);
int tex_slot_ready(int slot);
char *util_0740ac(int id);
void print_text_wrapped0(char *text, int x, int y, int flags, int color, int lines);
int battle_target_scope_text(int scope, char *buf);
void print_text_ex(char *text, int x, int y, int z, int flags, int n);
int util_074190(int item);
int util_074100(int item);
int util_074148(int item);
int gamedata_04c28e(int id);
int gamedata_04c2de(int id);
int gamedata_04c32e(int id);
void draw_sprite_rect(MRect *rect, float z, int color);
int gamedata_04c6f0(int id);
float gamedata_04c410(int id);
float gamedata_04c44c(int id);
void draw_string_small(char *text, TextDesc *desc);
int battle_03baa0(int id);
char *util_07427a(int id);
void menu_0584d8(float x, float y, float z, int color);
int gamedata_04c7c8(int id);
int util_074498(int id);
char *util_0749a2(int element);
int gamedata_04c958(Mind *mind);
void draw_sprite_uv_c(SpriteUV *uv, int id, float z, int color);
void draw_hgradient(MRect *rect, float z, int c0, int c1);
void menu_058d90(float x, float y, float z, float val, int idx);
void menu_059540(int x, int y, int w, int h, int style, int c0, int c1, int c2, int c3);
void menu_058c00(int x, int y, int w, int h);
void print_text_c(char *text, int x, int y, int flags, int color);
int util_073432(char *text, int w);
float dennou_05824e(void);
char *util_0743ca(int id);
int gamedata_04bfbe(int id);
void text_render_desc(char *text, TextDesc *desc, float scale);
void menu_059384(MRect *rect, float z, int style, int color, int frame);
void gamedata_04d1be(char *buf);
void gamedata_04d10a(char *buf);
void gamedata_04d31a(char *a, char *b, StatPair *out);
void gamedata_04d45a(char *a, short *out);
int gamedata_04d200(void);
void print_text(char *text, int x, int y, int flags);
void draw_ascii_string_desc(char *text, TextDesc *desc);
void sprite_create_child_a(int a, int b, float x, float y, float z, int color);
char *battle_03a2be(int lv);
int strlen(char *s);
char *strcpy(char *d, char *s);
void menu_058d4c(float x, float y, float z, float val, int idx);
void draw_line(int x0, int y0, int x1, int y1, float z, int c0, int c1);
void format_playtime(char *buf, int t);
void draw_ascii_string(char *s, int x, int y, int z, int color);
void draw_window_frame_inset(MRect *rect, int style, float z, int color);
void menu_0592ec(MRect *rect, int style, int color);
void menu_059338(MRect *rect, float z, int style, int color);
void menu_059414(MBox *box, float z, int style, int color, float scale);
int util_0740d6(int id);
int util_0741fc(int id);
void bgm_stop(int ch);
void util_073b74(int a, int n, void *list);
void draw_gauge(GaugeDesc *g);
void menu_058cb8(float x, float y, float z, float val, int idx, int color);
void menu_058b38(int x, int y, int z, int w, int h);
int menu_058770(int *val, int flags, int min, int max, int mode, int se, int step);
void util_073e6c(void *src, int size, void *dst, int work);
void pos_parse(void);
void tex_upload_from_file(char *buf, int type, int slot, int b);
void field_04773a(Task *task);
void field_047620(Task *task, int a, int color);
void menu_059268(Task *task);
void menu_05d284(Task *task);
void menu_05d35c(Task *task);

/* from src/menu/menu_05b580.c */


extern char *D_8C08B480[];

void menu_059724(int item);
void menu_05861c(int item, int *x, int *y);
void print_text_desc(char *text, TextDesc *desc);
void menu_058c00(int x, int y, int w, int h);
int gamedata_04dffe(void);
/* from src/menu/menu_05c600.c */



extern unsigned int B_8C555CE8;   /* frame counter */
extern char *D_8C08B87C[];
extern char *D_8C08B480[];        /* menu strings */
extern char D_8C0799AC[];         /* "%d"-style count format */

void menu_05861c(int item, int *x, int *y);
float nj_sin(int angle);
void sprite_create_c(int id, float x, float y, float z);
void print_text_c(char *text, int x, int y, int flags, int color);
void menu_058c00(int x, int y, int w, int h);
void menu_058680(int x, int y, int w, int top, int count, int rows);
int menu_0591bc(int id);
int gamedata_04cfc0(int id);
char *util_074088(int id);
void print_text_desc(char *text, TextDesc *desc);
int gd_item_get(int id);
int sprintf(char *buf, const char *fmt, ...);
void draw_ascii_string(char *s, int x, int y, int z, int color);
void menu_059724(int item);

void dennou_create(void)
{
    Task *task;
    int unused0;
    int unused1;
    int id;

    if (sys_0707a4() & 1) {
        title_create();
        return;
    }
    task = task_create(0, 12, dennou_update, dennou_057eb4, 9, 0, 3, 0);
    dennou_b_8C2EF520 = task->work;
    memset(dennou_b_8C2EF520, 0, 12);
    task->user_int = 0;
    dennou_b_8C2EF520->tex = id = tex_slot_load_afs(8, 4, 28);
    file_065b90(id, 1);
    dennou_b_8C2EF520->tex |= id = tex_slot_load_afs(8, 5, 29);
    file_065b90(id, 1);
    dennou_b_8C2EF520->tex |= id = tex_slot_load_afs(8, 6, 30);
    file_065b90(id, 1);
}

void dennou_057eb4(Task *task)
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
        field_047a94(dennou_b_8C2EF520->task, 15, 150, 15);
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
        field_047b24(dennou_b_8C2EF520->task, 15, 60, 15);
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
        field_047a94(dennou_b_8C2EF520->task, 15, 90, 15);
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
        movie_07257e(0, 0);
        movie_07271c(0, 1);
        movie_0726b4(0, 1);
        dennou_b_8C2EF520->task = task_create(0, 208, 0, 0, 9, 0, 3, 0);
        field_047c10(dennou_b_8C2EF520->task, 0, 15);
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
void dennou_058230(float slide, float speed)
{
    g_dennou_slide = slide;
    g_dennou_slide_speed = speed;
}

float dennou_05824e(void)
{
    return g_dennou_slide;
}

float dennou_058264(void)
{
    return g_dennou_slide_speed;
}

float dennou_058270(void)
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

    task = task_create(0, 0xBF0, menu_05d284, menu_059268, 9, 0, 3, 0);
    if (task == 0) {
        return 0;
    }
    task->user_ptr = arg;
    g_menu_work = task->work;
    memset(g_menu_work, 0, 0xBF0);
    g_menu_work->next_fn = menu_05d35c;
    dennou_058230(0.0f, 1.0f / 9.0f);
    sound_06f278(0, 1);
    sound_06f278(1, 1);
    bgm_play(27, 2);
    bgm_set_volume(2, 150);
    menu_05854c();
    util_073e6c(D_8C08D510, 0, _nj_texture_buffer_st, 0x7FFFFFFF);
    pos_parse();
    tex_upload_from_file(_nj_texture_buffer_st, 1, 31, 0);
    B_8C17AAD8[0].f_0C = 0;
    fx = task_create(0, 208, field_04773a, 0, 1, 31, 3, 0);
    g_menu_work->fx = fx;
    ((DennouFx *)fx->obj)->busy = 1;
    ((DennouFx *)fx->obj)->f_4C = 0.0f;
    ((DennouFx *)fx->obj)->sx = ((DennouFx *)fx->obj)->sy = ((DennouFx *)fx->obj)->sz = 0.5f;
    fx->pos.z = -90.0f;
    fx->scale.x = 2.5f;
    fx->scale.y = 2.5f;
    fx->scale.z = 0.0f;
    field_047620(fx, 9, 0xFFA0A0A0);
    return task;
}
void menu_058490(void)
{
    MRect rect;

    rect.x0 = 0;
    rect.y0 = 0;
    rect.x1 = 640;
    rect.y1 = 480;
    draw_rect_4color(&rect, -90.0f, 0xC0010101, 0xC0010101, 0xC0010101, 0xC0010101);
}

void menu_0584d8(float x, float y, float z, int color)
{
    MRect rect;

    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = x + 10.0f;
    rect.y1 = y + 16.0f;
    draw_rect_4color(&rect, z, color, color, color, color);
}

void menu_05854c(void)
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

void menu_0585b6(MenuPanel *p, int *x, int *y, float t)
{
    *x = ((float)p->x - p->x0) * t + p->x0;
    *y = ((float)p->y - p->y0) * t + p->y0;
}

void menu_05861c(int item, int *x, int *y)
{
    menu_0585b6(&menu_d_8C08B4E4[item], x, y, g_dennou_slide);
}

void menu_05864c(int item, int *x, int *y)
{
    *x = menu_d_8C08B4E4[item].x;
    *y = menu_d_8C08B4E4[item].y;
}

void menu_058680(int x, int y, int h, int top, int count, int rows)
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

void menu_05873c(int *a, int *b)
{
    if (*a > 0) {
        (*a)--;
    }
    if (*b > 0) {
        (*b)--;
    }
}

int menu_058770(int *val, int flags, int min, int max, int mode, int se, int step)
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

int menu_05890c(int *val, int flags, int min, int max)
{
    return menu_058770(val, flags, min, max, 1, 0x80, 1);
}

int menu_058942(int *val, int flags, int min, int max, int se)
{
    return menu_058770(val, flags, min, max, 1, se, 1);
}

int menu_058976(int *val, int flags, int min, int max, int step)
{
    return menu_058770(val, flags, min, max, 1, 0x80, step);
}

int menu_0589ae(int *val, int flags, int min, int max)
{
    return menu_058770(val, flags, min, max, 0, -1, 1);
}

int menu_0589e4(int *top, int *cur, unsigned int incmask, unsigned int decmask, int tmin, int tmax, int cmin, int cmax)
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

void menu_058af0(int i)
{
    g_menu_work->cursor[i] = 0;
    g_menu_work->scroll[i] = 0;
    g_menu_work->f_B70[i] = 0;
}

/* The rect is filled by ONE comma expression (a SET_RECT-style macro in the original): as four
 * statements, h lands in r2 instead of r3 before the pool dump (was NEAR 8; map pass 3). */
void menu_058b38(int x, int y, int z, int w, int h)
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

void menu_058c00(int x, int y, int w, int h)
{
    menu_058b38(x, y, -25, w, h);
}

void menu_058c26(int x, int y, int z, int w, int h)
{
    menu_058b38(x, y, z, w, h);
}

void menu_058c4c(int *tex, int *cur, int id, int kind)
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

void menu_058cb8(float x, float y, float z, float val, int idx, int color)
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

void menu_058d4c(float x, float y, float z, float val, int idx)
{
    menu_058cb8(x, y, z, val, idx, 0xFF30A030);
}

void menu_058d90(float x, float y, float z, float val, int idx)
{
    menu_058cb8(x, y, z, val, idx, 0xFF3030A0);
}

int menu_058dd4(MindSort *list, int mode)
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
    util_073b74(0, n, list);
    for (i = 0; i < n; i++) {
        list[i].key = p[list[i].id].id;
    }
    return n;
}

int menu_059176(int one)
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

int menu_0591bc(int id)
{
    int kind;

    switch (kind = util_0740d6(id)) {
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
    if ((util_0741fc(id) & 1 | 2) == 2) {
        return 17;
    }
    return 18;
}

void menu_059268(Task *task)
{
    sound_06f278(0, 0);
    sound_06f278(1, 0);
    bgm_stop(2);
    tex_slot_free(32);
    tex_slot_free(31);
    *(int *)task->user_ptr = 1;
    if (g_menu_work->fx != 0) {
        task_kill(g_menu_work->fx);
        ((DennouFx *)g_menu_work->fx->obj)->busy = 0;
    }
}

void menu_0592ec(MRect *rect, int style, int color)
{
    draw_rect_4color(rect, -40.0f, color, color, color, color);
    draw_window_frame_inset(rect, style, -30.0f, -1);
}

void menu_059338(MRect *rect, float z, int style, int color)
{
    draw_rect_4color(rect, z, color, color, color, color);
    draw_window_frame_inset(rect, style, z + 1.0f, -1);
}

void menu_059384(MRect *rect, float z, int style, int color, int frame)
{
    draw_rect_4color(rect, z, color, color, color, color);
    draw_window_frame_inset(rect, style, z + 1.0f, frame);
}

void menu_0593d4(MBox *box, int style, int color)
{
    MRect rect;

    rect.x0 = box->x;
    rect.y0 = box->y;
    rect.x1 = box->x + box->w;
    rect.y1 = box->y + box->h;
    menu_0592ec(&rect, style, color);
}

/* The rect is filled by one comma expression (map pass 3; four statements were NEAR). */
void menu_059414(MBox *box, float z, int style, int color, float scale)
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
    menu_059338(&rect, z, style, color);
}

void menu_059518(MBox *box, int style, int color, float scale)
{
    menu_059414(box, -40.0f, style, color, scale);
}

void menu_059540(int x, int y, int w, int h, int style, int c0, int c1, int c2, int c3)
{
    MRect rect;

    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = x + w;
    rect.y1 = y + h;
    draw_rect_4color(&rect, -40.0f, c0, c1, c2, c3);
    draw_window_frame_inset(&rect, style, -30.0f, -1);
}

void menu_0595a8(int item, MenuPanel *tab, float z)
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
    menu_05861c(item, &x, &y);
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

void menu_059724(int item)
{
    menu_0595a8(item, menu_d_8C08B4E4, g_dennou_slide);
}

void menu_059748(int item)
{
    char buf[32];
    int x;
    int y;

    menu_05861c(item, &x, &y);
    x += 12;
    y += 12;
    format_playtime(buf, g_play_time);
    draw_ascii_string(buf, x, y, -20, -1);
    menu_059724(item);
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
    menu_059724(item);
    menu_05861c(item, &x, &y);
    w = menu_d_8C08B4E4[item].w - 24;
    x += 12;
    y += 12;
    gamedata_04d1be(b34);
    gamedata_04d10a(b24);
    gamedata_04d31a(b24, b34, &b44);
    gamedata_04d45a(b24, b54);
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
    maxexp = gamedata_04d200();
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
    menu_058d4c(x + 96, desc.y, z, (float)st->exp / maxexp, 0);
    desc.y += gap;
    draw_ascii_string_desc("Exp.", &desc);
    desc.y += gap;
    sprintf(text, "%5d/", st->f_14);
    if (st->lv < 99) {
        sprintf(&text[6], "%5d", battle_03a2be(st->lv));
    } else {
        strcpy(&text[6], "-----");
    }
    draw_ascii_string(text, x + 32, desc.y, z, -1);
    desc.y += gap;
    sprintf(text, "$     %7d", st->f_18);
    draw_ascii_string_desc(text, &desc);
    desc.y += line;
}

int menu_059d4c(void)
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

int func_8c059da0(int id)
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

void menu_059e40(int item)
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
    menu_05861c(item, &x, &y);
    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = menu_d_8C08B4E4[item].w + x;
    rect.y1 = st->mem_size * 20 + y + 24;
    menu_059384(&rect, -30.0f, 6, 0xC0020202, 0xFFC07010);
    sprite_create_child_a(6, 35, x, y - 20, -20.0f, 0xFFC07010);
    x += 12;
    y += 12;
    gap = 20;
    scale = gap / 24.0f;
    if ((i = g_menu_work->cursor[6]) >= 1) {
        menu_058c00(x, (i - 1) * gap + y, gap * 7, gap);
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
            text = util_0743ca(st->minds[id].id);
            if (gamedata_04bfbe(id) < 0) {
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

void menu_05a084(int item)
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
    slide = dennou_05824e();
    if (slide != 1.0f) {
        return;
    }
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.flags = 1;
    desc.color = -1;
    desc.x = util_073432(D_8C08B480[23], w) + x;
    print_text_desc(D_8C08B480[23], &desc);
    desc.y += 24.0f;
    desc.x = util_073432(D_8C08B480[24], w) + x;
    print_text_desc(D_8C08B480[24], &desc);
}

void menu_05a150(int item)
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
    menu_05861c(item, &x, &y);
    print_text_c(D_8C08B480[15], x, y - 24, 1, -1);
    c0 = c1 = 0xC0020202;
    x += 12;
    y += 12;
    y += 2;
    gap = 20;
    scale = gap / 24.0f;
    if (g_menu_work->cursor[6] < 1) {
        menu_058c00(g_menu_work->cursor[7] * gap * 8 + x, y, gap * 7, gap);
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
        menu_059540(i * gap * 8 + x - 4, y - 4, gap * 7 + 8, gap + 8, 1, c0, c0, c1, c1);
        if (id < 0) {
            text = D_8C08B4C4[0];
            desc.color = -1;
        } else {
            text = util_0743ca(st->minds[id].id);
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

    menu_05861c(item, &x, &y);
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
    menu_059724(item);
    if (mind == 0) {
        desc.x = x + 48;
        desc.y = y + 96;
        desc.flags = 1;
        print_text_desc(D_8C08B480[16], &desc);
        return;
    }
    y += line;
    col = 96;
    sprintf(buf, "Lv %2d", util_074498(mind->id) + 1);
    draw_ascii_string(buf, x, y, z, -1);
    draw_ascii_string("EL", x + col, y, z, -1);
    print_text_c(util_0749a2(mind->element), x + col + 88, y, 1, -1);
    y += line;
    {
        SpriteUV uv;
        MRect rect;
        int cols[7] = {
            0xFFFF00FF, 0xFF0000FF, 0xFF00A064, 0xFFE8A000, 0xFFE00028, 0xFFA0A6A6, 0xFFFFE438
        };
        int grade;

        grade = gamedata_04c958(mind);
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
    menu_058d4c(x + 112, y + 8, z, (float)mind->hp / mind->hp_max, 2);
    y += 16;
    sprintf(buf, "MP    %3d/%3d", mind->mp, mind->mp_max);
    if (flags & 16) {
        color = 0xFFF08080;
    } else {
        color = -1;
    }
    draw_ascii_string(buf, x, y, z, color);
    y += 16;
    menu_058d90(x + 112, y + 8, z, (float)mind->mp / mind->mp_max, 2);
    y += 16;
}

void menu_05aa7c(int item, MindDef *def)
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
    menu_05861c(item, &x, &y);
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
    menu_059724(item);
    desc.flags = 1;
    if (def == 0) {
        desc.x = x + 48;
        desc.y = y + 72;
        print_text_desc(D_8C08B480[16], &desc);
        return;
    }
    if (gamedata_04c7c8(def->id) == 0) {
        desc.x = x + 24;
        desc.y = y + 72;
        print_text_desc(D_8C08B480[20], &desc);
        return;
    }
    sprintf(buf, "Lv %2d", util_074498(def->id) + 1);
    draw_ascii_string(buf, x, y, -10, -1);
    draw_ascii_string("EL", x + col, y, -10, -1);
    print_text_c(util_0749a2(def->element), x + col + 80, y, 1, -1);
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

void menu_05ae08(int item, short *list)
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
    menu_05861c(item, &x, &y);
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
    menu_059724(item);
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
            menu_0584d8(x, desc.y + 4.0f, z, battle_03baa0(id));
            text = util_07427a(id);
            print_text_desc(util_07427a(id), &desc);
        }
    }
}

void menu_05b038(int item)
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
    menu_059724(item);
    menu_05861c(item, &x, &y);
    x += 12;
    y += 12;
    line = 24;
    if (st->equip[0] == -1) {
        texts[0] = D_8C08B480[18];
    } else {
        texts[0] = util_074088(st->equip[0]);
    }
    if (st->equip[1] == -1) {
        texts[1] = D_8C08B480[18];
    } else {
        texts[1] = util_074088(st->equip[1]);
    }
    if (st->equip[2] == -1) {
        texts[2] = D_8C08B480[18];
    } else {
        texts[2] = util_074088(st->equip[2]);
    }
    if (st->equip[3] == -1) {
        texts[3] = D_8C08B480[18];
    } else {
        texts[3] = util_074088(st->equip[3]);
    }
    for (i = 0; i < 4; i++) {
        sprite_create_c(icons[i], x, y, -20.0f);
        print_text(texts[i], x + 24, y, 1);
        y += line;
    }
}

void menu_05b1a0(int item)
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
    menu_05861c(item, &x, &y);
    menu_059724(item);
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
            if (gamedata_04bfbe(id) >= 0) {
                rect.x0 = desc1.x;
                rect.y0 = desc1.y;
                rect.x1 = desc1.x + gap * 7;
                rect.y1 = desc1.y + gap;
                draw_sprite_rect(&rect, desc1.z, 0xFF505050);
            }
            if (gamedata_04c6f0(id) == 1) {
                desc1.color = 0xFFFF6666;
            } else {
                desc1.color = -1;
            }
            text_render_desc(util_0743ca(st->minds[id].id), &desc1, scale);
            menu_058d4c(gap * 7 + x + 4, y, -20.0f, gamedata_04c410(id), 1);
            sprintf(buf, "%3d", st->minds[id].hp);
            desc2.x = valx + x;
            desc2.y = y - 2;
            draw_string_small(buf, &desc2);
            menu_058d90(gap * 7 + x + 4, y + 12, -20.0f, gamedata_04c44c(id), 1);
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

void menu_05b580(int item)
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
    menu_059724(item);
    menu_05861c(item, &x, &y);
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
    menu_058c00(x, desc.y + g_menu_work->cursor[0] * 24, 96, 24);
    for (i = 0; i < n; i++) {
        desc.color = -1;
        if (i == 3 && gamedata_04dffe() == 0) {
            desc.color = 0xFF808080;
        }
        print_text_desc(D_8C08B480[i], &desc);
        desc.y += 24.0f;
    }
}
int menu_05b6a4(int item)
{
    int i;
    int n;
    int id;

    n = menu_b_8C2EDFB0.mem_size;
    g_menu_work->f_BD8 = util_074148(item);
    switch (g_menu_work->f_BD8) {
    case 10:
        if (gamedata_04d200() != menu_b_8C2EDFB0.exp) {
            return 1;
        }
        for (i = 0; i < n; i++) {
            if ((id = menu_b_8C2EDFB0.roster[i]) >= 0 && gamedata_04c28e(id) == 1) {
                return 1;
            }
        }
        break;
    case 11:
        for (i = 0; i < n; i++) {
            if ((id = menu_b_8C2EDFB0.roster[i]) >= 0 && gamedata_04c2de(id) == 1) {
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
            if ((id = menu_b_8C2EDFB0.roster[i]) >= 0 && gamedata_04c32e(id) == 1) {
                return 1;
            }
        }
        break;
    }
    return 0;
}

void menu_05b820(int item, int mind)
{
    int unused;
    int i;
    int kind;
    int sub;
    int amount;
    int cur;

    kind = util_074148(item);
    sub = util_074190(item);
    amount = util_074100(item) * 0.5f;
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

/* NEAR 24: only the constant fold of `240 + x - wob + 12` (ours: x - wob + 252; ROM keeps 240 and
 * +12 apart, same as menu_05c600); rest of the diff is the pool shift. Tried x + 240 ..., parens,
 * (int) casts on each part. fix2/sys also tried (all fold or load 240 first): long/Sint32 x, wob,
 * 240L/12L, (short)/(char)/(unsigned short) constants, `- (wob - 12)`, `+ (12 - wob)`,
 * `240 - (wob - x)`, (&x)[0], *&x, volatile x/wob, unsigned forms ((int)(240U + x), (unsigned)x:
 * NEAR 3 but 240 loaded before x; ROM loads x first and adds into 240's register, which our SHC
 * only does when x is the more complex operand). */
void menu_05ba20(int item, int active)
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
    menu_05861c(item, &x, &y);
    y += 12;
    flags = 0;
    if (active == 1) {
        wob = nj_sin(B_8C555CE8 * 12 * 65536.0f / 360.0f) * 3.0f;
        sprite_create_c(6, wob + x + 36, y, -20.0f);
        sprite_create_c(7, 240 + x - wob + 12, y, -20.0f);
    }
    print_text_c(D_8C08B868[g_menu_work->cursor[2]], x + 60, y, flags, -1);
    x += 36;
    y += 24;
    if (active == 1) {
        menu_058c00(x - 24, y + g_menu_work->cursor[1] * 24, 264, 24);
    }
    top = g_menu_work->scroll[1] - g_menu_work->cursor[1];
    if (active == 1) {
        menu_058680(x + 240, y, 288, top, g_menu_work->f_B70[1], 12);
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
            if (util_0741fc(id) & 1) {
                desc.color = -1;
            } else {
                desc.color = 0xFF808080;
            }
            sprite_create_c(menu_0591bc(id), x - 24, desc.y, -20.0f);
            print_text_desc(util_074088(id), &desc);
            sprintf(buf, "%3d", gd_item_get(id));
            draw_ascii_string(buf, x + 192, desc.y, -20, desc.color);
            desc.y += 24.0f;
        }
    } else {
        desc.x = x + 24;
        desc.y = y + 144;
        print_text_desc(D_8C08B480[22], &desc);
    }
    menu_059724(item);
}

void menu_05bda4(int item)
{
    PlayerStatus *st;
    int x;
    int y;
    int kind;
    int id;
    char buf[16];
    int n;

    st = &menu_b_8C2EDFB0;
    menu_05861c(item, &x, &y);
    if ((id = g_menu_work->items[g_menu_work->scroll[1]].id) < 0) {
        return;
    }
    x += 24;
    y += 12;
    print_text_c(D_8C08B480[13], x + 144, y, 0, -1);
    y += 24;
    print_text_wrapped0(util_0740ac(id), x, y, 1, -1, 8);
    kind = menu_0591bc(id);
    if (kind == 16 || kind == 17) {
        n = battle_target_scope_text(util_074190(id), buf);
        print_text_ex(buf, x + 96, y + 24, -10, 1, n);
    }
    menu_059724(item);
}

void menu_05beb4(int item, int active)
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
    kind = util_074190(itemid);
    menu_05861c(item, &x, &y);
    x += 12;
    y += 12;
    y += (6 - st->mem_size) * 24;
    scale = 0.8f;
    zero = 0;
    w = scale * 168.0f;
    if (active) {
        if (kind == 2 || kind == 3) {
            if (kind == 3) {
                menu_058c00(x, y, w, 24);
            }
            for (i = 0; i < menu_b_8C2EDFB0.mem_size; i++) {
                menu_058c00(x, (i + 1) * 24 + y, w, 24);
            }
        } else {
            menu_058c00(x, g_menu_work->cursor[9] * 24 + y, w, 24);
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
    menu_058d4c(x + w, y + 8, -20.0f, (float)st->exp / gamedata_04d200(), 3);
    sprintf(buf, "%3d", st->exp);
    desc2.x = x + w + 72;
    desc2.y = y;
    draw_string_small(buf, &desc2);
    sprintf(buf, "%3d", gamedata_04d200());
    desc2.x = x + w + 96;
    desc2.y = y + 12;
    draw_string_small(buf, &desc2);
    y += 24;
    desc1.y = y;
    for (i = 0; i < menu_b_8C2EDFB0.mem_size; i++) {
        id = menu_b_8C2EDFB0.roster[i];
        if (id >= 0) {
            if (gamedata_04c6f0(id) == 1) {
                desc1.color = 0xFFFF6666;
            } else {
                desc1.color = -1;
            }
            text_render_desc(util_0743ca(st->minds[id].id), &desc1, scale);
            menu_058d4c(x + w, y + 2, -20.0f, gamedata_04c410(id), 1);
            sprintf(buf, "%3d/%3d", st->minds[id].hp, st->minds[id].hp_max);
            desc2.x = x + w + 48;
            desc2.y = y - 2;
            draw_string_small(buf, &desc2);
            menu_058d90(x + w, y + 14, -20.0f, gamedata_04c44c(id), 1);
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
    menu_059724(item);
}

void menu_05c504(int item, int id)
{
    int slot;
    int x;
    int y;
    int w;
    int h;
    SpriteUV uv;

    menu_05861c(item, &x, &y);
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

/* NEAR: same constant fold as menu_05ba20 (`240 + x - wob + 12`). */
void menu_05c600(int item)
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
    menu_05861c(item, &x, &y);
    y += 12;
    flags = 0;
    wob = nj_sin(B_8C555CE8 * 12 * 65536.0f / 360.0f) * 3.0f;
    sprite_create_c(6, wob + x + 36, y, -20.0f);
    sprite_create_c(7, 240 + x - wob + 12, y, -20.0f);
    print_text_c(D_8C08B87C[g_menu_work->cursor[4]], x + 60, y, flags, -1);
    x += 36;
    y += 24;
    menu_058c00(x - 24, y + g_menu_work->cursor[3] * 24, 272, 24);
    top = g_menu_work->scroll[3] - g_menu_work->cursor[3];
    color = -1;
    menu_058680(x + 264, y, 240, top, g_menu_work->f_B70[3], 10);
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
            sprite_create_c(menu_0591bc(id), x - 24, desc.y, -20.0f);
            if (gamedata_04cfc0(id) == 1) {
                sprite_create_c(19, x - 24, desc.y, -19.5f);
            }
            print_text_desc(util_074088(id), &desc);
            sprintf(buf, "%2d", gd_item_get(id));
            draw_ascii_string(buf, x + 216, desc.y, -20, color);
            desc.y += 24.0f;
        }
    } else {
        desc.x = x + 24;
        desc.y = y + 144;
        print_text_desc(D_8C08B480[22], &desc);
    }
    menu_059724(item);
}
void menu_05c970(int item)
{
    PlayerStatus *st;
    int x;
    int y;

    st = &menu_b_8C2EDFB0;
    menu_05861c(item, &x, &y);
    x += 24;
    y += 12;
    print_text_c(D_8C08B480[14], x + 144, y, 0, -1);
    y += 24;
    print_text_wrapped0(util_0740ac(g_menu_work->items[g_menu_work->scroll[3]].id), x, y, 1, -1, 8);
    menu_059724(item);
}

void menu_05ca18(int a, int x, int y, int oldv, int newv)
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

void menu_05cb6c(int item)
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

    menu_05861c(item, &x, &y);
    x += 12;
    y += 12;
    gamedata_04d1be(b16);
    gamedata_04d10a(b8);
    gamedata_04d45a(b8, cur);
    gamedata_04d232(b8, g_menu_work->items[g_menu_work->scroll[3]].id);
    gamedata_04d45a(b8, nxt);
    util_074bf6(cur);
    util_074bf6(nxt);
    w = 48;
    gap = 24;
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    draw_ascii_string_desc("Atk", &desc);
    menu_05ca18(1, desc.x + w, desc.y, cur[0], nxt[0]);
    desc.y += gap;
    draw_ascii_string_desc("Def", &desc);
    menu_05ca18(1, desc.x + w, desc.y, cur[1], nxt[1]);
    desc.y += gap;
    draw_ascii_string_desc("Spd", &desc);
    menu_05ca18(1, desc.x + w, desc.y, cur[2], nxt[2]);
    desc.y += gap;
    draw_ascii_string_desc("VP", &desc);
    menu_05ca18(101, x + w, desc.y, cur[3], nxt[3]);
    menu_059724(item);
}

void menu_05cd8c(int item, Mind *mind)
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
    menu_05861c(item, &x, &y);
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
        menu_0584d8(x, y + 4, -20.0f, battle_03baa0(id));
        desc.x = x + 12;
        desc.y = y;
        print_text_desc(util_07427a(id), (TextDesc *)&desc);
        desc.x = x;
        desc.y = y + line;
        print_text_wrapped_desc(util_0742a2(id), &desc, 8);
        desc.color = battle_target_scope_text(util_0742c8(id), buf);
        desc.x = x + 204;
        desc.y = y + line;
        print_text_desc(buf, (TextDesc *)&desc);
        desc.color = -1;
        sprintf(buf, "MP%3d", util_0742ea(id));
        desc.x = x + 216;
        desc.y = line * 2 + y;
        draw_ascii_string_desc(buf, (TextDesc *)&desc);
        menu_059724(item);
        y += 78;
        menu_d_8C08B4E4[item].y += 78;
        menu_d_8C08B4E4[item].y0 += 78;
    }
}

void menu_05d06c(int item, int idx)
{
    menu_05cd8c(item, &g_minds[idx]);
}

void menu_05d094(int item, int id)
{
    int unused0;
    int x;
    int y;
    int z;
    int unused1;
    TextDescS desc;
    MenuPanel *p;

    p = &menu_d_8C08B4E4[item];
    menu_05861c(item, &x, &y);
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
    print_text_wrapped_desc(util_074404(id), &desc, 8);
    menu_059724(item);
}

void menu_05d1a4(int item, int mindid)
{
    PlayerStatus *st;
    int x;
    int y;
    int unused;

    st = &menu_b_8C2EDFB0;
    menu_05861c(item, &x, &y);
    x += 24;
    y += 12;
    print_text_c(util_0743ca(mindid), x, y, 0, -1);
    menu_059724(item);
}

void menu_05d210(int item, int idx)
{
    menu_05d1a4(item, g_minds[idx].id);
}

void menu_05d238(Task *task, TaskFunc next)
{
    g_menu_work->cur_fn = task->update;
    g_menu_work->next_fn = next;
    task->update = menu_05d284;
    dennou_058230(1.0f, -1.0f / 6.0f);
}

void menu_05d284(Task *task)
{
    float slide;

    pad_064f0c();
    if (dennou_058264() < 0.0f) {
        slide = dennou_058270();
        if (g_menu_work->cur_fn) {
            g_menu_work->cur_fn(task);
        }
        if (slide <= 0.0f) {
            dennou_058230(0.0f, 1.0f / 9.0f);
        }
    } else {
        if (g_menu_work->next_fn) {
            g_menu_work->next_fn(task);
        }
        if (dennou_058270() >= 1.0f) {
            dennou_058230(1.0f, 0.0f);
            task->update = g_menu_work->next_fn;
        }
    }
}

void menu_05d332(Task *task)
{
    task_kill(task);
}

void menu_05d35c(Task *task)
{
    int unused;
    int n;

    draw_dialog_box(0, 0);
    n = 5;
    menu_05890c(&g_menu_work->cursor[0], 3, 0, n - 1);
    menu_05b580(0);
    menu_status_page(1);
    menu_05b1a0(3);
    menu_059748(22);
    if ((B_8C2EF608.cur->pressed & PAD_Y) | (B_8C2EF608.cur->pressed & PAD_B)) {
        se_play(0x82);
        menu_05d238(task, menu_05d332);
        field_047620(g_menu_work->fx, 11, 0x606060);
        return;
    }
    if (B_8C2EF608.cur->pressed & PAD_A) {
        switch (g_menu_work->cursor[0]) {
        case 0:
            menu_05d238(task, menu_05d5b0);
            g_menu_work->f_BD0 = -1;
            menu_058af0(2);
            menu_058af0(1);
            break;
        case 1:
            menu_05d238(task, menu_05de0c);
            g_menu_work->f_BD0 = -1;
            menu_058af0(4);
            menu_058af0(3);
            break;
        case 2:
            if (gamedata_04c3cc()) {
                menu_058af0(5);
                menu_058af0(6);
                menu_058af0(7);
                menu_058af0(8);
                menu_05d238(task, menu_05dff0);
                g_menu_work->f_BDC = 0;
                g_menu_work->f_BC0 = -1;
            } else {
                sound_06ff2a(8);
                se_play(0x83);
                return;
            }
            break;
        case 3:
            if (gamedata_04dffe() == 1) {
                menu_05d238(task, menu_05e404);
                menu3_062164(&task->user_int);
            } else {
                sound_06ff2a(9);
                se_play(0x83);
                return;
            }
            break;
        case 4:
            task->user_int = -1;
            menu_05d238(task, menu_05e398);
            break;
        }
        se_play(0x81);
        return;
    }
}

void menu_05d5b0(Task *task)
{
    int n;
    int sel;
    short kinds[5] = { 16, 1, 19, 0, 6 };
    int i;

    draw_dialog_box(4, 0);
    sel = 0;
    if (menu_05890c(&g_menu_work->cursor[2], 5, 0, 4)) {
        menu_058af0(1);
        sel = 1;
    }
    n = party_get_member(g_menu_work->items, kinds[g_menu_work->cursor[2]]);
    util_073b74(0, n, g_menu_work->items);
    g_menu_work->f_B70[1] = n;
    if (n != 0 && sel == 0) {
        menu_0589e4(&g_menu_work->cursor[1], &g_menu_work->scroll[1], 32, 16, 0, 11, 0, n - 1);
    }
    sel = g_menu_work->items[g_menu_work->scroll[1]].id;
    menu_058c4c(&g_menu_work->f_BCC, &g_menu_work->f_BD0, sel, 0);
    menu_05bda4(5);
    menu_05ba20(4, 1);
    menu_05c504(8, sel);
    menu_05beb4(7, 0);
    if (n != 0) {
        if (B_8C2EF608.cur->pressed & PAD_A) {
            if (util_0741fc(sel) & 1) {
                if (menu_05b6a4(sel) == 0) {
                    sound_06ff2a(10);
                    se_play(0x83);
                    return;
                } else {
                    se_play(0x81);
                    menu_05d83c(g_menu_work->use, sel);
                    menu_058af0(9);
                    for (i = 0; i < menu_b_8C2EDFB0.mem_size + 1; i++) {
                        if (g_menu_work->use[i].id >= 0) {
                            g_menu_work->cursor[9] = i;
                            break;
                        }
                    }
                    task->update = menu_05da10;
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
        menu_05d238(task, menu_05d35c);
    }
}

int menu_05d83c(MindSort *list, int item)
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
    kind = util_074148(item);
    sub = util_074190(item);
    cnt = 0;
    switch (kind) {
    case 10:
        if (menu_b_8C2EDFB0.exp < gamedata_04d200()) {
            list->id = 999;
            cnt++;
        }
        for (i = 0; i < n; i++) {
            if ((id = menu_b_8C2EDFB0.roster[i]) >= 0 && gamedata_04c28e(id) == 1) {
                list[(int)(i + 1)].id = id;
                cnt++;
            }
        }
        break;
    case 11:
        for (i = 0; i < n; i++) {
            if ((id = menu_b_8C2EDFB0.roster[i]) >= 0 && gamedata_04c2de(id) == 1) {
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
            if ((id = menu_b_8C2EDFB0.roster[i]) >= 0 && gamedata_04c32e(id) == 1) {
                list[(int)(i + 1)].id = id;
                cnt++;
            }
        }
        break;
    }
    return cnt;
}

/* NEAR 54: at `case 2:` the ROM reloads the g_menu_work pool address (ours reuses r3 from the
 * switch dispatch); the rest is the resulting pool/branch shift. Tried g_menu_work as a struct member
 * (whole function: NEAR 240; case 2 only: NEAR 61), braces on case 1 / case 2, `(&g)[0]`, `g[0].`,
 * an unreferenced label, `;` / `if (1) {}` before the first statement (fix2/sys). */
void menu_05da10(Task *task)
{
    int i;
    int unused;
    int it;
    int kind;
    int n;
    int id;
    int sub;
    int amt;
    int cnt;

    draw_dialog_box(1, 0);
    it = g_menu_work->items[g_menu_work->scroll[1]].id;
    kind = util_074148(it);
    sub = util_074190(it);
    n = menu_b_8C2EDFB0.mem_size;
    if (g_menu_work->f_B70[9] == 0) {
        menu_05d83c(g_menu_work->use, it);
        g_menu_work->f_B70[9] = 1;
        g_menu_work->state = 0;
    }
    if (sub != 2 && sub != 3 && g_menu_work->state == 0) {
        menu_05890c(&g_menu_work->cursor[9], 3, 0, menu_b_8C2EDFB0.mem_size);
    }
    menu_058c4c(&g_menu_work->f_BCC, &g_menu_work->f_BD0, it, 0);
    menu_05ba20(4, 0);
    menu_05c504(8, it);
    menu_05beb4(7, 1);
    menu_05bda4(5);
    switch (g_menu_work->state) {
    case 0:
        if (B_8C2EF608.cur->pressed & PAD_A) {
            if (sub == 2 || sub == 3) {
                menu_05b820(it, 0);
                g_menu_work->state = 1;
            } else if ((id = g_menu_work->use[g_menu_work->cursor[9]].id) < 0) {
                se_play(0x83);
            } else {
                menu_05b820(it, id);
                g_menu_work->state = 1;
            }
        } else if (B_8C2EF608.cur->pressed & PAD_B) {
            se_play(0x82);
            task->update = menu_05d5b0;
        }
        break;
    case 1:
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
                        gamedata_04cd20(id, amt);
                        if (gamedata_04cdf8(id) == 1) {
                            g_menu_work->use[i].key = 0.0f;
                        }
                        break;
                    case 11:
                        gamedata_04ce86(id, amt);
                        if (gamedata_04cf04(id) == 1) {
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
    case 2:
        g_menu_work->state = 0;
        gamedata_04cc84(it);
        if (gd_item_get(it) == 0) {
            task->update = menu_05d5b0;
            if (g_menu_work->items[(int)(g_menu_work->scroll[1] + 1)].id == -1) {
                menu_05873c(&g_menu_work->cursor[1], &g_menu_work->scroll[1]);
            }
        } else if (menu_05d83c(g_menu_work->use, it) == 0) {
            task->update = menu_05d5b0;
        }
        break;
    }
}

void menu_05de0c(Task *task)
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
    moved = menu_05890c(&g_menu_work->cursor[4], 5, 0, 4);
    if (n != g_menu_work->cursor[4]) {
        menu_058af0(3);
    }
    n = party_get_member(g_menu_work->items, D_8C08B890[g_menu_work->cursor[4]]);
    g_menu_work->f_B70[3] = n;
    if (n != 0 && moved == 0) {
        menu_0589e4(&g_menu_work->cursor[3], &g_menu_work->scroll[3], 32, 16, 0, 9, 0, n - 1);
        if (B_8C2EF608.cur->pressed & PAD_A) {
            id = g_menu_work->items[g_menu_work->scroll[3]].id;
            if (gamedata_04d010(id) == 1) {
                snd = crt_074caa(id);
            } else {
                snd = 103;
            }
            se_play(snd);
        }
    }
    id = g_menu_work->items[g_menu_work->scroll[3]].id;
    menu_05c600(9);
    menu_05b038(2);
    if (n) {
        menu_05c970(10);
        menu_05cb6c(11);
        menu_058c4c(&g_menu_work->f_BCC, &g_menu_work->f_BD0, id, 0);
        menu_05c504(8, id);
    }
    if (g_menu_work->f_BCC == 0 && (B_8C2EF608.cur->pressed & PAD_B)) {
        se_play(0x82);
        menu_05d238(task, menu_05d35c);
    }
}

void menu_05dff0(Task *task)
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
    moved = menu_05890c(&g_menu_work->cursor[6], 3, 0, st->mem_size);
    k = g_menu_work->cursor[6];
    if (moved == 0 && k < 1) {
        menu_05890c(&g_menu_work->cursor[7], 5, 0, 1);
    }
    menu_05a150(17);
    menu_059e40(12);
    menu_05a084(17);
    card = 0;
    abil = 0;
    if ((cur = menu_059d4c()) != -1) {
        card = &st->minds[cur];
        abil = card->abilities;
    }
    menu_draw_mind_card(16, card, 0);
    menu_05ae08(15, abil);
    sel = menu_059d4c();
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
        } else if ((k = gamedata_04bfbe(sel)) >= 0) {
            menu_b_8C2EDFB0.field_minds[k] = -1;
            se_play(0x81);
        } else if ((k = gamedata_04c05a()) >= 0) {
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
        menu_05d238(task, menu_05e44c);
        return;
    } else if (B_8C2EF608.cur->pressed & PAD_B) {
        se_play(0x82);
        menu_05d238(task, menu_05d35c);
    }
}

void func_8c05e288(void)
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

void func_8c05e37a(Task *task)
{
    int unused;

    if (task->user_int) {
        task->update = menu_05d35c;
    }
}

void menu_05e398(Task *task)
{
    int unused;

    if (task->user_int == -1) {
        menu2_060750(&task->user_int);
        task->user_int = 0;
    } else if (task->user_int == 1) {
        menu_05d238(task, menu_05d35c);
        dennou_058230(0.0f, 1.0f / 9.0f);
        task->user_int = 0;
    }
}

void menu_05e404(Task *task)
{
    int unused;

    if (task->user_int == 1) {
        menu_05d238(task, menu_05d35c);
        dennou_058230(0.0f, 1.0f / 9.0f);
        task->user_int = 0;
    }
}

void menu_05e44c(Task *task)
{
    Vec3f pos;
    Task *m;

    draw_dialog_box(18, 0);
    menu_05d094(21, g_minds[menu_059d4c()].id);
    menu_05d06c(18, menu_059d4c());
    menu_05d210(20, menu_059d4c());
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
        menu_05d238(task, menu_05dff0);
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

