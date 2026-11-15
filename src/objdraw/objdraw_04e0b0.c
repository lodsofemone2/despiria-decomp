/* objdraw_04e0b0.c -- translation unit objdraw_04e0b0 (objdraw), 0x8C04E0B0-0x8C050EC4, 36 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

#include "types.h"
#include "task.h"
#include "pad.h"
#include <ninja.h>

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
void file_065b90(int tex, int b);
void dennou_058230(float, float);
float dennou_058264(void);
float dennou_05824e(void);
float dennou_058270(void);
void pad_064f0c(void);
int se_play(short);
void sound_06efb0(short, int, int);
void menu_059518(void *, int, int, float);
void objdraw_04e800(char *a, int b, int c, int d);
void sprite_create_child_a(int a, int b, float x, float y, float z, int color);
void sprite_create_a(int a, int b, float x, float y, float z);

typedef struct Rect {
    int x0, y0, x1, y1;
} Rect;

void draw_rect_4color(Rect *rect, float z, int c0, int c1, int c2, int c3);
int util_0740d6(int i);
int util_0741fc(int i);
int util_0741d8(int i);
char *util_0740ac(int i);
int util_074190(int i);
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
int menu_0591bc(int item);
int sprintf(char *buf, const char *fmt, ...);
typedef struct GameState {
    u8 pad00[0x18];
    int money;               /* 0x18 */
} GameState;

extern GameState menu_b_8C2EDFB0;
extern char *D_8C08B388[];
void print_text_c(char *s, int x, int y, int flags, int color);
void menu_058c00(int x, int y, int w, int h);
void sprite_create_c(int spr, float x, float y, float z);
char *util_074088(int i);
int gd_item_get(int id);
int gamedata_04cfc0(int id);
void menu_058680(int x, int y, int w, int top, int count, int rows);
extern char *D_8C08B374[];
extern char *D_8C08B354[];
extern char D_8C079484[];
extern char D_8C07948C[];
extern PadState *g_pad;
extern int g_money;
int menu_05890c(int *p, int a, int b, int c);
int file_load_done(int tex);
int sprite_anim_bind(char *a, char *b, int c);
void encounter_050ec4(Task *task);
void sound_06ff2a(int n);
void util_07322c(unsigned short *dst, int value, int ndigits);
void shop_050154(Task *task);
void shop_050bb4(Task *task);
void shop_0505d0(Task *task);
void shop_0504b8(Task *task);
int menu_059176(int sel);
void gd_item_add(int id, int n);
void gd_money_add(int n);
int util_074040(int id);
void gamedata_04d140(int id);
void gamedata_04d28c(void);
int party_get_member(ShopItem *list, int kind);
void menu_05873c(int *a, int *b);
void util_073b74(int from, int n, ShopItem *list);
void shop_050d0c(Task *task);
void shop_050334(Task *task);
void shop_0507a0(Task *task);
void shop_050a08(Task *task);
void menu_0589e4(int *a, int *b, int c, int d, int e, int f, int g, int h);
int crt_074caa(int id);
extern char D_8C079460[];
extern char D_8C079464[];
extern char D_8C07946C[];
unsigned int strlen(const char *s);
extern char D_8C07945C[];
extern u32 menu_b_8C555CE8;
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
/* NEAR 119 (mostly an 8-byte layout shift): (1) scl.y/scl.z *= use fr2/fr1, fr1/fr0 where the
 * original restarts at fr3/fr2 for each statement; (2) in the sqrt term the original loads fx and
 * fy twice ((fx*fx)*D290 via fmac with D290 loaded last), ours reuses the register. Tried compound
 * vs plain scale, 6 orders/groupings of the sqrt term. */
