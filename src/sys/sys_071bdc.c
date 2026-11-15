/* sys_071bdc.c -- translation unit sys_071bdc (sys), 0x8C071BDC-0x8C072FF8, 37 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */
/* link: movie_072a86 */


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

extern void mem_free(void *p);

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

extern void *mem_alloc(int size, char *name);
extern void obj_model_init(DrawObj *obj, int arg);
extern void obj_sprite_init(DrawObj *obj, int arg);
extern void objdraw_04e0b0(DrawObj *obj, int arg);
extern void obj_color_init(DrawObj *obj, int arg);
extern void obj_type8_init(DrawObj *obj, int arg);

/* task iterator: first/next task of one priority */
typedef struct TaskIter {
    Task *cur;
    int priority;
} TaskIter;

extern TaskIter *D_8C08C40C;

extern void lib_8c0c9010(int *cfg);
void movie_0724b4(int unused, char *name);
extern void lib_8c0ca09e(void (*func)(int, char *), int arg);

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

/* B_8C6F3628 (g_model_slots): the two 0x108-byte Sofdec player slots of the movie code below */
typedef struct MwPlyObj MwPlyObj;
typedef struct MwPlyVt {
    void (*f00)(MwPlyObj *ply);
    void (*f04)(MwPlyObj *ply);
    void (*f08)(MwPlyObj *ply);
    void (*f0c)(MwPlyObj *ply);
    void (*f10)(MwPlyObj *ply);
    void (*destroy)(MwPlyObj *ply);                 /* 0x14 */
    void (*start_fname)(MwPlyObj *ply, char *name); /* 0x18 */
    void (*stop)(MwPlyObj *ply);                    /* 0x1C */
    int (*get_stat)(MwPlyObj *ply);                 /* 0x20 */
    void (*f24)(MwPlyObj *ply);
    void (*set_loop)(MwPlyObj *ply, int on);        /* 0x28 */
    void (*f2c)(MwPlyObj *ply, int v);              /* 0x2C */
    void (*f30)(MwPlyObj *ply);
    void (*f34)(MwPlyObj *ply);
    void (*f38)(MwPlyObj *ply);
    void (*start_sj)(MwPlyObj *ply, int sj);        /* 0x3C */
} MwPlyVt;
struct MwPlyObj {
    MwPlyVt *vt;
};

typedef struct MvQuad {
    float x, y, w, h, z;
} MvQuad;                    /* 0x14 */

typedef struct Movie {
    MwPlyObj *ply;           /* 0x000 */
    SfdCprm cprm;            /* 0x004; cprm.f1c = type */
    int f28;                 /* 0x028 */
    int f2c;                 /* 0x02C */
    int short_name;          /* 0x030 */
    int loop;                /* 0x034 */
    int f38;
    int f3c;                 /* 0x03C */
    void *srf_buf;           /* 0x040 */
    int srf_size;            /* 0x044 */
    int f48;                 /* 0x048 */
    int nsrf;                /* 0x04C */
    MvQuad quad[9];          /* 0x050 */
    int f104;                /* 0x104 */
} Movie;                     /* 0x108 */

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

extern Movie B_8C6F3628[];
extern SfdDef D_8C07B1E8[];
extern Movie *B_8C6F3838;
extern int mwPlyCalcWorkCprmSfd(SfdCprm *cprm);
extern void *sys_malloc(int size);
extern MwPlyObj *mwPlyCreateSofdec(SfdCprm *cprm);
extern int mwPlyCalcSrfBufSize(void *ply, int n);

void sys_071c16(void)
{
    int unused[8];
    SfdCprm *cprm;
    Movie *slot;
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
        slot->short_name = 0;
        slot->loop = 0;
        slot->ply = mwPlyCreateSofdec(&slot->cprm);
        if (cprm->f1c == 3) {
            slot->srf_size = mwPlyCalcSrfBufSize(slot->ply, 36);
            slot->srf_buf = sys_malloc(slot->srf_size);
        }
    }
    B_8C6F3838 = B_8C6F3628;
}

