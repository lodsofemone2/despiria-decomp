/* text_draw_string.c -- translation unit text_draw_string (gfx), 0x8C011408-0x8C0194DC, 128 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */
/* link: msgwin_is_done */

#include "types.h"
#include <ninja.h>
#include <shinobi.h>

extern NJS_TEXLIST sprite_d_8C0810A4;
#include "task.h"
#include "pad.h"

extern PadState *g_pad;
extern u32 g_mode_bits;

void nj_set_texture(void *texlist);
void nj_set_render_mode(int mode);

/* from src/gfx/anim_frame_count.c */
extern int B_8C17A618[][10];
/* from src/gfx/text_draw_char.c */
typedef Vec3f Vec3;

typedef struct Vtx2 {
    float x, y;
} Vtx2;

typedef struct Uv {
    short u, v;
} Uv;

typedef union Argb {
    unsigned int argb;
    struct {
        unsigned char b, g, r, a;
    } c;
} Argb;

typedef struct Poly {
    Vtx2 *verts;
    Argb *colors;
    Uv *uvs;
} Poly;

typedef struct Glyph {
    char a;
    unsigned char b;
    unsigned char u, v;
} Glyph;


typedef struct Font {
    char pad00[0x18];
    Vec3 pos;                /* 0x18 */
    Vec3 rot;                /* 0x24 */
    Vec3 scale;              /* 0x30 */
    char pad3c[0x18];
    int tex;                 /* 0x54 */
    char pad58[0x04];
    int visible;             /* 0x5C */
    char pad60[0x04];
    char *text;              /* 0x64 */
    int base_tex;            /* 0x68 */
    int search;              /* 0x6C: 1 = look in the upper range first */
    int len;                 /* 0x70 */
    Argb color;              /* 0x74 */
    Argb shadow;             /* 0x78 */
    Vec3 adv;                /* 0x7C */
    int shadow_ofs;          /* 0x88 */
    unsigned int flags;      /* 0x8C */
} Font;

/* the sprite-font variant: same header as Font, a material colour at 0x70 */
typedef struct SprFont {
    char pad00[0x54];
    int tex;                 /* 0x54 */
    char pad58[0x0C];
    char *text;              /* 0x64 */
    int base_tex;            /* 0x68 */
    char pad6c[0x04];
    NJS_ARGB mat;            /* 0x70 */
} SprFont;

extern NJS_LIGHT B_8C555D00;

Glyph *font_find_glyph(unsigned short code, Font *font);
extern Glyph D_8C07E4A0[];
extern Glyph D_8C08000C[];
extern Glyph D_8C080F6C[];
extern Glyph D_8C080CC8[];
int font_char_width(int tex);
void nj_set_texture_num(int tex);
void nj_draw_polygon(Poly *poly, int n, float z, unsigned int attr);
/* from src/sprite/draw_digit.c */
typedef struct SprQuad {
    float x0, y0, x1, y1;
    float u0, v0, u1, v1;
} SprQuad;

typedef struct DigitPos {
    float x, y, z;
    int tex;            /* 0x0C */
    int attr;           /* 0x10 */
    int f14;            /* 0x14 */
} DigitPos;

void draw_sprite_uv_c(SprQuad *q, int tex, float z, int attr);

int text_draw_char(char *s, Font *font, Vec3 pos, Vec3 scale);

int text_draw_string(Font *font, Vec3 pos, Vec3 scale)
{
    Vec3 cur;
    int ok;
    int r;
    int i;
    char *p;
    unsigned short code;

    ok = 1;
    cur.x = pos.x;
    cur.y = pos.y;
    cur.z = pos.z;
    nj_set_texture(&sprite_d_8C0810A4);
    nj_set_render_mode(1);
    for (i = 0; i < font->len; i += 2) {
        p = font->text + i;
        code = (font->text[i] << 8) | (unsigned char)font->text[i + 1];
        if (code == 0xFF00) {
            cur.x = pos.x;
            cur.y += font->shadow_ofs;
        } else {
            r = text_draw_char(p, font, cur, scale);
            cur.x += font->adv.x;
            cur.y += font->adv.y;
            cur.z += font->adv.z;
        }
        if (r == 0) {
            ok = 0;
        }
    }
    return ok;
}
int font_char_width(int tex)
{
    int w;

    switch (tex) {
    case 0:
        w = 6;
        break;
    case 1:
        w = 12;
        break;
    case 2:
        w = 20;
        break;
    case 3:
        w = 16;
        break;
    }
    return w;
}

Glyph *font_find_glyph(unsigned short code, Font *font)
{
    Glyph *table;
    int unused;
    int n;
    int start;
    int lo;
    int hi;
    int mid;
    unsigned short c;

    switch (font->tex) {
    case 0:
        table = D_8C07E4A0;
        n = 1755;
        start = table[n - 1].u;
        break;
    case 1:
        table = D_8C08000C;
        n = 815;
        start = 0;
        break;
    case 2:
        table = D_8C080F6C;
        n = 71;
        start = 0;
        break;
    case 3:
        table = D_8C080CC8;
        n = 169;
        start = 0;
        break;
    }
    if (font->search == 1) {
        lo = n - start - 1;
        hi = n - 1;
        for (;;) {
            mid = lo + (hi - lo) / 2;
            c = (table[mid].a << 8) | table[mid].b;
            if (c == code) {
                return &table[mid];
            }
            if (c < code) {
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
            if (hi < lo) {
                break;
            }
        }
    }
    lo = 0;
    hi = n - start - 1;
    while (1) {
        mid = lo + (hi - lo) / 2;
        c = (table[mid].a << 8) | table[mid].b;
        if (c == code) {
            return &table[mid];
        }
        if (c < code) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
        if (hi < lo) {
            return 0;
        }
    }
}
int text_draw_char(char *s, Font *font, Vec3 pos, Vec3 scale)
{
    int unused0;
    Poly poly;
    Vtx2 verts[6];
    Argb colors[6];
    Uv uvs[6];
    char unused1[52];
    Glyph *glyph;
    Glyph gcopy;
    int ofs;
    unsigned int color;
    unsigned int shcol;
    int unused2;
    int i;
    int unused3;
    int unused4;
    float z;
    int width;
    short code;
    short unused5;
    int dx;
    int dy;
    int sh;

    code = (unsigned char)s[1] | (s[0] << 8);
    poly.verts = verts;
    poly.colors = colors;
    poly.uvs = uvs;
    font->tex = font->base_tex;
    if (font->tex < 0 || font->tex >= 21) {
        return 0;
    }
    glyph = font_find_glyph(code, font);
    if (glyph == 0) {
        return 0;
    }
    width = font_char_width(font->tex);
    if (font->tex == 1 && glyph->v >= 21) {
        gcopy = *glyph;
        glyph = &gcopy;
        gcopy.v -= 21;
        font->tex = 4;
    }
    color = font->color.argb;
    shcol = font->shadow.argb;
    nj_set_texture_num(font->tex);
    ofs = font->shadow_ofs;
    z = pos.z;
    if (z > -1.0f) {
        z = -1.0f;
    }
    if (font->shadow.c.a != 0 && (font->flags & 16) == 0) {
        dx = 0;
        dy = 0;
        sh = ofs * 1.15f;
        shcol = (shcol & 0x00FFFFFF) | (color & 0xFF000000);
        i = 0;
        poly.verts[i].x = pos.x + dx;
        poly.verts[i].y = pos.y + dy;
        poly.colors[i].argb = shcol;
        poly.uvs[i].u = glyph->u * width;
        poly.uvs[i].v = glyph->v * width;
        i++;
        poly.verts[i].x = pos.x + sh + dx;
        poly.verts[i].y = pos.y + dy;
        poly.colors[i].argb = shcol;
        poly.uvs[i].u = poly.uvs[0].u + width;
        poly.uvs[i].v = poly.uvs[0].v;
        i++;
        poly.verts[i].x = pos.x + sh + dx;
        poly.verts[i].y = pos.y + sh + dy;
        poly.colors[i].argb = shcol;
        poly.uvs[i].u = poly.uvs[0].u + width;
        poly.uvs[i].v = width + poly.uvs[0].v;
        i++;
        poly.verts[i].x = pos.x + dx;
        poly.verts[i].y = pos.y + sh + dy;
        poly.colors[i].argb = shcol;
        poly.uvs[i].u = poly.uvs[0].u;
        poly.uvs[i].v = width + poly.uvs[0].v;
        i++;
        nj_draw_polygon(&poly, i, z - 1.0f, 0x80000060);
    }
    i = 0;
    poly.verts[i].x = pos.x;
    poly.verts[i].y = pos.y;
    poly.colors[i].argb = color;
    poly.uvs[i].u = glyph->u * width;
    poly.uvs[i].v = glyph->v * width;
    i++;
    poly.verts[i].x = pos.x + ofs;
    poly.verts[i].y = pos.y;
    poly.colors[i].argb = color;
    poly.uvs[i].u = poly.uvs[0].u + width;
    poly.uvs[i].v = poly.uvs[0].v;
    i++;
    poly.verts[i].x = pos.x + ofs;
    poly.verts[i].y = pos.y + ofs;
    poly.colors[i].argb = color;
    poly.uvs[i].u = poly.uvs[0].u + width;
    poly.uvs[i].v = width + poly.uvs[0].v;
    i++;
    poly.verts[i].x = pos.x;
    poly.verts[i].y = pos.y + ofs;
    poly.colors[i].argb = color;
    poly.uvs[i].u = poly.uvs[0].u;
    poly.uvs[i].v = width + poly.uvs[0].v;
    i++;
    nj_draw_polygon(&poly, i, z, 0x80000060);
    if (font->flags & 15) {
        nj_set_texture_num(6);
        dy = font->flags - 1;
        dx = 256 - (3 - dy) * 16;
        poly.uvs[0].u = dx;
        poly.uvs[0].v = 240;
        poly.uvs[1].u = dx + 16;
        poly.uvs[1].v = 240;
        poly.uvs[2].u = dx + 16;
        poly.uvs[2].v = 256;
        poly.uvs[3].u = dx;
        poly.uvs[3].v = 256;
        poly.colors[0].argb = poly.colors[1].argb = poly.colors[2].argb = poly.colors[3].argb = shcol;
        nj_draw_polygon(&poly, i, z - 1.0f, 0x80000060);
    }
    return 1;
}
int text_draw_char_ex(char *s, SprFont *font, int angle, Vec3 pos, Vec3 scale);

int text_draw_char_scaled(SprFont *font, float angle, Vec3 pos, Vec3 scale)
{
    Vec3 cur;
    int ok;
    int r;
    int unused;
    char *p;
    char *q;

    ok = 1;
    cur.x = pos.x;
    cur.y = pos.y;
    cur.z = pos.z;
    nj_set_texture(&sprite_d_8C0810A4);
    p = font->text;
    q = font->text;
    r = text_draw_char_ex(p, font, angle, cur, scale);
    if (r == 0) {
        ok = 0;
    }
    njSetLightColor(&B_8C555D00, 1.0f, 1.0f, 1.0f);
    return ok;
}

int text_draw_char_ex(char *s, SprFont *font, int angle, Vec3 pos, Vec3 scale)
{
    NJS_SPRITE spr;
    NJS_TEXANIM anim;
    Glyph *glyph;
    int unused0;
    NJS_ARGB shadow = {1.0f, 0.1f, 0.1f, 0.1f};
    short code;
    short unused1;
    int width;

    code = (unsigned char)s[1] | (s[0] << 8);
    font->tex = font->base_tex;
    if (font->tex < 0 || font->tex >= 21) {
        return 0;
    }
    glyph = font_find_glyph(code, (Font *)font);
    if (glyph == 0) {
        return 0;
    }
    width = font_char_width(font->tex);
    njSetTextureNum(font->tex);
    anim.sx = 24;
    anim.sy = 24;
    anim.cx = 12;
    anim.cy = 12;
    anim.u1 = glyph->u * width;
    anim.v1 = glyph->v * width;
    anim.u2 = glyph->u * width + width;
    anim.v2 = glyph->v * width + width;
    anim.texid = font->tex;
    anim.attr = 0;
    spr.tlist = &sprite_d_8C0810A4;
    spr.tanim = &anim;
    spr.ang = NJM_DEG_ANG(angle);
    spr.sx = scale.x;
    spr.sy = scale.y;
    spr.p.x = pos.x;
    spr.p.y = pos.y;
    njSetConstantMaterial(&font->mat);
    njDrawSprite2D(&spr, 0, pos.z, 35);
    spr.p.x = pos.x + 2.0f;
    spr.p.y = pos.y + 2.0f;
    shadow.a = font->mat.a;
    njSetConstantMaterial(&shadow);
    njDrawSprite2D(&spr, 0, pos.z + -10.0f, 35);
    return 1;
}
typedef struct TextDesc {
    float x, y, z;
    int color;
    int f10;
    float scale;             /* 0x14 */
} TextDesc;

unsigned long strlen(const char *s);
char *strcpy(char *dst, const char *src);

void text_render_desc(char *s, TextDesc *desc, float scale);
void text_render_at(char *s, int x, int y, int z, float scale, int color, int f10);

void print_text(char *s, int x, int y, int color)
{
    text_render_at(s, x, y, 0, 1.0f, color, -1);
    return;
}

void print_text_desc(char *s, TextDesc *desc)
{
    text_render_desc(s, desc, 1.0f);
    return;
}

void print_text_c(char *s, int x, int y, int color, int f10)
{
    text_render_at(s, x, y, 0, 1.0f, color, f10);
    return;
}

void print_text_ex(char *s, int x, int y, int z, int color, int f10)
{
    text_render_at(s, x, y, z, 1.0f, color, f10);
    return;
}

void print_number(short code, int x, int y, int color, int f10)
{
    char buf[4] = {0, 0, 0, 0};
    float z;

    *(short *)buf = code;
    z = -15.0f;
    text_render_at(buf, x, y, z, 1.0f, color, f10);
    return;
}
int print_text_wrapped(char *s, int x, int y, int z, int color, int f10, int n)
{
    int len;
    char buf[128];

    len = (int)strlen(s) / 2;
    while (len > 0) {
        strcpy(buf, s);
        buf[n * 2] = 0;
        print_text_ex(buf, x, y, z, color, f10);
        s += n * 2;
        len -= n;
        y += 24;
    }
    return 1;
}

int print_text_wrapped_center(char *s, int x, int y, int z, int color, int f10, int n)
{
    int len;
    int w;
    char buf[64];

    len = (int)strlen(s) / 2;
    while (len > 0) {
        strcpy(buf, s);
        buf[n * 2] = 0;
        if ((w = strlen(buf)) < n * 2) {
            w = (n * 2 - w) / 2 * 24 / 2;
        } else {
            w = 0;
        }
        print_text_ex(buf, x + w, y, z, color, f10);
        s += n * 2;
        len -= n;
        y += 24;
    }
    return 1;
}

int print_text_wrapped_desc(char *s, TextDesc *desc, int n)
{
    int len;
    int y0;
    char buf[128];

    len = (int)strlen(s) / 2;
    y0 = desc->y;
    while (len > 0) {
        strcpy(buf, s);
        buf[n * 2] = 0;
        text_render_desc(buf, desc, desc->scale);
        s += n * 2;
        len -= n;
        desc->y += desc->scale * 24.0f;
    }
    desc->y = y0;
    return 1;
}

void print_text_wrapped0(char *s, int x, int y, int color, int f10, int n)
{
    print_text_wrapped(s, x, y, 0, color, f10, n);
}
void text_render(char *s, TextDesc *desc, float scale, int flag)
{
    Font font;
    int i;
    Vec3 sc;
    Vec3 unused0;
    Vec3 pos;
    int unused1;

    i = 0;
    sc.x = scale;
    sc.y = scale;
    sc.z = scale;
    pos.x = desc->x;
    pos.y = desc->y;
    pos.z = desc->z;
    for (i = 0; s[i] != 0; i++) {
    }
    font.base_tex = desc->color;
    font.text = s;
    font.len = i;
    font.color.argb = desc->f10;
    font.shadow.argb = (font.color.c.a << 24) + 0x20202;
    font.search = 0;
    font.flags = flag;
    if (desc->color == 3) {
        font.shadow_ofs = sc.x * 16.0f;
        font.adv.x = sc.x * 16.0f;
        font.adv.y = 0.0f;
        font.adv.z = 0.0f;
    } else if (desc->color == 2) {
        font.shadow_ofs = sc.x * 20.0f;
        font.adv.x = sc.x * 20.0f;
        font.adv.y = 0.0f;
        font.adv.z = 0.0f;
    } else {
        font.adv.x = sc.x * 24.0f;
        font.adv.y = 0.0f;
        font.adv.z = 0.0f;
        font.shadow_ofs = sc.x * 24.0f;
    }
    text_draw_string(&font, pos, sc);
    return;
}
void text_render_desc(char *s, TextDesc *desc, float scale)
{
    text_render(s, desc, scale, 0);
}

void text_render_at(char *s, int x, int y, int z, float scale, int color, int f10)
{
    TextDesc desc;

    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.color = color;
    desc.f10 = f10;
    text_render_desc(s, &desc, scale);
}
void print_text_small(char *s, int x, int y, int color, int f10)
{
    TextDesc desc;

    desc.x = x;
    desc.y = y;
    desc.z = 0.0f;
    desc.color = color;
    desc.f10 = f10;
    text_render(s, &desc, 1.0f, 16);
}

int print_text_small_wrapped(char *s, int x, int y, int color, int f10, int n)
{
    int len;
    char buf[128];

    len = (int)strlen(s) / 2;
    while (len > 0) {
        strcpy(buf, s);
        buf[n * 2] = 0;
        print_text_small(buf, x, y, color, f10);
        s += n * 2;
        len -= n;
        y += 24;
    }
    return 1;
}

void text_render_glyphs(char *s, TextDesc *desc, int max)
{
    Font font;
    int i = 0;
    Vec3 sc = {1.0f, 1.0f, 1.0f};
    Vec3 unused;
    Vec3 pos;

    pos.x = desc->x;
    pos.y = desc->y;
    pos.z = desc->z;
    for (i = 0; s[i] != 0 || s[i + 1] != 0; i++) {
    }
    if (i > max) {
        i = max;
    }
    font.base_tex = desc->color;
    font.text = s;
    font.len = i;
    font.color.argb = desc->f10;
    font.shadow.argb = 0;
    font.search = 0;
    font.flags = 0;
    if (desc->color == 3) {
        font.shadow_ofs = 16;
        font.adv.x = sc.x * 16.0f;
        font.adv.y = 0.0f;
        font.adv.z = 0.0f;
    } else {
        font.adv.x = sc.x * 24.0f;
        font.adv.y = 0.0f;
        font.adv.z = 0.0f;
        font.shadow_ofs = 24;
    }
    text_draw_string(&font, pos, sc);
    return;
}
typedef struct Rgba {
    unsigned char r, g, b, a;
} Rgba;

typedef struct MsgGlyph {
    int *state;              /* 0x00: 0 fade in, 1 fade out, 2 kill */
    float speed;             /* 0x04 */
    float alpha;             /* 0x08 */
    Rgba c0;                 /* 0x0C: colour at alpha 0 */
    Rgba c1;                 /* 0x10: colour at alpha 1 */
    Task *ref;               /* 0x14: position/scale are relative to it */
    Vec3 pos;                /* 0x18 */
    Vec3 scale;              /* 0x24 */
} MsgGlyph;

void msg_glyph_update(Task *t)
{
    MsgGlyph *w;
    Font *o;

    w = t->work;
    o = t->obj;
    switch (*w->state) {
    case 0:
        w->alpha += w->speed;
        break;
    case 1:
        w->alpha -= w->speed;
        if (w->alpha <= 0.0f) {
            task_kill(t);
        }
        break;
    case 2:
        task_kill(t);
    }
    if (w->alpha > 1.0f) {
        w->alpha = 1.0f;
    }
    if (w->alpha < 0.0f) {
        w->alpha = 0.0f;
    }
    o->color.c.r = w->c1.r * w->alpha + w->c0.r * (1.0f - w->alpha);
    o->color.c.g = w->c1.g * w->alpha + w->c0.g * (1.0f - w->alpha);
    o->color.c.b = w->c1.b * w->alpha + w->c0.b * (1.0f - w->alpha);
    o->color.c.a = w->c1.a * w->alpha + w->c0.a * (1.0f - w->alpha);
    t->pos.x = w->pos.x;
    t->pos.y = w->pos.y;
    t->pos.z = w->pos.z;
    t->pos.x += w->ref->pos.x;
    t->pos.y += w->ref->pos.y;
    t->pos.z += w->ref->pos.z;
    t->scale.x = w->scale.x;
    t->scale.y = w->scale.y;
    t->scale.z = w->scale.z;
    t->scale.x += w->ref->scale.x;
    t->scale.y += w->ref->scale.y;
    t->scale.z += w->ref->scale.z;
}
Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);

