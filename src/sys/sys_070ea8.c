/* sys_070ea8.c -- translation unit sys_070ea8 (sys), 0x8C070EA8-0x8C071BDC, 15 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */
/* link: islands */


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

int sys_070ea8(void)
{
    g_task_list->next = g_task_list;
    g_task_list->priority = 12;
    g_task_list->tail = g_task_list;
    g_task_list->f_058 = 0;
    return 1;
}
/* 0x8C070ED0: hidden function */
extern void mem_free(void *p);
/* The end test compares with the ADDRESS of the head's first member (an embedded sentinel,
 * `&list->top` in the original's terms): a plain `t != g_task_list` allocates the loop condition
 * r3/r2/r1 instead of r1/r2/r3 (docs/compiler.md open problem 1; mem_alloc.c the same). */
void sys_070ed0(void)
{
    Task *prev;
    Task *t;
    Task *next;

    prev = g_task_list;
    t = g_task_list->next;
    while (t != (Task *)&g_task_list->next) {
        next = t->next;
        if (t->kill > 0) {
            if (t->destroy) {
                t->destroy(t);
            }
            mem_free(t);
            prev->next = next;
        }
        prev = t;
        t = next;
    }
}
/* Task.obj as the draw loop reads it */
typedef struct DrawObj {
    u8 pad[0x40];
    f32 r;          /* 0x40 */
    f32 g;          /* 0x44 */
    f32 b;          /* 0x48 */
    f32 a;          /* 0x4C */
    int type;       /* 0x50: 0 none, 1 sprite 3D, 2 sprite, 3 model, 4..8 see task_run_all */
    int f54;        /* 0x54 */
    int f58;        /* 0x58 */
    int visible;    /* 0x5C */
    u32 flags;      /* 0x60 */
    u8 uv[4];       /* 0x64 */
} DrawObj;

extern void lib_8c0d7318(void);
extern void lib_8c0d72e8(void);
extern void model_draw(DrawObj *obj);
extern void sprite_draw_3d(DrawObj *obj, Vec3f pos, Vec3f scale, f32 angle);
extern void sprite_draw_simple(DrawObj *obj, Vec3f pos, Vec3f scale, f32 angle);
extern void objdraw_04e104(DrawObj *obj, Vec3f pos, Vec3f scale, f32 angle);
extern void text_draw_string(DrawObj *obj, Vec3f pos, Vec3f scale);
extern void text_draw_char_scaled(DrawObj *obj, Vec3f pos, Vec3f scale, f32 angle);
extern void draw_textured_quad(DrawObj *obj, Vec3f pos, Vec3f scale);
extern void draw_sprite_uv_c(void *uv, int a, f32 z, int b);
extern int B_8C555CF4;
extern int B_8C555CF8;
Task *sys_071bac(Task *t);
u32 sys_071b30(Task *t);

/* MATCH in TU context; EQUIV here only while sys_071984 is listed as a function (it is
 * sys_071952's dead epilogue: with it removed every function after it lines up). Loop ends at the
 * sentinel `(Task *)&g_task_list->next`, as in sys_070ed0. */
