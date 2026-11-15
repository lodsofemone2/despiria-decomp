/* obj_color_init.c -- translation unit obj_color_init (gfx), 0x8C010080-0x8C011408, 17 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

#include "types.h"

/* from src/gfx/obj_color.c */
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
void draw_rect_4color(Rect *rect, float z, int c0, int c1, int c2, int c3) { } /* STUB 0x8C0101DE 406 bytes */
void draw_textured_quad(s32 p0, s32 p1, f32 p2, f32 p3, s32 p4, f32 p5, f32 p6) { } /* STUB 0x8C010374 760 bytes */
void draw_rect_color(s32 p0, s32 * p1, s8 p2, s8 p3, s8 p4, s8 p5) { } /* STUB 0x8C01066C 504 bytes */
s32 draw_frame_border(s32 p0, f32 p1, f32 p2, s32 p3, f32 p4, f32 p5) { return 0; } /* STUB 0x8C010864 666 bytes */
s32 draw_box_shaded(s32 p0, s32 p1, f32 p2, f32 p3, s32 p4, f32 p5, f32 p6) { return 0; } /* STUB 0x8C010AFE 606 bytes */
void fade_update(void * p0) { } /* STUB 0x8C010D5C 424 bytes */
s32 fade_create(s32 p0, s8 p1, s8 p2, s8 p3, s8 p4, s8 p5, s8 p6, s8 p7, s8 p8, s32 p9, s32 p10, s32 p11, s32 p12, s32 p13, s32 p14) { return 0; } /* STUB 0x8C010F04 328 bytes */
void fade_retarget(s32 p0, s32 p1, u8 p2, u8 p3, u8 p4, u8 p5) { } /* STUB 0x8C01104C 452 bytes */
void fade_set_rect(s32 p0, s32 * p1) { } /* STUB 0x8C011210 66 bytes */
void letterbox_create(void) { } /* STUB 0x8C011252 54 bytes */
void letterbox_update(void * p0) { } /* STUB 0x8C011288 280 bytes */
void letterbox_open(s32 p0, s32 p1, s32 p2, s32 p3) { } /* STUB 0x8C0113A0 64 bytes */
void letterbox_close(s32 p0, s32 p1) { } /* STUB 0x8C0113E0 40 bytes */
/* link: obj_color_init */