Task *msg_glyph_spawn(Task *ref, Font *src, int *state, float speed, int search, Vec3 pos, Vec3 scale)
{
    Task *t;
    MsgGlyph *w;
    Font *o;

    t = task_create(3, 48, msg_glyph_update, 0, 5, 0, 3, 0);
    if (t == 0) {
        return 0;
    }
    w = t->work;
    w->state = state;
    w->speed = speed;
    w->alpha = 0.0f;
    w->c0.r = w->c0.g = w->c0.b = w->c0.a = 0;
    w->c1.r = src->color.c.r;
    w->c1.g = src->color.c.g;
    w->c1.b = src->color.c.b;
    w->c1.a = src->color.c.a;
    o = t->obj;
    o->text = src->text;
    o->len = src->len;
    o->color.c.r = o->color.c.g = o->color.c.b = o->color.c.a = 0;
    o->shadow.c.r = src->shadow.c.r;
    o->shadow.c.g = src->shadow.c.g;
    o->shadow.c.b = src->shadow.c.b;
    o->shadow.c.a = src->shadow.c.a;
    o->base_tex = src->base_tex;
    o->search = search;
    o->shadow_ofs = 24;
    o->flags = src->flags;
    o->adv.x = src->adv.x;
    o->adv.y = src->adv.y;
    o->adv.z = src->adv.z;
    ((Font *)t->obj)->visible = 1;
    w->ref = ref;
    w->pos.x = pos.x;
    w->pos.y = pos.y;
    w->pos.z = pos.z;
    w->scale.x = scale.x;
    w->scale.y = scale.y;
    w->scale.z = scale.z;
    t->pos.x = w->pos.x;
    t->pos.y = w->pos.y;
    t->pos.z = w->pos.z;
    t->pos.x += w->ref->pos.x;
    t->pos.y += w->ref->pos.y;
    t->pos.z += w->ref->pos.z;
    t->scale.x = w->scale.x;
    t->scale.y = w->scale.y;
    t->scale.z = w->scale.z;
    t->scale.x += w->ref->scale.x;
    t->scale.y += w->ref->scale.y;
    t->scale.z += w->ref->scale.z;
    t->pos.x -= 2.0f;
    return t;
}
int func_8c012f12(char *s, int len)
{
    int i;
    int n;

    if (len <= 0) {
        return -1;
    }
    i = 0;
    n = 0;
    while (i + n < len) {
        if (s[i + n] == -1) {
            switch (s[i + n + 1]) {
            case 1:
            case 13:
            case 14:
            case 16:
            case 19:
            case 20:
            case 21:
            case 22:
                n += 2;
                break;
            case 2:
            case 3:
            case 12:
                n += 4;
                break;
            case 0:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
                goto end;
            }
        } else {
            i += 2;
        }
    }
end:
    return i / 2;
}

typedef struct MsgWin {
    Vec3 org;                /* 0x00 */
    Vec3 size;               /* 0x0C */
    Rgba color;              /* 0x18 */
    Rgba shadow;             /* 0x1C */
    Rgba wcolor;             /* 0x20: window colour */
    char pad24[0x04];
    int f28;                 /* 0x28 */
    int dx;                  /* 0x2C: advance per glyph, horizontal text */
    int dy;                  /* 0x30: advance per glyph, vertical text */
    int vertical;            /* 0x34 */
    int font;                /* 0x38 */
    char *text;              /* 0x3C */
    int wait;                /* 0x40 */
    int done;                /* 0x44 */
    int f48;                 /* 0x48 */
    int timer;               /* 0x4C */
    int states[2][10];       /* 0x50 */
    int n;                   /* 0xA0 */
    int page;                /* 0xA4 */
    int pos;                 /* 0xA8 */
    int fAC;                 /* 0xAC */
    int stop;                /* 0xB0 */
    Vec3 at;                 /* 0xB4 */
    Task *tasks[256];        /* 0xC0 */
    int count;               /* 0x4C0 */
    int nowait;              /* 0x4C4 */
    int f4C8;                /* 0x4C8 */
} MsgWin;

/* the window object (t->obj) */
typedef struct WinObj {
    char pad00[0x5C];
    int visible;             /* 0x5C */
    char pad60[0x04];
    unsigned char r, g, b, a;    /* 0x64 */
    Vec3 scale;              /* 0x68 */
} WinObj;

void *memcpy(void *dst, const void *src, unsigned long n);

void msgwin_destroy(Task *t)
{
    MsgWin *w;
    int i;

    w = t->work;
    for (i = 0; i < w->count; i++) {
        task_kill(w->tasks[i]);
    }
    w->count = 0;
}

int msgwin_is_done(Task *t)
{
    MsgWin *w;

    w = t->work;
    if (w->done == 1) {
        return 1;
    }
    return 0;
}
int util_0736bc(int id);
int dict_get_state(int id);
void dict_set_state(int id, unsigned char state);
int script_0674f8(void);

/* NEAR 5: the switch's default. The original's out-of-range jump and cases 8-11 go straight to
 * the switch end and a dead `bra` over the pool follows case 20/21; here the dead bra only
 * appears with an explicit `default: break;`, whose dispatch then targets that bra (same open
 * problem as master_create). Tried: no default, `default: ;`, `case 8..11: default:`, a for loop
 * with `default: continue;`, a double `break;`. */