/* ---- from src/movie/movie_stop_all.c ---- */
/* movie_stop_all.c -- translation unit movie_stop_all (movie), 0x8C071D6C-0x8C072FF8, 32 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

#include "types.h"
#include "pad.h"

void file_065f88(int kind);
MwPlyObj *mwPlyCreate(SfdCprm *cprm);
int util_0734bc(char *name);
void movie_071ddc(int idx, int on);
void movie_071e04(int idx, int layer, float *quad);
void movie_071e48(int idx, int w, int h);
void movie_07271c(int idx, int on);
void lib_8c0c9a42(MwPlyObj *ply, int on);
int lib_8c0c6a0c(int file, int mode);
int lib_8c0c7e8c(MwPlyObj *ply);
int ADXF_GetFsizeSct(int adxf);
void ADXF_ReadSj32(int adxf, int nsct, int sj);

void movie_0728e4(int idx);
void mwPlySetSrfPntBuf(MwPlyObj *ply, int n, void *buf, int size);
void mwPlySetSrfPos(MwPlyObj *ply, int n, float x, float y, float z);
void mwPlySetImgPos(MwPlyObj *ply, int n, float u, float v);

/* NEAR 16: register choice only (r1/r2 swapped from the first instruction). EQUIV with
 * --prefix 'extern int zz; void zdummy(int a){ zz = a; }': the original file had something
 * before this function. It MATCHes after the real sys_071c16: movie.c and the task code are one file. */
void movie_stop_all(void)
{
    Movie *mv;
    int i;

    for (i = 0; i < 2; i++) {
        mv = &B_8C6F3628[i];
        if (mv->ply != 0) {
            mv->ply->vt->stop(mv->ply);
            mv->ply->vt->destroy(mv->ply);
            movie_0728e4(i);
            mv->ply = 0;
        }
    }
}
void movie_071ddc(int idx, int n)
{
    B_8C6F3628[idx].nsrf = n;
}
void movie_071e04(int idx, int layer, float *quad)
{
    B_8C6F3628[idx].quad[layer] = *(MvQuad *)quad;
}
void movie_071e48(int idx, int w, int h)
{
    Movie *mv;
    int unused;
    int i;
    MvQuad *q;

    mv = &B_8C6F3628[idx];
    mwPlySetSrfPntBuf(mv->ply, mv->nsrf * 4, mv->srf_buf, mv->srf_size);
    q = mv->quad;
    for (i = 0; i < mv->nsrf; i++) {
        mwPlySetSrfPos(mv->ply, i * 4, q->x, q->y, -q->z);
        mwPlySetSrfPos(mv->ply, i * 4 + 1, q->x + q->w - 1.0f, q->y, -q->z);
        mwPlySetSrfPos(mv->ply, i * 4 + 2, q->x, q->y + q->h - 1.0f, -q->z);
        mwPlySetSrfPos(mv->ply, i * 4 + 3, q->x + q->w - 1.0f, q->y + q->h - 1.0f, -q->z);
        mwPlySetImgPos(mv->ply, i * 4, 0.0f, 0.0f);
        mwPlySetImgPos(mv->ply, i * 4 + 1, w - 1, 0.0f);
        mwPlySetImgPos(mv->ply, i * 4 + 2, 0.0f, h - 1);
        mwPlySetImgPos(mv->ply, i * 4 + 3, w - 1, h - 1);
        q++;
    }
}

