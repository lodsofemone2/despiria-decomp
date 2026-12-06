/* popup_text_create.c -- translation unit popup_text_create (field), 0x8C045F20-0x8C047CE0, 28 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */
/* link: all */

#include "types.h"
#include "globals.h"
#include "task.h"

/* popup text: a row of letter tasks that fly in along up to 4 keys (battle_popup_letter_update) */
typedef struct PopupDef {
    short wait;                 /* 0x00: per-letter delay of the last phase */
    short step;                 /* 0x02 */
    short code[4];              /* 0x04: per key: pos mode | time << 4 | scale << 8 | rot << 12 */
} PopupDef;                     /* 0x0C, D_8C08B124[] */

typedef struct PopupText {
    char *str;
    short def;
    short vertical;
} PopupText;

typedef struct PopupKey {
    int time;                   /* 0x00 */
    float f04;                  /* 0x04 */
    short x, y;                 /* 0x08 */
    float sx, sy;               /* 0x0C */
    int rot;                    /* 0x14 */
} PopupKey;                     /* 0x18 */

typedef struct PopupWork {
    int phase;                  /* 0x00 */
    short t;                    /* 0x04 */
    PopupKey key[4];            /* 0x08 */
} PopupWork;                    /* 0x68 */

typedef struct PopupColor {
    float a, r, g, b;
} PopupColor;

typedef struct PopupPos {
    short x, y;
} PopupPos;

typedef struct PopupObj {
    u8 pad00[0x64];
    char *str;                  /* 0x64 */
    int f68;                    /* 0x68 */
    int vertical;               /* 0x6C */
    PopupColor col;             /* 0x70 */
    short wait;                 /* 0x80 */
} PopupObj;

extern PopupDef D_8C08B124[];
extern int D_8C08B09C[];
extern int D_8C08B0BC[];
extern float D_8C08B0DC[];
extern float D_8C08B114[];
Task *task_create(int prio, int work_size, TaskFunc update, int d, int layer, int f, int g, int h);
void text_measure(char *s, int *len, int *width);
void random_popup_pos(int mode, PopupPos *pos);
void battle_popup_letter_update(Task *task);
int rand(void);

void popup_text_create(PopupText *text, int x, int y)
{
    Task *task;
    PopupObj *obj;
    PopupWork *work;
    PopupKey *key;
    int i;
    int j;
    int len;
    int width;
    int mode;
    char *str;
    PopupDef *def;
    int code;
    int dx;
    int dy;
    int vertical;
    PopupColor col;
    PopupPos pos;

    col.r = col.g = col.b = 1.0f;
    col.a = 0.0f;
    def = &D_8C08B124[text->def];
    str = text->str;
    text_measure(str, &len, &width);
    if (text->vertical == 0) {
        dx = 24;
        dy = 0;
        vertical = 0;
    } else {
        dx = 0;
        dy = 24;
        vertical = 1;
    }
    for (i = 0; i < len; i++) {
        task = task_create(3, 104, battle_popup_letter_update, 0, 6, 0, 3, 0);
        work = task->work;
        obj = task->obj;
        work->phase = 0;
        work->t = 0;
        for (j = 0; j < 4; j++) {
            code = def->code[j];
            key = &work->key[j];
            key->x = i * dx + x;
            key->y = i * dy + y;
            mode = -1;
            switch (code & 15) {
            case 0:
                break;
            case 1:
                key->x = x;
                key->y = y;
                break;
            case 2:
                key->x = key[-1].x;
                key->y = key[-1].y;
                break;
            case 3:
                key->y += 120;
                break;
            case 4:
                mode = 0;
                break;
            case 5:
                mode = 1;
                break;
            case 6:
                mode = 2;
                break;
            case 7:
                mode = 3;
                break;
            case 8:
                mode = 4;
                break;
            case 9:
                mode = 5;
                break;
            }
            if (mode >= 0) {
                pos.x = key->x;
                pos.y = key->y;
                random_popup_pos(mode, &pos);
                key->x = pos.x;
                key->y = pos.y;
            }
            key->time = D_8C08B09C[(code >> 4) & 15];
            if (j == 2) {
                key->time += def->step * i;
            }
            key->sx = D_8C08B0DC[((code >> 8) & 15) * 2];
            key->sy = D_8C08B0DC[((code >> 8) & 15) * 2 + 1];
            if (D_8C08B0BC[(code >> 12) & 15] == -1) {
                key->rot = rand() % 359;
            } else {
                key->rot = D_8C08B0BC[(code >> 12) & 15];
            }
            key->f04 = D_8C08B114[j];
        }
        task->pos.z = -15.0f - i * 0.01f;
        if (str[0] == -1) {
            switch (str[1]) {
            case 22:
                col.r = col.g = col.b = 1.0f;
                str += 2;
                break;
            case 2:
                col.r = str[2] * 1.0f / 15.0f;
                col.g = str[3] * 1.0f / 15.0f;
                col.b = str[4] * 1.0f / 15.0f;
                str += 6;
                break;
            }
        }
        obj->str = str;
        obj->col = col;
        obj->f68 = 0;
        obj->vertical = vertical;
        obj->wait = def->wait * i;
        str += 2;
    }
}