void msgwin_update(Task *t)
{
    int unused;
    int i;
    Font font;
    MsgWin *w = t->work;
    Font *o = t->obj;
    Vec3 sc = {1.0f, 1.0f, 1.0f};
    unsigned char op;
    unsigned short code;
    unsigned char bit;
    int base;

    if (w->text[w->pos] == 0 && w->text[w->pos + 1] == 0) {
        w->done = 1;
        return;
    }
    do {
        if (w->wait > w->timer) {
        } else {
            while (w->text[w->pos] == -1) {
                op = w->text[w->pos + 1];
                switch (op) {
                case 0:
                    if (w->vertical == 0) {
                        w->at.x = 0.0f;
                        w->at.y += w->dy;
                    } else {
                        w->at.x += w->dx;
                        w->at.y = 0.0f;
                    }
                    w->n++;
                    if (w->n >= 10) {
                        for (i = 0; i < w->count; i++) {
                            task_kill(w->tasks[i]);
                        }
                        w->count = 0;
                        for (i = 0; i < 10; i++) {
                            w->states[w->page ^ 1][i] = 0;
                        }
                        w->at.x = 0.0f;
                        w->at.y = 0.0f;
                        w->at.z = 0.0f;
                        w->page ^= 1;
                        w->n = 0;
                    }
                    break;
                case 1:
                    w->wait = (unsigned short)w->text[w->pos + 2];
                    if (w->wait == 0) {
                        w->nowait = 1;
                    } else {
                        w->nowait = 0;
                    }
                    w->pos += 2;
                    break;
                case 2:
                    w->color.r = w->text[w->pos + 2] * 15;
                    w->color.g = w->text[w->pos + 3] * 15;
                    w->color.b = w->text[w->pos + 4] * 15;
                    w->color.a = w->text[w->pos + 5] * 15;
                    w->pos += 4;
                    break;
                case 22:
                    w->color.r = w->color.g = w->color.b = w->color.a = 255;
                    break;
                case 3:
                    w->shadow.r = w->text[w->pos + 2] * 15;
                    w->shadow.g = w->text[w->pos + 3] * 15;
                    w->shadow.b = w->text[w->pos + 4] * 15;
                    w->shadow.a = w->text[w->pos + 5] * 15;
                    w->pos += 4;
                    break;
                case 4:
                    w->font = 0;
                    break;
                case 5:
                    w->font = 1;
                    break;
                case 6:
                    w->font = 2;
                    break;
                case 7:
                    w->f28 = 7;
                    break;
                case 12:
                    w->dx = (int)(w->text + w->pos + 2);
                    w->dy = (int)(w->text + w->pos + 4);
                    w->pos += 4;
                    break;
                case 13:
                    w->pos += 2;
                    break;
                case 14:
                    w->pos += 2;
                    break;
                case 15:
                    break;
                case 16:
                    w->pos += 2;
                    break;
                case 17:
                    break;
                case 18:
                    w->stop = 1;
                    break;
                case 19:
                    w->pos += 2;
                    break;
                case 20:
                case 21:
                    if (op == 21) {
                        base = 180;
                    } else {
                        base = 0;
                    }
                    code = *(unsigned short *)(w->text + w->pos + 2);
                    bit = (unsigned char)code & 7;
                    code = util_0736bc(code >> 4);
                    if (dict_get_state(base + code) != bit) {
                        dict_set_state(base + code, bit | 8);
                        w->color.r = w->color.b = 90;
                        w->color.g = w->color.a = 255;
                    }
                    w->pos += 2;
                    break;
                case 8:
                case 9:
                case 10:
                case 11:
                default:
                    break;
                }
                w->pos += 2;
            }
            if (w->text[w->pos] == 0 && w->text[w->pos + 1] == 0) {
                w->done = 1;
                return;
            }
            if (w->stop == 1) {
                if (g_pad->pressed & 6) {
                    w->stop = 0;
                }
            }
            if (w->stop == 1) {
                return;
            }
            w->timer = 0;
            font.base_tex = w->font;
            font.text = w->text + w->pos;
            font.len = 2;
            font.color.c.a = w->color.a;
            font.color.c.r = w->color.r;
            font.color.c.g = w->color.g;
            font.color.c.b = w->color.b;
            font.shadow.c.a = w->shadow.a;
            font.shadow.c.r = w->shadow.r;
            font.shadow.c.g = w->shadow.g;
            font.shadow.c.b = w->shadow.b;
            if (w->vertical == 0 && script_0674f8() == 0) {
                if (w->at.x == 0.0f) {
                    font.flags = 1;
                } else if (w->text[w->pos + 2] == 0 && w->text[w->pos + 2 + 1] == 0) {
                    font.flags = 3;
                } else if (w->text[w->pos + 2] == -1 && w->text[w->pos + 2 + 1] == 0) {
                    font.flags = 3;
                } else if (w->text[w->pos + 2] == -1 && w->text[w->pos + 2 + 1] == 18) {
                    if (w->text[w->pos + 2 + 2] == -1 && w->text[w->pos + 2 + 3] == 0) {
                        font.flags = 3;
                    } else if (w->text[w->pos + 2 + 2] == 0 && w->text[w->pos + 2 + 3] == 0) {
                        font.flags = 3;
                    } else {
                        font.flags = 2;
                    }
                } else {
                    font.flags = 2;
                }
            } else {
                font.flags = 0;
            }
            if (w->count < 256) {
                w->tasks[w->count] = msg_glyph_spawn(t, &font, &w->states[w->page][w->n], 0.1f, w->vertical, w->at, sc);
                w->count++;
            }
            if (w->vertical == 0) {
                w->at.x += w->dx;
            } else {
                w->at.y += w->dy;
            }
            w->pos += 2;
        }
    } while (w->nowait == 1);
    w->timer++;
    if ((g_pad->held & 2) && t->user_int < 5 && !(g_mode_bits & 2)) {
        t->user_int++;
        msgwin_update(t);
    } else {
        t->user_int = 0;
    }
}
Task *msgwin_create(MsgWin *def)
{
    Task *t;
    MsgWin *w;
    WinObj *o;

    t = task_create(3, 0x4CC, msgwin_update, msgwin_destroy, 7, 1, 3, 0);
    if (t == 0) {
        goto fail;
    }
    w = t->work;
    t->user_int = 0;
    memcpy(w, def, 72);
    w->timer = 0;
    w->done = 0;
    w->f4C8 = 30;
    o = t->obj;
    o->r = w->wcolor.r;
    o->g = w->wcolor.g;
    o->b = w->wcolor.b;
    o->a = w->wcolor.a;
    t->pos.x = w->org.x;
    t->pos.y = w->org.y;
    t->pos.z = w->org.z;
    o->scale.x = w->size.x;
    o->scale.y = w->size.y;
    o->scale.z = w->size.z;
    o->scale.x *= 24.0f;
    o->scale.y *= 24.0f;
    ((WinObj *)t->obj)->visible = 1;
    return t;
fail:
    return 0;
}

void text_measure(unsigned short *s, int *width, int *height)
{
    unsigned short *p;
    unsigned short c;
    int lines;
    int cur;
    int max;

    lines = 1;
    cur = max = 0;
    p = s;
    for (;;) {
        if ((c = *p++) == 0) {
            max = (max > cur) ? max : cur;
            break;
        }
        if ((c & 0xFF) == 0xFF) {
            switch ((unsigned char)(c >> 8)) {
            case 1:
            case 13:
            case 14:
            case 16:
            case 19:
            case 20:
            case 21:
                p++;
                break;
            case 2:
            case 3:
            case 12:
                p += 2;
                break;
            case 0:
                if (cur > max) {
                    max = cur;
                }
                cur = 0;
                lines++;
                break;
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 18:
            case 22:
                break;
            }
        } else {
            cur++;
        }
    }
    *width = max;
    *height = lines;
}
/* one texture-font sheet, D_8C081088[] */
typedef struct TexFont {
    char *chars;             /* 0x00: the characters in sheet order */
    int w;                   /* 0x04 */
    int h;                   /* 0x08 */
    int cols;                /* 0x0C */
    int f10;                 /* 0x10 */
    int cw;                  /* 0x14 */
    int ch;                  /* 0x18 */
} TexFont;

extern TexFont D_8C081088[];
extern Sint8 B_8C17D020[];
extern NJS_TEXMEMLIST B_8C17AF70[];
extern Uint32 B_8C29D040[];
extern int B_8C29D020;

int util_0733e0(char *chars, char *c);

int font_glyph_uv(int font, char *c, SprQuad *q)
{
    int n;
    int unused0;
    float du;
    float dv;
    int unused1[2];
    TexFont *f;

    if ((n = util_0733e0(D_8C081088[font].chars, c)) == -1) {
        return 0;
    }
    f = &D_8C081088[font];
    du = 1.0f / f->w * f->cw;
    dv = 1.0f / f->h * f->ch;
    q->u0 = (n % f->cols) * du;
    q->u1 = q->u0 + du;
    q->v0 = (n / f->cols) * dv;
    q->v1 = q->v0 + dv;
    return 1;
}

/* MATCHes once draw_sprite_uv_c (0x8C017514) is out of bsr range: with the stubs in between it is
 * still close enough for a bsr (checked with the stub removed: gfx_013c08..gfx_clear_flag MATCH). */
void gfx_013c08(char *s, DigitPos *pos, int tex)
{
    SprQuad q;
    int size;
    int font;

    size = 36;
    font = 0;
    q.x0 = pos->x;
    q.y0 = pos->y;
    q.y1 = q.y0 + size;
    while (*s != 0) {
        if (font_glyph_uv(font, s, &q) == 1) {
            q.x1 = q.x0 + size;
            draw_sprite_uv_c(&q, tex, pos->z, pos->attr);
        }
        q.x0 += size;
        s += 2;
    }
}

void gfx_init(void)
{
    int unused;

    njInitTextureBuffer(B_8C17D020, 0x120000);
    njInitTexture(B_8C17AF70, 123);
    njSetVertexBuffer(B_8C29D040, 0x4E554);
    njInitVertexBuffer(80000, 0, -200000, 0, 0);
}

Sint8 *gfx_013cde(void)
{
    return B_8C17D020;
}

void gfx_clear_flag(void)
{
    if (B_8C29D020 == 1) {
        B_8C29D020 = 0;
    }
}
void lib_8c0ce31a(Uint32 *whole, Uint32 *max);

/* "m %d/f %d MEM", "m %d/f %d TEX": as literals the C section is not found in one piece */
extern char D_8C078668[];
extern char D_8C078678[];

void debug_show_memory(void)
{
    Uint32 whole;
    Uint32 max;

    if (g_pad->held & 8) {
        lib_8c0ce31a(&whole, &max);
        njPrint(NJM_LOCATION(20, 40), D_8C078668, max >> 10, whole >> 10);
    } else {
        njPrint(NJM_LOCATION(20, 40), D_8C078678, njCalcTexture(1) >> 10, njCalcTexture(0) >> 10);
    }
}

/* the sprite texture names, B_8C2EB594[] (the first 26 from D_8C078530) */

/* sprite texture slot info, g_tex_slots[] (anim_frame_count reads the same rows as int[10]
 * from B_8C17A618 = &g_tex_slots[0].counts) */
typedef struct TexSlotInfo {
    int w;                   /* 0x00 */
    int h;                   /* 0x04 */
    int f08;                 /* 0x08 */
    NJS_TEXANIM *anims[3];   /* 0x0C */
    int counts[3];           /* 0x18 */
    short loaded;            /* 0x24 */
    short f26;               /* 0x26 */
} TexSlotInfo;

extern NJS_TEXNAME B_8C2EB594[];
extern const NJS_TEXNAME D_8C078530[26];
extern TexSlotInfo g_tex_slots[];
extern int B_8C17AF3C;

void model_slots_init(void);

void tex_slots_init(void)
{
    int i;

    for (i = 0; i < sizeof(D_8C078530) / sizeof(D_8C078530[0]); i++) {
        B_8C2EB594[i] = D_8C078530[i];
    }
    for (i = 0; i < 59; i++) {
        B_8C2EB594[i].attr = 0x800000;
        B_8C2EB594[i].texaddr = i;
    }
    for (i = 0; i < 59; i++) {
        g_tex_slots[i].loaded = 0;
        g_tex_slots[i].f26 = 0;
    }
}

void gfx_reset(void)
{
    int unused;

    B_8C17AF3C = 0;
    B_8C29D020 = 0;
    tex_slots_init();
    model_slots_init();
    njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
    njClipZ(-100.0f, -30000.0f);
}

void nop_13ecc(void)
{
    int unused;
}

typedef struct SprObj {
    NJS_MATRIX m;            /* 0x00 */
    char pad40[0x44];
    float f84;               /* 0x84 */
    float f88;               /* 0x88 */
    float f8C;               /* 0x8C */
    int f90;                 /* 0x90 */
    int f94;                 /* 0x94 */
    int f98;                 /* 0x98 */
    int f9C;                 /* 0x9C */
} SprObj;

void obj_sprite_init(SprObj *o, int arg)
{
    o->f84 = 0.0f;
    njUnitMatrix(&o->m);
    o->f90 = o->f98 = 0;
    o->f94 = o->f9C = 255;
}

void obj_type8_init(SprObj *o, int arg)
{
    o->f84 = 0.0f;
    o->f88 = 0.0f;
    o->f8C = 0.0f;
}

void angle_wrap(float *a)
{
    if (*a >= 65536.0f) {
        *a -= 65536.0f;
        angle_wrap(a);
    } else if (*a < 0.0f) {
        *a += 65536.0f;
        angle_wrap(a);
    }
}
float crt_075114(float y, float x);