int movie_play_afs(int idx, int file, int mode, char *name)
{
    Movie *mv;
    int unused0;
    int unused1;
    int w;
    int h;

    mv = &B_8C6F3628[idx];
    file_065f88(0);
    if (mv->ply != 0) {
        mv->ply->vt->stop(mv->ply);
        mv->ply->vt->destroy(mv->ply);
    }
    mv->ply = mwPlyCreateSofdec(&mv->cprm);
    if (mv->ply == 0) {
        return 0;
    }
    {
        int adxf;
        int sj;

        mv->f48 = adxf = lib_8c0c6a0c(file, mode);
        sj = lib_8c0c7e8c(mv->ply);
        ADXF_ReadSj32(adxf, ADXF_GetFsizeSct(adxf), sj);
        mv->ply->vt->start_sj(mv->ply, sj);
    }
    mv->loop = 1;
    mv->ply->vt->set_loop(mv->ply, mv->loop);
    movie_07271c(idx, 0);
    mv->f2c = 1;
    mv->f28 = 0;
    mv->f3c = 0;
    mv->f104 = -50;
    if (idx == 0) {
        float quad[5];

        if (util_0734bc(name) == '1') {
            w = 320;
            h = 192;
        } else {
            w = 320;
            h = 240;
        }
        if ((int)strlen(name) <= 10) {
            mv->short_name = 1;
        } else {
            mv->short_name = 0;
        }
        movie_071ddc(idx, 1);
        quad[0] = (640 - w * 2) / 2;
        quad[1] = (480 - h * 2) / 2;
        quad[2] = w * 2;
        quad[3] = h * 2;
        quad[4] = -1000.0f;
        movie_071e04(idx, 0, quad);
    } else {
        w = h = 128;
    }
    if (mv->cprm.f1c == 3) {
        movie_071e48(idx, w, h);
    }
    return 1;
}
int movie_play_file(int idx, int kind, char *name)
{
    Movie *mv;
    int unused0;
    int unused1;
    int w;
    int h;

    mv = &B_8C6F3628[idx];
    if (kind == 13) {
        file_065f88(0);
    } else {
        file_065f88(kind);
    }
    if (mv->ply != 0) {
        mv->ply->vt->stop(mv->ply);
        mv->ply->vt->destroy(mv->ply);
    }
    mv->ply = mwPlyCreate(&mv->cprm);
    if (mv->ply == 0) {
        return 0;
    }
    if (idx == 0) {
        float quad[5];

        if (util_0734bc(name) == '1') {
            w = 320;
            h = 192;
        } else {
            w = 320;
            h = 240;
        }
        if ((int)strlen(name) <= 10) {
            mv->short_name = 1;
        } else {
            mv->short_name = 0;
        }
        movie_071ddc(idx, 1);
        quad[0] = (640 - w * 2) / 2;
        quad[1] = (480 - h * 2) / 2;
        quad[2] = w * 2;
        quad[3] = h * 2;
        quad[4] = -1000.0f;
        movie_071e04(idx, 0, quad);
    } else {
        w = h = 128;
    }
    if (mv->cprm.f1c == 3) {
        movie_071e48(idx, w, h);
    }
    lib_8c0c9a42(mv->ply, 1);
    if (kind == 13) {
        int adxf;
        int sj;

        adxf = lib_8c0c6a0c(12, 0);
        sj = lib_8c0c7e8c(mv->ply);
        ADXF_ReadSj32(adxf, ADXF_GetFsizeSct(adxf), sj);
        mv->ply->vt->start_sj(mv->ply, sj);
    } else {
        mv->ply->vt->start_fname(mv->ply, name);
    }
    mv->loop = 1;
    mv->ply->vt->set_loop(mv->ply, mv->loop);
    movie_07271c(idx, 0);
    mv->f48 = 0;
    mv->f2c = 1;
    mv->f28 = 0;
    mv->f3c = 0;
    mv->f104 = -50;
    return 1;
}
void func_8c07245e(int idx)
{
    Movie *mv;

    mv = &B_8C6F3628[idx];
    if (mv->ply != 0) {
        mv->ply->vt->stop(mv->ply);
        mv->ply->vt->destroy(mv->ply);
        mv->ply = 0;
    }
}
extern int D_8C08C410;
extern char D_8C08C414[];

