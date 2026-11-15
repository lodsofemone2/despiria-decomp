/* sys_0709bc.c -- translation unit sys_0709bc (sys), 0x8C0709BC-0x8C070EA8, 3 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

/* (link directive removed by the map pass) */

#include "types.h"
#include "globals.h"
#include "task.h"

#include <string.h>

typedef struct DialogDef {
    s16 item[8];
} DialogDef;

extern DialogDef D_8C07AEE8[];
extern char *D_8C08C2A8[];
extern int B_8C6F35C0;

void sys_0709bc(int n, int *pw, int *ph)
{
    DialogDef *p;
    int maxw;
    int w;
    int i;
    int cw;
    int lh;

    p = &D_8C07AEE8[n];
    maxw = 0;
    cw = 20;
    lh = 22;
    for (i = 0; i < 8; i++) {
        if (p->item[i] != 0) {
            w = (int)strlen(D_8C08C2A8[p->item[i]]) / 2 * cw;
            if (w > maxw) {
                maxw = w;
            }
        }
    }
    *pw = maxw + 160;
    *ph = lh * 7;
    if (p->item[7] == 0) {
        *ph -= lh;
    }
}
void sys_070a74(void)
{
    B_8C6F35C0 = 0;
}
/* print_text_desc's text descriptor (24 bytes) */
typedef struct TextDesc {
    f32 x;          /* 0x00 */
    f32 y;          /* 0x04 */
    f32 pri;        /* 0x08 */
    int mode;       /* 0x0C */
    u32 color;      /* 0x10 */
    int f14;        /* 0x14 */
} TextDesc;

/* D_8C08C328: one dialog row per item (28 bytes) */
typedef struct DialogItem {
    int sprite;     /* 0x00 */
    int x;          /* 0x04 */
    int y;          /* 0x08 */
    int f0c;        /* 0x0C */
    int text_y;     /* 0x10 */
    int f14;        /* 0x14 */
    int line_y;     /* 0x18 */
} DialogItem;

typedef struct Rect {
    int x0, y0, x1, y1;
} Rect;

typedef struct SpriteObj {
    u8 pad[0x60];
    u32 flags;      /* 0x60 */
} SpriteObj;

extern DialogItem D_8C08C328[];
extern char D_8C07B018[];
extern void pad_064f0c(void);
extern void draw_rect_4color(Rect *rect, f32 pri, u32 c0, u32 c1, u32 c2, u32 c3);
extern void draw_window_frame_inset(Rect *rect, int style, f32 pri, u32 color);
extern void draw_line(int x0, int y0, int x1, int y1, f32 pri, u32 c0, u32 c1);
extern void print_text_desc(char *text, TextDesc *desc);
extern Task *sprite_create_c(int id, f32 x, f32 y, f32 pri);

/* NEAR 31 (17 with the proposed TU split): r1/r2/r3 rotation in rect.y1 and the two calls after
 * it, and one in the item loop. Tried operand orders and a Rect struct (fixed the rest). */
void draw_dialog_box(int n, int arg1)
{
    int i;
    int x0;
    int y0;
    int pri;
    int w;
    int h;
    int unused74;
    int unused70;
    int tx;
    int ty;
    TextDesc desc;
    u32 color;
    u32 line_color;
    Rect rect;
    int style;
    DialogDef *p;
    int unused10[8];
    int lx;
    int ly;
    int spr;
    DialogItem *e;

    pri = -5;
    color = 0xD0020202;
    style = 1;
    if (g_pad->held & 0x400) {
        B_8C6F35C0 = 1;
        pad_064f0c();
    } else {
        return;
    }
    if (B_8C6F35C0 != 0) {
        pad_064f0c();
        sys_0709bc(n, &w, &h);
        x0 = 320 - w / 2;
        y0 = 240 - h / 2;
        rect.x0 = x0 - 12;
        rect.y0 = y0 - 12;
        rect.x1 = x0 + w + 12;
        rect.y1 = y0 + h + 12;
        draw_rect_4color(&rect, pri - 3, color, color, color, color);
        draw_window_frame_inset(&rect, style, pri - 1, 0xFFFFFFFF);
        desc.x = x0;
        desc.y = y0;
        desc.pri = pri - 0.5f;
        desc.mode = 1;
        desc.color = 0xFFFFFFFF;
        p = &D_8C07AEE8[n];
        line_color = 0xFFA0A0A0;
        tx = x0;
        ty = desc.y;
        desc.x = tx + 160;
        desc.mode = 2;
        for (i = 0; i < 8; i++) {
            if (i == 7 && p->item[7] == 0) {
                continue;
            }
            e = &D_8C08C328[i];
            lx = tx + e->x;
            ly = ty + e->y;
            if ((spr = e->sprite) >= 0) {
                sprite_create_c(spr, lx, ly, pri - 1);
            }
            if (p->item[i] != 0) {
                desc.y = ty + e->text_y;
                draw_line(lx + 12, ly + e->line_y, desc.x, desc.y + 12.0f, pri - 1.5f, line_color, line_color);
                print_text_desc(D_8C08C2A8[p->item[i]], &desc);
            }
        }
        sprite_create_c(28, tx + 14, ty + 16, pri - 2);
        ((SpriteObj *)sprite_create_c(1, tx + D_8C08C328[0].x, ty + 48, pri - 2)->obj)->flags |= 0x80;
        ((SpriteObj *)sprite_create_c(0, tx, ty + D_8C08C328[1].y, pri - 2)->obj)->flags |= 0x40;
        sprite_create_c(28, tx - 2, ty + 106, pri - 2);
        desc.x = tx + 28;
        desc.y = ty + 114;
        print_text_desc(D_8C07B018, &desc);
    }
}