int sprite_draw_centered(SprObj *o, short *px, short *py, float scale, short x0, short y0)
{
    float len;
    float ang;
    float x;
    float y;

    x = x0 - o->f94 / 2;
    y = y0 - 128;
    ang = NJM_RAD_ANG(crt_075114(y, x));
    len = njSqrt(x * x + y * y);
    ang += scale * (256.0f - len * len / 256.0f);
    angle_wrap(&ang);
    *px = njCos(ang) * len + o->f94 / 2;
    *py = njSin(ang) * len + 128.0f;
    if (*px < o->f90) {
        *px = o->f90;
    }
    if (*py < o->f98) {
        *py = o->f98;
    }
    if (*px >= o->f94) {
        *px = o->f94 - 1;
    }
    if (*py >= o->f9C) {
        *py = o->f9C - 1;
    }
    return 1;
}
/* a sprite object (t->obj of the sprite tasks) */
typedef struct SprDrawObj {
    NJS_MATRIX m;            /* 0x00 */
    float r, g, b, a;        /* 0x40 */
    int f50;                 /* 0x50 */
    int slot;                /* 0x54: texture slot */
    char pad58[0x04];
    int visible;             /* 0x5C */
    int flags;               /* 0x60: 0x40 flip x, 0x80 flip y */
    NJS_SPRITE spr;          /* 0x64 */
    float frame;             /* 0x84 */
    int anim;                /* 0x88 */
    char pad8c[0x14];
    float amp;               /* 0xA0: wave amplitude, 0 = plain sprite */
    short speed;             /* 0xA4: wave phase step */
} SprDrawObj;


extern NJS_TEXANIM D_8C0894CC;

int sprite_draw(SprDrawObj *o, float ang, Vec3 pos, Vec3 scale)
{
    NJS_TEXANIM unused;
    NJS_ARGB col;
    float frac;
    float a1;
    float a2;
    int attr;

    if (o->slot < 0) {
        return 0;
    }
    if (sprite_d_8C0810A4.nbTexture <= o->slot) {
        return 0;
    }
    if (g_tex_slots[o->slot].loaded == 0) {
        return 0;
    }
    if (o->a == 0.0f) {
        return 0;
    }
    njControl3D(0x820);
    njSetTexture(&sprite_d_8C0810A4);
    frac = o->frame - (int)o->frame;
    a1 = (1.0f - frac) * 1.0f + frac * 0.0f;
    a2 = 1.0f;
    o->spr.tlist = &sprite_d_8C0810A4;
    if (g_tex_slots[o->slot].anims[o->anim] == 0) {
        D_8C0894CC.sx = g_tex_slots[o->slot].w;
        D_8C0894CC.sy = g_tex_slots[o->slot].h;
        D_8C0894CC.texid = o->slot;
        o->spr.tanim = &D_8C0894CC;
        o->spr.ang = ang;
        o->spr.sx = scale.x;
        o->spr.sy = scale.y;
        o->spr.p.x = pos.x;
        o->spr.p.y = pos.y;
        o->spr.p.z = pos.z;
    } else {
        o->spr.tanim = g_tex_slots[o->slot].anims[o->anim];
        o->spr.ang = ang;
        o->spr.sx = scale.x;
        o->spr.sy = scale.y;
        o->spr.p.x = pos.x;
        o->spr.p.y = pos.y;
        o->spr.p.z = pos.z;
    }
    col.r = o->r;
    col.g = o->g;
    col.b = o->b;
    col.a = o->a * a1;
    njSetConstantMaterial(&col);
    if (ang == 0.0f) {
        attr = 34;
    } else {
        attr = 35;
    }
    if (o->flags & 64) {
        attr |= 4;
    }
    if (o->flags & 128) {
        attr |= 8;
    }
    njDrawSprite2D(&o->spr, (int)o->frame, pos.z, attr);
    if (o->frame != (int)o->frame) {
        o->spr.tanim = g_tex_slots[o->slot].anims[o->anim];
        col.a = o->a * a2;
        njSetConstantMaterial(&col);
        njDrawSprite2D(&o->spr, (int)o->frame + 1, pos.z + -1.0f, attr);
    }
    col.r = col.g = col.b = col.a = 1.0f;
    njSetConstantMaterial(&col);
}
int sprite_draw_simple(SprDrawObj *o, float ang, Vec3 pos, Vec3 scale)
{
    NJS_TEXANIM anim;
    NJS_ARGB col;
    int attr;

    if (o->slot < 0) {
        return 0;
    }
    if (sprite_d_8C0810A4.nbTexture <= o->slot) {
        return 0;
    }
    if (g_tex_slots[o->slot].loaded == 0) {
        return 0;
    }
    njSetTexture(&sprite_d_8C0810A4);
    o->spr.tlist = &sprite_d_8C0810A4;
    if (g_tex_slots[o->slot].anims[o->anim] == 0) {
        anim.sx = g_tex_slots[o->slot].w;
        anim.sy = g_tex_slots[o->slot].h;
        anim.cx = 0;
        anim.cy = 0;
        anim.u1 = anim.v1 = 0;
        anim.u2 = anim.v2 = 255;
        anim.texid = o->slot;
        o->spr.tanim = &anim;
        o->spr.ang = ang;
        o->spr.sx = scale.x;
        o->spr.sy = scale.y;
        o->spr.p.x = pos.x;
        o->spr.p.y = pos.y;
        o->spr.p.z = pos.z;
    } else {
        o->spr.tanim = g_tex_slots[o->slot].anims[o->anim];
        o->spr.ang = ang;
        o->spr.sx = scale.x;
        o->spr.sy = scale.y;
        o->spr.p.x = pos.x;
        o->spr.p.y = pos.y;
        o->spr.p.z = pos.z;
    }
    col.r = o->r;
    col.g = o->g;
    col.b = o->b;
    col.a = o->a;
    njSetConstantMaterial(&col);
    if (ang == 0.0f) {
        attr = 34;
    } else {
        attr = 35;
    }
    attr |= 16;
    njDrawSprite3D(&o->spr, (int)o->frame, attr);
    col.r = col.g = col.b = col.a = 1.0f;
    njSetConstantMaterial(&col);
}
/* the sprite drawn as a mesh of strips (each glyph cell through sprite_draw_centered), or as a
 * waving band when flags & 0x20 */
extern Uint32 menu_b_8C555CE8;

int sprite_draw_3d(SprDrawObj *o, float ang, Vec3 pos, Vec3 scale)
{
    NJS_POINT2 pts[64];
    NJS_COLOR cols[64];
    NJS_COLOR uvs[64];
    NJS_POINT2COL pc;
    NJS_MATRIX unused;
    int j;
    int k;
    int n;
    int cu;
    NJS_TEXANIM *ta;
    NJS_TEXANIM anim;
    float frac;
    float a1;
    float a2;
    Uint32 attr;
    NJS_COLOR col;
    int segs;
    float dv;
    float v;
    float dy;
    float x0;
    float y0;
    float y;
    float w;
    float phase;
    float speed;
    float amp;
    float s;

    if (o->amp == 0.0f) {
        return sprite_draw(o, ang, pos, scale);
    }
    if (o->a == 0.0f) {
        return 0;
    }
    if (g_tex_slots[o->slot].loaded == 0) {
        return 0;
    }
    if (g_tex_slots[o->slot].anims[o->anim] != 0) {
        ta = g_tex_slots[o->slot].anims[o->anim] + (int)o->frame;
    } else {
        anim.sx = g_tex_slots[o->slot].w;
        anim.sy = g_tex_slots[o->slot].h;
        anim.cx = 0;
        anim.cy = 0;
        anim.u1 = anim.v1 = 0;
        anim.u2 = anim.v2 = 255;
        anim.texid = o->slot;
        ta = &anim;
    }
    pc.p = pts;
    pc.col = cols;
    pc.tex = uvs;
    njSetTexture(&sprite_d_8C0810A4);
    njSetTextureNum(o->slot);
    if (o->flags & 32) {
        col.argb.r = o->r * 255.0f;
        col.argb.g = o->g * 255.0f;
        col.argb.b = o->b * 255.0f;
        col.argb.a = o->a * 255.0f;
        attr = 0x80000060;
        segs = 64;
        amp = o->amp;
        speed = o->speed;
        pc.tex[0].tex.u = 0;
        pc.tex[1].tex.u = ta->u2;
        pc.tex[2].tex.u = ta->u2;
        pc.tex[3].tex.u = 0;
        for (n = 0; n < 4; n++) {
            pc.col[n] = col;
        }
        dv = (float)ta->v2 / segs;
        if (dv < 1.0f) {
            dv = 1.0f;
        }
        v = 0.0f;
        y = 0.0f;
        phase = menu_b_8C555CE8;
        w = ta->sx * scale.x;
        x0 = pos.x - ta->cx * scale.x;
        y0 = pos.y - ta->cy * scale.y;
        dy = (float)ta->sy / segs * scale.y;
        for (n = 0; n < segs; n++) {
            s = njCos(NJM_DEG_ANG(phase)) * amp;
            pc.p[0].x = x0 + s;
            pc.p[1].x = pc.p[0].x + w;
            pc.p[0].y = pc.p[1].y = y0 + y;
            pc.tex[0].tex.v = pc.tex[1].tex.v = v;
            phase += speed;
            y += dy;
            v += dv;
            s = njCos(NJM_DEG_ANG(phase)) * amp;
            pc.p[3].x = x0 + s;
            pc.p[2].x = pc.p[3].x + w;
            pc.p[2].y = pc.p[3].y = y0 + y;
            pc.tex[2].tex.v = pc.tex[3].tex.v = v;
            njDrawPolygon2D(&pc, 4, pos.z, attr);
        }
    } else if (o->frame != (int)o->frame && g_tex_slots[o->slot].anims[o->anim] != 0) {
        frac = o->frame - (int)o->frame;
        a1 = (1.0f - frac) * 1.0f + frac * 0.0f;
        a2 = 1.0f;
        col.argb.r = o->r * a1 * 255.0f;
        col.argb.g = o->g * a1 * 255.0f;
        col.argb.b = o->b * a1 * 255.0f;
        col.argb.a = o->a * a1 * 255.0f;
        for (j = 0; j < ta->sx; j += ta->sx / 4) {
            n = 0;
            cu = j;
            for (k = 0; k <= ta->sy; k += ta->sy / 4, n++) {
                pc.p[n].x = pos.x + cu * scale.x - ta->cx * scale.x;
                pc.p[n].y = pos.y + k * scale.y - ta->cy * scale.y;
                sprite_draw_centered((SprObj *)o, &pc.tex[n].tex.u, &pc.tex[n].tex.v, o->amp,
                                     ta->u1 + cu * (ta->u2 - ta->u1) / ta->sx,
                                     ta->v1 + k * (ta->v2 - ta->v1) / ta->sy);
                pc.col[n] = col;
            }
            cu += ta->sx / 4;
            for (k = ta->sy; k >= 0; k -= ta->sy / 4, n++) {
                pc.p[n].x = pos.x + cu * scale.x - ta->cx * scale.x;
                pc.p[n].y = pos.y + k * scale.y - ta->cy * scale.y;
                sprite_draw_centered((SprObj *)o, &pc.tex[n].tex.u, &pc.tex[n].tex.v, o->amp,
                                     ta->u1 + cu * (ta->u2 - ta->u1) / ta->sx,
                                     ta->v1 + k * (ta->v2 - ta->v1) / ta->sy);
                pc.col[n] = col;
            }
            pc.num = n;
            njDrawPolygon2D(&pc, n, pos.z + 1.0f, 0x80000060);
        }

        ta = &g_tex_slots[o->slot].anims[o->anim][(int)o->frame + 1];
        col.argb.a = o->a * a2 * 255.0f;
        for (j = 0; j < ta->sx; j += ta->sx / 4) {
            n = 0;
            cu = j;
            for (k = 0; k <= ta->sy; k += ta->sy / 4, n++) {
                pc.p[n].x = pos.x + cu * scale.x - ta->cx * scale.x;
                pc.p[n].y = pos.y + k * scale.y - ta->cy * scale.y;
                sprite_draw_centered((SprObj *)o, &pc.tex[n].tex.u, &pc.tex[n].tex.v, o->amp,
                                     ta->u1 + cu * (ta->u2 - ta->u1) / ta->sx,
                                     ta->v1 + k * (ta->v2 - ta->v1) / ta->sy);
                pc.col[n] = col;
            }
            cu += ta->sx / 4;
            for (k = ta->sy; k >= 0; k -= ta->sy / 4, n++) {
                pc.p[n].x = pos.x + cu * scale.x - ta->cx * scale.x;
                pc.p[n].y = pos.y + k * scale.y - ta->cy * scale.y;
                sprite_draw_centered((SprObj *)o, &pc.tex[n].tex.u, &pc.tex[n].tex.v, o->amp,
                                     ta->u1 + cu * (ta->u2 - ta->u1) / ta->sx,
                                     ta->v1 + k * (ta->v2 - ta->v1) / ta->sy);
                pc.col[n] = col;
            }
            pc.num = n;
            njDrawPolygon2D(&pc, n, pos.z + -1.0f, 0x80000060);
        }

    } else {
        col.argb.r = o->r * 255.0f;
        col.argb.g = o->g * 255.0f;
        col.argb.b = o->b * 255.0f;
        col.argb.a = o->a * 255.0f;
        if (o->a != 1.0f) {
            attr = 0x80000060;
        } else {
            attr = 0x80000020;
        }
        for (j = 0; j < ta->sx; j += ta->sx / 4) {
            n = 0;
            cu = j;
            for (k = 0; k <= ta->sy; k += ta->sy / 4, n++) {
                pc.p[n].x = pos.x + cu * scale.x - ta->cx * scale.x;
                pc.p[n].y = pos.y + k * scale.y - ta->cy * scale.y;
                sprite_draw_centered((SprObj *)o, &pc.tex[n].tex.u, &pc.tex[n].tex.v, o->amp,
                                     ta->u1 + cu * (ta->u2 - ta->u1) / ta->sx,
                                     ta->v1 + k * (ta->v2 - ta->v1) / ta->sy);
                pc.col[n] = col;
            }
            cu += ta->sx / 4;
            for (k = ta->sy; k >= 0; k -= ta->sy / 4, n++) {
                pc.p[n].x = pos.x + cu * scale.x - ta->cx * scale.x;
                pc.p[n].y = pos.y + k * scale.y - ta->cy * scale.y;
                sprite_draw_centered((SprObj *)o, &pc.tex[n].tex.u, &pc.tex[n].tex.v, o->amp,
                                     ta->u1 + cu * (ta->u2 - ta->u1) / ta->sx,
                                     ta->v1 + k * (ta->v2 - ta->v1) / ta->sy);
                pc.col[n] = col;
            }
            pc.num = n;
            njDrawPolygon2D(&pc, n, pos.z, attr);
        }

    }
}
void tex_release(NJS_TEXLIST *tl, int n);

