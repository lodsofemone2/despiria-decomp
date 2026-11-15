/* gfx: first translation unit of the game code (0x8C010080-). */

typedef struct Obj {
    char pad00[0x64];
    unsigned char r, g, b, a;   /* 0x64 */
    float fr, fg, fb;           /* 0x68 */
} Obj;

typedef struct Rect {
    int x0, y0, x1, y1;
} Rect;

void draw_rect_4color(Rect *rect, float z, int c0, int c1, int c2, int c3);

void obj_color_init(Obj *obj, int unused)
{
    obj->r = 128;
    obj->g = 128;
    obj->b = 128;
    obj->a = 128;
    obj->fr = 1.0f;
    obj->fg = 1.0f;
    obj->fb = 1.0f;
}

void draw_gradient_quad(Rect *rect, float z, int col0, int col1, int vertical)
{
    Rect r;
    int d;
    int *hi;
    int *lo;
    int save;
    int ca;
    int cb;

    r = *rect;
    if (vertical == 0) {
        hi = &r.x1;
        lo = &r.x0;
        save = r.x1;
        ca = col0;
        cb = col1;
    } else {
        hi = &r.y1;
        lo = &r.y0;
        save = r.y1;
        ca = cb = col1;
        col1 = col0;
    }
    d = *hi - *lo;
    *hi = d / 2 + *lo;
    draw_rect_4color(&r, z, col0, col1, ca, cb);
    *lo = *hi;
    *hi = save;
    draw_rect_4color(&r, z, cb, ca, col1, col0);
}

void draw_hgradient(Rect *rect, float z, int col0, int col1)
{
    draw_gradient_quad(rect, z, col0, col1, 0);
}

void draw_vgradient(Rect *rect, float z, int col0, int col1)
{
    draw_gradient_quad(rect, z, col0, col1, 1);
}

void draw_rect_4color(Rect *rect, float z, int c0, int c1, int c2, int c3)   /* placeholder: rest of the translation unit, not yet decompiled */
{
}
