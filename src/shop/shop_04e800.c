/* shop_04e800.c -- translation unit shop_04e800 (shop), 0x8C04E800-0x8C050EC4, 33 functions.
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
    s32 pos[2];              /* 0x8D8: [1] = selected list row; long: pos[1] + 1 is not folded (shop_st_sell_confirm) */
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

extern float D_8C08B264, D_8C08B268, D_8C08B26C, D_8C08B270, D_8C08B274, D_8C08B278;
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

void shop_set_message(char *a, int b, int c, int d)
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

    task = task_create(0, sizeof(ShopState), shop_st_transition, 0, 9, 0, 3, 0);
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
    file_load_set_packed(B_8C2EF514->tex, 1);
    shop_change_state(task, shop_load);
    dennou_slide_set(0.0f, 0.1f);
    shop_set_message(0, 0, 0, 0);
    se_set_pitch(se_play(22), -1024, 0);
    return task;
}
void shop_change_state(Task *task, TaskFunc next)
{
    B_8C2EF514->prev = task->update;
    B_8C2EF514->next = next;
    task->update = shop_st_transition;
    dennou_slide_set(1.0f, -1.0f / 6.0f);
}
void shop_st_transition(Task *task)
{
    float f;

    pad_suspend();
    if (dennou_slide_get_speed() < 0.0f) {
        f = dennou_slide_step();
        if (B_8C2EF514->prev != 0) {
            B_8C2EF514->prev(task);
        }
        if (f <= 0.0f) {
            dennou_slide_set(0.0f, 0.1f);
        }
    } else {
        if (B_8C2EF514->next != 0) {
            B_8C2EF514->next(task);
        }
        if (dennou_slide_step() >= 1.0f) {
            dennou_slide_set(1.0f, 0.0f);
            task->update = B_8C2EF514->next;
        }
    }
}
void shop_draw_scaled_box(int i)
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
    menu_draw_scaled_box(v, n, 0xC0020202, dennou_slide_get());
}
void shop_get_panel_pos(int i, int *x, int *y)
{
    float f;

    f = dennou_slide_get();
    *x = ((float)shop_d_8C08B2A4[i].x - shop_d_8C08B2A4[i].x0) * f + shop_d_8C08B2A4[i].x0;
    *y = ((float)shop_d_8C08B2A4[i].y - shop_d_8C08B2A4[i].y0) * f + shop_d_8C08B2A4[i].y0;
}
void shop_draw_active_glow(int k)
{
    int unused0;
    int x;
    int y;
    int z;
    int spr;
    int color;
    int unused[4];

    shop_get_panel_pos(k, &x, &y);
    z = -30;
    color = (int)(njCos(NJM_DEG_ANG(menu_b_8C555CE8 * 6)) * 127.0f) + 128 << 24 | 0x00FFFFFF;
    switch (k) {
    case 3:
        sprite_create_child_a(31, 31, x + 16, y, z + 1, color);
        break;
    case 4:
        sprite_create_child_a(31, 28, x + 16, y + 8, z + 1, color);
        break;
    case 5:
        if (B_8C2EF514->f8c0[0] == 0) {
            spr = 30;
        } else {
            spr = 29;
        }
        sprite_create_child_a(31, spr, x + 8, y + 8, z + 1, color);
        break;
    }
}
void shop_draw_panel_frame(int k)
{
    int unused;
    int x;
    int y;
    int z;
    int rx;
    int ry;
    int rw;
    int rh;
    int spr;
    Rect rect;

    shop_get_panel_pos(k, &x, &y);
    z = -30;
    rw = 0;
    switch (k) {
    case 0:
        shop_draw_scaled_box(k);
        break;
    case 1:
        shop_draw_scaled_box(k);
        break;
    case 2:
        sprite_create_a(31, 12, x, y, z);
        break;
    case 3:
        sprite_create_a(31, 15, x, y, z);
        sprite_create_a(31, 16, x, y + 32, z);
        sprite_create_a(31, 16, x + 240, y + 32, z);
        sprite_create_a(31, 17, x, y + 192, z);
        rx = 16;
        ry = 32;
        rw = 224;
        rh = 160;
        break;
    case 4:
        sprite_create_a(31, 0, x, y, z);
        sprite_create_a(31, 1, x, y + 40, z);
        sprite_create_a(31, 1, x + 240, y + 40, z);
        sprite_create_a(31, 2, x, y + 200, z);
        rx = 16;
        ry = 40;
        rw = 224;
        rh = 160;
        break;
    case 5:
        if (B_8C2EF514->f8c0[0] == 0) {
            spr = 8;
        } else {
            spr = 9;
        }
        sprite_create_a(31, spr, x, y, z);
        sprite_create_a(31, 10, x + 32, y, z);
        break;
    case 6:
        shop_draw_scaled_box(k);
        break;
    case 7:
        spr = B_8C2EF514->list[B_8C2EF514->f8c0[1]].id;
        spr = item_get_type(spr);
        if (spr >= 10 && spr <= 13) {
            spr = 7;
        } else {
            spr = 3;
        }
        sprite_create_a(31, spr, x, y, z);
        sprite_create_a(31, 4, x, y + 40, z);
        sprite_create_a(31, 5, x + 224, y + 40, z);
        sprite_create_a(31, 6, x, y + 80, z);
        rx = 8;
        ry = 24;
        rw = 216;
        rh = 88;
        break;
    case 8:
        shop_draw_scaled_box(k);
        break;
    case 9:
        sprite_create_a(31, 13, x, y, z);
        sprite_create_a(31, 14, x, y + 8, z);
        sprite_create_a(31, 14, x + 224, y + 8, z);
        sprite_create_a(31, 13, x, y + 120, z);
        rx = 8;
        ry = 8;
        rw = 224;
        rh = 112;
        break;
    case 10:
        sprite_create_a(31, 11, x, y, z);
        break;
    }
    if (rw != 0) {
        rect.x0 = x + rx;
        rect.y0 = y + ry;
        rect.x1 = x + rx + rw;
        rect.y1 = y + ry + rh;
        draw_rect_4color(&rect, -40.0f, 0xC0020202, 0xC0020202, 0xC0020202, 0xC0020202);
    }
}
void shop_draw_digits(unsigned char *str, int x, int y)
{
    float z;
    unsigned char c;
    int color;

    z = -20.0f;
    color = 0xFF90F098;
    for (; (c = *str) != 0; x += 16, str++) {
        if (c != ' ') {
            c += 0xE2;
            sprite_create_child(31, c, x, y, z, color, 1.0f, 1.0f);
        }
    }
}
int shop_filter_sellable(ShopItem *list)
{
    ShopItem *out;
    int id;
    int unused;
    int n;

    out = list;
    n = 0;
    for (;;) {
        if ((id = list->id) == -1) {
            break;
        }
        if (item_get_flags(id) & 4) {
            *out++ = *list;
            n++;
        }
        list++;
    }
    out->id = -1;
    return n;
}
void shop_draw_item_info(int k, int sel)
{
    GameState *p;
    int x;
    int y;
    int z;
    int unused1;
    int type;
    int price;
    TextDesc desc;
    char buf[16];
    int unused2;

    p = &menu_b_8C2EDFB0;
    shop_get_panel_pos(k, &x, &y);
    x += 20;
    y += 28;
    z = -20;
    price = item_get_price(sel);
    shop_draw_panel_frame(k);
    if (sel < 0) {
        return;
    }
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.flags = 1;
    desc.color = -1;
    desc.scale = 1.0f;
    print_text_wrapped_desc(item_get_desc(sel), &desc, 8);
    type = menu_item_icon_frame(sel);
    if (type == 16 || type == 17) {
        desc.x = x + 100;
        desc.y = y + 24;
        desc.color = battle_target_scope_text(item_get_scope(sel), buf);
        print_text_desc(buf, &desc);
    }
    if (B_8C2EF514->f8c0[0] == 1) {
        price /= 2;
    } else {
        price = price * B_8C2EF514->f928 / 100;
    }
    sprintf(buf, D_8C07945C, price);
    shop_draw_digits(buf, x + 76, y + 60);
}
void shop_draw_top_menu(int k)
{
    int i;
    int unused;
    int x;
    int y;
    TextDesc desc;

    shop_draw_panel_frame(k);
    if (dennou_slide_get() != 1.0f) {
        return;
    }
    x = shop_d_8C08B2A4[k].x;
    y = shop_d_8C08B2A4[k].y;
    x += 12;
    y += 12;
    menu_draw_cursor_bar(x, y + B_8C2EF514->f8c0[0] * 24, 96, 24);
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    for (i = 0; i < 3; i++) {
        desc.y = i * 24 + y;
        print_text_desc(D_8C08B388[i], &desc);
    }
}
/* The rect is filled by one comma expression (map pass 3; four statements were NEAR). */
void shop_draw_message_bar(int k)
{
    int unused1;
    int flags;
    int x;
    int y;
    int unused2;
    char *text;
    int color;
    Rect rect;
    ShopRect *p;

    p = &shop_d_8C08B2A4[k];
    x = p->x;
    y = p->y;
    y += 8;
    flags = 1;
    rect.x0 = 0, rect.y0 = y, rect.x1 = 640, rect.y1 = p->h + y;
    draw_rect_4color(&rect, -40.0f, 0xC0020202, 0xC0020202, 0xC0020202, 0xC0020202);
    color = (int)(dennou_slide_get() * 255.0f) << 24 | 0x00FFFFFF;
    if ((text = B_8C2EF514->f90c) != 0) {
        print_text_c(text, 320 - (int)strlen(text) * 24 / 2 / 2, y + (p->h - 24) / 2, flags, color);
    }
}
void shop_draw_money(int k)
{
    GameState *p;
    int x;
    int y;
    int z;
    char buf[32];
    int color;

    p = &menu_b_8C2EDFB0;
    shop_get_panel_pos(k, &x, &y);
    x += 50;
    y += 18;
    z = -20;
    color = -1;
    shop_draw_panel_frame(k);
    sprintf(buf, D_8C07945C, p->money);
    shop_draw_digits(buf, x, y);
}
void shop_draw_total_price(int k)
{
    GameState *p;
    int x;
    int y;
    int z;
    char buf[16];
    int color;
    int price;
    int id;

    p = &menu_b_8C2EDFB0;
    shop_get_panel_pos(k, &x, &y);
    x += 56;
    y += 8;
    z = -20;
    color = -1;
    shop_draw_panel_frame(k);
    id = B_8C2EF514->list[B_8C2EF514->pos[1]].id;
    if (id < 0) {
        price = 0;
    } else {
        price = item_get_price(id) * B_8C2EF514->f8c0[3];
    }
    if (B_8C2EF514->f8c0[0] == 0) {
        price = price * B_8C2EF514->f928 / 100;
    } else {
        price /= 2;
    }
    if (price > 9999999) {
        price = 9999999;
    }
    sprintf(buf, D_8C07945C, price);
    shop_draw_digits(buf, x, y);
}
void shop_draw_buy_list(int k)
{
    GameState *p;
    int x;
    int y;
    int i;
    int id;
    int unused;
    TextDesc desc;

    p = &menu_b_8C2EDFB0;
    shop_get_panel_pos(k, &x, &y);
    x += 20;
    y += 48;
    shop_draw_panel_frame(k);
    menu_draw_cursor_bar(x, B_8C2EF514->f8c0[1] * 24 + y, 216, 24);
    desc.x = x + 24;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    for (i = 0; i < B_8C2EF514->f8f4; i++) {
        desc.y = i * 24 + y;
        id = B_8C2EF514->list[i].id;
        sprite_create_c(menu_item_icon_frame(id), x, desc.y, -20.0f);
        print_text_desc(item_get_name(id), &desc);
    }
}
void shop_draw_qty_panel(int k, int blink)
{
    int x;
    int y;
    int z;
    char buf[24];
    int color;
    int have;
    int unused1;
    int unused2;
    int id;
    int unused3;

    shop_get_panel_pos(k, &x, &y);
    x += 16;
    y += 16;
    z = -20;
    color = -1;
    shop_draw_panel_frame(k);
    id = B_8C2EF514->list[B_8C2EF514->pos[1]].id;
    have = gd_item_get(id);
    if (blink == 0 || (menu_b_8C555CE8 & 31) < 25) {
        sprintf(buf, D_8C079460, B_8C2EF514->f8c0[3]);
        shop_draw_digits(buf, x + 24, y);
    }
    sprintf(buf, D_8C079460, have);
    shop_draw_digits(buf, x + 104, y);
}
void shop_draw_buy_qty(int k, int blink)
{
    shop_draw_qty_panel(k, blink);
}
void shop_draw_yesno(int k)
{
    int x;
    int y;
    TextDesc desc;
    int sel;

    x = shop_d_8C08B2A4[k].x;
    y = shop_d_8C08B2A4[k].y;
    x += 8;
    y += 8;
    shop_draw_panel_frame(k);
    if (dennou_slide_get() != 1.0f) {
        return;
    }
    sel = B_8C2EF514->f8c0[5];
    menu_draw_cursor_bar(x, sel * 24 + y, 72, 24);
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    print_text_desc(D_8C079464, &desc);
    desc.x += 12.0f;
    desc.y += 24.0f;
    print_text_desc(D_8C07946C, &desc);
}
void shop_draw_sell_yesno(int arg)
{
    shop_draw_yesno(arg);
}
void shop_draw_equip_preview(int shop)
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

    shop_draw_panel_frame(shop);
    shop_get_panel_pos(shop, &x, &y);
    gd_player_get_base_stats(party);
    gd_equip_get_all(equip);
    gd_equip_bonuses(equip, now);
    gd_equip_preview_set(equip, B_8C2EF514->list[B_8C2EF514->pos[1]].id);
    gd_equip_bonuses(equip, after);
    stat7_clamp(now);
    stat7_clamp(after);
    x += 16;
    y += 16;
    dy = 24;
    dx = 52;
    color = -1;
    draw_ascii_string(D_8C079474, x, y, -20, color);
    menu_draw_stat_diff(3, x + dx, y, now[0], after[0]);
    y += dy;
    draw_ascii_string(D_8C079478, x, y, -20, color);
    menu_draw_stat_diff(3, x + dx, y, now[1], after[1]);
    y += dy;
    draw_ascii_string(D_8C07947C, x, y, -20, color);
    menu_draw_stat_diff(3, x + dx, y, now[2], after[2]);
    y += dy;
    draw_ascii_string(D_8C079480, x, y, -20, color);
    menu_draw_stat_diff(103, x + dx, y, now[3], after[3]);
    y += dy;
}
void shop_draw_sell_qty(int k, int blink)
{
    shop_draw_qty_panel(k, blink);
}
void shop_draw_sell_categories(int k)
{
    int unused1;
    int unused2;
    int unused3;
    int x;
    int y;
    TextDesc desc;

    shop_draw_panel_frame(k);
    if (dennou_slide_get() != 1.0f) {
        return;
    }
    x = shop_d_8C08B2A4[k].x;
    y = shop_d_8C08B2A4[k].y;
    x += 12;
    y += 12;
    menu_draw_cursor_bar(x, y + B_8C2EF514->f8c0[4] * 24, 96, 24);
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    print_text_desc(D_8C08B374[0], &desc);
    desc.x += 12.0f;
    desc.y += 24.0f;
    print_text_desc(D_8C08B374[1], &desc);
}
void shop_draw_sell_list(int k)
{
    GameState *p;
    int x;
    int y;
    int i;
    int top;
    int unused1;
    int id;
    char unused2[32];
    TextDesc desc;

    p = &menu_b_8C2EDFB0;
    shop_get_panel_pos(k, &x, &y);
    x += 16;
    y += 40;
    shop_draw_panel_frame(k);
    top = B_8C2EF514->pos[1] - B_8C2EF514->f8c0[1];
    menu_draw_scroll_arrows(x + 216, y, 144, top, B_8C2EF514->f8f4, 6);
    menu_draw_cursor_bar(x, B_8C2EF514->f8c0[1] * 24 + y, 216, 24);
    desc.x = x + 24;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    for (i = 0; i < 6; i++) {
        if (top + i >= B_8C2EF514->f8f4) {
            break;
        }
        id = B_8C2EF514->list[top + i].id;
        desc.y = i * 24 + y;
        sprite_create_c(menu_item_icon_frame(id), x, desc.y, -20.0f);
        if (gd_is_item_equipped(id) == 1) {
            sprite_create_c(19, x, desc.y, -19.5f);
        }
        print_text_desc(item_get_name(id), &desc);
    }
}
/* case 0 is a braced block: without it SHC keeps the switch head's registers live into case 1
 * and picks r2 for the call address (was NEAR 2; map pass 3). */