void tex_slot_free(int slot)
{
    if (slot < 0 || slot >= 59) {
        return;
    }
    if (g_tex_slots[slot].loaded == 0) {
        return;
    }
    tex_release(&sprite_d_8C0810A4, slot);
    B_8C29D020 = 1;
    g_tex_slots[slot].loaded = 0;
}

void tex_slots_free_dynamic(void)
{
    int i;

    for (i = 22; i < 59; i++) {
        tex_slot_free(i);
    }
}

/* the size words of a texture header */
typedef struct TexHdr {
    int f00;
    unsigned short w;        /* 0x04 */
    unsigned short h;        /* 0x06 */
} TexHdr;

void file_065f88(char *dir);
void script_06806c(TexHdr *hdr, int n);

int func_8c01595c(char *dir, char *name, int slot)
{
    TexHdr hdr;
    int unused;

    if (slot < 0 || slot >= 59) {
        return 0;
    }
    njSetTexture(&sprite_d_8C0810A4);
    tex_slot_free(slot);
    B_8C2EB594[slot].filename = name;
    B_8C2EB594[slot].texaddr = slot;
    B_8C2EB594[slot].attr = 0x800000;
    file_065f88(dir);
    if (njLoadTextureNum(slot) != 1) {
        return 0;
    }
    script_06806c(&hdr, slot);
    g_tex_slots[slot].w = hdr.w;
    g_tex_slots[slot].h = hdr.h;
    g_tex_slots[slot].f08 = slot;
    g_tex_slots[slot].anims[0] = 0;
    g_tex_slots[slot].loaded = 1;
    return 1;
}

void tex_slot_set_size(TexHdr *hdr, int slot)
{
    g_tex_slots[slot].w = hdr->w;
    g_tex_slots[slot].h = hdr->h;
    g_tex_slots[slot].f08 = slot;
}
void tex_slot_set_flag(int slot, int flag)
{
    g_tex_slots[slot].loaded = flag;
}

int tex_slot_width(int slot)
{
    return g_tex_slots[slot].w;
}

int file_load_name(int afs, char *name, void *dest, int size, int param);
int file_load_afs(int afs, int entry, void *dest, int size, int param);
void file_load_set_slot(int req, int a, int b);

int tex_slot_load_file(int afs, char *name, int slot)
{
    int req;

    if (slot < 0 || slot >= 59) {
        return 0;
    }
    req = file_load_name(afs, name, _nj_texture_buffer_st, 0, 1);
    g_tex_slots[slot].anims[0] = 0;
    file_load_set_slot(req, slot, 0);
    return req;
}

int tex_slot_load_afs(int afs, int entry, int slot)
{
    int req;

    if (slot < 0 || slot >= 59) {
        return 0;
    }
    req = file_load_afs(afs, entry, _nj_texture_buffer_st, 0, 1);
    g_tex_slots[slot].anims[0] = 0;
    file_load_set_slot(req, slot, 0);
    return req;
}
extern int overlay_b_8C17AF40;
/* {0, 0, 0} and {1, 1, 1}: probably initialised locals in the original; as initialisers here the
 * C section has a gap (D_8C0784DC..D_8C078688 is not defined in this file) and cannot be placed.
 * The struct copies compile to the same code. */
extern const Vec3 D_8C078688;
extern const Vec3 D_8C078694;

void *sys_malloc(unsigned long size);
void sys_free(void *p);
void syCacheOCWB(void *address, Uint32 size);
void movie_07271c(int a, int b);
void tex_slot_upload(int slot, int w, int h);

/* the captured screen texture (slot overlay_b_8C17AF40), shrunk to 320x240 and drawn once.
 * NEAR 1: the switch's default: the original's compare jumps straight to the end and a dead
 * `bra` follows case 1, here only `default: break;` gives the dead bra and the jump targets it
 * (open problem, see msgwin_update). */
int overlay_draw(void)
{
    int unused;
    SprDrawObj obj;
    Vec3 pos;
    Vec3 scale;
    short *buf;
    int size;
    int ofs;
    short *pix;
    int x;
    int y;

    pos = D_8C078688;
    scale = D_8C078694;
    njSetTexture(&sprite_d_8C0810A4);
    switch (B_8C17AF3C) {
    case 1:
        if (g_tex_slots[overlay_b_8C17AF40].loaded != 0) {
            njRenderTextureNum(overlay_b_8C17AF40);
        } else {
            for (;;) {
            }
        }
        size = g_tex_slots[overlay_b_8C17AF40].w * g_tex_slots[overlay_b_8C17AF40].h * 2;
        buf = sys_malloc(size);
        ofs = 0;
        njReadTexturePartNum(overlay_b_8C17AF40, (Sint8 *)buf, ofs, size);
        tex_slot_free(overlay_b_8C17AF40);
        tex_slot_upload(overlay_b_8C17AF40, 0x200, 0x100);
        pix = buf;
        for (y = 0; y < 240; y++) {
            for (x = 0; x < 320; x++) {
                pix[y * 512 + x] = pix[(int)(x * 2.0f) + y * 2048];
            }
        }
        syCacheOCWB(buf, size);
        njReLoadTexturePartNum(overlay_b_8C17AF40, (Sint8 *)buf, ofs, size);
        sys_free(buf);
        B_8C17AF3C = 0;
        movie_07271c(0, 0);
        njUnitMatrix(&obj.m);
        obj.f50 = 1;
        obj.slot = overlay_b_8C17AF40;
        obj.visible = 1;
        obj.r = 1.0f;
        obj.g = 1.0f;
        obj.b = 1.0f;
        obj.a = 1.0f;
        obj.frame = 0.0f;
        obj.anim = 0;
        obj.amp = 0.0f;
        sprite_draw_3d(&obj, 0.0f, pos, scale);
        break;
    default:
        break;
    }
    return 1;
}

int overlay_hide(void)
{
    B_8C17AF3C = 0;
    tex_slot_free(overlay_b_8C17AF40);
    return 1;
}

int overlay_show(int slot)
{
    B_8C17AF3C = 1;
    overlay_b_8C17AF40 = slot;
    return 1;
}
/* named animation sets for sprite_anim_bind, D_8C0894E0[] (ends with a null name: the default) */
typedef struct AnimDef {
    char *name;
    NJS_TEXANIM *anim;
    int count;
} AnimDef;

int strcmp(const char *a, const char *b);

extern AnimDef D_8C0894E0[];
extern char D_8C078768[];
extern char D_8C0786A0[];
extern NJS_TEXANIM D_8C081BD8[];
extern NJS_TEXANIM D_8C081C64[];
extern NJS_TEXANIM D_8C081CF0[];
extern NJS_TEXANIM D_8C081D7C[];
extern NJS_TEXANIM D_8C081DE0[];
extern NJS_TEXANIM D_8C081E44[];

int sprite_anim_bind(int unused, char *name, int slot)
{
    int j;
    int n;
    int i;
    AnimDef *d = D_8C0894E0;

    if (slot < 0 || slot >= 59) {
        return 0;
    }
    n = 1;
    if (strcmp(name, D_8C078768) == 0) {
        g_tex_slots[slot].anims[0] = D_8C081BD8;
        g_tex_slots[slot].counts[0] = 7;
        g_tex_slots[slot].anims[1] = D_8C081C64;
        g_tex_slots[slot].counts[1] = 7;
        g_tex_slots[slot].anims[2] = D_8C081CF0;
        g_tex_slots[slot].counts[2] = 7;
        n = 3;
    } else if (strcmp(name, D_8C0786A0) == 0) {
        g_tex_slots[slot].anims[0] = D_8C081D7C;
        g_tex_slots[slot].counts[0] = 5;
        g_tex_slots[slot].anims[1] = D_8C081DE0;
        g_tex_slots[slot].counts[1] = 5;
        g_tex_slots[slot].anims[2] = D_8C081E44;
        g_tex_slots[slot].counts[2] = 6;
        n = 3;
    } else {
        for (; d->name != 0; d++) {
            if (strcmp(name, d->name) == 0) {
                g_tex_slots[slot].anims[0] = d->anim;
                g_tex_slots[slot].counts[0] = d->count;
                break;
            }
        }
        if (d->name == 0) {
            g_tex_slots[slot].anims[0] = d->anim;
            g_tex_slots[slot].counts[0] = d->count;
        }
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < g_tex_slots[slot].counts[i]; j++) {
            g_tex_slots[slot].anims[i][j].texid = slot;
        }
    }
    return 1;
}
/* fixed animation sets per slot, D_8C08978C[12] and D_8C08981C[6] */
typedef struct AnimSlot {
    int slot;
    NJS_TEXANIM *anim;
    int count;
} AnimSlot;

extern AnimSlot D_8C08978C[];
extern AnimSlot D_8C08981C[];

int sprite_anims_bind_a(int tex)
{
    int j;
    int s;
    int unused;
    int n;
    int i;
    AnimSlot *e = D_8C08978C;

    n = 12;
    for (i = 0; i < n; i++) {
        s = e->slot;
        g_tex_slots[s].anims[0] = e->anim;
        g_tex_slots[s].counts[0] = e->count;
        for (j = 0; j < g_tex_slots[s].counts[0]; j++) {
            g_tex_slots[s].anims[0][j].texid = tex;
        }
        g_tex_slots[s].f08 = tex;
        g_tex_slots[s].loaded = 1;
        e++;
    }
    return 1;
}

int sprite_anims_bind_b(int tex)
{
    int j;
    int s;
    int unused;
    int n;
    int i;
    AnimSlot *e = D_8C08981C;

    n = 6;
    for (i = 0; i < n; i++) {
        s = e->slot;
        g_tex_slots[s].anims[0] = e->anim;
        g_tex_slots[s].counts[0] = e->count;
        for (j = 0; j < g_tex_slots[s].counts[0]; j++) {
            g_tex_slots[s].anims[0][j].texid = tex;
        }
        g_tex_slots[s].f08 = tex;
        g_tex_slots[s].loaded = 1;
        e++;
    }
    return 1;
}
int anim_frame_count(int anim, int frame)
{
    return B_8C17A618[anim][frame];
}
int tex_slot_ready(int slot)
{
    if (g_tex_slots[slot].f26) {
        return 1;
    } else if (g_tex_slots[slot].loaded) {
        return 1;
    }
    return 0;
}
int sprite_create(int type, int frame, float x, float y, float z)
{
    Task *t;
    SprDrawObj *o;

    t = task_create(4, 0, 0, 0, 1, type, 3, 0);
    if (t == 0) {
        return 0;
    }
    ((SprDrawObj *)t->obj)->visible = 1;
    o = t->obj;
    o->frame = frame;
    t->pos.x = x;
    t->pos.y = y;
    t->pos.z = z;
    ((SprDrawObj *)t->obj)->a = 1.0f;
    task_kill(t);
    return 1;
}

int func_8c016488(int type, int frame, float x, float y, float z, float r, float g, float b, float a)
{
    Task *t;
    SprDrawObj *o;

    t = task_create(4, 0, 0, 0, 1, type, 3, 0);
    if (t == 0) {
        return 0;
    }
    ((SprDrawObj *)t->obj)->visible = 1;
    o = t->obj;
    o->frame = frame;
    t->pos.x = x;
    t->pos.y = y;
    t->pos.z = z;
    o->r = r;
    o->g = g;
    o->b = b;
    ((SprDrawObj *)t->obj)->a = a;
    task_kill(t);
    return 1;
}

int sprite_create_scaled(int type, int frame, float x, float y, float z, float sx, float sy)
{
    Task *t;
    SprDrawObj *o;

    t = task_create(4, 0, 0, 0, 1, type, 3, 0);
    if (t == 0) {
        return 0;
    }
    ((SprDrawObj *)t->obj)->visible = 1;
    o = t->obj;
    o->frame = frame;
    ((SprDrawObj *)t->obj)->a = 1.0f;
    t->pos.x = x;
    t->pos.y = y;
    t->pos.z = z;
    t->scale.x = sx;
    t->scale.y = sy;
    t->scale.z = 1.0f;
    task_kill(t);
    return 1;
}
void sprite_anim_loop_update(Task *t)
{
    SprDrawObj *o;
    int slot;
    int step;
    int n;

    o = t->obj;
    slot = o->slot;
    step = 1;
    o->frame += step;
    n = anim_frame_count(slot, 0);
    if (o->frame >= n) {
        o->frame -= n;
    }
}

Task *sprite_create_ex(int type, int frame, float x, float y, float z, float a, float sx, float sy)
{
    Task *t;
    SprDrawObj *o;

    if ((t = task_create(4, 0, 0, 0, 1, type, 3, 0)) == 0) {
        return 0;
    }
    ((SprDrawObj *)t->obj)->visible = 1;
    o = t->obj;
    o->frame = frame;
    ((SprDrawObj *)t->obj)->a = a;
    t->pos.x = x;
    t->pos.y = y;
    t->pos.z = z;
    t->scale.x = sx;
    t->scale.y = sy;
    t->scale.z = 1.0f;
    task_kill(t);
    return t;
}