void movie_0724b4(int unused, char *name)
{
    D_8C08C410++;
    strncpy(D_8C08C414, name, 256);
    return;
}
int movie_0724f0(int idx)
{
    Movie *mv;

    mv = &B_8C6F3628[idx];
    if (mv->f2c == 0) {
        return 0;
    }
    return 1;
}
int movie_is_playing(int idx)
{
    return B_8C6F3628[idx].f2c;
}
int movie_072550(int idx)
{
    return B_8C6F3628[idx].short_name;
}
void movie_07257e(int idx, int loop)
{
    Movie *mv;

    mv = &B_8C6F3628[idx];
    if (mv->ply == 0) {
        return;
    }
    mv->loop = loop;
    mv->ply->vt->set_loop(mv->ply, mv->loop);
}
void movie_0725d2(int idx)
{
    Movie *mv;

    mv = &B_8C6F3628[idx];
    if (mv->ply == 0) {
        return;
    }
    if (mv->f3c & 1) {
        return;
    }
    if (mv->ply->vt->get_stat(mv->ply) != 2) {
        return;
    }
    if (mv->short_name == 0) {
        return;
    }
    mv->ply->vt->stop(mv->ply);
    mv->ply->vt->destroy(mv->ply);
    movie_0728e4(idx);
    mv->ply = 0;
    mv->loop = 1;
    mv->f2c = 0;
}
void movie_07267c(int idx, int v)
{
    Movie *mv;

    mv = &B_8C6F3628[idx];
    if (mv->ply != 0) {
        mv->f104 = v;
    }
}
void movie_0726b4(int idx, int v)
{
    Movie *mv;

    mv = &B_8C6F3628[idx];
    if (mv->ply != 0) {
        mv->f3c = v;
    }
}
void movie_0726e8(int idx, int v)
{
    Movie *mv;

    mv = &B_8C6F3628[idx];
    if (mv->ply != 0) {
        mv->f38 = v;
    }
}
void mwPlySetVideoSw(MwPlyObj *ply, int on);

void movie_07271c(int idx, int on)
{
    Movie *mv;

    mv = &B_8C6F3628[idx];
    if (mv->ply != 0) {
        mwPlySetVideoSw(mv->ply, on);
    }
}
void mwPlySetDispPos(MwPlyObj *ply, float x, float y);
void mwPlySetDispSize(MwPlyObj *ply, float w, float h);
void mwPlySetDispZ(MwPlyObj *ply, float z);
void lib_8c0c6ab8(int adxf);

void func_8c07275c(int idx, int x, int y, int z, int w, int h)
{
    Movie *mv;

    mv = &B_8C6F3628[idx];
    if (mv->ply == 0) {
        return;
    }
    mwPlySetDispPos(mv->ply, x, y);
    mwPlySetDispSize(mv->ply, w, h);
    mwPlySetDispZ(mv->ply, -z);
}
void func_8c0727ec(int idx, int x, int y, int z, int w, int h)
{
    Movie *mv;

    mv = &B_8C6F3628[idx];
    if (mv->ply == 0) {
        return;
    }
    mwPlySetDispPos(mv->ply, x - w / 2, y - h / 2);
    mwPlySetDispSize(mv->ply, w, h);
    mwPlySetDispZ(mv->ply, -z);
}
int movie_state(int idx)
{
    Movie *mv;

    mv = &B_8C6F3628[idx];
    if (mv->ply == 0) {
        return -1;
    }
    return mv->ply->vt->get_stat(mv->ply);
}
void movie_0728e4(int idx)
{
    Movie *mv;

    mv = &B_8C6F3628[idx];
    if (mv->f48 != 0) {
        lib_8c0c6ab8(mv->f48);
        mv->f48 = 0;
    }
}
void mwExecMainServer(void);

/* movie_service + movie_072a86: byte-identical; movie_072a86 (0x8C072A86, 46 bytes) is a hidden
 * function (found by tools/split.py). */
