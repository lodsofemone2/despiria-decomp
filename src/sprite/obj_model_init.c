/* obj_model_init.c -- translation unit obj_model_init (sprite), 0x8C0182D0-0x8C019210, 21 functions.
 * The model file: model slots, model tasks, transforms. Split from text_draw_string (map pass 3).
 * Workflow: docs/WORKFLOW.md. */
/* link: all */

#include "types.h"
#include <ninja.h>
#include <shinobi.h>
#include "task.h"

typedef Vec3f Vec3;

extern NJS_TEXLIST sprite_d_8C0810A4;

Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);
/* a model slot, model_d_8C0898FC[15] */
typedef struct ModelSlot {
    char pad00[0x60];
    void *bufs[11];          /* 0x60: the loaded files */
    NJS_CNK_OBJECT *object;  /* 0x8C */
    NJS_TEXLIST *texlist;    /* 0x90 */
    NJS_MOTION *motions[7];  /* 0x94 */
    NJS_MOTION *shape;       /* 0xB0 */
    int loaded;              /* 0xB4 */
} ModelSlot;

/* a model object (t->obj of the model tasks) */
typedef struct ModelObj {
    NJS_MATRIX m;            /* 0x00 */
    float r, g, b, a;        /* 0x40 */
    char pad50[0x04];
    int slot;                /* 0x54 */
    char pad58[0x04];
    int visible;             /* 0x5C */
    char pad60[0x04];
    float frame;             /* 0x64 */
    float speed;             /* 0x68 */
    int mot;                 /* 0x6C */
    int mot2;                /* 0x70: motion blended from */
    float blend;             /* 0x74 */
    int f78;                 /* 0x78 */
    Vec3 amb;                /* 0x7C: ambient light colour */
} ModelObj;

extern ModelSlot model_d_8C0898FC[];

void movie_cam_apply(void);
void battle_lights_setup(Vec3 *amb);

int obj_model_init(ModelObj *o, int slot)
{
    ModelSlot *m;

    if (slot < 0 || slot >= 15) {
        return 0;
    }
    m = &model_d_8C0898FC[slot];
    o->mot2 = o->mot = 0;
    o->frame = 0.0f;
    o->speed = 1.0f;
    o->blend = 0.0f;
    o->amb.x = o->amb.y = o->amb.z = 0.2f;
}

int model_draw(ModelObj *o)
{
    ModelSlot *m;
    int slot;
    NJS_CNK_OBJECT *obj;
    NJS_ARGB col;
    NJS_MOTION *mot;
    NJS_MOTION_LINK link;

    slot = o->slot;
    movie_cam_apply();
    battle_lights_setup(&o->amb);
    njControl3D(0x820);
    njSetConstantAttr(-1, 0x800);
    col.r = o->r;
    col.g = o->g;
    col.b = o->b;
    col.a = o->a + -1.0f;
    njSetConstantMaterial(&col);
    if (slot < 0 || slot >= 15) {
        return 0;
    }
    m = &model_d_8C0898FC[slot];
    if (m->loaded != 1) {
        return 0;
    }
    njPushMatrix(0);
    if (m->texlist != 0) {
        njSetTexture(m->texlist);
    } else {
        njSetTexture(&sprite_d_8C0810A4);
    }
    njMultiMatrix(0, &o->m);
    obj = m->object;
    if (m->shape == 0) {
        if (m->motions[0] == 0) {
            njCnkDrawObject(obj);
            njCnkEasyMultiDrawObject(obj);
        } else {
            mot = m->motions[o->mot];
            if (o->blend) {
                link.motion[0] = m->motions[o->mot2];
                link.motion[1] = mot;
                link.frame[0] = 0.0f;
                link.frame[1] = o->frame;
                njCnkEasyMultiDrawMotionLink(obj, &link, o->blend);
            } else {
                njCnkEasyMultiDrawMotion(obj, mot, o->frame);
            }
        }
    } else {
        mot = m->motions[o->mot];
        njCnkDrawShapeMotion(obj, mot, m->shape, o->frame);
    }
    njPopMatrix(1);
    col.r = col.g = col.b = col.a = 1.0f;
    njSetConstantMaterial(&col);
}
void model_slot_free(int slot)
{
    ModelSlot *m;
    int i;
    void *p;

    if (slot < 0 || slot >= 15) {
        return;
    }
    m = &model_d_8C0898FC[slot];
    if (m->loaded == 0) {
        return;
    }
    if ((p = m->object) != 0) {
        sys_free(p);
        m->object = 0;
    }
    if ((p = m->texlist) != 0) {
        sys_free(p);
    }
    for (i = 0; i < 7; i++) {
        if ((p = m->motions[i]) != 0) {
            sys_free(p);
        }
        m->motions[i] = 0;
    }
    if ((p = m->shape) != 0) {
        sys_free(p);
        m->shape = 0;
    }
    if (m->texlist != 0) {
        texlist_release(m->texlist);
        m->texlist = 0;
    }
    m->loaded = 0;
}

void model_slots_free_all(void)
{
    int i;

    for (i = 0; i < 15; i++) {
        model_slot_free(i);
    }
}