void sys_071a9c(Task *t, Task *parent);

Task *sprite_create_child(int type, int frame, float x, float y, float z, Task *parent, float sx, float sy)
{
    Task *t;

    t = sprite_create_ex(type, frame, x, y, z, 0.0f, sx, sy);
    sys_071a9c(t, parent);
    return t;
}
Task *sprite_create_a(int type, int frame, float x, float y, float z)
{
    return sprite_create_ex(type, frame, x, y, z, 1.0f, 1.0f, 1.0f);
}

Task *sprite_create_child_a(int type, int frame, float x, float y, float z, Task *parent)
{
    return sprite_create_child(type, frame, x, y, z, parent, 1.0f, 1.0f);
}

Task *sprite_create_b(int frame, float x, float y, float z, float a, float sx, float sy)
{
    int unused[2];

    return sprite_create_ex(6, frame, x, y, z, a, sx, sy);
}

Task *sprite_create_c(int frame, float x, float y, float z)
{
    return sprite_create_ex(6, frame, x, y, z, 1.0f, 1.0f, 1.0f);
}
extern char D_8C089864[];
extern char D_8C0898A3[];

/* a string drawn with the sprite font of type 35 (characters looked up in D_8C089864) */
void sprite_01692a(char *s, float x, float y, float z)
{
    int idx;
    int i;
    char *p;
    char *q;

    i = 0;
    for (p = s; *p != 0; p++, i++) {
        idx = 0;
        for (q = D_8C089864; *q != 0; q++, idx++) {
            if (*p == *q) {
                break;
            }
        }
        func_8c016488(35, idx, x + i * 16, y, z, 0.0f, 0.0f, 0.0f, 1.0f);
    }
}

void sprite_0169ca(char *s, float x, float y, float z, float r, float g, float b, float a)
{
    int idx;
    int i;
    char *p;
    char *q;

    i = 0;
    for (p = s; *p != 0; p++, i++) {
        idx = 0;
        for (q = D_8C0898A3; *q != 0; q++, idx++) {
            if (*p == *q) {
                break;
            }
        }
        func_8c016488(34, idx + 31, x + i * 24, y, z, r, g, b, a);
    }
}
extern char D_8C0898CB[];

void sprite_016a92(char *s, float x, float y, float z, float r, float g, float b, float a, int step, int base)
{
    int idx;
    int i;
    char *q;

    for (i = 0; *s != 0; s++, i++) {
        idx = 0;
        for (q = D_8C0898CB; *q != 0; q++, idx++) {
            if (*s == *q) {
                break;
            }
        }
        if (*q != 0) {
            func_8c016488(34, base + idx, x + i * step, y, z, r, g, b, a);
        }
    }
}

void sprite_016b60(char *s, float x, float y, float z, float r, float g, float b, float a)
{
    sprite_016a92(s, x, y, z, r, g, b, a, 24, 31);
}
void movie_072fa0(int r, int g, int b, int a, int *col);
void draw_ascii_string(char *s, int x, int y, int z, int col);

void draw_color_quad_f(char *s, float x, float y, float z, float r, float g, float b, float a)
{
    int col;

    r *= 255.0f;
    g *= 255.0f;
    b *= 255.0f;
    a *= 255.0f;
    if (r > 255.0f) {
        r = 255.0f;
    }
    if (g > 255.0f) {
        g = 255.0f;
    }
    if (b > 255.0f) {
        b = 255.0f;
    }
    if (a > 255.0f) {
        a = 255.0f;
    }
    movie_072fa0(r, g, b, a, &col);
    draw_ascii_string(s, x, y, z, col);
}
void draw_digit(int ch, DigitPos *p)
{
    SprQuad q;
    int size;
    float zero;
    float ubase;
    float v;
    float du;

    size = 12;
    ch -= '0';
    du = size / 256.0f;
    zero = 0.0f;
    v = 0.9375f;
    q.x0 = p->x;
    q.y0 = p->y;
    q.x1 = p->x + size;
    q.y1 = p->y + size;
    q.u0 = ch * du + ubase;
    q.v0 = v;
    q.u1 = (ch + 1) * du + ubase;
    q.v1 = v + du;
    draw_sprite_uv_c(&q, p->tex, p->z, p->attr);
}
void draw_string_small(char *s, DigitPos *src)
{
    int unused;
    DigitPos pos;

    pos = *src;
    pos.tex = 5;
    while (*s != 0) {
        if (*s != ' ') {
            if (*s == '/') {
                draw_digit(':', &pos);
            } else {
                draw_digit(*s, &pos);
            }
        }
        pos.x += 12.0f;
        s++;
    }
}

void tex_desc_init(NJS_TEXMEMLIST *m)
{
    m->count = 1;
    m->texaddr = 2;
    m->dummy = 0;
}

void tex_desc_clear(NJS_TEXMEMLIST *m)
{
    m->globalIndex = -1;
    m->bank = -1;
    m->tspparambuffer = 0;
    m->texparambuffer = 0;
    m->texinfo.texaddr = 0;
    m->texinfo.texsurface.Type = 0;
    m->texinfo.texsurface.BitDepth = 0;
    m->texinfo.texsurface.PixelFormat = 0;
    m->texinfo.texsurface.nWidth = 0;
    m->texinfo.texsurface.nHeight = 0;
    m->texinfo.texsurface.TextureSize = 0;
    m->texinfo.texsurface.fSurfaceFlags = 0;
    m->texinfo.texsurface.pSurface = 0;
    m->texaddr = 0;
    m->count = 0;
}

void tex_release(NJS_TEXLIST *tl, int n)
{
    NJS_TEXMEMLIST *m;

    m = (NJS_TEXMEMLIST *)tl->textures[n].texaddr;
    if (m->texaddr & 2) {
        njReleaseTextureLow(m);
        _nj_tex_count--;
        tex_desc_clear(m);
    }
}

void tex_release_ref(NJS_TEXLIST *tl, int n)
{
    NJS_TEXMEMLIST *m;

    m = (NJS_TEXMEMLIST *)tl->textures[n].texaddr;
    if (m->texaddr & 2) {
        if (m->count > 1) {
            m->count--;
        } else {
            njReleaseTextureLow(m);
            _nj_tex_count--;
            tex_desc_clear(m);
        }
    }
}
void texlist_release(NJS_TEXLIST *tl)
{
    int i;

    for (i = 0; i < tl->nbTexture; i++) {
        tex_release_ref(tl, i);
    }
}

void sprite_016f80(void);

int func_8c016f62(void)
{
    int unused;

    sprite_016f80();
    goto end;
end:
    return 1;
}

void sprite_016f80(void)
{
    _nj_texerr_.n = -1;
    _nj_texerr_.globalIndex = -1;
    _nj_texerr_.texerr = 0;
    _nj_texerr_.gdstat = 0;
    _nj_texerr_.gderr = 0;
}

void gfx_frame_setup(void)
{
    njExitPrint();
    njGarbageTexture(B_8C17AF70, sprite_d_8C0810A4.nbTexture);
    njInitPrint(0, 0, 0);
    njPrintSize(16);
}

void tex_slot_upload(int slot, int w, int h)
{
    NJS_TEXINFO info;
    int r;

    njSetTexture(&sprite_d_8C0810A4);
    njSetTextureInfo(&info, (Uint16 *)B_8C17D020, 0x901, w, h);
    njSetTextureName(&B_8C2EB594[slot], &info, slot, 0x40800000);
    B_8C17D020[0] = B_8C17D020[1] = 0;
    r = njLoadTextureNum(slot);
    g_tex_slots[slot].w = w;
    g_tex_slots[slot].h = h;
    g_tex_slots[slot].f08 = slot;
    g_tex_slots[slot].loaded = 1;
    g_tex_slots[slot].f26 = 0;
}
/* NEAR 15 (2 instructions of substance): in `slot = i;` and the loop condition after it the
 * original uses r1, then r3/r2, here r3, then r2/r3. Tried: if/else-if (better than two ifs),
 * `_nj_texmemsize > i`, `i += 1`, casts on the compare. */
NJS_TEXMEMLIST *tex_cache_find(Uint32 gidx, int *found)
{
    int i;
    int slot;

    slot = -1;
    for (i = 0; i < _nj_texmemsize; i++) {
        if (_nj_texmemlist[i].globalIndex == gidx) {
            _nj_texmemlist[i].count++;
            *found = 1;
            return &_nj_texmemlist[i];
        } else if (slot < 0 && _nj_texmemlist[i].globalIndex == -1) {
            slot = i;
        }
    }
    if (slot == -1) {
        return 0;
    }
    *found = 0;
    return &_nj_texmemlist[slot];
}

typedef struct Rect {
    int x0, y0, x1, y1;
} Rect;

void draw_sprite_rect(Rect *r, float z, Uint32 col)
{
    NJS_POINT2COL pc;
    NJS_POINT2 pts[5];
    NJS_COLOR cols[5];
    int i;
    Uint32 attr;

    pc.p = pts;
    pc.col = cols;
    pc.tex = 0;
    pc.num = 5;
    i = 0;
    pts[i].x = r->x0;
    pts[i].y = r->y0;
    cols[i++].color = col;
    pts[i].x = r->x1;
    pts[i].y = r->y0;
    cols[i++].color = col;
    pts[i].x = r->x1;
    pts[i].y = r->y1;
    cols[i++].color = col;
    pts[i].x = r->x0;
    pts[i].y = r->y1;
    cols[i++].color = col;
    pts[i].x = r->x0;
    pts[i].y = r->y0;
    cols[i++].color = col;
    if ((col & 0xFF000000) != 0xFF000000) {
        attr = 66;
    } else {
        attr = 2;
    }
    njDrawLine2D(&pc, pc.num, z, attr);
}
void draw_sprite_uv(SprQuad *q, int tex, float z, int filter, Uint32 c0, Uint32 c1, Uint32 c2, Uint32 c3)
{
    NJS_TEXTURE_VTX vtx[4];
    int unused;

    njSetTexture(&sprite_d_8C0810A4);
    njSetTextureNum(tex);
    if (z == 0.0f) {
        z = 1.0f;
    } else {
        z = -(1.0f / z);
    }
    vtx[0].x = q->x0;
    vtx[0].y = q->y0;
    vtx[0].z = z;
    vtx[0].u = q->u0;
    vtx[0].v = q->v0;
    vtx[0].col = c0;
    vtx[1].x = q->x0;
    vtx[1].y = q->y1;
    vtx[1].z = z;
    vtx[1].u = q->u0;
    vtx[1].v = q->v1;
    vtx[1].col = c1;
    vtx[2].x = q->x1;
    vtx[2].y = q->y0;
    vtx[2].z = z;
    vtx[2].u = q->u1;
    vtx[2].v = q->v0;
    vtx[2].col = c2;
    vtx[3].x = q->x1;
    vtx[3].y = q->y1;
    vtx[3].z = z;
    vtx[3].u = q->u1;
    vtx[3].v = q->v1;
    vtx[3].col = c3;
    njTextureFilterMode(filter);
    njDrawTexture(vtx, 4, tex, 1);
    njTextureFilterMode(1);
}

void draw_sprite_uv_c(SprQuad *q, int tex, float z, int attr)
{
    draw_sprite_uv(q, tex, z, 0, attr, attr, attr, attr);
}
/* a line through the point at t between the ends, coloured c0 / c1 / c2 */
void func_8c01754a(int x0, int y0, int x1, int y1, float z, float t, Uint32 c0, Uint32 c1, Uint32 c2)
{
    NJS_POINT2COL pc;
    NJS_POINT2 pts[3];
    NJS_COLOR cols[3];
    int i;
    Uint32 attr;
    int mx;
    int my;

    pc.p = pts;
    pc.col = cols;
    pc.tex = 0;
    pc.num = 3;
    i = 0;
    mx = ((float)x1 - x0) * t + x0;
    my = ((float)y1 - y0) * t + y0;
    pts[i].x = x0;
    pts[i].y = y0;
    cols[i++].color = c0;
    pts[i].x = mx;
    pts[i].y = my;
    cols[i++].color = c1;
    pts[i].x = x1;
    pts[i].y = y1;
    cols[i++].color = c2;
    attr = 66;
    njDrawLine2D(&pc, pc.num, z, attr);
}

