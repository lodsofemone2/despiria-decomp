/* obj_color_init.c -- translation unit obj_color_init (gfx), 0x8C010080-0x8C011408, 17 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

#include "types.h"
#include <ninja.h>

typedef struct Obj {
    char pad00[0x54];
    int type;                   /* 0x54: 0 quad, 1 frame, 2 shaded box */
    char pad58[0x0C];
    unsigned char r, g, b, a;   /* 0x64 */
    float sx, sy, sz;           /* 0x68: scale */
} Obj;

typedef struct Rect {
    int x0, y0, x1, y1;
} Rect;

void draw_rect_4color(Rect *rect, float z, int c0, int c1, int c2, int c3);
int draw_frame_border(Obj *obj, NJS_POINT3 pos, NJS_POINT3 size);
int draw_box_shaded(Obj *obj, NJS_POINT3 pos, NJS_POINT3 size);

void obj_color_init(Obj *obj, int unused)
{
    obj->r = 128;
    obj->g = 128;
    obj->b = 128;
    obj->a = 128;
    obj->sx = 1.0f;
    obj->sy = 1.0f;
    obj->sz = 1.0f;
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
void draw_rect_4color(Rect *rect, float z, int c0, int c1, int c2, int c3)
{
    NJS_POINT2COL poly;
    NJS_POINT2 pt[4];
    NJS_COLOR col[4];
    int i;

    poly.p = pt;
    poly.col = col;
    poly.tex = NULL;
    poly.num = 4;
    i = 0;
    pt[i].x = rect->x0;
    pt[i].y = rect->y0;
    col[i++].color = c0;
    pt[i].x = rect->x1;
    pt[i].y = rect->y0;
    col[i++].color = c1;
    pt[i].x = rect->x1;
    pt[i].y = rect->y1;
    col[i++].color = c3;
    pt[i].x = rect->x0;
    pt[i].y = rect->y1;
    col[i++].color = c2;
    if (col[0].argb.a == 0xFF && col[1].argb.a == 0xFF && col[2].argb.a == 0xFF && col[3].argb.a == 0xFF) {
        njDrawPolygon2D(&poly, 4, z, NJD_FILL);
    } else {
        njDrawPolygon2D(&poly, 4, z, NJD_FILL | NJD_TRANSPARENT);
    }
}
void draw_textured_quad(Obj *obj, NJS_POINT3 pos, NJS_POINT3 size)
{
    NJS_POINT2COL poly;
    NJS_POINT2 pt[4];
    NJS_COLOR col[4];
    int i;

    switch (obj->type) {
    case 0:
        break;
    case 1:
        draw_frame_border(obj, pos, size);
        return;
    case 2:
        draw_box_shaded(obj, pos, size);
        return;
    default:
        return;
    }
    poly.p = pt;
    poly.col = col;
    poly.tex = NULL;
    poly.num = 4;
    if (obj->a == 0) {
        return;
    }
    i = 0;
    pt[i].x = pos.x;
    pt[i].y = pos.y;
    col[i].argb.a = obj->a;
    col[i].argb.r = obj->r;
    col[i].argb.g = obj->g;
    col[i].argb.b = obj->b;
    i++;
    pt[i].x = pos.x;
    pt[i].y = obj->sy * size.y + pos.y;
    col[i].argb.a = obj->a;
    col[i].argb.r = obj->r;
    col[i].argb.g = obj->g;
    col[i].argb.b = obj->b;
    i++;
    pt[i].x = obj->sx * size.x + pos.x;
    pt[i].y = obj->sy * size.y + pos.y;
    col[i].argb.a = obj->a;
    col[i].argb.r = obj->r;
    col[i].argb.g = obj->g;
    col[i].argb.b = obj->b;
    i++;
    pt[i].x = obj->sx * size.x + pos.x;
    pt[i].y = pos.y;
    col[i].argb.a = obj->a;
    col[i].argb.r = obj->r;
    col[i].argb.g = obj->g;
    col[i].argb.b = obj->b;
    i++;
    njDrawPolygon2D(&poly, i, pos.z, NJD_FILL | NJD_TRANSPARENT);
}
void draw_rect_color(NJS_POINT3 *rect, char r, char g, char b, char a)
{
    NJS_POINT2COL poly;
    NJS_POINT2 pt[4];
    NJS_COLOR col[4];
    int i;

    poly.p = pt;
    poly.col = col;
    poly.tex = NULL;
    poly.num = 4;
    i = 0;
    pt[i].x = rect[0].x;
    pt[i].y = rect[0].y;
    col[i].argb.a = a;
    col[i].argb.r = r;
    col[i].argb.g = g;
    col[i].argb.b = b;
    i++;
    pt[i].x = rect[0].x;
    pt[i].y = rect[1].y;
    col[i].argb.a = a;
    col[i].argb.r = r;
    col[i].argb.g = g;
    col[i].argb.b = b;
    i++;
    pt[i].x = rect[1].x;
    pt[i].y = rect[1].y;
    col[i].argb.a = a;
    col[i].argb.r = r;
    col[i].argb.g = g;
    col[i].argb.b = b;
    i++;
    pt[i].x = rect[1].x;
    pt[i].y = rect[0].y;
    col[i].argb.a = a;
    col[i].argb.r = r;
    col[i].argb.g = g;
    col[i].argb.b = b;
    i++;
    njDrawPolygon2D(&poly, i, -5.0f, NJD_FILL | NJD_TRANSPARENT);
}
int draw_frame_border(Obj *obj, NJS_POINT3 pos, NJS_POINT3 size)
{
    NJS_POINT3 rect[2];

    if (obj->r == 0 && obj->g == 0 && obj->b == 0 && obj->a == 0) {
        return 0;
    }
    rect[0].x = pos.x - 3.0f;
    rect[0].y = pos.y - 3.0f;
    rect[0].z = pos.z;
    rect[1].x = pos.x;
    rect[1].y = obj->sy * size.y + pos.y + 3.0f;
    rect[1].z = pos.z;
    draw_rect_color(rect, obj->r, obj->g, obj->b, obj->a);
    rect[0].x = obj->sx * size.x + pos.x;
    rect[0].y = pos.y - 3.0f;
    rect[0].z = pos.z;
    rect[1].x = obj->sx * size.x + pos.x + 3.0f;
    rect[1].y = obj->sy * size.y + pos.y + 3.0f;
    rect[1].z = pos.z;
    draw_rect_color(rect, obj->r, obj->g, obj->b, obj->a);
    rect[0].x = pos.x;
    rect[0].y = pos.y - 3.0f;
    rect[0].z = pos.z;
    rect[1].x = obj->sx * size.x + pos.x;
    rect[1].y = pos.y;
    rect[1].z = pos.z;
    draw_rect_color(rect, obj->r, obj->g, obj->b, obj->a);
    rect[0].x = pos.x;
    rect[0].y = obj->sy * size.y + pos.y;
    rect[0].z = pos.z;
    rect[1].x = obj->sx * size.x + pos.x;
    rect[1].y = obj->sy * size.y + pos.y + 3.0f;
    rect[1].z = pos.z;
    draw_rect_color(rect, obj->r, obj->g, obj->b, obj->a);
    rect[0].x = pos.x;
    rect[0].y = pos.y;
    rect[0].z = pos.z;
    rect[1].x = obj->sx * size.x + pos.x;
    rect[1].y = obj->sy * size.y + pos.y;
    rect[1].z = pos.z;
    draw_rect_color(rect, 0, 0, 0, 0xA0);
    return 1;
}
int draw_box_shaded(Obj *obj, NJS_POINT3 pos, NJS_POINT3 size)
{
    NJS_POINT3 rect[2];
    NJS_POINT2COL poly;
    NJS_POINT2 pt[4];
    NJS_COLOR col[4];
    int i;

    if (obj->r == 0 && obj->g == 0 && obj->b == 0 && obj->a == 0) {
        return 0;
    }
    rect[0].x = pos.x;
    rect[0].y = pos.y;
    rect[0].z = pos.z;
    rect[1].x = obj->sx * size.x + pos.x;
    rect[1].y = obj->sy * size.y + pos.y;
    rect[1].z = pos.z;
    poly.p = pt;
    poly.col = col;
    poly.tex = NULL;
    poly.num = 4;
    i = 0;
    pt[i].x = rect[0].x;
    pt[i].y = rect[0].y;
    col[i].argb.r = obj->r;
    col[i].argb.g = obj->g;
    col[i].argb.b = obj->b;
    col[i].argb.a = obj->a;
    i++;
    pt[i].x = rect[0].x;
    pt[i].y = rect[1].y;
    col[i].argb.r = 0xA0;
    col[i].argb.g = 0xA0;
    col[i].argb.b = 0xA0;
    col[i].argb.a = obj->a;
    i++;
    pt[i].x = rect[1].x;
    pt[i].y = rect[1].y;
    col[i].argb.r = 0x30;
    col[i].argb.g = 0x30;
    col[i].argb.b = 0x30;
    col[i].argb.a = obj->a;
    i++;
    pt[i].x = rect[1].x;
    pt[i].y = rect[0].y;
    col[i].argb.r = 0xA0;
    col[i].argb.g = 0xA0;
    col[i].argb.b = 0xA0;
    col[i].argb.a = obj->a;
    i++;
    njDrawPolygon2D(&poly, i, -5.0f, NJD_FILL | NJD_TRANSPARENT);
    return 1;
}
void fade_update(void * p0) { } /* STUB 0x8C010D5C 424 bytes */
s32 fade_create(s32 p0, s8 p1, s8 p2, s8 p3, s8 p4, s8 p5, s8 p6, s8 p7, s8 p8, s32 p9, s32 p10, s32 p11, s32 p12, s32 p13, s32 p14) { return 0; } /* STUB 0x8C010F04 328 bytes */
void fade_retarget(s32 p0, s32 p1, u8 p2, u8 p3, u8 p4, u8 p5) { } /* STUB 0x8C01104C 452 bytes */
void fade_set_rect(s32 p0, s32 * p1) { } /* STUB 0x8C011210 66 bytes */
void letterbox_create(void) { } /* STUB 0x8C011252 54 bytes */
void letterbox_update(void * p0) { } /* STUB 0x8C011288 280 bytes */
void letterbox_open(s32 p0, s32 p1, s32 p2, s32 p3) { } /* STUB 0x8C0113A0 64 bytes */
void letterbox_close(s32 p0, s32 p1) { } /* STUB 0x8C0113E0 40 bytes */
/* link: draw_box_shaded */
