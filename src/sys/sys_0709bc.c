/* sys_0709bc.c -- translation unit sys_0709bc (sys), 0x8C0709BC-0x8C071D6C, 17 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

/* link: sys_0709bc */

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
int sys_070ea8(void)
{
    g_task_list->next = g_task_list;
    g_task_list->priority = 12;
    g_task_list->tail = g_task_list;
    g_task_list->f_058 = 0;
    return 1;
}
/* not in symbols.txt: 0x8C070ED0, inside sys_070ea8's extent (proposal) */
extern void mem_free(void *p);
/* NEAR 4: loop condition registers (see task_create / mem_alloc) */
void func_8c070ed0(void)
{
    Task *prev;
    Task *t;
    Task *next;

    prev = g_task_list;
    t = g_task_list->next;
    while (t != g_task_list) {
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

/* NEAR: every `t != g_task_list` loop condition gets r1/r2/r3 in another order (as mem_alloc),
 * which also moves two literal-pool dumps; the C structure is otherwise instruction-identical. */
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
    while (t != g_task_list) {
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
    while (t != g_task_list) {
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
    while (t != g_task_list) {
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
    for (t = g_task_list->next, nobj = 0; t != g_task_list; t = next) {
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

/* NEAR: only the `x == g_task_list` compares differ (orig loads the pool address into r1 and
 * reloads g_task_list after the test; ours keeps the value), plus their knock-on. */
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

    for (p = g_task_list;; p = p->next) {
        next = p->next;
        if (next == g_task_list) {
            break;
        }
        if (p == g_task_list) {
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
    if (next == g_task_list) {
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

/* NEAR: loop condition registers (see mem_alloc) and the first literal pool is dumped after
 * `return t` here, after the `break` in the original. Tried for/while, else-if. */
Task *func_8c0718e0(int priority)
{
    int unused;
    Task *t;
    Task *next;
    int i;

    t = g_task_list->next;
    i = 0;
    while (t != g_task_list) {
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
/* not in symbols.txt: 0x8C071952 and 0x8C071984, inside func_8c0718e0's extent (proposal) */
Task *func_8c071952(void)
{
    if (D_8C08C40C->cur->next->priority == D_8C08C40C->priority) {
        return D_8C08C40C->cur = D_8C08C40C->cur->next;
    } else {
        return 0;
    }
}
void func_8c071984(void)
{
}
/* NEAR: loop condition registers only (see task_create) */
int sys_071988(int type, int kill)
{
    int unused10;
    Task *t;
    Task *next;
    int unused04;
    int n;

    n = 0;
    for (t = g_task_list->next; t != g_task_list; t = next) {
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
extern void lib_8c0c9010(int *cfg);
extern void movie_0724b4(void);
extern void lib_8c0ca09e(void (*func)(void), int arg);

void sys_071bdc(void)
{
    int cfg[8];

    memset(cfg, 0, 32);
    cfg[0] = 52;
    cfg[1] = 0;
    cfg[2] = 1;
    cfg[3] = 2;
    lib_8c0c9010(cfg);
    lib_8c0ca09e(movie_0724b4, 0);
}
/* Sofdec player creation parameters (MWS_PLY_CPRM_SFD-like), slot + 4 */
typedef struct SfdCprm {
    int f00;        /* 0x00 */
    int f04;        /* 0x04 */
    int f08;        /* 0x08 */
    int f0c;        /* 0x0C */
    int f10;        /* 0x10 */
    void *work;     /* 0x14 */
    int work_size;  /* 0x18 */
    int f1c;        /* 0x1C */
    int f20;        /* 0x20 */
} SfdCprm;

/* g_model_slots is really two 0x108-byte Sofdec player slots here */
typedef struct SfdSlot {
    void *ply;      /* 0x00 */
    SfdCprm cprm;   /* 0x04 */
    int f28;        /* 0x28 */
    int f2c;        /* 0x2C */
    int f30;        /* 0x30 */
    int f34;        /* 0x34 */
    int f38;        /* 0x38 */
    int f3c;        /* 0x3C */
    void *buf;      /* 0x40 */
    int buf_size;   /* 0x44 */
    u8 pad[0xC0];
} SfdSlot;

/* D_8C07B1E8: per-slot settings (28 bytes) */
typedef struct SfdDef {
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    int f18;
} SfdDef;

extern SfdSlot B_8C6F3628[];
extern SfdDef D_8C07B1E8[];
extern SfdSlot *B_8C6F3838;
extern int mwPlyCalcWorkCprmSfd(SfdCprm *cprm);
extern void *sys_malloc(int size);
extern void *mwPlyCreateSofdec(SfdCprm *cprm);
extern int mwPlyCalcSrfBufSize(void *ply, int n);

void sys_071c16(void)
{
    int unused[8];
    SfdCprm *cprm;
    SfdSlot *slot;
    SfdDef *def;
    int i;

    for (i = 0; i < 2; i++) {
        slot = &B_8C6F3628[i];
        memset(slot, 0, 264);
        def = &D_8C07B1E8[i];
        cprm = &slot->cprm;
        cprm->f00 = 1;
        cprm->f1c = def->f04;
        cprm->f20 = def->f08;
        cprm->f04 = def->f0c;
        cprm->f08 = def->f10;
        cprm->f0c = def->f14;
        cprm->f10 = def->f18;
        cprm->work_size = mwPlyCalcWorkCprmSfd(cprm);
        cprm->work = sys_malloc(cprm->work_size);
        slot->f38 = def->f00;
        slot->f2c = 0;
        slot->f30 = 0;
        slot->f34 = 0;
        slot->ply = mwPlyCreateSofdec(&slot->cprm);
        if (cprm->f1c == 3) {
            slot->buf_size = mwPlyCalcSrfBufSize(slot->ply, 36);
            slot->buf = sys_malloc(slot->buf_size);
        }
    }
    B_8C6F3838 = B_8C6F3628;
}