int task_run_all(int layer)
{
    Task *prev;
    Task *t;
    Task *next;
    int count;
    int nobj;
    int unused;
    int last_type;
    int n;
    int nkill;

    if (g_task_list->f_058 == 1) {
        return 0;
    }
    n = 0;
    nkill = 0;
    t = g_task_list->next;
    while (t != (Task *)&g_task_list->next) {
        next = t->next;
        if (t->kill > 0) {
            nkill++;
        }
        n++;
        t = next;
    }
    if (nkill != 0) {
        n = nkill;
    }
    prev = g_task_list;
    t = g_task_list->next;
    while (t != (Task *)&g_task_list->next) {
        next = t->next;
        if (t->kill > 0) {
            if (t->destroy) {
                t->destroy(t);
                next = t->next;
                prev = sys_071bac(t);
            }
            mem_free(t);
            prev->next = next;
        } else {
            prev = t;
        }
        t = next;
    }
    lib_8c0d7318();
    njSetColorClamp(B_8C555CF4, B_8C555CF8);
    t = g_task_list->next;
    count = 0;
    while (t != (Task *)&g_task_list->next) {
        next = t->next;
        if (t->layer >= layer && t->update) {
            t->update(t);
        }
        t = next;
        count++;
    }
    if (g_task_list->f_058 == 1) {
        return 0;
    }
    last_type = 9;
    for (t = g_task_list->next, nobj = 0; t != (Task *)&g_task_list->next; t = next) {
        next = t->next;
        if (t->obj == 0) {
            continue;
        }
        nobj++;
        if (((DrawObj *)t->obj)->visible < 1) {
            continue;
        }
        switch (((DrawObj *)t->obj)->type) {
        case 0:
            break;
        case 3:
            if (last_type != ((DrawObj *)t->obj)->type) {
                njControl3D(0x800);
            }
            last_type = ((DrawObj *)t->obj)->type;
            if (((DrawObj *)t->obj)->flags & 8) {
                njColorClampMode(1);
            } else {
                njColorClampMode(0);
            }
            model_draw(t->obj);
            njColorClampMode(0);
            break;
        case 1:
        case 2:
            if (last_type != ((DrawObj *)t->obj)->type) {
                njControl3D(0x10004);
            }
            if (((DrawObj *)t->obj)->flags & 1) {
                njTextureFilterMode(0);
            } else {
                njTextureFilterMode(1);
            }
            if (((DrawObj *)t->obj)->flags & 16) {
                njTextureClampMode(0);
                njSetConstantAttr(0xFFFE7FFF, 0);
            } else {
                njTextureClampMode(3);
                njSetConstantAttr(0, 0x18000);
            }
            if (((DrawObj *)t->obj)->flags & 2) {
                njColorBlendingMode(0, 8);
                njColorBlendingMode(1, 10);
            }
            last_type = ((DrawObj *)t->obj)->type;
            if (((DrawObj *)t->obj)->type == 1) {
                sprite_draw_3d(t->obj, t->pos, t->scale, t->rot.z);
            } else {
                sprite_draw_simple(t->obj, t->pos, t->scale, t->rot.z);
            }
            njColorBlendingMode(0, 8);
            njColorBlendingMode(1, 6);
            break;
        case 4:
            if (last_type != ((DrawObj *)t->obj)->type) {
                njControl3D(0x10004);
            }
            last_type = ((DrawObj *)t->obj)->type;
            njTextureClampMode(3);
            objdraw_04e104(t->obj, t->pos, t->scale, t->rot.y);
            break;
        case 5:
            if (last_type != ((DrawObj *)t->obj)->type) {
                njControl3D(0x10004);
            }
            last_type = ((DrawObj *)t->obj)->type;
            text_draw_string(t->obj, t->pos, t->scale);
            break;
        case 6:
            if (last_type != ((DrawObj *)t->obj)->type) {
                njControl3D(0x10004);
            }
            last_type = ((DrawObj *)t->obj)->type;
            text_draw_char_scaled(t->obj, t->pos, t->scale, t->rot.x);
            break;
        case 7:
            if (last_type != ((DrawObj *)t->obj)->type) {
                njControl3D(0x10004);
            }
            last_type = ((DrawObj *)t->obj)->type;
            draw_textured_quad(t->obj, t->pos, t->scale);
            break;
        case 8:
            if (last_type != ((DrawObj *)t->obj)->type) {
                njControl3D(0x10004);
            }
            last_type = ((DrawObj *)t->obj)->type;
            draw_sprite_uv_c(((DrawObj *)t->obj)->uv, ((DrawObj *)t->obj)->f54, t->pos.z, sys_071b30(t));
            break;
        default:
            t->obj = 0;
            break;
        }
    }
    lib_8c0d72e8();
    return count;
}
void task_kill(Task *t)
{
    if (t != 0) {
        t->kill = 1;
    }
}
extern void *mem_alloc(int size, char *name);
extern void obj_model_init(DrawObj *obj, int arg);
extern void obj_sprite_init(DrawObj *obj, int arg);
extern void objdraw_04e0b0(DrawObj *obj, int arg);
extern void obj_color_init(DrawObj *obj, int arg);
extern void obj_type8_init(DrawObj *obj, int arg);