int movie_service(void)
{
    int stat;
    Movie *mv;
    int i;

    for (i = 0; i < 2; i++) {
        mv = &B_8C6F3628[i];
        if ((g_pad_work.cur->pressed & 8) && i == 0) {
            movie_0725d2(i);
        }
        if (mv->ply != 0) {
            stat = mv->ply->vt->get_stat(mv->ply);
            switch (mv->f2c) {
            case 1:
                if (stat == 2) {
                    mv->f2c = 2;
                    mv->ply->vt->f2c(mv->ply, mv->f104);
                }
                break;
            case 2:
                if (mv->loop != 1) {
                    mv->f28++;
                }
                mv->ply->vt->f2c(mv->ply, mv->f104);
                if (stat == 3 || stat == 4) {
                    if (mv->f38 & 1) {
                        movie_0728e4(i);
                        mv->ply->vt->stop(mv->ply);
                        mv->ply->vt->destroy(mv->ply);
                        mv->ply = 0;
                    } else {
                        movie_0728e4(i);
                        mv->ply->vt->set_loop(mv->ply, 1);
                        mv->loop = 1;
                    }
                    mv->f2c = 0;
                }
                break;
            case 0:
                break;
            }
        }
    }
    mwExecMainServer();
    return 1;
}
void movie_072a86(void)
{
    int i;

    for (i = 1; i < 4; i++) {
        func_8c07245e(i);
    }
}
typedef struct MvCam {
    float px, py, pz;        /* 0x00 */
    float rx;                /* 0x0C */
    float ry;                /* 0x10 */
    float dist;              /* 0x14 */
    float fov;               /* 0x18 */
} MvCam;

extern MvCam D_8C08C514;
void movie_072c7c(void);

/* movie_072ab4 matches; movie_072ac0 (0x8C072AC0, 316 bytes) is NEAR:
 * the original starts with r3 instead of r2, dumps a literal pool after the first `bra`
 * (0x8C072B04) and reloads &g_pad for the first inner `if` of the 0x10000 block, where ours
 * reuses r2 -> 312 bytes instead of 316, so everything after it compiles 4 bytes early. */
void movie_072ab4(void)
{
    movie_072c7c();
}
void movie_072ac0(void)
{
    if (g_pad_work.cur->held & 0x40) {
        D_8C08C514.ry += 2.0f;
    }
    if (g_pad_work.cur->held & 0x80) {
        D_8C08C514.ry -= 2.0f;
    }
    if (D_8C08C514.ry >= 360.0f) {
        D_8C08C514.ry -= 360.0f;
    } else if (D_8C08C514.ry < 0.0f) {
        D_8C08C514.ry += 360.0f;
    }
    if (g_pad_work.cur->held & 0x10000) {
        if (g_pad_work.cur->held & 0x10) {
            D_8C08C514.dist -= 0.5f;
        }
        if (g_pad_work.cur->held & 0x20) {
            D_8C08C514.dist += 0.5f;
        }
        if (D_8C08C514.dist > 60.0f) {
            D_8C08C514.dist = 60.0f;
        } else if (D_8C08C514.dist < 15.0f) {
            D_8C08C514.dist = 15.0f;
        }
    } else {
        if (g_pad_work.cur->held & 0x10) {
            D_8C08C514.rx -= 2.0f;
        }
        if (g_pad_work.cur->held & 0x20) {
            D_8C08C514.rx += 2.0f;
        }
        if (D_8C08C514.rx > 60.0f) {
            D_8C08C514.rx = 60.0f;
        } else if (D_8C08C514.rx < -60.0f) {
            D_8C08C514.rx = -60.0f;
        }
    }
}
void movie_072bfc(float ry, float rx, float dist)
{
    MvCam *cam;

    cam = &D_8C08C514;
    cam->ry = ry;
    cam->rx = rx;
    cam->dist = dist;
}
void movie_072c3c(float x, float y, float z)
{
    MvCam *cam;

    cam = &D_8C08C514;
    cam->px = x;
    cam->py = y;
    cam->pz = z;
}
void movie_072c7c(void)
{
    movie_072bfc(0.0f, 0.0f, 30.0f);
    movie_072c3c(0.0f, 0.0f, 0.0f);
}
typedef struct MvPoint3 {
    float x, y, z;
} MvPoint3;

