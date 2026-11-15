/* gfx: fragment at 0x8C011740 (sample-20). */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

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
    unsigned char a, b;
    unsigned char u, v;
} Glyph;


typedef struct Font {
    char pad00[0x54];
    int tex;                 /* 0x54 */
    char pad58[0x10];
    int base_tex;            /* 0x68 */
    char pad6c[0x08];
    unsigned int color;      /* 0x74 */
    Argb shadow;             /* 0x78 */
    char pad7c[0x0C];
    int shadow_ofs;          /* 0x88 */
    unsigned int flags;      /* 0x8C */
} Font;

Glyph *font_find_glyph(int code, Font *font);
int font_char_width(int tex);
void nj_set_texture_num(int tex);
void nj_draw_polygon(Poly *poly, int n, float z, unsigned int attr);

int text_draw_char(char *s, Font *font, Vec3 pos)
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
    color = font->color;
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

Glyph *font_find_glyph(int code, Font *font)   /* placeholder: later in the same translation unit */
{
    return 0;
}

int font_char_width(int tex)   /* placeholder: later in the same translation unit */
{
    return 0;
}