void objdraw_04e104(ObjDraw *obj, float t, NJS_POINT3 pos, NJS_POINT3 scl)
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
    float fx;
    float fy;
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
    scl.x *= D_8C08B264;
    scl.y *= D_8C08B268;
    scl.z *= D_8C08B26C;
    njScale(&m, scl.x, scl.y, scl.z);
    m[12] = D_8C08B270 + pos.x;
    m[13] = D_8C08B274 + pos.y + D_8C08B298;
    m[14] = D_8C08B278 + pos.z + D_8C08B29C + -170.0f;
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
                fx = p3c.p[n].x;
                fy = p3c.p[n].y;
                p3c.p[n].z = pos.z - njCos(njAbs(njSqrt(fx * fx * D_8C08B290 + fy * fy * D_8C08B294) * 16384.0f) / D_8C08B280) * D_8C08B284;
                p3c.tex[n].tex.u = (u << 9) / 1280;
                p3c.tex[n].tex.v = (y << 8) / 480;
                p3c.col[n].color = col.color;
            }
            u += 28;
            for (y = 480; y >= 0; y -= 480, n++) {
                p3c.p[n].x = (k * 559 - off + u) * D_8C08B2A0;
                p3c.p[n].y = 240 - y;
                fx = p3c.p[n].x;
                fy = p3c.p[n].y;
                p3c.p[n].z = pos.z - njCos(njAbs(njSqrt(fx * fx * D_8C08B290 + fy * fy * D_8C08B294) * 16384.0f) / D_8C08B280) * D_8C08B284;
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
void objdraw_04e800(char *a, int b, int c, int d)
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
void shop_04eafc(int i, int *x, int *y)
{
    float f;

    f = dennou_05824e();
    *x = ((float)shop_d_8C08B2A4[i].x - shop_d_8C08B2A4[i].x0) * f + shop_d_8C08B2A4[i].x0;
    *y = ((float)shop_d_8C08B2A4[i].y - shop_d_8C08B2A4[i].y0) * f + shop_d_8C08B2A4[i].y0;
}
void shop_04eb9c(int k)
{
    int unused0;
    int x;
    int y;
    int z;
    int spr;
    int color;
    int unused[4];

    shop_04eafc(k, &x, &y);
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
void shop_04ece4(int k)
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

    shop_04eafc(k, &x, &y);
    z = -30;
    rw = 0;
    switch (k) {
    case 0:
        shop_04eaa0(k);
        break;
    case 1:
        shop_04eaa0(k);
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
        shop_04eaa0(k);
        break;
    case 7:
        spr = B_8C2EF514->list[B_8C2EF514->f8c0[1]].id;
        spr = util_0740d6(spr);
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
        shop_04eaa0(k);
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
void shop_04f190(unsigned char *str, int x, int y)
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
int shop_04f214(ShopItem *list)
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
        if (util_0741fc(id) & 4) {
            *out++ = *list;
            n++;
        }
        list++;
    }
    out->id = -1;
    return n;
}
void shop_04f284(int k, int sel)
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
    shop_04eafc(k, &x, &y);
    x += 20;
    y += 28;
    z = -20;
    price = util_0741d8(sel);
    shop_04ece4(k);
    if (sel < 0) {
        return;
    }
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.flags = 1;
    desc.color = -1;
    desc.scale = 1.0f;
    print_text_wrapped_desc(util_0740ac(sel), &desc, 8);
    type = menu_0591bc(sel);
    if (type == 16 || type == 17) {
        desc.x = x + 100;
        desc.y = y + 24;
        desc.color = battle_target_scope_text(util_074190(sel), buf);
        print_text_desc(buf, &desc);
    }
    if (B_8C2EF514->f8c0[0] == 1) {
        price /= 2;
    } else {
        price = price * B_8C2EF514->f928 / 100;
    }
    sprintf(buf, D_8C07945C, price);
    shop_04f190(buf, x + 76, y + 60);
}
void shop_04f41c(int k)
{
    int i;
    int unused;
    int x;
    int y;
    TextDesc desc;

    shop_04ece4(k);
    if (dennou_05824e() != 1.0f) {
        return;
    }
    x = shop_d_8C08B2A4[k].x;
    y = shop_d_8C08B2A4[k].y;
    x += 12;
    y += 12;
    menu_058c00(x, y + B_8C2EF514->f8c0[0] * 24, 96, 24);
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
/* NEAR 7: the colour constant for draw_rect_4color is loaded into r3 in the original (r1 here)
 * and the call address into r1 (r2): register choice only (tried y + p->h). */
void shop_04f50c(int k)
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
    rect.x0 = 0;
    rect.y0 = y;
    rect.x1 = 640;
    rect.y1 = p->h + y;
    draw_rect_4color(&rect, -40.0f, 0xC0020202, 0xC0020202, 0xC0020202, 0xC0020202);
    color = (int)(dennou_05824e() * 255.0f) << 24 | 0x00FFFFFF;
    if ((text = B_8C2EF514->f90c) != 0) {
        print_text_c(text, 320 - (int)strlen(text) * 24 / 2 / 2, y + (p->h - 24) / 2, flags, color);
    }
}
void shop_04f614(int k)
{
    GameState *p;
    int x;
    int y;
    int z;
    char buf[32];
    int color;

    p = &menu_b_8C2EDFB0;
    shop_04eafc(k, &x, &y);
    x += 50;
    y += 18;
    z = -20;
    color = -1;
    shop_04ece4(k);
    sprintf(buf, D_8C07945C, p->money);
    shop_04f190(buf, x, y);
}
void shop_04f67c(int k)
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
    shop_04eafc(k, &x, &y);
    x += 56;
    y += 8;
    z = -20;
    color = -1;
    shop_04ece4(k);
    id = B_8C2EF514->list[B_8C2EF514->pos[1]].id;
    if (id < 0) {
        price = 0;
    } else {
        price = util_0741d8(id) * B_8C2EF514->f8c0[3];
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
    shop_04f190(buf, x, y);
}
void shop_04f778(int k)
{
    GameState *p;
    int x;
    int y;
    int i;
    int id;
    int unused;
    TextDesc desc;

    p = &menu_b_8C2EDFB0;
    shop_04eafc(k, &x, &y);
    x += 20;
    y += 48;
    shop_04ece4(k);
    menu_058c00(x, B_8C2EF514->f8c0[1] * 24 + y, 216, 24);
    desc.x = x + 24;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    for (i = 0; i < B_8C2EF514->f8f4; i++) {
        desc.y = i * 24 + y;
        id = B_8C2EF514->list[i].id;
        sprite_create_c(menu_0591bc(id), x, desc.y, -20.0f);
        print_text_desc(util_074088(id), &desc);
    }
}
void shop_04f8a0(int k, int blink)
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

    shop_04eafc(k, &x, &y);
    x += 16;
    y += 16;
    z = -20;
    color = -1;
    shop_04ece4(k);
    id = B_8C2EF514->list[B_8C2EF514->pos[1]].id;
    have = gd_item_get(id);
    if (blink == 0 || (menu_b_8C555CE8 & 31) < 25) {
        sprintf(buf, D_8C079460, B_8C2EF514->f8c0[3]);
        shop_04f190(buf, x + 24, y);
    }
    sprintf(buf, D_8C079460, have);
    shop_04f190(buf, x + 104, y);
}
void shop_04f97c(int k, int blink)
{
    shop_04f8a0(k, blink);
}
void shop_04f994(int k)
{
    int x;
    int y;
    TextDesc desc;
    int sel;

    x = shop_d_8C08B2A4[k].x;
    y = shop_d_8C08B2A4[k].y;
    x += 8;
    y += 8;
    shop_04ece4(k);
    if (dennou_05824e() != 1.0f) {
        return;
    }
    sel = B_8C2EF514->f8c0[5];
    menu_058c00(x, sel * 24 + y, 72, 24);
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
    gamedata_04d232(equip, B_8C2EF514->list[B_8C2EF514->pos[1]].id);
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
void shop_04fc7c(int k, int blink)
{
    shop_04f8a0(k, blink);
}
void shop_04fc94(int k)
{
    int unused1;
    int unused2;
    int unused3;
    int x;
    int y;
    TextDesc desc;

    shop_04ece4(k);
    if (dennou_05824e() != 1.0f) {
        return;
    }
    x = shop_d_8C08B2A4[k].x;
    y = shop_d_8C08B2A4[k].y;
    x += 12;
    y += 12;
    menu_058c00(x, y + B_8C2EF514->f8c0[4] * 24, 96, 24);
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
void shop_04fd80(int k)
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
    shop_04eafc(k, &x, &y);
    x += 16;
    y += 40;
    shop_04ece4(k);
    top = B_8C2EF514->pos[1] - B_8C2EF514->f8c0[1];
    menu_058680(x + 216, y, 144, top, B_8C2EF514->f8f4, 6);
    menu_058c00(x, B_8C2EF514->f8c0[1] * 24 + y, 216, 24);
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
        sprite_create_c(menu_0591bc(id), x, desc.y, -20.0f);
        if (gamedata_04cfc0(id) == 1) {
            sprite_create_c(19, x, desc.y, -19.5f);
        }
        print_text_desc(util_074088(id), &desc);
    }
}
/* NEAR 35 (one instruction + one pool word, rest is layout): the else-if test of g_pad reloads
 * &g_pad from a new pool word in the original; ours reuses the register (the "&g_pad reloaded"
 * case of docs/compiler.md open problem 1; tried g_pad[0].pressed). */