extern int movie_b_8C555CA0;
void njInitCamera(void *cam);
void njUnitMatrix(float *m);
void njRotateXYZ(float *m, int ax, int ay, int az);
void njCalcPoint(float *m, MvPoint3 *ps, MvPoint3 *pd);
void njTranslateCameraPosition(void *cam, float x, float y, float z);
void njPointCameraInterest(void *cam, float x, float y, float z);
void njSetCameraAngle(void *cam, int ang);
void njSetCamera(void *cam);

/* NEAR (layout only): instructions identical; the original dumps the last literal pool right
 * after this function, ours defers it to the first `bra` of movie_072db8. Cause not found. */
void movie_072ca0(void)
{
    MvCam *cam;
    MvPoint3 unused;
    float mtx[16];
    MvPoint3 v;
    MvPoint3 p;

    cam = &D_8C08C514;
    njInitCamera(&movie_b_8C555CA0);
    njUnitMatrix(mtx);
    njRotateXYZ(mtx, (int)(cam->rx * 65536.0f / 360.0f), (int)(cam->ry * 65536.0f / 360.0f), 0);
    v.x = v.y = 0.0f;
    v.z = cam->dist;
    njCalcPoint(mtx, &v, &p);
    njTranslateCameraPosition(&movie_b_8C555CA0, p.x, p.y, p.z);
    njPointCameraInterest(&movie_b_8C555CA0, cam->px, cam->py, cam->pz);
    njSetCameraAngle(&movie_b_8C555CA0, (int)(cam->fov * 65536.0f / 360.0f));
    njSetCamera(&movie_b_8C555CA0);
}
int movie_072db8(unsigned int *list)
{
    int n;
    int base;

    n = 0;
    base = (int)list;
    for (;; n++, list++) {
        if (*list > 0xFFFFFF) {
            if (*list != 0xFFFFFFFF) {
                break;
            }
        } else {
            *list += base;
        }
    }
    return n;
}
int movie_072e0e(unsigned int mask, int bit, int step)
{
    unsigned int i;

    if ((~(1 << bit) & mask) == 0) {
        return bit;
    }
    for (i = 1; i < 32; i++) {
        bit += step;
        if (bit > 31) {
            bit = 0;
        } else if (bit < 0) {
            bit = 31;
        }
        if ((1 << bit) & mask) {
            break;
        }
    }
    return bit;
}
/* out is a byte-colour struct (script_get_string's Rgba8): with named fields SHC re-reads the
 * low byte of col from the stack after each shift, as the original does; `unsigned char *out`
 * with out[3]..out[0] reuses the shifted register (was NEAR 6). */
typedef struct Rgba8 {
    unsigned char r, g, b, a;
} Rgba8;

void movie_072e7e(unsigned int col, Rgba8 *out)
{
    out->a = col;
    col >>= 8;
    out->b = col;
    col >>= 8;
    out->g = col;
    col >>= 8;
    out->r = col;
}
/* movie_072eb4 + movie_072f44: movie_072f44 (0x8C072F44, 92 bytes incl. pool) is a hidden
 * function (found by tools/split.py). */
void movie_072eb4(unsigned int col, float *r, float *g, float *b, float *a)
{
    *a = (float)(col >> 24 & 0xFF) / 255.0f;
    *r = (float)(col >> 16 & 0xFF) / 255.0f;
    *g = (float)(col >> 8 & 0xFF) / 255.0f;
    *b = (float)(col & 0xFF) / 255.0f;
}
void movie_072f44(unsigned char a, unsigned char r, unsigned char g, unsigned char b, unsigned int *out)
{
    *out = (a << 24 & 0xFF000000) | (r << 16 & 0xFF0000) | (g << 8 & 0xFF00) | (b & 0xFF);
}
void movie_072fa0(unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned int *out)
{
    *out = (a << 24 & 0xFF000000) | (r << 16 & 0xFF0000) | (g << 8 & 0xFF00) | (b & 0xFF);
}