/* ---- field effects (formerly popup_text_set_def.c) ---- */

float njCos(int ang);
float njSin(int ang);
Task *task_create(int prio, int work_size, TaskFunc update, int d, int layer, int f, int g, int h);
void task_kill(Task *task);
int rand(void);
int abs(int n);
void sprite_anim_update2(Task *task);

typedef struct FieldSprite {
    u8 pad00[0x40];
    f32 r;                      /* 0x40 */
    f32 g;                      /* 0x44 */
    f32 b;                      /* 0x48 */
    f32 alpha;                  /* 0x4C */
    u8 pad50[0x5C - 0x50];
    s32 visible;                /* 0x5C */
    s32 f_60;                   /* 0x60 */
    u8 pad64[0xA0 - 0x64];
    f32 f_A0;                   /* 0xA0 */
} FieldSprite;

typedef struct BounceWork {
    u8 pad00[0x80];
    f32 v[10];                  /* 0x80 */
    u8 padA8[0xCC - 0xA8];
    s32 step;                   /* 0xCC */
} BounceWork;

extern float D_8C08B1F0;

typedef struct SprQuad {
    float x0, y0, x1, y1;
    float u0, v0, u1, v1;
} SprQuad;

void draw_sprite_uv(SprQuad *q, int tex, float z, int attr, int c0, int c1, int c2, int c3);

extern int B_8C2EDF58;          /* fog colours (ARGB) */
extern int B_8C2EDF5C;
extern int B_8C2EDF60;
extern int D_8C08B1F4;          /* frames per scroll step */
extern float D_8C08B1F8;        /* fade-in step */

int se_play(int id);
void se_set_pitch(int handle, int a, int b);
void task_set_obj_color_f(Task *task, float a, float r, float g, float b);
int movie_is_playing(int id);
void movie_set_no_skip(int id, int a);
void movie_skip(int id);

/* 0x24-byte object record: table field_d_8C08A3CC[], also the head of the light work */
typedef struct FieldObj {
    s32 type;                   /* 0x00 */
    f32 r, g, b;                /* 0x04 (0.9f each) */
    f32 x, y, z;                /* 0x10 */
    f32 f_1C;                   /* 0x1C */
    f32 f_20;                   /* 0x20 */
} FieldObj;

typedef struct LightWork {
    FieldObj obj;               /* 0x00 */
    u8 pad24[0x80 - 0x24];
    f32 prm[4];                 /* 0x80 slot, radius, speed, angle */
    u8 pad90[0xC0 - 0x90];
    f32 f_C0;                   /* 0xC0 */
    f32 f_C4;                   /* 0xC4 */
    f32 f_C8;                   /* 0xC8 */
    s32 step;                   /* 0xCC */
} LightWork;

extern FieldObj field_d_8C08A3CC[];

typedef struct LabelBox {
    s16 f_0;
    s16 f_2;
    s16 f_4;
    s16 f_6;
    s16 f_8;
    s16 f_A;
} LabelBox;

extern LabelBox D_8C08B184;

