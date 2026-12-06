/* func_8c04e050.c -- translation unit func_8c04e050 (gamedata), 0x8C04E050-0x8C04E800, 4 functions:
 * the object draw file (view scale/offset, objdraw_panorama_init..objdraw_panorama_draw); objdraw_set_view_rect is in
 * module gamedata by the old analysis only.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */
/* link: all */

#include "types.h"
#include "task.h"
#include "pad.h"
#include <ninja.h>

/* from src/shop/shop_draw_sell_yesno.c */
void shop_draw_yesno(int arg);
/* from src/shop/shop_draw_equip_preview.c */
typedef struct ShopItem {
    int id;
    int price;
} ShopItem;

typedef struct ShopState {
    ShopItem list[280];      /* 0x000 */
    int f8c0[6];             /* 0x8C0 */
    int pos[2];              /* 0x8D8: [1] = selected list row */
    u8 pad8e0[0x14];
    int f8f4;                /* 0x8F4 */
    u8 pad8f8[0x10];
    int f908;                /* 0x908 */
    char *f90c;              /* 0x90C: help text */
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
    unsigned char item[8];   /* 0x00: 255 = end */
    short f08;               /* 0x08 */
} ShopDef;

typedef struct ShopRect {
    short x, y, w, h;
    short x0, y0;            /* 0x08: slide-in start */
    short f0c[2];
} ShopRect;                  /* 0x10, shop_d_8C08B2A4[] */

typedef struct ObjDrawWork {
    u8 pad00[0x64];
    int f64;                 /* 0x64 */
    int f68;                 /* 0x68 */
    int f6c;                 /* 0x6C */
    int f70;                 /* 0x70 */
} ObjDrawWork;

typedef struct ObjDraw {
    u8 pad00[0x40];
    float r, g, b, a;        /* 0x40 */
    u8 pad50[4];
    int tex;                 /* 0x54: first texture number */
} ObjDraw;

typedef struct TexSlot {
    short used;              /* 0x00 */
    u8 pad02[38];
} TexSlot;                   /* 0x28 */

/* view scale and offset (objdraw_set_view_rect sets sx/sy/x/y; objdraw_panorama_draw applies all six) */
typedef struct ObjView {
    float sx;                    /* 0x00 */
    float sy;                    /* 0x04 */
    float sz;                    /* 0x08 */
    float x;                     /* 0x0C */
    float y;                     /* 0x10 */
    float z;                     /* 0x14 */
} ObjView;

extern ObjView D_8C08B264;
extern int D_8C08B27C;
extern float D_8C08B280;
extern int D_8C08B284;
extern int D_8C08B288;
extern float D_8C08B290, D_8C08B294, D_8C08B298, D_8C08B29C, D_8C08B2A0;
extern u32 g_movie_flags;
extern NJS_CAMERA movie_b_8C555CA0;
extern NJS_TEXLIST sprite_d_8C0810A4;
extern TexSlot B_8C17A624[];
extern ShopDef *B_8C2EF510;
extern ShopRect shop_d_8C08B2A4[];

Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);
void *memset(void *p, int c, unsigned int n);
int tex_slot_load_afs(int a, int b, int c);
void file_load_set_packed(int tex, int b);
void dennou_slide_set(float, float);
float dennou_slide_get_speed(void);
float dennou_slide_get(void);
float dennou_slide_step(void);
void pad_suspend(void);
int se_play(short);
void se_set_pitch(short, int, int);
void menu_draw_scaled_box(void *, int, int, float);
void shop_set_message(char *a, int b, int c, int d);
void sprite_create_child_a(int a, int b, float x, float y, float z, int color);
void sprite_create_a(int a, int b, float x, float y, float z);

typedef struct Rect {
    int x0, y0, x1, y1;
} Rect;

void draw_rect_4color(Rect *rect, float z, int c0, int c1, int c2, int c3);
int item_get_type(int i);
int item_get_flags(int i);
int item_get_price(int i);
char *item_get_desc(int i);
int item_get_scope(int i);
void sprite_create_child(int a, int b, float x, float y, float z, int color, float sx, float sy);

typedef struct TextDesc {
    float x, y, z;
    int flags;               /* 0x0C */
    int color;               /* 0x10 */
    float scale;             /* 0x14 */
} TextDesc;