void shop_load(Task *task)
{
    int i;
    int n;
    int unused;
    ShopDef *p;

    menu_cursor_move(&B_8C2EF514->f8c0[0], 3, 0, 2);
    shop_draw_top_menu(0);
    shop_set_message(D_8C08B354[0], 0, 0, 0);
    shop_draw_message_bar(1);
    if (B_8C2EF514->tex != 0) {
        if (file_load_done(B_8C2EF514->tex) == 1) {
            sprite_anim_bind(D_8C079484, D_8C07948C, 31);
            B_8C2EF514->tex = 0;
        } else {
            return;
        }
    }
    if (g_pad_work.cur->pressed & 2) {
        se_play(130);
        shop_change_state(task, encounter_shop_close);
        task->user_int = 30;
    } else if (g_pad_work.cur->pressed & 4) {
        se_play(129);
        switch (B_8C2EF514->f8c0[0]) {
        case 0: {
            n = 0;
            p = &B_8C2EF510[B_8C2EF514->shop];
            for (i = 0; i < 6; i++) {
                if (p->item[i] == 255) {
                    break;
                }
                B_8C2EF514->list[i].id = p->item[i];
                n++;
            }
            B_8C2EF514->list[i].id = -1;
            B_8C2EF514->f8f4 = n;
            shop_change_state(task, shop_st_buy_list);
            break;
        }
        case 1:
            shop_change_state(task, shop_st_sell_category);
            break;
        case 2:
            shop_change_state(task, encounter_shop_close);
            task->user_int = 30;
            break;
        }
        return;
    }
}
void shop_st_buy_list(Task *task)
{
    int id;
    int price;
    unsigned short buf[32];
    int type;

    menu_cursor_move(&B_8C2EF514->f8c0[1], 3, 0, B_8C2EF514->f8f4 - 1);
    B_8C2EF514->pos[1] = B_8C2EF514->f8c0[1];
    id = B_8C2EF514->list[B_8C2EF514->f8c0[1]].id;
    price = item_get_price(id) * B_8C2EF514->f928 / 100;
    shop_draw_active_glow(4);
    shop_draw_buy_list(4);
    shop_draw_item_info(7, id);
    B_8C2EF514->f8c0[3] = 0;
    shop_draw_buy_qty(5, 0);
    type = item_get_type(id);
    if (type >= 10 && type <= 13) {
        shop_draw_equip_preview(9);
    }
    format_sjis_int_padded(buf, price, 8);
    shop_set_message(D_8C08B354[1], 0, 0, 0);
    shop_draw_message_bar(1);
    shop_draw_money(2);
    if (g_pad_work.cur->pressed & 4) {
        if (g_money < price) {
            sys_msg_show(22);
            se_play(131);
        } else if (gd_item_get(id) == 99) {
            sys_msg_show(23);
            se_play(131);
        } else {
            task->update = shop_st_buy_qty;
            B_8C2EF514->f8c0[3] = 1;
            se_play(129);
        }
    } else if (g_pad_work.cur->pressed & 2) {
        se_play(130);
        shop_change_state(task, shop_load);
        return;
    }
}
void shop_st_buy_confirm(Task *task)
{
    int id;
    int qty;
    int price;
    int r;
    int type;

    qty = B_8C2EF514->f8c0[3];
    id = B_8C2EF514->list[B_8C2EF514->f8c0[1]].id;
    price = item_get_price(id) * B_8C2EF514->f928 / 100;
    menu_cursor_move(&B_8C2EF514->f8c0[5], 2, 0, 1);
    shop_draw_yesno(6);
    shop_draw_buy_list(4);
    shop_draw_buy_qty(5, 0);
    shop_draw_item_info(7, id);
    shop_set_message(D_8C08B354[6], 0, 0, 0);
    shop_draw_message_bar(1);
    shop_draw_money(2);
    shop_draw_total_price(10);
    type = item_get_type(id);
    if (type >= 10 && type <= 13) {
        shop_draw_equip_preview(9);
    }
    switch (r = menu_poll_yesno(B_8C2EF514->f8c0[5])) {
    case 1:
        se_play(139);
        gd_item_add(id, qty);
        gd_money_add(-(price * qty));
        if (item_is_equipment(id) == 1) {
            task->update = shop_st_equip_prompt;
            B_8C2EF514->f8c0[5] = 0;
        } else {
            task->update = shop_st_buy_list;
        }
        break;
    case 2:
        se_play(130);
        task->update = shop_st_buy_list;
    }
}
void shop_st_equip_prompt(Task *task)
{
    int id;
    int r;
    int type;

    id = B_8C2EF514->list[B_8C2EF514->f8c0[1]].id;
    menu_cursor_move(&B_8C2EF514->f8c0[5], 2, 0, 1);
    shop_draw_yesno(6);
    shop_draw_buy_list(4);
    shop_draw_buy_qty(5, 0);
    shop_draw_item_info(7, id);
    shop_set_message(D_8C08B354[3], 0, 0, 0);
    shop_draw_message_bar(1);
    shop_draw_money(2);
    type = item_get_type(id);
    if (type >= 10 && type <= 13) {
        shop_draw_equip_preview(9);
    }
    switch (r = menu_poll_yesno(B_8C2EF514->f8c0[5])) {
    case 1:
        se_play(item_type_se(id));
        gd_equip_set(id);
        task->update = shop_st_buy_list;
        break;
    case 2:
        se_play(130);
        task->update = shop_st_buy_list;
    }
}
void shop_st_buy_qty(Task *task)
{
    int id;
    int max;
    int qty;
    int room;
    int price;
    int type;
    unsigned short buf[32];

    id = B_8C2EF514->list[B_8C2EF514->pos[1]].id;
    price = item_get_price(id) * B_8C2EF514->f928 / 100;
    max = g_money / price;
    room = 99 - gd_item_get(id);
    if (max > room) {
        max = room;
    }
    menu_cursor_move(&B_8C2EF514->f8c0[3], 16, 1, max);
    qty = B_8C2EF514->f8c0[3];
    shop_draw_active_glow(5);
    shop_draw_buy_qty(5, 1);
    shop_draw_buy_list(4);
    shop_draw_item_info(7, id);
    format_sjis_int_padded(buf, price, 8);
    shop_set_message(D_8C08B354[4], 0, 0, 0);
    shop_draw_message_bar(1);
    shop_draw_total_price(10);
    shop_draw_money(2);
    type = item_get_type(id);
    if (type >= 10 && type <= 13) {
        shop_draw_equip_preview(9);
    }
    if (g_pad_work.cur->pressed & 4) {
        se_play(129);
        B_8C2EF514->f8c0[5] = 0;
        task->update = shop_st_buy_confirm;
    } else if (g_pad_work.cur->pressed & 2) {
        se_play(130);
        task->update = shop_st_buy_list;
        return;
    }
}
void shop_st_sell_confirm(Task *task)
{
    int id;
    int qty;
    int price;
    int t;
    int r;
    int n;

    qty = B_8C2EF514->f8c0[3];
    id = B_8C2EF514->list[B_8C2EF514->pos[1]].id;
    price = item_get_price(id) / 2;
    menu_cursor_move(&B_8C2EF514->f8c0[5], 2, 0, 1);
    shop_draw_sell_yesno(6);
    shop_draw_sell_list(3);
    shop_draw_sell_qty(5, 0);
    shop_draw_item_info(7, id);
    if (B_8C2EF514->f924 == 1) {
        shop_set_message(D_8C08B354[5], 0, 0, 0);
    } else {
        shop_set_message(D_8C08B354[6], 0, 0, 0);
    }
    shop_draw_message_bar(1);
    shop_draw_money(2);
    shop_draw_total_price(10);
    t = item_get_type(id);
    if (t >= 10 && t <= 13) {
        shop_draw_equip_preview(9);
    }
    switch (r = menu_poll_yesno(B_8C2EF514->f8c0[5])) {
    case 1:
        se_play(139);
        gd_item_add(id, -qty);
        gd_equip_prune_missing();
        gd_money_add(price * qty);
        if (gd_item_get(id) == 0) {
            if (B_8C2EF514->list[B_8C2EF514->pos[1] + 1].id == -1) {
                menu_cursor_step_back(&B_8C2EF514->f8c0[1], &B_8C2EF514->pos[1]);
            }
        }
        if (B_8C2EF514->f8c0[4] == 0) {
            t = 16;
        } else {
            t = 15;
        }
        n = party_get_member(B_8C2EF514->list, t);
        sort_items(0, n, B_8C2EF514->list);
        if ((B_8C2EF514->f8f4 = shop_filter_sellable(B_8C2EF514->list)) != 0) {
            task->update = shop_st_sell_list;
        } else {
            shop_change_state(task, shop_st_sell_category);
        }
        break;
    case 2:
        se_play(130);
        task->update = shop_st_sell_list;
        return;
    }
}
void shop_st_sell_qty(Task *task)
{
    int id;
    int unused1;
    int qty;
    int unused2;
    int unused3;
    int type;
    int have;
    char unused4[64];

    id = B_8C2EF514->list[B_8C2EF514->pos[1]].id;
    have = gd_item_get(id);
    menu_cursor_move(&B_8C2EF514->f8c0[3], 16, 1, have);
    qty = B_8C2EF514->f8c0[3];
    shop_draw_active_glow(5);
    shop_draw_sell_list(3);
    shop_draw_sell_qty(5, 1);
    shop_set_message(D_8C08B354[4], 0, 0, 0);
    shop_draw_item_info(7, id);
    shop_draw_message_bar(1);
    shop_draw_money(2);
    shop_draw_total_price(10);
    type = item_get_type(id);
    if (type >= 10 && type <= 13) {
        shop_draw_equip_preview(9);
    }
    if (g_pad_work.cur->pressed & 4) {
        se_play(129);
        if (qty == have && gd_is_item_equipped(id) == 1) {
            B_8C2EF514->f924 = 1;
            B_8C2EF514->f8c0[5] = 1;
        } else {
            B_8C2EF514->f924 = 0;
            B_8C2EF514->f8c0[5] = 0;
        }
        task->update = shop_st_sell_confirm;
    } else if (g_pad_work.cur->pressed & 2) {
        se_play(130);
        task->update = shop_st_sell_list;
        return;
    }
}
void shop_st_sell_category(Task *task)
{
    int n;
    int t;

    menu_cursor_move(&B_8C2EF514->f8c0[4], 3, 0, 1);
    shop_draw_sell_categories(8);
    shop_set_message(D_8C08B354[2], 0, 0, 0);
    shop_draw_message_bar(1);
    if (g_pad_work.cur->pressed & 4) {
        if (B_8C2EF514->f8c0[4] == 0) {
            t = 16;
        } else {
            t = 15;
        }
        n = party_get_member(B_8C2EF514->list, t);
        sort_items(0, n, B_8C2EF514->list);
        if ((B_8C2EF514->f8f4 = shop_filter_sellable(B_8C2EF514->list)) != 0) {
            se_play(129);
            B_8C2EF514->f8c0[1] = B_8C2EF514->pos[1] = 0;
            shop_change_state(task, shop_st_sell_list);
        } else {
            sys_msg_show(21);
            se_play(131);
        }
        return;
    } else if (g_pad_work.cur->pressed & 2) {
        se_play(130);
        shop_change_state(task, shop_load);
        return;
    }
}
/* shop_draw_sell_list is called with jsr: more than 4 KB away. */
void shop_st_sell_list(Task *task)
{
    int id;
    int price;
    int type;
    unsigned short buf[32];

    menu_scroll_cursor_move(&B_8C2EF514->f8c0[1], &B_8C2EF514->pos[1], 32, 16, 0, 5, 0, B_8C2EF514->f8f4 - 1);
    id = B_8C2EF514->list[B_8C2EF514->pos[1]].id;
    price = item_get_price(id);
    shop_draw_active_glow(3);
    shop_draw_sell_list(3);
    format_sjis_int_padded(buf, price / 2, 8);
    shop_set_message(D_8C08B354[1], 0, 0, 0);
    shop_draw_item_info(7, id);
    shop_draw_message_bar(1);
    B_8C2EF514->f8c0[3] = 0;
    shop_draw_sell_qty(5, 0);
    shop_draw_money(2);
    type = item_get_type(id);
    if (type >= 10 && type <= 13) {
        shop_draw_equip_preview(9);
    }
    if (g_pad_work.cur->pressed & 4) {
        se_play(129);
        task->update = shop_st_sell_qty;
        B_8C2EF514->f8c0[2] = 1;
        B_8C2EF514->f8c0[3] = 1;
    } else if (g_pad_work.cur->pressed & 2) {
        se_play(130);
        shop_change_state(task, shop_st_sell_category);
        return;
    }
}