/* NEAR 10 as a file head (r2/r3 swapped in the first stores); MATCH after popup_text_create.
 * Writes f_0 twice (b overwrites a): as in the original. */
void popup_text_set_def(int a, int b, int c, int d, int e, int f)
{
    LabelBox *p;

    p = &D_8C08B184;
    p->f_0 = a;
    p->f_0 = b;
    p->f_4 = c;
    p->f_6 = d;
    p->f_8 = e;
    p->f_A = f;
}
void field_fx_orbit_light_update(Task *task)
{
    LightWork *w;
    FieldObj *o;
    float radius;
    int slot;
    int ang;

    w = task->work;
    o = (FieldObj *)w;
    switch (w->step) {
    case 0:
        o->type = 3;
        o->r = o->g = o->b = 0.9f;
        o->f_1C = 15.0f;
        o->f_20 = 60.0f;
        w->prm[0] = 2.0f;
        w->prm[1] = 20.0f;
        w->prm[2] = 3.0f;
        w->prm[3] = 0.0f;
        w->step = 1;
    case 1:
        slot = w->prm[0];
        w->prm[3] += w->prm[2];
        ang = (int)w->prm[3] & 0xFFFF;
        w->prm[3] = ang;
        ang = ang * 65536.0f / 360.0f;
        radius = w->prm[1];
        field_d_8C08A3CC[slot] = *o;
        field_d_8C08A3CC[slot].x = task->pos.x + njCos(ang) * radius;
        field_d_8C08A3CC[slot].y = task->pos.y + njSin(ang) * radius;
        field_d_8C08A3CC[slot].z = -5.0f;
        break;
    }
}
void field_fx_orbit_light_create(void)
{
    task_create(2, sizeof(LightWork), field_fx_orbit_light_update, 0, 9, 0, 3, 0);
}
void field_fx_flash_light_update(Task *task)
{
    LightWork *w;
    FieldObj *o;
    float rate;
    int slot;

    w = task->work;
    o = (FieldObj *)w;
    switch (w->step) {
    case 0:
        o->type = 3;
        o->r = o->g = o->b = 0.8f;
        w->prm[0] = 3.0f;
        w->prm[1] = 1.0f / 30.0f;
        w->prm[2] = 15.0f;
        w->f_C0 = w->f_C4 = w->f_C8 = 0.0f;
        w->prm[3] = 1.0f;
        w->step = 1;
    case 1:
        slot = w->prm[0];
        rate = w->prm[1];
        o->x = task->pos.x;
        o->y = task->pos.y;
        o->z = task->pos.z;
        o->f_1C = w->prm[2] * w->prm[3];
        o->f_20 = o->f_1C * 1.5f;
        field_d_8C08A3CC[slot] = *o;
        w->prm[3] -= w->prm[1];
        if (w->prm[3] <= 0.0f) {
            field_d_8C08A3CC[slot].type = 0;
            task_kill(task);
        }
        break;
    }
}
void field_fx_flash_light_create(void)
{
    task_create(2, sizeof(LightWork), field_fx_flash_light_update, 0, 9, 0, 3, 0);
    return;
}
void field_fx_bounce_sprite_update(Task *task)
{
    BounceWork *w;
    float ang;
    float len;
    int unused1;
    int unused2;

    w = task->work;
    switch (w->step) {
    case 0:
        if (w->v[7]-- > 0.0f) {
            break;
        }
        ang = w->v[0];
        len = w->v[1];
        w->v[0] = D_8C08B1F0;
        w->v[1] = len * njCos(ang);
        w->v[2] = w->v[0] + w->v[1] / 2.0f;
        w->v[3] = 0.7f;
        w->v[4] = task->pos.y;
        w->v[5] = len * njSin(ang);
        w->v[6] = 0.0f;
        w->step = 1;
    case 1:
        w->v[2] -= w->v[0];
        task->pos.y += w->v[2];
        task->pos.x += w->v[5];
        if (task->pos.y > w->v[4]) {
            task->pos.y = w->v[4];
            w->v[1] = -(w->v[2] * w->v[3]);
            w->v[2] = w->v[1] + w->v[0] / 2.0f;
            w->v[6]++;
            if (abs(w->v[1]) <= 0.5f || w->v[6] > 10.0f) {
                w->step = 2;
            }
        }
        break;
    case 2:
        if (((FieldSprite *)task->obj)->alpha < 0.05f) {
            ((FieldSprite *)task->obj)->visible = 0;
            task_kill(task);
        } else {
            ((FieldSprite *)task->obj)->alpha *= 0.95f;
        }
        break;
    }
    sprite_anim_update2(task);
}
Task *field_fx_bounce_trail_spawn(int arg)
{
    Task *t;
    int i;
    BounceWork *w;
    float ang;
    float len;
    float alpha;
    int spread;

    alpha = 1.0f;
    spread = 10;
    ang = (int)((rand() % (spread + spread) - spread + 180) * 65536.0f / 360.0f);
    len = 50.0f - rand() % 20;
    for (i = 0; i < 6; i++) {
        t = task_create(2, sizeof(BounceWork), field_fx_bounce_sprite_update, 0, 1, arg, 3, 0);
        t->pos.x = 320.0f;
        t->pos.y = 400.0f;
        t->pos.z = 0.0f;
        ((FieldSprite *)t->obj)->visible = 1;
        ((FieldSprite *)t->obj)->alpha = alpha;
        w = t->work;
        w->v[0] = ang;
        w->v[1] = len;
        alpha -= 2.0f / 15.0f;
        w->v[7] = i;
        ((FieldSprite *)t->obj)->f_60 = 2;
    }
    return t;
}
void field_fx_zoom_sprite_update(Task *task)
{
    BounceWork *w;
    int unused;
    float scale;

    w = task->work;
    if (w->v[6] > 0.0f) {
        w->v[6]--;
        return;
    }
    switch (w->step) {
    case 0:
        ((FieldSprite *)task->obj)->alpha *= 1.08f;
        if (((FieldSprite *)task->obj)->alpha > 1.0f) {
            ((FieldSprite *)task->obj)->alpha = 1.0f;
            w->step = 1;
        }
        task->pos.x = w->v[0] + (w->v[3] - w->v[0]) * ((FieldSprite *)task->obj)->alpha;
        task->pos.y = w->v[1] + (w->v[4] - w->v[1]) * ((FieldSprite *)task->obj)->alpha;
        task->pos.z = w->v[2] + (w->v[5] - w->v[2]) * ((FieldSprite *)task->obj)->alpha;
        scale = 1.0f + (task->pos.z + 50.0f) / 50.0f * 0.8f;
        scale /= 2.0f;
        ((FieldSprite *)task->obj)->r = scale;
        ((FieldSprite *)task->obj)->g = scale;
        ((FieldSprite *)task->obj)->b = scale;
        break;
    case 1:
        w->v[5] = 15.0f;
        w->step = 2;
        break;
    case 2:
        if (w->v[5]-- <= 0.0f) {
            ((FieldSprite *)task->obj)->visible = 0;
            task_kill(task);
        }
        break;
    }
}
Task *field_fx_converge_spawn(int arg)
{
    Task *t;
    int i;
    int j;
    BounceWork *w;
    int x;
    int y;
    int z;

    for (i = 0; i < 2; i++) {
        x = rand() % 400 + 120;
        y = rand() % 300 + 90;
        z = rand() % 100 - 100;
        for (j = 0; j < 3; j++) {
            t = task_create(2, sizeof(BounceWork), field_fx_zoom_sprite_update, 0, 1, arg, 3, 0);
            t->pos.x = x;
            t->pos.y = y;
            t->pos.z = 0.0f;
            ((FieldSprite *)t->obj)->visible = 1;
            ((FieldSprite *)t->obj)->alpha = 0.01f;
            w = t->work;
            w->v[0] = x;
            w->v[1] = y;
            w->v[2] = z;
            w->v[3] = 320.0f;
            w->v[4] = 240.0f;
            w->v[5] = -50.0f;
            w->v[6] = j;
            ((FieldSprite *)t->obj)->f_60 = 2;
        }
    }
    return t;
}
void field_fx_fog_scroll_update(Task *task)
{
    BounceWork *w;
    SprQuad q;
    float u0;
    float v0;
    float u1;
    float v1;
    float vm;
    float d;
    int i;

    w = task->work;
    switch (w->step) {
    case 0:
        B_8C2EDF58 = 0x00FFFFFF;
        B_8C2EDF5C = 0x60FFFFFF;
        B_8C2EDF60 = 0xA0FFFFFF;
        w->v[0] = 0.0f;
        w->v[1] = 0.0f;
        w->v[2] = 1.0f;
        w->v[3] = 1.0f;
        w->v[4] = 0.01f + (rand() % 6 + 2) * 0.001f;
        w->v[5] = -0.002f + rand() % 4 * 0.001f;
        w->step = 1;
    case 1:
        d = w->v[4];
        w->v[1] += d;
        w->v[3] += d;
        d = w->v[5];
        w->v[0] += d;
        w->v[2] += d;
        for (i = 0; i < 2; i++) {
            if (w->v[i] > 32.0f) {
                w->v[i] -= 32.0f;
                w->v[(int)(i + 2)] -= 32.0f;
            } else if (w->v[i] < -32.0f) {
                w->v[i] += 32.0f;
                w->v[(int)(i + 2)] += 32.0f;
            }
        }
        break;
    }
    u0 = w->v[0];
    v0 = w->v[1];
    u1 = w->v[2];
    v1 = w->v[3];
    vm = v0 + (v1 - v0) * 0.4f;
    q.x0 = task->pos.x;
    q.y0 = task->pos.y;
    q.x1 = task->pos.x + 200.0f;
    q.y1 = task->pos.y + 100.0f;
    q.u0 = u0;
    q.v0 = v0;
    q.u1 = u1;
    q.v1 = vm;
    draw_sprite_uv(&q, task->user_int, task->pos.z, 1, B_8C2EDF58, B_8C2EDF5C, B_8C2EDF58, B_8C2EDF5C);
    q.x0 = task->pos.x;
    q.y0 = task->pos.y + 100.0f;
    q.x1 = task->pos.x + 200.0f;
    q.y1 = task->pos.y + 200.0f;
    q.u0 = u0;
    q.v0 = vm;
    q.u1 = u1;
    q.v1 = v1;
    draw_sprite_uv(&q, task->user_int, task->pos.z, 1, B_8C2EDF5C, B_8C2EDF60, B_8C2EDF5C, B_8C2EDF60);
}
Task *field_fx_fog_scroll_create(int tex)
{
    Task *t;
    int unused;

    t = task_create(2, sizeof(BounceWork), field_fx_fog_scroll_update, 0, 9, 0, 3, 0);
    t->user_int = tex;
    t->pos.x = 320.0f;
    t->pos.y = 240.0f;
    t->pos.z = 0.0f;
    t->scale.x = 3.0f;
    t->scale.y = 3.0f;
    t->scale.z = 3.0f;
    ((FieldSprite *)t->obj)->visible = 1;
    return t;
}
void field_fx_sweep_quad_update(Task *task)
{
    BounceWork *w = task->work;
    SprQuad q;
    int color;
    int unused[7];
    int colors[3] = { 0xFFFFFFFF, 0x80FFFFFF, 0x40FFFFFF };

    switch (w->step) {
    case 0:
        task->pos.x = -460.8f - task->user_int * 56;
        task->pos.y = 19.200012f;
        task->pos.z = -task->user_int - 5;
        w->step = 1;
    case 1:
        task->pos.x += 640 / D_8C08B1F4;
        if (task->pos.x >= 640.0f) {
            task_kill(task);
        }
        break;
    }
    q.x0 = task->pos.x;
    q.y0 = task->pos.y;
    q.x1 = task->pos.x + 460.8f;
    q.y1 = task->pos.y + 460.8f;
    q.u0 = 0.75f;
    q.v0 = 0.25f;
    q.u1 = 1.0f;
    q.v1 = 0.5f;
    color = colors[task->user_int];
    draw_sprite_uv(&q, 30, task->pos.z, 1, color, color, color, color);
}
void field_fx_sweep_quads_spawn(void)
{
    Task *t;

    t = task_create(2, sizeof(BounceWork), field_fx_sweep_quad_update, 0, 9, 0, 3, 0);
    t->user_int = 0;
    t = task_create(2, sizeof(BounceWork), field_fx_sweep_quad_update, 0, 9, 0, 3, 0);
    t->user_int = 1;
    t = task_create(2, sizeof(BounceWork), field_fx_sweep_quad_update, 0, 9, 0, 3, 0);
    t->user_int = 2;
}
void field_fx_zoom_in_sprite_update(Task *task)
{
    float s;
    float k;
    int unused1;
    int unused2;

    s = 1.7f;
    k = 0.4f;
    switch (task->user_int) {
    case 0:
        task->pos.x = 102.0f;
        task->pos.y = 44.0f;
        task->pos.z = -140.0f;
        ((FieldSprite *)task->obj)->alpha = 0.0f;
        ((FieldSprite *)task->obj)->visible = 1;
        task->user_int = 1;
    case 1:
        ((FieldSprite *)task->obj)->alpha += D_8C08B1F8;
        if (((FieldSprite *)task->obj)->alpha >= 1.0f) {
            ((FieldSprite *)task->obj)->alpha = 1.0f;
            task_kill(task);
        }
        s *= k - k * ((FieldSprite *)task->obj)->alpha + 1.0f;
        task->pos.x = 320.0f - s * 128.0f;
        task->pos.y = 480.0f - s * 256.0f;
        task->scale.x = s;
        task->scale.y = s;
        task->scale.z = 1.0f;
    }
}
void field_fx_zoom_in_spr20(void)
{
    Task *t;

    t = task_create(0, 0, field_fx_zoom_in_sprite_update, 0, 1, 20, 3, 0);
    t->user_int = 0;
}
void field_sprite_kill_timer(Task *task)
{
    if (task->user_int <= 0) {
        task_kill(task);
        ((FieldSprite *)task->obj)->visible = 0;
    } else {
        task->user_int--;
    }
}
/* colour fade: v[0..3] target a,r,g,b, v[4..7] start, v[8] step, v[9] t */
void field_fx_color_fade_start(Task *task, int frames, u32 color)
{
    BounceWork *w;

    w = task->work;
    w->v[0] = (color >> 24 & 0xFF) / 255.0f;
    w->v[1] = (color >> 16 & 0xFF) / 255.0f;
    w->v[2] = (color >> 8 & 0xFF) / 255.0f;
    w->v[3] = (color & 0xFF) / 255.0f;
    w->v[4] = ((FieldSprite *)task->obj)->alpha;
    w->v[5] = ((FieldSprite *)task->obj)->r;
    w->v[6] = ((FieldSprite *)task->obj)->g;
    w->v[7] = ((FieldSprite *)task->obj)->b;
    if (frames == 0) {
        frames = 1;
    }
    w->v[8] = 1.0f / frames;
    w->v[9] = 0.0f;
}
void field_fx_color_fade_update(Task *task)
{
    BounceWork *w;
    float t;

    w = task->work;
    if (w->v[8]) {
        w->v[9] += w->v[8];
        if (w->v[9] >= 1.0f) {
            w->v[9] = 1.0f;
            w->v[8] = 0.0f;
        }
        t = w->v[9];
        ((FieldSprite *)task->obj)->alpha = w->v[4] + (w->v[0] - w->v[4]) * t;
        ((FieldSprite *)task->obj)->r = w->v[5] + (w->v[1] - w->v[5]) * t;
        ((FieldSprite *)task->obj)->g = w->v[6] + (w->v[2] - w->v[6]) * t;
        ((FieldSprite *)task->obj)->b = w->v[7] + (w->v[3] - w->v[7]) * t;
    }
}
void field_sprite_show_timer(Task *task)
{
    if (task->user_int == 0) {
        ((FieldSprite *)task->obj)->visible = 1;
    } else {
        task->user_int--;
    }
}
void field_fx_glyph_reveal_update(Task *task)
{
    if (task->user_int == 0) {
        ((FieldSprite *)task->obj)->visible = 1;
        se_set_pitch(se_play(22), 0x200, 0);
        task->update = NULL;
    } else {
        task->user_int--;
    }
}
void field_fx_glyph_fade_out_update(Task *task)
{
    if (task->user_int <= 0) {
        task_kill(task);
        ((FieldSprite *)task->obj)->visible = 0;
    } else {
        task->user_int--;
        ((FieldSprite *)task->obj)->alpha -= task->f_03C;
        if (((FieldSprite *)task->obj)->alpha < 0.0f) {
            ((FieldSprite *)task->obj)->alpha = 0.0f;
        }
    }
}
/* fade in / hold / fade out: v[0] in frames, v[1] hold, v[2] out, v[3] counter, v[4] skippable */
void field_fx_splash_fade_update(Task *task)
{
    BounceWork *w;
    float f;
    int unused;

    w = task->work;
    switch (w->step) {
    case 0:
        w->v[3]++;
        if (w->v[3] > w->v[0]) {
            w->v[3] = w->v[0];
        }
        f = w->v[3] / w->v[0];
        if (w->v[3] >= w->v[0]) {
            w->v[3] = 0.0f;
            w->step = 1;
        }
        break;
    case 1:
        f = 1.0f;
        w->v[3]++;
        if (w->v[3] >= w->v[1] || (w->v[4] == 1.0f && (g_pad_work.cur->pressed & 0x60E))) {
            w->v[3] = w->v[2];
            w->step = 2;
        }
        break;
    case 2:
        w->v[3]--;
        if (w->v[3] < 0.0f) {
            w->v[3] = 0.0f;
        }
        f = w->v[3] / w->v[2];
        if (w->v[3] <= 0.0f) {
            w->step = 999;
            ((FieldSprite *)task->obj)->visible = 0;
        }
        break;
    default:
        f = 0.0f;
    }
    task_set_obj_color_f(task, 1.0f, f, f, f);
}
void field_fx_splash_fade_start(Task *task, int in, int hold, int out)
{
    BounceWork *w;

    w = task->work;
    w->v[0] = in;
    w->v[1] = hold;
    w->v[2] = out;
    w->v[3] = 0.0f;
    w->v[4] = 1.0f;
    w->step = 0;
    ((FieldSprite *)task->obj)->visible = 1;
    task_set_obj_color_f(task, 1.0f, 0.0f, 0.0f, 0.0f);
    task->update = field_fx_splash_fade_update;
}
void field_fx_splash_fade_noskip(Task *task, int in, int hold, int out)
{
    BounceWork *w;

    w = task->work;
    field_fx_splash_fade_start(task, in, hold, out);
    w->v[4] = 0.0f;
}
void field_fx_movie_wait_update(Task *task)
{
    BounceWork *w;
    int unused1;
    int unused2;
    int id;

    w = task->work;
    id = w->v[0];
    switch (w->step) {
    case 0:
        if (movie_is_playing(id) == 2) {
            if (g_pad_work.cur->pressed & 0x60E) {
                w->step = 1;
            }
        } else if (movie_is_playing(id) == 0) {
            w->step = 2;
        }
        break;
    case 1:
        movie_set_no_skip(id, 0);
        movie_skip(id);
        w->step = 2;
        break;
    case 2:
        task->user_int = 1;
        break;
    }
}
void field_fx_movie_wait_start(Task *task, int id, int b)
{
    BounceWork *w;

    w = task->work;
    w->v[0] = id;
    w->v[2] = b;
    w->v[3] = 0.0f;
    w->step = 0;
    task->user_int = 0;
    task->update = field_fx_movie_wait_update;
}
void field_debug_wave_amp(Task *task)
{
    float d;
    FieldSprite *o;

    o = task->obj;
    d = 0.0f;
    if (g_pad_work.cur->held & 0x10) {
        d = 10.0f;
    }
    if (g_pad_work.cur->held & 0x20) {
        d = -10.0f;
    }
    if (g_pad_work.cur->held & 0x10000) {
        d *= 10.0f;
    }
    o->f_A0 += d;
}