void draw_line(int x0, int y0, int x1, int y1, float z, Uint32 c0, Uint32 c1)
{
    NJS_POINT2COL pc;
    NJS_POINT2 pts[2];
    NJS_COLOR cols[2];
    int i;
    Uint32 attr;

    pc.p = pts;
    pc.col = cols;
    pc.tex = 0;
    pc.num = 2;
    i = 0;
    pts[i].x = x0;
    pts[i].y = y0;
    cols[i++].color = c0;
    pts[i].x = x1;
    pts[i].y = y1;
    cols[i++].color = c1;
    attr = 64;
    njDrawLine2D(&pc, pc.num, z, attr);
}
/* the eight 16-pixel border pieces around r, from row `style` of texture 7 */
void draw_window_frame(Rect *r, int style, float z, int col)
{
    float v0;
    float u;
    float du;
    float v1;
    SprQuad q;
    int tex;

    du = 0.125f;
    v1 = 0.125f;
    u = 0.0f;
    v0 = style * v1;
    v1 += v0;
    tex = 7;
    q.x0 = r->x0 - 16;
    q.y0 = r->y0 - 16;
    q.x1 = r->x0;
    q.y1 = r->y0;
    q.u0 = u;
    q.v0 = v0;
    u += du;
    q.u1 = u;
    q.v1 = v1;
    draw_sprite_uv_c(&q, tex, z, col);
    q.x0 = r->x0;
    q.y0 = r->y0 - 16;
    q.x1 = r->x1;
    q.y1 = r->y0;
    q.u0 = u;
    q.v0 = v0;
    u += du;
    q.u1 = u;
    q.v1 = v1;
    draw_sprite_uv_c(&q, tex, z, col);
    q.x0 = r->x1;
    q.y0 = r->y0 - 16;
    q.x1 = r->x1 + 16;
    q.y1 = r->y0;
    q.u0 = u;
    q.v0 = v0;
    u += du;
    q.u1 = u;
    q.v1 = v1;
    draw_sprite_uv_c(&q, tex, z, col);
    q.x0 = r->x0 - 16;
    q.y0 = r->y1;
    q.x1 = r->x0;
    q.y1 = r->y1 + 16;
    q.u0 = u;
    q.v0 = v0;
    u += du;
    q.u1 = u;
    q.v1 = v1;
    draw_sprite_uv_c(&q, tex, z, col);
    q.x0 = r->x0;
    q.y0 = r->y1;
    q.x1 = r->x1;
    q.y1 = r->y1 + 16;
    q.u0 = u;
    q.v0 = v0;
    u += du;
    q.u1 = u;
    q.v1 = v1;
    draw_sprite_uv_c(&q, tex, z, col);
    q.x0 = r->x1;
    q.y0 = r->y1;
    q.x1 = r->x1 + 16;
    q.y1 = r->y1 + 16;
    q.u0 = u;
    q.v0 = v0;
    u += du;
    q.u1 = u;
    q.v1 = v1;
    draw_sprite_uv_c(&q, tex, z, col);
    q.x0 = r->x0 - 16;
    q.y0 = r->y0;
    q.x1 = r->x0;
    q.y1 = r->y1;
    q.u0 = u;
    q.v0 = v0;
    u += du;
    q.u1 = u;
    q.v1 = v1;
    draw_sprite_uv_c(&q, tex, z, col);
    q.x0 = r->x1;
    q.y0 = r->y0;
    q.x1 = r->x1 + 16;
    q.y1 = r->y1;
    q.u0 = u;
    q.v0 = v0;
    u += du;
    q.u1 = u;
    q.v1 = v1;
    draw_sprite_uv_c(&q, tex, z, col);
}
void draw_window_frame_inset(Rect *r, int style, float z, int col)
{
    r->x0 += 8;
    r->y0 += 8;
    r->x1 -= 8;
    r->y1 -= 8;
    draw_window_frame(r, style, z, col);
}

extern float D_8C0898F8;

void sprite_anim_update2(Task *t)
{
    int n;
    SprDrawObj *o;

    o = t->obj;
    o->frame += D_8C0898F8;
    n = anim_frame_count(((SprDrawObj *)t->obj)->slot, o->anim) - 1;
    if (o->frame >= n) {
        o->frame -= n;
    }
}

/* one character of the 16x24 ASCII font in texture 5 (16 per row, from ' ') */
void draw_ascii_char(char c, int x, int y, int z, float scale, int col)
{
    SprQuad q;
    int tex;
    float u;
    float v;

    tex = 5;
    c -= 32;
    u = c % 16 * 16 * (1.0f / 256.0f);
    v = c / 16 * 24 * (1.0f / 256.0f);
    q.x0 = x;
    q.y0 = y;
    q.x1 = x + 16.0f * scale;
    q.y1 = y + 24.0f * scale;
    q.u0 = u;
    q.v0 = v;
    q.u1 = u + 0.0625f;
    q.v1 = v + 0.09375f;
    draw_sprite_uv_c(&q, tex, z, col);
}

void draw_ascii_char1(char c, int x, int y, int z, int col)
{
    draw_ascii_char(c, x, y, z, 1.0f, col);
}

void draw_ascii_string(char *s, int x, int y, int z, int col)
{
    int step;

    step = 16;
    while (*s != 0) {
        draw_ascii_char1(*s++, x, y, z, col);
        x += step;
    }
}

void draw_ascii_string_desc(char *s, DigitPos *p)
{
    draw_ascii_string(s, p->x, p->y, p->z, p->attr);
}

void draw_ascii_string_scaled(char *s, int x, int y, int z, float scale, int col)
{
    int step;

    step = scale * 16.0f;
    while (*s != 0) {
        draw_ascii_char(*s++, x, y, z, scale, col);
        x += step;
    }
}
typedef struct Gauge {
    int x, y, z;             /* 0x00 */
    int w, h;                /* 0x0C */
    float frac;              /* 0x14: filled part */
    int flags;               /* 0x18: 2 = blink */
    Argb col;                /* 0x1C: filled colour */
    Uint32 bg;               /* 0x20: empty colour */
    int frame;               /* 0x24: < 0 none, 100 plain rectangle, else window frame */
} Gauge;

void util_073024(Argb *dst, float t, Argb target);
void draw_rect_4color(Rect *rect, float z, int c0, int c1, int c2, int c3);

void draw_gauge(Gauge *g)
{
    Rect r;
    int fill;
    int w;
    Uint32 c;
    Argb c0;
    Argb blink;
    int t;

    w = g->w;
    if ((fill = w * g->frac) != 0) {
        c0.argb = g->col.argb;
        if (g->flags & 2) {
            blink.argb = 0x80A0A0A0;
            blink.c.a = c0.c.a;
            t = (10.0f - g->frac * 10.0f) / 2.0f;
            util_073024(&c0, (njSin(NJM_DEG_ANG((menu_b_8C555CE8 << t) % 360)) + 1.0f) / 2.0f, blink);
        }
        r.x0 = g->x;
        r.y0 = g->y;
        r.x1 = g->x + fill;
        r.y1 = g->y + g->h;
        c = g->col.argb;
        draw_rect_4color(&r, g->z, c, c0.argb, c, c0.argb);
    }
    if (fill != w) {
        r.x0 = g->x + fill;
        r.y0 = g->y;
        r.x1 = g->x + g->w;
        r.y1 = g->y + g->h;
        c = g->bg;
        draw_rect_4color(&r, g->z, c, c, c, c);
    }
    if (g->frame >= 0) {
        r.x0 = g->x;
        r.y0 = g->y;
        r.x1 = g->x + g->w;
        r.y1 = g->y + g->h;
        if (g->frame == 100) {
            draw_sprite_rect(&r, g->z + 1, 0xFFA0A0A0);
        } else {
            draw_window_frame_inset(&r, 1, g->z + 1, -1);
        }
    }
}
/* the four corners of sprite frame n as textured vertices (the last y adds w: original bug) */
void func_8c018054(NJS_SPRITE *sp, int n, float pri, NJS_TEXTUREH_VTX *vtx)
{
    float x0;
    float y0;
    float w;
    float h;
    float u0;
    float v0;
    float u1;
    float v1;
    Uint32 bcol;
    Uint32 ocol;
    NJS_TEXANIM *ta;

    ta = &sp->tanim[n];
    w = ta->sx * sp->sx;
    h = ta->sy * sp->sy;
    u0 = ta->u1 * (1.0f / 256.0f);
    v0 = ta->v1 * (1.0f / 256.0f);
    u1 = ta->u2 * (1.0f / 256.0f);
    v1 = ta->v2 * (1.0f / 256.0f);
    pri = 1.0f / -pri;
    x0 = sp->p.x - ta->cx * sp->sx;
    y0 = sp->p.y - ta->cy * sp->sy;
    bcol = -1;
    ocol = 0;
    vtx->x = x0;
    vtx->y = y0;
    vtx->z = pri;
    vtx->u = u0;
    vtx->v = v0;
    vtx->bcol = bcol;
    vtx->ocol = ocol;
    vtx++;
    vtx->x = x0;
    vtx->y = y0 + h;
    vtx->z = pri;
    vtx->u = u0;
    vtx->v = v1;
    vtx->bcol = bcol;
    vtx->ocol = ocol;
    vtx++;
    vtx->x = x0 + w;
    vtx->y = y0;
    vtx->z = pri;
    vtx->u = u1;
    vtx->v = v0;
    vtx->bcol = bcol;
    vtx->ocol = ocol;
    vtx++;
    vtx->x = x0 + w;
    vtx->y = y0 + w;
    vtx->z = pri;
    vtx->u = u1;
    vtx->v = v1;
    vtx->bcol = bcol;
    vtx->ocol = ocol;
    vtx++;
}

void sprite_set_frame(Task *t, int frame)
{
    SprDrawObj *o;

    o = t->obj;
    o->frame = frame;
}

void util_073e6c(char *name, int a, void *buf, int size);
void pos_parse(void);
void tex_upload_from_file(void *buf, int a, int n, int b);

void load_pos_file(char *name, int n)
{
    util_073e6c(name, 0, _nj_texture_buffer_st, 0x7FFFFFFF);
    pos_parse();
    tex_upload_from_file(_nj_texture_buffer_st, 1, n, 0);
}
/* a model slot, model_d_8C0898FC[15] */
typedef struct ModelSlot {
    char pad00[0x60];
    void *bufs[11];          /* 0x60: the loaded files */
    NJS_CNK_OBJECT *object;  /* 0x8C */
    NJS_TEXLIST *texlist;    /* 0x90 */
    NJS_MOTION *motions[7];  /* 0x94 */
    NJS_MOTION *shape;       /* 0xB0 */
    int loaded;              /* 0xB4 */
} ModelSlot;

/* a model object (t->obj of the model tasks) */
typedef struct ModelObj {
    NJS_MATRIX m;            /* 0x00 */
    float r, g, b, a;        /* 0x40 */
    char pad50[0x04];
    int slot;                /* 0x54 */
    char pad58[0x04];
    int visible;             /* 0x5C */
    char pad60[0x04];
    float frame;             /* 0x64 */
    float speed;             /* 0x68 */
    int mot;                 /* 0x6C */
    int mot2;                /* 0x70: motion blended from */
    float blend;             /* 0x74 */
    int f78;                 /* 0x78 */
    Vec3 amb;                /* 0x7C: ambient light colour */
} ModelObj;

extern ModelSlot model_d_8C0898FC[];

void movie_072ca0(void);
void battle_lights_setup(Vec3 *amb);

int obj_model_init(ModelObj *o, int slot)
{
    ModelSlot *m;

    if (slot < 0 || slot >= 15) {
        return 0;
    }
    m = &model_d_8C0898FC[slot];
    o->mot2 = o->mot = 0;
    o->frame = 0.0f;
    o->speed = 1.0f;
    o->blend = 0.0f;
    o->amb.x = o->amb.y = o->amb.z = 0.2f;
}

int model_draw(ModelObj *o)
{
    ModelSlot *m;
    int slot;
    NJS_CNK_OBJECT *obj;
    NJS_ARGB col;
    NJS_MOTION *mot;
    NJS_MOTION_LINK link;

    slot = o->slot;
    movie_072ca0();
    battle_lights_setup(&o->amb);
    njControl3D(0x820);
    njSetConstantAttr(-1, 0x800);
    col.r = o->r;
    col.g = o->g;
    col.b = o->b;
    col.a = o->a + -1.0f;
    njSetConstantMaterial(&col);
    if (slot < 0 || slot >= 15) {
        return 0;
    }
    m = &model_d_8C0898FC[slot];
    if (m->loaded != 1) {
        return 0;
    }
    njPushMatrix(0);
    if (m->texlist != 0) {
        njSetTexture(m->texlist);
    } else {
        njSetTexture(&sprite_d_8C0810A4);
    }
    njMultiMatrix(0, &o->m);
    obj = m->object;
    if (m->shape == 0) {
        if (m->motions[0] == 0) {
            njCnkDrawObject(obj);
            njCnkEasyMultiDrawObject(obj);
        } else {
            mot = m->motions[o->mot];
            if (o->blend) {
                link.motion[0] = m->motions[o->mot2];
                link.motion[1] = mot;
                link.frame[0] = 0.0f;
                link.frame[1] = o->frame;
                njCnkEasyMultiDrawMotionLink(obj, &link, o->blend);
            } else {
                njCnkEasyMultiDrawMotion(obj, mot, o->frame);
            }
        }
    } else {
        mot = m->motions[o->mot];
        njCnkDrawShapeMotion(obj, mot, m->shape, o->frame);
    }
    njPopMatrix(1);
    col.r = col.g = col.b = col.a = 1.0f;
    njSetConstantMaterial(&col);
}
void model_slot_free(int slot)
{
    ModelSlot *m;
    int i;
    void *p;

    if (slot < 0 || slot >= 15) {
        return;
    }
    m = &model_d_8C0898FC[slot];
    if (m->loaded == 0) {
        return;
    }
    if ((p = m->object) != 0) {
        sys_free(p);
        m->object = 0;
    }
    if ((p = m->texlist) != 0) {
        sys_free(p);
    }
    for (i = 0; i < 7; i++) {
        if ((p = m->motions[i]) != 0) {
            sys_free(p);
        }
        m->motions[i] = 0;
    }
    if ((p = m->shape) != 0) {
        sys_free(p);
        m->shape = 0;
    }
    if (m->texlist != 0) {
        texlist_release(m->texlist);
        m->texlist = 0;
    }
    m->loaded = 0;
}

void model_slots_free_all(void)
{
    int i;

    for (i = 0; i < 15; i++) {
        model_slot_free(i);
    }
}

int model_slot_load_afs(int afs, int entry, int slot);

int model_slot_load0(int entry, int slot)
{
    int r;

    r = model_slot_load_afs(0, entry, slot);
    return r;
}

