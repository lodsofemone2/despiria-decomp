/* obj_color_init.c -- translation unit obj_color_init (gfx), 0x8C010080-0x8C011408, 17 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

#include "types.h"
#include "task.h"
#include <ninja.h>

typedef struct Obj {
    char pad00[0x54];
    int type;                   /* 0x54: 0 quad, 1 frame, 2 shaded box */
    char pad58[0x04];
    int visible;                /* 0x5C */
    char pad60[0x04];
    unsigned char r, g, b, a;   /* 0x64 */
    NJS_POINT3 scale;           /* 0x68 */
} Obj;

typedef struct FadeWork {
    unsigned char from[4];      /* 0x00: r, g, b, a at count == total */
    unsigned char to[4];        /* 0x04: r, g, b, a at count == 0 */
    int count;                  /* 0x08: frames left */
    int total;                  /* 0x0C */
} FadeWork;

typedef struct Rect {
    int x0, y0, x1, y1;
} Rect;

void draw_rect_4color(Rect *rect, float z, int c0, int c1, int c2, int c3);
int draw_frame_border(Obj *obj, NJS_POINT3 pos, NJS_POINT3 size);
Task *task_create(int prio, int work_size, TaskFunc update, int d, int layer, int f, int g, int h);
void fade_update(Task *task);
void letterbox_update(Task *task);
int draw_box_shaded(Obj *obj, NJS_POINT3 pos, NJS_POINT3 size);