/* Every head compare (and the walk's start) uses the sentinel `(Task *)&g_task_list->next`. */
Task *task_create(int priority, int work_size, TaskFunc update, TaskFunc destroy,
                  int obj_type, int obj_arg, int user0, int user1)
{
    Task *p;
    Task *next;
    Task *task;
    int hdr;
    int wsize;
    int osize;
    int usize;
    u8 *mem;

    for (p = (Task *)&g_task_list->next;; p = p->next) {
        next = p->next;
        if (next == (Task *)&g_task_list->next) {
            break;
        }
        if (p == (Task *)&g_task_list->next) {
            if (next->priority > priority) {
                break;
            }
        } else {
            if (next->priority > priority && priority >= p->priority && next->priority > p->priority) {
                break;
            }
        }
    }
    hdr = 96;
    if (work_size > 0) {
        wsize = (work_size + 15) & ~15;
    } else {
        wsize = 0;
    }
    switch (obj_type) {
    case 0:
        osize = 112;
        break;
    case 3:
        osize = 0x90;
        break;
    case 1:
    case 2:
        osize = 0xB0;
        break;
    case 4:
        osize = 0x80;
        break;
    case 7:
        osize = 0x80;
        break;
    case 5:
        osize = 0x90;
        break;
    case 6:
        osize = 0x90;
        break;
    case 8:
        osize = 0x90;
        break;
    default:
        osize = 0;
        break;
    }
    switch (user0) {
    case 0:
        usize = 16;
    default:
        usize = 0;
        break;
    }
    if ((mem = mem_alloc(hdr + wsize + osize + usize, "task")) == 0) {
        goto error;
    }
    task = (Task *)mem;
    memset(mem, 0, hdr + wsize + osize + usize);
    if (wsize != 0) {
        task->work = mem + hdr;
    } else {
        task->work = 0;
    }
    if (osize != 0) {
        task->obj = mem + hdr + wsize;
        switch (obj_type) {
        case 0:
        case 5:
        case 6:
            break;
        case 3:
            obj_model_init(task->obj, obj_arg);
            break;
        case 1:
        case 2:
            obj_sprite_init(task->obj, obj_arg);
            break;
        case 4:
            objdraw_04e0b0(task->obj, obj_arg);
            break;
        case 7:
            obj_color_init(task->obj, obj_arg);
            break;
        case 8:
            obj_type8_init(task->obj, obj_arg);
            break;
        default:
            break;
        }
    } else {
        task->obj = 0;
    }
    if (usize != 0) {
        task->f_50 = (s32)(mem + hdr + wsize + osize);
    } else {
        task->f_50 = 0;
    }
    if (next == (Task *)&g_task_list->next) {
        g_task_list->tail = task;
    }
    task->next = next;
    p->next = task;
    task->priority = priority;
    task->update = update;
    task->destroy = destroy;
    if (task->obj != 0) {
        ((DrawObj *)task->obj)->type = obj_type;
        ((DrawObj *)task->obj)->f54 = obj_arg;
        ((DrawObj *)task->obj)->r = 1.0f;
        ((DrawObj *)task->obj)->g = 1.0f;
        ((DrawObj *)task->obj)->b = 1.0f;
        ((DrawObj *)task->obj)->a = 1.0f;
        ((DrawObj *)task->obj)->flags = 0;
    }
    if (task->f_50 != 0) {
        ((int *)task->f_50)[0] = user0;
        ((int *)task->f_50)[1] = user1;
    }
    task->pos.x = 0.0f;
    task->pos.y = 0.0f;
    task->pos.z = 0.0f;
    task->scale.x = 1.0f;
    task->scale.y = 1.0f;
    task->scale.z = 1.0f;
    task->f_03C = 0.0f;
    return task;
error:
    if (task != 0) {
        mem_free(task);
    }
    return 0;
}
/* task iterator: first/next task of one priority */
typedef struct TaskIter {
    Task *cur;
    int priority;
} TaskIter;

extern TaskIter *D_8C08C40C;

Task *func_8c0718e0(int priority)
{
    int unused;
    Task *t;
    Task *next;
    int i;

    t = g_task_list->next;
    i = 0;
    while (t != (Task *)&g_task_list->next) {
        next = t->next;
        if (t->priority == priority) {
            D_8C08C40C->cur = t;
            D_8C08C40C->priority = priority;
            return t;
        }
        if (t->priority > priority) {
            break;
        }
        t = next;
        i++;
    }
    return 0;
}
/* 0x8C071952, 0x8C071984: hidden functions (the empty one is in config/hidden_functions.csv).
 * NEAR 2 by extent only: the trailing `rts; nop` after the pool (0x8C071984) is this function's
 * dead epilogue (if/else both return), not a separate function; with sys_071984 removed the whole
 * file MATCHes. */
Task *sys_071952(void)
{
    if (D_8C08C40C->cur->next->priority == D_8C08C40C->priority) {
        return D_8C08C40C->cur = D_8C08C40C->cur->next;
    } else {
        return 0;
    }
}
void sys_071984(void)
{
}
/* EQUIV only through sys_071984 (see task_run_all); MATCH with that map fix. */
int sys_071988(int type, int kill)
{
    int unused10;
    Task *t;
    Task *next;
    int unused04;
    int n;

    n = 0;
    for (t = g_task_list->next; t != (Task *)&g_task_list->next; t = next) {
        next = t->next;
        if (t->obj == 0) {
            continue;
        }
        if (((DrawObj *)t->obj)->type == type) {
            n++;
            if (kill == 1) {
                task_kill(t);
            }
        }
    }
    return n;
}
void sys_071a00(int type)
{
    sys_071988(type, 1);
}
int func_8c071a16(int type)
{
    return sys_071988(type, 0);
}
void sys_071a34(Task *t, f32 a, f32 r, f32 g, f32 b)
{
    DrawObj *obj;

    if (t == 0) {
        return;
    }
    if ((obj = t->obj) == 0) {
        return;
    }
    obj->a = a;
    obj->r = r;
    obj->g = g;
    obj->b = b;
}
void sys_071a9c(Task *t, u32 color)
{
    sys_071a34(t, ((color >> 24) & 0xFF) / 255.0f, ((color >> 16) & 0xFF) / 255.0f,
               ((color >> 8) & 0xFF) / 255.0f, (color & 0xFF) / 255.0f);
}
u32 sys_071b30(Task *t)
{
    u32 color;

    color = (int)(((DrawObj *)t->obj)->a * 255.0f) << 24;
    color |= (int)(((DrawObj *)t->obj)->r * 255.0f) << 16;
    color |= (int)(((DrawObj *)t->obj)->g * 255.0f) << 8;
    color |= (int)(((DrawObj *)t->obj)->b * 255.0f);
    return color;
}
Task *sys_071bac(Task *t)
{
    Task *p;
    int unused;

    p = g_task_list;
    while (p->next != t) {
        p = p->next;
    }
    return p;
}