/* the model, texture and motion files of a slot: AFS entries entry*3 .. entry*3+2 */
int model_slot_load_afs(int afs, int entry, int slot)
{
    ModelSlot *m;
    int unused0;
    int unused1;
    float f;
    int req;
    int ok;
    int unused2;
    int unused3;

    f = 15.0f;
    ok = 0;
    if (slot < 0 || slot >= 15) {
        return 0;
    }
    m = &model_d_8C0898FC[slot];
    model_slot_free(slot);
    ok |= req = file_load_afs(afs, entry * 3, 0, 0, 3);
    file_load_set_slot(req, slot, 0);
    ok |= req = file_load_afs(afs, entry * 3 + 2, _nj_texture_buffer_st, 0, 4);
    file_load_set_slot(req, slot, 0);
    ok |= req = file_load_afs(afs, entry * 3 + 1, 0, 0, 2);
    file_load_set_slot(req, slot, 0);
    return ok;
}
/* the model, texture and motion files of a slot by name (0 = none) */
int sprite_0187e2(int afs, char * mdl, char * tex, char * mot, int slot)
{
    ModelSlot *m;
    int unused0;
    int unused1;
    float f;
    int req;
    int ok;

    f = 15.0f;
    ok = 0;
    if (slot < 0 || slot >= 15) {
        return 0;
    }
    m = &model_d_8C0898FC[slot];
    model_slot_free(slot);
    if (mdl != 0) {
        ok |= req = file_load_name(afs, mdl, 0, 0, 3);
        file_load_set_slot(req, slot, 0);
    }
    if (tex != 0) {
        ok |= req = file_load_name(afs, tex, _nj_texture_buffer_st, 0, 4);
        file_load_set_slot(req, slot, 0);
    }
    if (mot != 0) {
        ok |= req = file_load_name(afs, mot, 0, 0, 2);
        file_load_set_slot(req, slot, 0);
    }
    return ok;
}

/* the same by AFS entry (< 0 = none) */
int model_slot_load_parts(int afs, int mdl, int tex, int mot, int slot)
{
    ModelSlot *m;
    int unused0;
    int unused1;
    float f;
    int req;
    int ok;

    f = 15.0f;
    ok = 0;
    if (slot < 0 || slot >= 15) {
        return 0;
    }
    m = &model_d_8C0898FC[slot];
    model_slot_free(slot);
    if (mdl >= 0) {
        ok |= req = file_load_afs(afs, mdl, 0, 0, 3);
        file_load_set_slot(req, slot, 0);
    }
    if (tex >= 0) {
        ok |= req = file_load_afs(afs, tex, _nj_texture_buffer_st, 0, 4);
        file_load_set_slot(req, slot, 0);
    }
    if (mot >= 0) {
        ok |= req = file_load_afs(afs, mot, 0, 0, 2);
        file_load_set_slot(req, slot, 0);
    }
    return ok;
}
void *mem_alloc(int size, char *name);
/* "test" */
extern char D_8C078A64[];

/* reads a Ninja binary file into slot buffer idx and binds its chunks */
int func_8c0189ec(ModelSlot *m, char *fname, int idx)
{
    GDFS fd;
    Sint32 sectors;
    Uint32 type;
    Uint32 ptr;
    void *data;
    int unused0;
    int unused1;

    ptr = 0;
    fd = gdFsOpen(fname, 0);
    gdFsGetFileSctSize(fd, &sectors);
    m->bufs[idx] = mem_alloc(sectors * 2048 + 8, D_8C078A64);
    if (m->bufs[idx] == 0) {
        for (;;) {
        }
    }
    gdFsRead(fd, sectors, m->bufs[idx]);
    gdFsClose(fd);
    for (;;) {
        data = njReadBinary(m->bufs[idx], &ptr, &type);
        switch (type) {
        case 0x4E4A494E: /* NJIN */
            break;
        case 0x4E4A434D: /* NJCM */
            m->object = data;
            break;
        case 0x4E4A544C: /* NJTL */
            m->texlist = data;
            njLoadTexture(m->texlist);
            break;
        case 0x4E4A4C49: /* NJLI */
            break;
        case 0x4E4A4341: /* NJCA */
            break;
        case 0x4E4D444D: /* NMDM */
            m->motions[idx - 1] = data;
            break;
        case 0x4E4C494D: /* NLIM */
            break;
        case 0x4E43414D: /* NCAM */
            break;
        case 0x4E53534D: /* NSSM */
            m->shape = data;
            break;
        default:
            goto end;
        }
    }
end:
    return 1;
}

int model_slot_motion(int slot, int n)
{
    ModelSlot *m;

    if (slot < 0 || slot >= 15) {
        return 0;
    }
    m = &model_d_8C0898FC[slot];
    if (m->motions[n] != 0) {
        return m->motions[n]->nbFrame;
    }
    return 0;
}

void model_set_motion(ModelObj *o, int mot)
{
    if (o->mot == 3 && mot == 1) {
        return;
    }
    o->mot2 = mot;
    o->blend = 1.0f;
}

void model_set_pos(ModelObj *o, float x, float y, float z)
{
    o->amb.x = x;
    o->amb.y = y;
    o->amb.z = z;
}
/* the loader task of a model slot */
typedef struct LoadTask {
    char pad00[0x34];
    Sint8 *buf;              /* 0x34: the file read by the task */
    char pad38[0x18];
    int slot;                /* 0x50 */
} LoadTask;

void model_bind_textures(LoadTask *t)
{
    Uint32 type;
    Sint8 *buf;
    ModelSlot *m;
    Uint32 ptr;
    int i;

    ptr = 0;
    m = &model_d_8C0898FC[t->slot];
    buf = t->buf;
    for (i = 0; i < 7; i++) {
        m->motions[i] = njReadBinary(buf, &ptr, &type);
    }
    sys_free(t->buf);
}

void model_bind_textures2(LoadTask *t)
{
    Uint32 type;
    Sint8 *buf;
    void *data;
    ModelSlot *m;
    Uint32 ptr;
    int unused;

    ptr = 0;
    m = &model_d_8C0898FC[t->slot];
    buf = t->buf;
    for (;;) {
        data = njReadBinary(buf, &ptr, &type);
        switch (type) {
        case 0x4E4A544C: /* NJTL */
            m->texlist = data;
            break;
        case 0x4E4A434D: /* NJCM */
            m->object = data;
            break;
        default:
            sys_free(t->buf);
            m->loaded = 1;
            return;
        }
    }
}

NJS_TEXLIST *model_slot_data(int slot)
{
    return model_d_8C0898FC[slot].texlist;
}

void model_slots_init(void)
{
    int i;

    for (i = 0; i < 15; i++) {
        model_d_8C0898FC[i].loaded = 0;
    }
}
void model_set_transform(NJS_MATRIX *m, Vec3 scale, Vec3 rot, Vec3 pos);

void model_task_update(Task *t)
{
    int mot;
    ModelObj *o;
    int idle;

    o = t->obj;
    mot = o->mot;
    if (o->f78 <= 20) {
        idle = 5;
    } else {
        idle = 0;
    }
    if (o->blend == 0.0f && (mot == 0 || mot == 5)) {
        if (mot != idle) {
            model_set_motion(o, idle);
        }
    }
    if (((ModelObj *)t->obj)->r < 1.0f) {
        ((ModelObj *)t->obj)->r += 0.01f;
        ((ModelObj *)t->obj)->g += 0.01f;
        ((ModelObj *)t->obj)->b += 0.01f;
    } else if (o->blend > 0.0f) {
        o->blend -= 0.25f;
        if (o->blend <= 0.0f) {
            o->blend = 0.0f;
            o->mot = o->mot2;
            o->frame = 0.0f;
        }
    } else {
        o->frame += o->speed;
        if (o->frame >= model_slot_motion(((ModelObj *)t->obj)->slot, mot)) {
            switch (mot) {
            case 1:
                model_set_motion(o, 3);
                o->frame = model_slot_motion(((ModelObj *)t->obj)->slot, mot) - 1;
                break;
            case 2:
            case 4:
            case 6:
                model_set_motion(o, idle);
                o->frame = model_slot_motion(((ModelObj *)t->obj)->slot, mot) - 1;
                break;
            default:
                o->frame -= model_slot_motion(((ModelObj *)t->obj)->slot, mot);
            }
        }
    }
    model_set_transform(t->obj, t->scale, t->rot, t->pos);
}

Task *model_create(float speed, int type, Vec3 pos)
{
    ModelObj *o;
    Task *t;

    t = task_create(4, 0, model_task_update, 0, 3, type, 3, 0);
    if (t == 0) {
        return 0;
    }
    o = t->obj;
    ((ModelObj *)t->obj)->visible = 1;
    t->pos.x = pos.x;
    t->pos.y = pos.y;
    t->pos.z = pos.z;
    o->speed = speed;
    o->f78 = 100;
    t->scale.x = 0.7f;
    t->scale.y = 0.7f;
    t->scale.z = 0.7f;
    model_set_transform(t->obj, t->scale, t->rot, t->pos);
    return t;
}

void model_set_transform(NJS_MATRIX *m, Vec3 scale, Vec3 rot, Vec3 pos)
{
    njUnitMatrix(m);
    njScale(m, scale.x, scale.y, scale.z);
    rot.x = NJM_DEG_ANG(rot.x);
    rot.y = NJM_DEG_ANG(rot.y);
    rot.z = NJM_DEG_ANG(rot.z);
    njRotateXYZ(m, rot.x, rot.y, rot.z);
    (*m)[12] = pos.x;
    (*m)[13] = pos.y;
    (*m)[14] = pos.z;
}

int func_8c0191ac(int a, int b)
{
    int r;

    return r;
}

void model_apply_transform(Task *t)
{
    model_set_transform(t->obj, t->scale, t->rot, t->pos);
}
/* the battle lights, field_d_8C08A3CC[7] (entry 0 unused) */
typedef struct LightDef {
    int type;                /* 0x00: 0 off, 2 directional, 3 point */
    float r, g, b;           /* 0x04 */
    float x, y, z;           /* 0x10: direction or position */
    float near, far;         /* 0x1C: point light range */
} LightDef;

extern LightDef field_d_8C08A3CC[];
extern Int D_8C08A4C8[];

void battle_lights_setup(Vec3 *amb)
{
    int ang;
    LightDef *l;
    int i;
    int k;
    Int n;

    n = 0;
    l = field_d_8C08A3CC;
    for (i = 1; i < 7; i++) {
        if (field_d_8C08A3CC[i].type != 0) {
            n++;
        }
    }
    njCnkSetEasyMultiLight(n);
    njCnkSetEasyMultiAmbient(amb->x, amb->y, amb->z);
    ang = NJM_DEG_ANG(menu_b_8C555CE8);
    k = 0;
    for (i = 1; i < 7; i++) {
        l++;
        switch (l->type) {
        case 2:
            n = D_8C08A4C8[k++];
            njCnkSetEasyMultiLightVectorEx(n, l->x, l->y, l->z);
            njCnkSetEasyMultiLightColor(n, l->r, l->g, l->b);
            break;
        case 3:
            n = D_8C08A4C8[k++];
            njCnkSetEasyMultiLightPoint(n, l->x, l->y, l->z);
            njCnkSetEasyMultiLightRange(n, l->near, l->far);
            njCnkSetEasyMultiLightColor(n, l->r, l->g, l->b);
            break;
        }
    }
    njCnkSetEasyMultiLightMatrices();
}

extern short battle_b_8C2EBC44;
extern short battle_b_8C2EBA62;
extern short battle_b_8C2EBA60;
extern short battle_b_8C2EBAAC;
extern short battle_b_8C2EBA50;
extern short B_8C2EBCB4;
extern short battle_b_8C2EB9BE;
extern short battle_b_8C2EB9BC;
extern short battle_b_8C2EB9C0;
extern float B_8C2EBA58;
extern int battle_b_8C2EBA54;
extern char B_8C2EBA64[6];
extern char B_8C2EBA6A[6];
extern char battle_b_8C2EBA5C[];
extern char battle_b_8C2EB9B0[12];
extern short battle_b_8C2EBA88[18];
extern short battle_b_8C2EBAA8;
extern short B_8C2EBAAA;

void *memset(void *dst, int c, unsigned long n);
void battle_slots_reset(void *slots);

void battle_vars_reset(void)
{
    battle_b_8C2EBC44 = 0;
    battle_b_8C2EBA60 = battle_b_8C2EBA62 = -1;
    battle_b_8C2EBAAC = 0;
    battle_b_8C2EBA50 = 0;
    B_8C2EBCB4 = 0;
    battle_b_8C2EB9BE = 0;
    battle_b_8C2EB9BC = 0;
    battle_b_8C2EB9C0 = 0;
    B_8C2EBA58 = 1.0f;
    battle_b_8C2EBA54 = 0;
    memset(B_8C2EBA64, 0, 6);
    memset(B_8C2EBA6A, 0, 6);
    battle_slots_reset(battle_b_8C2EBA5C);
    memset(battle_b_8C2EB9B0, 0, 12);
    memset(battle_b_8C2EBA88, -1, 36);
    battle_b_8C2EBA88[0] = 39;
    battle_b_8C2EBA88[1] = 40;
    battle_b_8C2EBA88[2] = 41;
    battle_b_8C2EBA88[3] = 42;
    battle_b_8C2EBA88[4] = 43;
    battle_b_8C2EBA88[5] = 44;
    battle_b_8C2EBA88[6] = 45;
    battle_b_8C2EBA88[7] = 46;
    battle_b_8C2EBAA8 = 0;
    B_8C2EBAAA = 8;
}