void obj_color_init(Obj *obj, int unused)
{
    obj->r = 128;
    obj->g = 128;
    obj->b = 128;
    obj->a = 128;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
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
    pt[i].y = obj->scale.y * size.y + pos.y;
    col[i].argb.a = obj->a;
    col[i].argb.r = obj->r;
    col[i].argb.g = obj->g;
    col[i].argb.b = obj->b;
    i++;
    pt[i].x = obj->scale.x * size.x + pos.x;
    pt[i].y = obj->scale.y * size.y + pos.y;
    col[i].argb.a = obj->a;
    col[i].argb.r = obj->r;
    col[i].argb.g = obj->g;
    col[i].argb.b = obj->b;
    i++;
    pt[i].x = obj->scale.x * size.x + pos.x;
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
    rect[1].y = obj->scale.y * size.y + pos.y + 3.0f;
    rect[1].z = pos.z;
    draw_rect_color(rect, obj->r, obj->g, obj->b, obj->a);
    rect[0].x = obj->scale.x * size.x + pos.x;
    rect[0].y = pos.y - 3.0f;
    rect[0].z = pos.z;
    rect[1].x = obj->scale.x * size.x + pos.x + 3.0f;
    rect[1].y = obj->scale.y * size.y + pos.y + 3.0f;
    rect[1].z = pos.z;
    draw_rect_color(rect, obj->r, obj->g, obj->b, obj->a);
    rect[0].x = pos.x;
    rect[0].y = pos.y - 3.0f;
    rect[0].z = pos.z;
    rect[1].x = obj->scale.x * size.x + pos.x;
    rect[1].y = pos.y;
    rect[1].z = pos.z;
    draw_rect_color(rect, obj->r, obj->g, obj->b, obj->a);
    rect[0].x = pos.x;
    rect[0].y = obj->scale.y * size.y + pos.y;
    rect[0].z = pos.z;
    rect[1].x = obj->scale.x * size.x + pos.x;
    rect[1].y = obj->scale.y * size.y + pos.y + 3.0f;
    rect[1].z = pos.z;
    draw_rect_color(rect, obj->r, obj->g, obj->b, obj->a);
    rect[0].x = pos.x;
    rect[0].y = pos.y;
    rect[0].z = pos.z;
    rect[1].x = obj->scale.x * size.x + pos.x;
    rect[1].y = obj->scale.y * size.y + pos.y;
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
    rect[1].x = obj->scale.x * size.x + pos.x;
    rect[1].y = obj->scale.y * size.y + pos.y;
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
void fade_update(Task *task)
{
    FadeWork *w;
    Obj *obj;

    w = task->work;
    obj = task->obj;
    if (w->count <= 0) {
        return;
    }
    w->count--;
    obj = task->obj;
    obj->r = w->from[0] * ((float)w->count / (float)w->total) + w->to[0] * (1.0f - (float)w->count / (float)w->total);
    obj->g = w->from[1] * ((float)w->count / (float)w->total) + w->to[1] * (1.0f - (float)w->count / (float)w->total);
    obj->b = w->from[2] * ((float)w->count / (float)w->total) + w->to[2] * (1.0f - (float)w->count / (float)w->total);
    obj->a = w->from[3] * ((float)w->count / (float)w->total) + w->to[3] * (1.0f - (float)w->count / (float)w->total);
    if (obj->a == 0) {
        ((Obj *)task->obj)->visible = 0;
    } else {
        ((Obj *)task->obj)->visible = 1;
    }
}
Task *fade_create(int frames, char r, char g, char b, char a, char to_r, char to_g, char to_b, char to_a,
                  NJS_POINT3 pos, NJS_POINT3 size)
{
    Task *task;
    FadeWork *w;
    Obj *obj;

    task = task_create(0, 16, fade_update, 0, 7, 0, 3, 0);
    if (task == NULL) {
        return NULL;
    }
    w = task->work;
    w->from[0] = r;
    w->from[1] = g;
    w->from[2] = b;
    w->from[3] = a;
    w->to[0] = to_r;
    w->to[1] = to_g;
    w->to[2] = to_b;
    w->to[3] = to_a;
    w->count = frames;
    w->total = frames;
    ((Obj *)task->obj)->visible = 1;
    task->layer = 999;
    obj = task->obj;
    obj->r = r;
    obj->g = g;
    obj->b = b;
    obj->a = a;
    task->pos.x = pos.x;
    task->pos.y = pos.y;
    task->pos.z = pos.z;
    obj->scale.x = size.x;
    obj->scale.y = size.y;
    obj->scale.z = size.z;
    njSubVector(&obj->scale, &pos);
    return task;
}
void fade_retarget(Task *task, int frames, char r, char g, char b, char a)
{
    FadeWork *w;
    Obj *obj;

    w = task->work;
    w->from[0] = w->from[0] * ((float)w->count / (float)w->total) + w->to[0] * (1.0f - (float)w->count / (float)w->total);
    w->from[1] = w->from[1] * ((float)w->count / (float)w->total) + w->to[1] * (1.0f - (float)w->count / (float)w->total);
    w->from[2] = w->from[2] * ((float)w->count / (float)w->total) + w->to[2] * (1.0f - (float)w->count / (float)w->total);
    w->from[3] = w->from[3] * ((float)w->count / (float)w->total) + w->to[3] * (1.0f - (float)w->count / (float)w->total);
    w->to[0] = r;
    w->to[1] = g;
    w->to[2] = b;
    w->to[3] = a;
    w->count = frames;
    w->total = frames;
    obj = task->obj;
    obj->r = w->from[0];
    obj->g = w->from[1];
    obj->b = w->from[2];
    obj->a = w->from[3];
}
void fade_set_rect(Task *task, float *rect)
{
    Obj *obj;

    obj = task->obj;
    task->pos.x = rect[0];
    task->pos.y = rect[1];
    obj->scale.x = rect[2];
    obj->scale.y = rect[3];
}
void letterbox_create(void)
{
    task_create(0, 0, letterbox_update, 0, 9, 0, 3, 0);
    return;
}
void letterbox_update(Task *task)
{
    Rect rect;
    int top;
    int bottom;
    int color;
    float z;

    if (task->pos.x) {
        task->pos.z += task->pos.x;
        if (task->pos.z < 0.0f) {
            task->pos.z = 0.0f;
            task->pos.x = 0.0f;
        } else if (task->pos.z >= 1.0f) {
            task->pos.z = 1.0f;
            task->pos.x = 0.0f;
        }
    }
    if (task->pos.z == 0.0f) {
        return;
    }
    top = task->pos.y * task->pos.z;
    bottom = task->scale.y * task->pos.z;
    color = 0xFF020202;
    z = -5.0f;
    rect.x0 = 0;
    rect.y0 = 0;
    rect.x1 = 640;
    rect.y1 = top;
    draw_rect_4color(&rect, z, color, color, color, color);
    rect.x0 = 0;
    rect.y0 = 480 - bottom;
    rect.x1 = 640;
    rect.y1 = 480;
    draw_rect_4color(&rect, z, color, color, color, color);
}
void letterbox_open(Task *task, int frames, int top, int bottom)
{
    task->pos.x = 1.0f / frames;
    task->pos.y = top;
    task->pos.z = 0.0f;
    task->scale.y = bottom;
}
void letterbox_close(Task *task, int frames)
{
    task->pos.x = -(1.0f / frames);
    task->pos.z = 1.0f;
}
/* link: all */