void print_text_desc(char *s, TextDesc *desc);
void print_text_wrapped_desc(char *s, TextDesc *desc, int lines);
int battle_target_scope_text(int scope, char *buf);
int menu_item_icon_frame(int item);
int sprintf(char *buf, const char *fmt, ...);
typedef struct GameState {
    u8 pad00[0x18];
    int money;               /* 0x18 */
} GameState;

extern GameState menu_b_8C2EDFB0;
extern char *D_8C08B388[];
void print_text_c(char *s, int x, int y, int flags, int color);
void menu_draw_cursor_bar(int x, int y, int w, int h);
void sprite_create_c(int spr, float x, float y, float z);
char *item_get_name(int i);
int gd_item_get(int id);
int gd_is_item_equipped(int id);
void menu_draw_scroll_arrows(int x, int y, int w, int top, int count, int rows);
extern char *D_8C08B374[];
extern char *D_8C08B354[];
extern char D_8C079484[];
extern char D_8C07948C[];
extern int g_money;
int menu_cursor_move(int *p, int a, int b, int c);
int file_load_done(int tex);
int sprite_anim_bind(char *a, char *b, int c);
void encounter_shop_close(Task *task);
void sys_msg_show(int n);
void format_sjis_int_padded(unsigned short *dst, int value, int ndigits);
void shop_st_buy_list(Task *task);
void shop_st_sell_category(Task *task);
void shop_st_buy_qty(Task *task);
void shop_st_equip_prompt(Task *task);
int menu_poll_yesno(int sel);
void gd_item_add(int id, int n);
void gd_money_add(int n);
int item_is_equipment(int id);
void gd_equip_set(int id);
void gd_equip_prune_missing(void);
int party_get_member(ShopItem *list, int kind);
void menu_cursor_step_back(int *a, int *b);
void sort_items(int from, int n, ShopItem *list);
void shop_st_sell_list(Task *task);
void shop_st_buy_confirm(Task *task);
void shop_st_sell_confirm(Task *task);
void shop_st_sell_qty(Task *task);
void menu_scroll_cursor_move(int *a, int *b, int c, int d, int e, int f, int g, int h);
int item_type_se(int id);
extern char D_8C079460[];
extern char D_8C079464[];
extern char D_8C07946C[];
unsigned int strlen(const char *s);
extern char D_8C07945C[];
extern u32 menu_b_8C555CE8;
void shop_change_state(Task *task, TaskFunc next);
void shop_st_transition(Task *task);
void shop_load(Task *task);

extern ShopState *B_8C2EF514;
extern char D_8C079474[];    /* row labels */
extern char D_8C079478[];
extern char D_8C07947C[];
extern char D_8C079480[];

void shop_draw_panel_frame(int shop);
void shop_get_panel_pos(int shop, int *x, int *y);
void gd_player_get_base_stats(char *buf);
void gd_equip_get_all(char *buf);
void gd_equip_bonuses(char *buf, short *stats);
void gd_equip_preview_set(char *buf, int item);
void stat7_clamp(short *stats);
void draw_ascii_string(char *s, int x, int y, int z, int color);
void menu_draw_stat_diff(int kind, int x, int y, int now, int after);

void objdraw_set_view_rect(float x, float y, float w, float h)
{
    D_8C08B264.sx = w / 640.0f;
    D_8C08B264.sy = h / 480.0f;
    D_8C08B264.x = x;
    D_8C08B264.y = y;
}