void shop_load(Task *task)
{
    int i;
    int n;
    int unused;
    ShopDef *p;

    menu_05890c(&B_8C2EF514->f8c0[0], 3, 0, 2);
    shop_04f41c(0);
    objdraw_04e800(D_8C08B354[0], 0, 0, 0);
    shop_04f50c(1);
    if (B_8C2EF514->tex != 0) {
        if (file_load_done(B_8C2EF514->tex) == 1) {
            sprite_anim_bind(D_8C079484, D_8C07948C, 31);
            B_8C2EF514->tex = 0;
        } else {
            return;
        }
    }
    if (g_pad->pressed & 2) {
        se_play(130);
        shop_04e99a(task, encounter_050ec4);
        task->user_int = 30;
    } else if (g_pad->pressed & 4) {
        se_play(129);
        switch (B_8C2EF514->f8c0[0]) {
        case 0:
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
            shop_04e99a(task, shop_050154);
            break;
        case 1:
            shop_04e99a(task, shop_050bb4);
            break;
        case 2:
            shop_04e99a(task, encounter_050ec4);
            task->user_int = 30;
            break;
        }
        return;
    }
}
/* NEAR 28: same &g_pad reload in the else-if as shop_load (open problem 1); all else matches. */
void shop_050154(Task *task)
{
    int id;
    int price;
    unsigned short buf[32];
    int type;

    menu_05890c(&B_8C2EF514->f8c0[1], 3, 0, B_8C2EF514->f8f4 - 1);
    B_8C2EF514->pos[1] = B_8C2EF514->f8c0[1];
    id = B_8C2EF514->list[B_8C2EF514->f8c0[1]].id;
    price = util_0741d8(id) * B_8C2EF514->f928 / 100;
    shop_04eb9c(4);
    shop_04f778(4);
    shop_04f284(7, id);
    B_8C2EF514->f8c0[3] = 0;
    shop_04f97c(5, 0);
    type = util_0740d6(id);
    if (type >= 10 && type <= 13) {
        shop_04faa0(9);
    }
    util_07322c(buf, price, 8);
    objdraw_04e800(D_8C08B354[1], 0, 0, 0);
    shop_04f50c(1);
    shop_04f614(2);
    if (g_pad->pressed & 4) {
        if (g_money < price) {
            sound_06ff2a(22);
            se_play(131);
        } else if (gd_item_get(id) == 99) {
            sound_06ff2a(23);
            se_play(131);
        } else {
            task->update = shop_0505d0;
            B_8C2EF514->f8c0[3] = 1;
            se_play(129);
        }
    } else if (g_pad->pressed & 2) {
        se_play(130);
        shop_04e99a(task, shop_load);
        return;
    }
}
void shop_050334(Task *task)
{
    int id;
    int qty;
    int price;
    int r;
    int type;

    qty = B_8C2EF514->f8c0[3];
    id = B_8C2EF514->list[B_8C2EF514->f8c0[1]].id;
    price = util_0741d8(id) * B_8C2EF514->f928 / 100;
    menu_05890c(&B_8C2EF514->f8c0[5], 2, 0, 1);
    shop_04f994(6);
    shop_04f778(4);
    shop_04f97c(5, 0);
    shop_04f284(7, id);
    objdraw_04e800(D_8C08B354[6], 0, 0, 0);
    shop_04f50c(1);
    shop_04f614(2);
    shop_04f67c(10);
    type = util_0740d6(id);
    if (type >= 10 && type <= 13) {
        shop_04faa0(9);
    }
    switch (r = menu_059176(B_8C2EF514->f8c0[5])) {
    case 1:
        se_play(139);
        gd_item_add(id, qty);
        gd_money_add(-(price * qty));
        if (util_074040(id) == 1) {
            task->update = shop_0504b8;
            B_8C2EF514->f8c0[5] = 0;
        } else {
            task->update = shop_050154;
        }
        break;
    case 2:
        se_play(130);
        task->update = shop_050154;
    }
}
void shop_0504b8(Task *task)
{
    int id;
    int r;
    int type;

    id = B_8C2EF514->list[B_8C2EF514->f8c0[1]].id;
    menu_05890c(&B_8C2EF514->f8c0[5], 2, 0, 1);
    shop_04f994(6);
    shop_04f778(4);
    shop_04f97c(5, 0);
    shop_04f284(7, id);
    objdraw_04e800(D_8C08B354[3], 0, 0, 0);
    shop_04f50c(1);
    shop_04f614(2);
    type = util_0740d6(id);
    if (type >= 10 && type <= 13) {
        shop_04faa0(9);
    }
    switch (r = menu_059176(B_8C2EF514->f8c0[5])) {
    case 1:
        se_play(crt_074caa(id));
        gamedata_04d140(id);
        task->update = shop_050154;
        break;
    case 2:
        se_play(130);
        task->update = shop_050154;
    }
}
/* NEAR 22: the else-if test of g_pad reloads the pool address (open problem 1, as shop_load). */
void shop_0505d0(Task *task)
{
    int id;
    int max;
    int qty;
    int room;
    int price;
    int type;
    unsigned short buf[32];

    id = B_8C2EF514->list[B_8C2EF514->pos[1]].id;
    price = util_0741d8(id) * B_8C2EF514->f928 / 100;
    max = g_money / price;
    room = 99 - gd_item_get(id);
    if (max > room) {
        max = room;
    }
    menu_05890c(&B_8C2EF514->f8c0[3], 16, 1, max);
    qty = B_8C2EF514->f8c0[3];
    shop_04eb9c(5);
    shop_04f97c(5, 1);
    shop_04f778(4);
    shop_04f284(7, id);
    util_07322c(buf, price, 8);
    objdraw_04e800(D_8C08B354[4], 0, 0, 0);
    shop_04f50c(1);
    shop_04f67c(10);
    shop_04f614(2);
    type = util_0740d6(id);
    if (type >= 10 && type <= 13) {
        shop_04faa0(9);
    }
    if (g_pad->pressed & 4) {
        se_play(129);
        B_8C2EF514->f8c0[5] = 0;
        task->update = shop_050334;
    } else if (g_pad->pressed & 2) {
        se_play(130);
        task->update = shop_050154;
        return;
    }
}
/* NEAR 21: list[pos[1] + 1]: the original adds 1 to the index (add #1, @r0) where SHC folds it
 * into the displacement (@(8,r0)); tried (int)(i + 1) (unfolds but then reloads g_shop_work),
 * 1 + i, + 1U. */