int model_slot_load_afs(int afs, int entry, int slot);

int model_slot_load0(int entry, int slot)
{
    int r;

    r = model_slot_load_afs(0, entry, slot);
    return r;
}

/* the model, texture and motion files of a slot: AFS entries entry*3 .. entry*3+2 */
int model_slot_load_afs(int afs, int entry, int slot)
{
    ModelSlot *m;
    int unused0;
    int unused1;
    float f;
    int req;
    int ok;
    int unused2;
    int unused3;

    f = 15.0f;
    ok = 0;
    if (slot < 0 || slot >= 15) {
        return 0;
    }
    m = &model_d_8C0898FC[slot];
    model_slot_free(slot);
    ok |= req = file_load_afs(afs, entry * 3, 0, 0, 3);
    file_load_set_slot(req, slot, 0);
    ok |= req = file_load_afs(afs, entry * 3 + 2, _nj_texture_buffer_st, 0, 4);
    file_load_set_slot(req, slot, 0);
    ok |= req = file_load_afs(afs, entry * 3 + 1, 0, 0, 2);
    file_load_set_slot(req, slot, 0);
    return ok;
}
/* the model, texture and motion files of a slot by name (0 = none) */
int model_slot_load_names(int afs, char * mdl, char * tex, char * mot, int slot)
{
    ModelSlot *m;
    int unused0;
    int unused1;
    float f;
    int req;
    int ok;

    f = 15.0f;
    ok = 0;
    if (slot < 0 || slot >= 15) {
        return 0;
    }
    m = &model_d_8C0898FC[slot];
    model_slot_free(slot);
    if (mdl != 0) {
        ok |= req = file_load_name(afs, mdl, 0, 0, 3);
        file_load_set_slot(req, slot, 0);
    }
    if (tex != 0) {
        ok |= req = file_load_name(afs, tex, _nj_texture_buffer_st, 0, 4);
        file_load_set_slot(req, slot, 0);
    }
    if (mot != 0) {
        ok |= req = file_load_name(afs, mot, 0, 0, 2);
        file_load_set_slot(req, slot, 0);
    }
    return ok;
}

/* the same by AFS entry (< 0 = none) */
int model_slot_load_parts(int afs, int mdl, int tex, int mot, int slot)
{
    ModelSlot *m;
    int unused0;
    int unused1;
    float f;
    int req;
    int ok;

    f = 15.0f;
    ok = 0;
    if (slot < 0 || slot >= 15) {
        return 0;
    }
    m = &model_d_8C0898FC[slot];
    model_slot_free(slot);
    if (mdl >= 0) {
        ok |= req = file_load_afs(afs, mdl, 0, 0, 3);
        file_load_set_slot(req, slot, 0);
    }
    if (tex >= 0) {
        ok |= req = file_load_afs(afs, tex, _nj_texture_buffer_st, 0, 4);
        file_load_set_slot(req, slot, 0);
    }
    if (mot >= 0) {
        ok |= req = file_load_afs(afs, mot, 0, 0, 2);
        file_load_set_slot(req, slot, 0);
    }
    return ok;
}
void *mem_alloc(int size, char *name);
/* "test" */
extern char D_8C078A64[];

/* reads a Ninja binary file into slot buffer idx and binds its chunks */
int model_slot_read_nj(ModelSlot *m, char *fname, int idx)
{
    GDFS fd;
    Sint32 sectors;
    Uint32 type;
    Uint32 ptr;
    void *data;
    int unused0;
    int unused1;

    ptr = 0;
    fd = gdFsOpen(fname, 0);
    gdFsGetFileSctSize(fd, &sectors);
    m->bufs[idx] = mem_alloc(sectors * 2048 + 8, D_8C078A64);
    if (m->bufs[idx] == 0) {
        for (;;) {
        }
    }
    gdFsRead(fd, sectors, m->bufs[idx]);
    gdFsClose(fd);
    for (;;) {
        data = njReadBinary(m->bufs[idx], &ptr, &type);
        switch (type) {
        case 0x4E4A494E: /* NJIN */
            break;
        case 0x4E4A434D: /* NJCM */
            m->object = data;
            break;
        case 0x4E4A544C: /* NJTL */
            m->texlist = data;
            njLoadTexture(m->texlist);
            break;
        case 0x4E4A4C49: /* NJLI */
            break;
        case 0x4E4A4341: /* NJCA */
            break;
        case 0x4E4D444D: /* NMDM */
            m->motions[idx - 1] = data;
            break;
        case 0x4E4C494D: /* NLIM */
            break;
        case 0x4E43414D: /* NCAM */
            break;
        case 0x4E53534D: /* NSSM */
            m->shape = data;
            break;
        default:
            goto end;
        }
    }
end:
    return 1;
}

int model_slot_motion(int slot, int n)
{
    ModelSlot *m;

    if (slot < 0 || slot >= 15) {
        return 0;
    }
    m = &model_d_8C0898FC[slot];
    if (m->motions[n] != 0) {
        return m->motions[n]->nbFrame;
    }
    return 0;
}