int objdraw_panorama_init(ObjDrawWork *w, int arg)
{
    w->f64 = 300;
    w->f68 = 1;
    w->f6c = 256;
    w->f70 = 256;
    D_8C08B27C = -1;
    return 1;
}
void objdraw_panorama_set_color(int v)
{
    D_8C08B27C = v;
}
/* The sqrt term loads x and y twice each (no reuse) only with array elements (map pass 3: was NEAR 111). */
void objdraw_panorama_draw(ObjDraw *obj, float t, NJS_POINT3 pos, NJS_POINT3 scl)
{
    int off;
    int k;
    NJS_POINT3 pt[100];
    NJS_COLOR cols[100];
    NJS_COLOR tex[100];
    NJS_POINT3COL p3c;
    NJS_MATRIX m;
    int x;
    int y;
    int unused2;
    int n;
    int u;
    int tn;
    float d[2];              /* d[1] = x, d[0] = y: as two scalars SHC reuses the loaded value in d[1] * d[1] */
    Uint32 attr;
    int unused3;
    NJS_COLOR col;

    if (g_movie_flags & 1) {
        return;
    }
    col.argb.a = (Uint32)(obj->a * 255.0f) & 0xFF;
    col.argb.r = (Uint32)(obj->r * 255.0f) & 0xFF;
    col.argb.g = (Uint32)(obj->g * 255.0f) & 0xFF;
    col.argb.b = (Uint32)(obj->b * 255.0f) & 0xFF;
    col.color = D_8C08B27C;
    if (col.argb.a != 255) {
        attr = 0x80000060;
    } else {
        attr = 0x80000020;
    }
    p3c.p = pt;
    p3c.col = cols;
    p3c.tex = tex;
    off = t;
    if (off < 0) {
        off += 0x690;
    }
    off %= 0x690;
    njPushMatrix(NULL);
    njUnitMatrix(&m);
    scl.x *= D_8C08B264.sx;
    scl.y *= D_8C08B264.sy;
    scl.z *= D_8C08B264.sz;
    njScale(&m, scl.x, scl.y, scl.z);
    m[12] = D_8C08B264.x + pos.x;
    m[13] = D_8C08B264.y + pos.y + D_8C08B298;
    m[14] = D_8C08B264.z + pos.z + D_8C08B29C + -170.0f;
    njInitCamera(&movie_b_8C555CA0);
    njTranslateCameraPosition(&movie_b_8C555CA0, 0.0f, 0.0f, 100.0f);
    njSetCameraAngle(&movie_b_8C555CA0, NJM_DEG_ANG(D_8C08B288));
    njSetCamera(&movie_b_8C555CA0);
    njMultiMatrix(NULL, &m);
    njSetTexture(&sprite_d_8C0810A4);
    njTextureFilterMode(1);
    for (k = -1; k < 4; k++) {
        if (k == 3) {
            tn = obj->tex + 22;
            if (B_8C17A624[tn].used == 0) {
                continue;
            }
            njSetTextureNum(tn);
        } else if (k == -1) {
            tn = obj->tex + 24;
            if (B_8C17A624[tn].used == 0) {
                continue;
            }
            njSetTextureNum(tn);
        } else {
            tn = obj->tex + k + 22;
            if (B_8C17A624[tn].used == 0) {
                continue;
            }
            njSetTextureNum(tn);
        }
        for (x = 0; x < 0x230; x += 28) {
            n = 0;
            u = x;
            for (y = 0; y <= 480; y += 480, n++) {
                p3c.p[n].x = (k * 559 - off + u) * D_8C08B2A0;
                p3c.p[n].y = 240 - y;
                d[1] = p3c.p[n].x;
                d[0] = p3c.p[n].y;
                p3c.p[n].z = pos.z - njCos(njAbs(njSqrt(d[1] * d[1] * D_8C08B290 + d[0] * d[0] * D_8C08B294) * 16384.0f) / D_8C08B280) * D_8C08B284;
                p3c.tex[n].tex.u = (u << 9) / 1280;
                p3c.tex[n].tex.v = (y << 8) / 480;
                p3c.col[n].color = col.color;
            }
            u += 28;
            for (y = 480; y >= 0; y -= 480, n++) {
                p3c.p[n].x = (k * 559 - off + u) * D_8C08B2A0;
                p3c.p[n].y = 240 - y;
                d[1] = p3c.p[n].x;
                d[0] = p3c.p[n].y;
                p3c.p[n].z = pos.z - njCos(njAbs(njSqrt(d[1] * d[1] * D_8C08B290 + d[0] * d[0] * D_8C08B294) * 16384.0f) / D_8C08B280) * D_8C08B284;
                p3c.tex[n].tex.u = (u << 9) / 1280;
                p3c.tex[n].tex.v = (y << 8) / 480;
                p3c.col[n].color = col.color;
            }
            p3c.num = n;
            njDrawPolygon3D(&p3c, n, attr);
        }
    }
    njSetConstantAttr(0, 0x18000);
    njPopMatrix(1);
}