void shop_0507a0(Task *task)
{
    int id;
    int qty;
    int price;
    int t;
    int r;
    int n;

    qty = B_8C2EF514->f8c0[3];
    id = B_8C2EF514->list[B_8C2EF514->pos[1]].id;
    price = util_0741d8(id) / 2;
    menu_05890c(&B_8C2EF514->f8c0[5], 2, 0, 1);
    shop_04fa8c(6);
    shop_04fd80(3);
    shop_04fc7c(5, 0);
    shop_04f284(7, id);
    if (B_8C2EF514->f924 == 1) {
        objdraw_04e800(D_8C08B354[5], 0, 0, 0);
    } else {
        objdraw_04e800(D_8C08B354[6], 0, 0, 0);
    }
    shop_04f50c(1);
    shop_04f614(2);
    shop_04f67c(10);
    t = util_0740d6(id);
    if (t >= 10 && t <= 13) {
        shop_04faa0(9);
    }
    switch (r = menu_059176(B_8C2EF514->f8c0[5])) {
    case 1:
        se_play(139);
        gd_item_add(id, -qty);
        gamedata_04d28c();
        gd_money_add(price * qty);
        if (gd_item_get(id) == 0 && B_8C2EF514->list[1 + B_8C2EF514->pos[1]].id == -1) {
            menu_05873c(&B_8C2EF514->f8c0[1], &B_8C2EF514->pos[1]);
        }
        if (B_8C2EF514->f8c0[4] == 0) {
            t = 16;
        } else {
            t = 15;
        }
        n = party_get_member(B_8C2EF514->list, t);
        util_073b74(0, n, B_8C2EF514->list);
        if ((B_8C2EF514->f8f4 = shop_04f214(B_8C2EF514->list)) != 0) {
            task->update = shop_050d0c;
        } else {
            shop_04e99a(task, shop_050bb4);
        }
        break;
    case 2:
        se_play(130);
        task->update = shop_050d0c;
        return;
    }
}
/* NEAR: the else-if test of g_pad reloads &g_pad from a new pool word (open problem 1). */
void shop_050a08(Task *task)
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
    menu_05890c(&B_8C2EF514->f8c0[3], 16, 1, have);
    qty = B_8C2EF514->f8c0[3];
    shop_04eb9c(5);
    shop_04fd80(3);
    shop_04fc7c(5, 1);
    objdraw_04e800(D_8C08B354[4], 0, 0, 0);
    shop_04f284(7, id);
    shop_04f50c(1);
    shop_04f614(2);
    shop_04f67c(10);
    type = util_0740d6(id);
    if (type >= 10 && type <= 13) {
        shop_04faa0(9);
    }
    if (g_pad->pressed & 4) {
        se_play(129);
        if (qty == have && gamedata_04cfc0(id) == 1) {
            B_8C2EF514->f924 = 1;
            B_8C2EF514->f8c0[5] = 1;
        } else {
            B_8C2EF514->f924 = 0;
            B_8C2EF514->f8c0[5] = 0;
        }
        task->update = shop_0507a0;
    } else if (g_pad->pressed & 2) {
        se_play(130);
        task->update = shop_050d0c;
        return;
    }
}
/* NEAR: the else-if test of g_pad reloads &g_pad from a new pool word (open problem 1). */
void shop_050bb4(Task *task)
{
    int n;
    int t;

    menu_05890c(&B_8C2EF514->f8c0[4], 3, 0, 1);
    shop_04fc94(8);
    objdraw_04e800(D_8C08B354[2], 0, 0, 0);
    shop_04f50c(1);
    if (g_pad->pressed & 4) {
        if (B_8C2EF514->f8c0[4] == 0) {
            t = 16;
        } else {
            t = 15;
        }
        n = party_get_member(B_8C2EF514->list, t);
        util_073b74(0, n, B_8C2EF514->list);
        if ((B_8C2EF514->f8f4 = shop_04f214(B_8C2EF514->list)) != 0) {
            se_play(129);
            B_8C2EF514->f8c0[1] = B_8C2EF514->pos[1] = 0;
            shop_04e99a(task, shop_050d0c);
        } else {
            sound_06ff2a(21);
            se_play(131);
        }
        return;
    } else if (g_pad->pressed & 2) {
        se_play(130);
        shop_04e99a(task, shop_load);
        return;
    }
}
/* NEAR: the else-if test of g_pad reloads the pool address (open problem 1); the bsr to
 * shop_04fd80 is a jsr in the original (out of bsr range once the earlier NEARs are fixed). */
void shop_050d0c(Task *task)
{
    int id;
    int price;
    int type;
    unsigned short buf[32];

    menu_0589e4(&B_8C2EF514->f8c0[1], &B_8C2EF514->pos[1], 32, 16, 0, 5, 0, B_8C2EF514->f8f4 - 1);
    id = B_8C2EF514->list[B_8C2EF514->pos[1]].id;
    price = util_0741d8(id);
    shop_04eb9c(3);
    shop_04fd80(3);
    util_07322c(buf, price / 2, 8);
    objdraw_04e800(D_8C08B354[1], 0, 0, 0);
    shop_04f284(7, id);
    shop_04f50c(1);
    B_8C2EF514->f8c0[3] = 0;
    shop_04fc7c(5, 0);
    shop_04f614(2);
    type = util_0740d6(id);
    if (type >= 10 && type <= 13) {
        shop_04faa0(9);
    }
    if (g_pad->pressed & 4) {
        se_play(129);
        task->update = shop_050a08;
        B_8C2EF514->f8c0[2] = 1;
        B_8C2EF514->f8c0[3] = 1;
    } else if (g_pad->pressed & 2) {
        se_play(130);
        shop_04e99a(task, shop_050bb4);
        return;
    }
}