void model_set_motion(ModelObj *o, int mot)
{
    if (o->mot == 3 && mot == 1) {
        return;
    }
    o->mot2 = mot;
    o->blend = 1.0f;
}

void model_set_pos(ModelObj *o, float x, float y, float z)
{
    o->amb.x = x;
    o->amb.y = y;
    o->amb.z = z;
}
/* the loader task of a model slot */
typedef struct LoadTask {
    char pad00[0x34];
    Sint8 *buf;              /* 0x34: the file read by the task */
    char pad38[0x18];
    int slot;                /* 0x50 */
} LoadTask;

void model_bind_textures(LoadTask *t)
{
    Uint32 type;
    Sint8 *buf;
    ModelSlot *m;
    Uint32 ptr;
    int i;

    ptr = 0;
    m = &model_d_8C0898FC[t->slot];
    buf = t->buf;
    for (i = 0; i < 7; i++) {
        m->motions[i] = njReadBinary(buf, &ptr, &type);
    }
    sys_free(t->buf);
}

void model_bind_textures2(LoadTask *t)
{
    Uint32 type;
    Sint8 *buf;
    void *data;
    ModelSlot *m;
    Uint32 ptr;
    int unused;

    ptr = 0;
    m = &model_d_8C0898FC[t->slot];
    buf = t->buf;
    for (;;) {
        data = njReadBinary(buf, &ptr, &type);
        switch (type) {
        case 0x4E4A544C: /* NJTL */
            m->texlist = data;
            break;
        case 0x4E4A434D: /* NJCM */
            m->object = data;
            break;
        default:
            sys_free(t->buf);
            m->loaded = 1;
            return;
        }
    }
}

NJS_TEXLIST *model_slot_data(int slot)
{
    return model_d_8C0898FC[slot].texlist;
}

void model_slots_init(void)
{
    int i;

    for (i = 0; i < 15; i++) {
        model_d_8C0898FC[i].loaded = 0;
    }
}
void model_set_transform(NJS_MATRIX *m, Vec3 scale, Vec3 rot, Vec3 pos);

void model_task_update(Task *t)
{
    int mot;
    ModelObj *o;
    int idle;

    o = t->obj;
    mot = o->mot;
    if (o->f78 <= 20) {
        idle = 5;
    } else {
        idle = 0;
    }
    if (o->blend == 0.0f && (mot == 0 || mot == 5)) {
        if (mot != idle) {
            model_set_motion(o, idle);
        }
    }
    if (((ModelObj *)t->obj)->r < 1.0f) {
        ((ModelObj *)t->obj)->r += 0.01f;
        ((ModelObj *)t->obj)->g += 0.01f;
        ((ModelObj *)t->obj)->b += 0.01f;
    } else if (o->blend > 0.0f) {
        o->blend -= 0.25f;
        if (o->blend <= 0.0f) {
            o->blend = 0.0f;
            o->mot = o->mot2;
            o->frame = 0.0f;
        }
    } else {
        o->frame += o->speed;
        if (o->frame >= model_slot_motion(((ModelObj *)t->obj)->slot, mot)) {
            switch (mot) {
            case 1:
                model_set_motion(o, 3);
                o->frame = model_slot_motion(((ModelObj *)t->obj)->slot, mot) - 1;
                break;
            case 2:
            case 4:
            case 6:
                model_set_motion(o, idle);
                o->frame = model_slot_motion(((ModelObj *)t->obj)->slot, mot) - 1;
                break;
            default:
                o->frame -= model_slot_motion(((ModelObj *)t->obj)->slot, mot);
            }
        }
    }
    model_set_transform(t->obj, t->scale, t->rot, t->pos);
}

Task *model_create(float speed, int type, Vec3 pos)
{
    ModelObj *o;
    Task *t;

    t = task_create(4, 0, model_task_update, 0, 3, type, 3, 0);
    if (t == 0) {
        return 0;
    }
    o = t->obj;
    ((ModelObj *)t->obj)->visible = 1;
    t->pos.x = pos.x;
    t->pos.y = pos.y;
    t->pos.z = pos.z;
    o->speed = speed;
    o->f78 = 100;
    t->scale.x = 0.7f;
    t->scale.y = 0.7f;
    t->scale.z = 0.7f;
    model_set_transform(t->obj, t->scale, t->rot, t->pos);
    return t;
}

void model_set_transform(NJS_MATRIX *m, Vec3 scale, Vec3 rot, Vec3 pos)
{
    njUnitMatrix(m);
    njScale(m, scale.x, scale.y, scale.z);
    rot.x = NJM_DEG_ANG(rot.x);
    rot.y = NJM_DEG_ANG(rot.y);
    rot.z = NJM_DEG_ANG(rot.z);
    njRotateXYZ(m, rot.x, rot.y, rot.z);
    (*m)[12] = pos.x;
    (*m)[13] = pos.y;
    (*m)[14] = pos.z;
}

int func_8c0191ac(int a, int b)
{
    int r;

    return r;
}

void model_apply_transform(Task *t)
{
    model_set_transform(t->obj, t->scale, t->rot, t->pos);
}
