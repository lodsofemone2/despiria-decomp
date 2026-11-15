/* master_create.c -- translation unit master_create (master), 0x8C047CE0-0x8C04B4B4, 42 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

/* link: master_047fac */

#include "types.h"
#include "globals.h"
#include "task.h"
#include "field.h"

typedef struct TextDesc {
    float x, y, z;
    int f0C;
    unsigned int color;
    float scale;
} TextDesc;

typedef struct IRect {
    int x0, y0, x1, y1;
} IRect;

typedef struct MasterWork {
    int active;                 /* 0x00: 0 -> back to master_st_field_init */
    int f04;                    /* 0x04 */
    Task *battle;               /* 0x08: battle_start() */
} MasterWork;                   /* 0x0C */

typedef struct MasterGlobals {
    int state;                  /* 0x00 8C2EDF68 B_8C2EDF68.state */
    Task *field_task;           /* 0x04 B_8C2EDF68.field_task */
    Task *battle_task;          /* 0x08 */
    unsigned int movie_flags;   /* 0x0C g_movie_flags */
    int f10;
    int f14;                    /* 0x14 8C2EDF7C */
    int f18;                    /* 0x18 8C2EDF80 */
    int f1C;
    int f20;
    int load_mask;              /* 0x24 8C2EDF8C */
} MasterGlobals;
extern MasterGlobals B_8C2EDF68;
extern unsigned int B_8C2EDF90;   /* ARGB colours */
extern unsigned int B_8C2EDF94;
extern char B_8C2EDF98;
/* a *.POS file: count, then 0x30-byte hotspot records */
typedef struct PosFile {
    unsigned short count;
    PosHotspot spot[1];
} PosFile;

/* hotspot query (field_find_hotspot -> field_hotspot_test), at FieldWork+0x0C */
typedef struct HotspotQuery {
    float x;                    /* 0x00 (+0x0C): view left edge in POS units */
    unsigned int hits;          /* 0x04 (+0x10): bit per spot near the centre */
    short f14;                  /* 0x08 (+0x14) */
    short cur;                  /* 0x0A (+0x16): current spot */
    short sel;                  /* 0x0C (+0x18): nearest spot */
    unsigned short f1A;         /* 0x0E (+0x1A) */
} HotspotQuery;

/* field task work (FieldWork in field.h), 0x6C bytes */
typedef struct FieldState {
    int state;                  /* 0x00 */
    float f04;                  /* 0x04 */
    PosFile *pos_data;          /* 0x08: POS hotspot table */
    HotspotQuery q;             /* 0x0C: field_hotspot_test */
    int f1C;                    /* 0x1C */
    float zoom;                 /* 0x20: 0..1 hotspot zoom */
    char *pano_name;            /* 0x24 */
    char *archive;              /* 0x28 */
    int afs_index;              /* 0x2C */
    int f30;                    /* 0x30 */
    int turn_t;                 /* 0x34 */
    int turn_frames;            /* 0x38 */
    float turn_step;            /* 0x3C */
    float view_max;             /* 0x40: rot.y range (1680 = full circle) */
    float view_min;             /* 0x44 */
    int f48;                    /* 0x48 */
    int f4C;                    /* 0x4C */
    short f50[4];               /* 0x50: -1 = none */
    short f58[4];               /* 0x58: string ids for f50[] */
    int f60;                    /* 0x60 */
    unsigned short pos_index;   /* 0x64 */
    short f66;                  /* 0x66 */
    int f68;                    /* 0x68 */
} FieldState;

typedef struct FieldObj {
    char pad00[0x40];
    float f40;                  /* 0x40 */
    float f44;                  /* 0x44 */
    float f48;                  /* 0x48 */
    float f4C;                  /* 0x4C */
    char pad50[0x0C];
    int f5C;                    /* 0x5C */
    int f60;                    /* 0x60 */
} FieldObj;

/* pad globals: g_pad is the first member of a struct (address reloaded per access) */
typedef struct PadGlobals {
    PadState *cur;              /* 0x00 8C2EF608 g_pad */
    int port_init;              /* 0x04 8C2EF60C g_pad_port_init */
} PadGlobals;
extern PadGlobals B_8C2EF608;

/* sprite draw request (sprite_draw), 0xAC bytes */
typedef struct SpriteDraw {
    float m[16];                /* 0x00 */
    float sx, sy, sz;           /* 0x40 */
    float alpha;                /* 0x4C */
    int f50;                    /* 0x50 */
    int slot;                   /* 0x54: texture slot */
    int f58;                    /* 0x58 */
    int f5C;                    /* 0x5C */
    char pad60[0x24];
    float f84;                  /* 0x84 */
    int frame;                  /* 0x88 */
    char pad8C[0x14];
    float fA0;                  /* 0xA0 */
    char padA4[0x08];
} SpriteDraw;

typedef struct TexRect {
    short w, h, x, y;
} TexRect;

/* g_tex_slots (TexSlot in slots.h) with the frame rectangle table at 0x0C */
typedef struct TexSlotR {
    int f00;
    int f04;
    int f08;
    TexRect *rect[6];           /* 0x0C */
    short f24;
    short f26;
} TexSlotR;

/* title screen work, 0x50 bytes (title_create) */
typedef struct TitleWork {
    Task *task[3];              /* 0x00 */
    int menu[5];                /* 0x0C: menu cursors (0 = title menu, 1 = options, 4 = sound) */
    int f20[5];                 /* 0x20 */
    void *buf;                  /* 0x34: syCfg work buffer */
    int timer;                  /* 0x38: attract-mode countdown */
    float fade;                 /* 0x3C */
    int save_state;             /* 0x40: saveload_create result */
    int fade_color;             /* 0x44 */
    int mask;                   /* 0x48: texture load mask */
    int frame;                  /* 0x4C */
} TitleWork;

extern TitleWork *B_8C2EDFAC;
extern unsigned int B_8C555CFC;
extern int B_8C2EF3EC;
extern char D_8C08D2A0[];
extern char *D_8C08B218[];
extern char *D_8C08B214[];
extern char *D_8C08B220[];
extern char D_8C079328[];
extern char D_8C079330[];
extern char D_8C079338[];
extern char D_8C079344[];
extern TexRect D_8C08B200;
extern TexSlotR B_8C17A600[];
extern unsigned int B_8C555CE8;
extern int B_8C2EDFA8;
extern int D_8C08B1FC;          /* fade-in frame count */
extern char D_8C079324[];
extern void **B_8C2F0428[];
extern int B_8C2F049C[];

typedef struct GameState {
    unsigned int mode_bits;     /* 0x00 8C2EF3E4 g_mode_bits */
    unsigned int play_time;     /* 0x04 8C2EF3E8 g_play_time, frames */
} GameState;
extern GameState B_8C2EF3E4;
extern int B_8C2EBA24;
extern int B_8C2EBA28;
extern int B_8C2EBA30;
extern int B_8C2EBA34;
extern int B_8C2EB9E0;
extern int B_8C2EDFA0;
extern int B_8C2EDFA4;
extern char D_8C07930C[];
extern char D_8C079314[];

Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);
int tex_slot_load_afs(int a, int b, int c);
int file_load_done(int mask);
void tex_slot_set_flag(int slot, int flag);
void sprite_anim_bind(void *a, void *b, int c);
void sprite_anims_bind_a(int c);
void sys_066000(void);
void nop_13ecc(void);
void gamedata_04b4b4(void);
void field_046534(void);
void sys_066bf8(void);
int movie_0724f0(int a);
int movie_072550(int a);
int encounter_check(void);
int encounter_pick(int a);
void script_0674b0(void);
void script_068040(void);
void bgm_stop(int a);
void sound_06f22c(int a);
int sound_06f342(int a);
Task *battle_start(void);
int se_play(short id);
void sys_free(void *p);
void field_destroy(Task *task);
void field_st_load_panorama(Task *task);
void field_st_turning(Task *task);
/* no <string.h>: its strcpy/strcmp macros expand to SHC builtins; the original calls the
 * library functions */
void *memset(void *p, int c, unsigned int n);
char *strcpy(char *d, const char *s);
int strcmp(const char *a, const char *b);
int afs_find_by_name();       /* called with a name string and with a file number */
int tex_slot_load_file(char *archive, char *name, int slot);
void file_065c90(int mask, int a);
void util_073504(char *s, int a);
void util_07354e(char *s, char *ext);
int script_06754e(void);
void script_067498(void);
void field_st_fade_in_setup(Task *task);
void field_st_fade_in(Task *task);
void field_st_main(Task *task);
void field_st_zoom(Task *task);
void field_draw_cursor(FieldState *work, float alpha);
void field_draw_hotspot(Task *task);
int movie_072e0e(int a, int cur, int dir);
int gamedata_04cb14(int a, int b);
float njSin(int ang);
float njCos(int ang);
int abs(int x);
void menu_create(FieldState *work);
void menu3_0632e0(FieldState *work);
Task *sprite_create_child_a(int a, int b, float x, float y, float z, unsigned int color);
void sprite_create_c(int a, float x, float y, float z);
int movie_state(int a);
void field_find_hotspot(Task *task);
void field_turn_to(Task *task, float angle, int frames);

void field_st_idle(Task *task);
void task_kill(Task *task);
void overlay_hide(void);
void objdraw_04e0f4(unsigned int c);
void field_hotspot_test(PosFile *pos, HotspotQuery *q, unsigned int mask);
void field_draw(unsigned char alpha, Vec3f pos, Vec3f size);
void draw_rect_color(Vec3f *rect, char r, char g, char b, char a);
void njUnitMatrix(float *m);
void sprite_draw(SpriteDraw *sd, float f, Vec3f pos, Vec3f size);
Task *sprite_create_b(int a, float x, float y, float z, float k, float sx, float sy);
int strlen(const char *s);
int script_0674ba(void);
unsigned short *script_get_string(int set, int id);
void print_text_small(unsigned short *s, int x, int y, int a, unsigned int color);
void menu_059384(int *rect, float z, int a, unsigned int c0, unsigned int c1);
void sys_067168(int a, int b);
void *sys_malloc(int size);
void syCfgInit(void *buf);
void syCfgGetSoundMode(int *mode);
void syCfgExit(void);
void sound_06f920(int a);
void njSetBackColor(unsigned int a, unsigned int b, unsigned int c);
void title_update(Task *task);
void tex_slot_free(int slot);
int syTmrGetCount(void);
void srand(unsigned int seed);
void sys_07077c(int a);
void master_047f9c(int state);
int master_047fac(void);
void field_04a118(Task *task);
void field_04a14c(int on);
void script_system_create(void);
Task *sprite_create_child(int a, int b, float x, float y, float z, unsigned int color, float sx, float sy);
void file_065b90(int mask, int a);
void load_pos_file(void *name, int slot);
void sprite_set_frame(Task *t, int frame);
unsigned int sys_0707a4(void);
void movie_play_afs(int a, int b, int c, void *d);
void movie_07257e(int a, int b);
void movie_07271c(int a, int b);
void movie_0726b4(int a, int b);
int movie_is_playing(int a);
void movie_0725d2(int a);
void movie_07267c(int a, int b);
int save_vmu_info(int port);
int menu_05890c(int *sel, int a, int b, int max);
void saveload_create(int *state, int a);
void saveload_05eb74(int a, short *x, short *y);
void draw_rect_4color(int *rect, float z, int c0, int c1, int c2, int c3);
void field_04a05c(Task *task);
void field_04a1a8(void);
void title_04af84(Task *task);
void title_04acc4(void);
void title_04b0c8(Task *task);
void title_04b32c(Task *task);
void syCfgSetSoundMode(int mode);
void title_04b23c(void);
void menu_0589e4(int *sel, int *top, int a, int b, int c, int d, int e, int max);
void movie_play_file(int a, int name, char *s);
void menu_058c00(int x, int y, int w, int h);
void print_text_wrapped_desc(char *s, TextDesc *d, int w);
void draw_sprite_uv_c(float *q, int slot, float z, unsigned int color);
void menu_059338(IRect *rect, float z, int a, unsigned int color);
void draw_ascii_string(char *s, int x, int y, int z, unsigned int color);
void master_st_boot(Task *task);
void master_st_field_init(Task *task);
void master_st_field_load(Task *task);
void master_st_field(Task *task);

Task *master_create(void)
{
    Task *task;
    MasterWork *work;
    int i;
    int j;

    task = task_create(2, 12, master_st_boot, 0, 9, 0, 3, 0);
    if (task == 0) {
        return 0;
    }
    task->layer = 999;
    work = task->work;
    work->active = 1;
    memset(&B_8C2EDF68, 0, sizeof(MasterGlobals));
    B_8C2EDF68.state = 0;
    B_8C2EDF68.field_task = 0;
    B_8C2EDF68.battle_task = 0;
    task->user_int = 0;
    B_8C2EDF68.load_mask = tex_slot_load_afs(8, 17, 1);
    B_8C2EDF68.load_mask |= tex_slot_load_afs(8, 18, 4);
    B_8C2EDF68.load_mask |= tex_slot_load_afs(8, 22, 7);
    B_8C2EDF68.load_mask |= tex_slot_load_afs(8, 21, 5);
    return task;
}

void master_st_boot(Task *task)
{
    if (file_load_done(B_8C2EDF68.load_mask) == 1) {
        task->update = master_st_field_init;
        sys_066000();
        nop_13ecc();
        gamedata_04b4b4();
    }
    return;
}

void master_st_field_init(Task *task)
{
    MasterWork *work;

    work = task->work;
    field_046534();
    B_8C2EDF90 = 0xC04545D0;
    B_8C2EDF94 = 0xC0202020;
    B_8C2EDF98 = 1;
    g_options = 0;
    sys_066bf8();
    work->active = 1;
    work->f04 = 0;
    task->update = master_st_field_load;
    work->battle = 0;
}

void master_st_field_load(Task *task)
{
    switch (B_8C2EDF68.state) {
    case 4:
        B_8C2EDF68.load_mask = tex_slot_load_afs(8, 16, 0);
        B_8C2EDF68.load_mask |= tex_slot_load_afs(8, 19, 2);
        B_8C2EDF68.load_mask |= tex_slot_load_afs(8, 20, 3);
        B_8C2EDF68.load_mask |= tex_slot_load_afs(8, 23, 6);
        B_8C2EDF68.load_mask |= tex_slot_load_afs(8, 24, 21);
        B_8C2EDF68.state = 5;
        break;
    case 5:
        if (file_load_done(B_8C2EDF68.load_mask) == 1) {
            tex_slot_set_flag(6, 1);
            tex_slot_set_flag(21, 1);
            sprite_anim_bind(D_8C07930C, D_8C079314, 6);
            sprite_anims_bind_a(6);
            task->update = master_st_field;
            B_8C2EDF68.state = 0;
        }
        break;
    }
    return;
}

void master_047f9c(int state)
{
    B_8C2EDF68.state = state;
}

int master_047fac(void)
{
    return B_8C2EDF68.state;
}

/* NEAR 1: the closing switch. The original's default goes straight to the epilogue, and a dead
 * `bra` over the pool follows case 1 (0x8C04813E); here the dead bra only appears with an explicit
 * `default: break;`, whose dispatch then targets that bra. Tried: no default, `default: ;`,
 * `case 1: default:`, `default: case 1:`, trailing `;` / `return;`. */
void master_st_field(Task *task)
{
    MasterWork *work;
    int i;
    int j;

    work = task->work;
    B_8C2EF3E4.play_time++;
    if (B_8C2EF3E4.play_time >= 10800000) {
        B_8C2EF3E4.play_time = 10799999;
    }
    if (B_8C2EDF68.state == 0) {
        if ((B_8C2EF3E4.mode_bits & 5) == 0 && movie_0724f0(0) == 1 && movie_072550(0) == 0
            && encounter_check() == 1) {
            B_8C2EBA28 = 0;
            B_8C2EDF68.state = 1;
            B_8C2EBA30 = 0;
            B_8C2EB9E0 = encounter_pick(B_8C2EBA24);
            B_8C2EBA34 = 1;
        }
    } else if (B_8C2EDF68.state == 3) {
        script_0674b0();
        work->battle = 0;
        B_8C2EDF68.state = 0;
        bgm_stop(2);
        if (B_8C2EDFA0 >= 0) {
            sound_06f22c(0);
        }
        if (B_8C2EDFA4 >= 0) {
            sound_06f22c(1);
        }
    } else if (B_8C2EDF68.state == 1) {
        script_068040();
        B_8C2EDF68.state = 2;
        work->battle = battle_start();
        if (B_8C2EBA34 == 1) {
            se_play(0x85);
        }
        B_8C2EDFA0 = -1;
        B_8C2EDFA4 = -1;
        if (sound_06f342(0) == 2) {
            B_8C2EDFA0 = 1;
        }
        if (sound_06f342(1) == 2) {
            B_8C2EDFA4 = 1;
        }
    }
    switch (work->active) {
    case 0:
        task->update = master_st_field_init;
        break;
    case 1:
        break;
    default:
        break;
    }
}
void master_04817e(int v)
{
    B_8C2EDF68.f14 = v;
}

void master_048194(int v)
{
    B_8C2EDF68.f18 = v;
}

int master_0481a4(void)
{
    return B_8C2EDF68.f14;
}

int master_0481b8(void)
{
    return B_8C2EDF68.f18;
}
/* empty function (hidden in master_0481b8's old extent) */
void master_0481c4(void)
{
}

int field_set_view_range(Task *task, int w, int h)
{
    FieldState *work;

    work = task->work;
    work->view_min = w * 1680.0f / 1344.0f;
    work->view_max = h * 1680.0f / 1344.0f;
    return 1;
}
Task *field_create(void)
{
    Task *task;
    FieldState *work;

    B_8C2EDF68.field_task = task = task_create(0, 108, field_st_load_panorama, field_destroy, 4, 0, 3, 0);
    if (task == 0) {
        return 0;
    }
    work = task->work;
    memset(work, 0, 108);
    work->state = 4;
    work->pos_data = 0;
    work->view_min = 0.0f;
    work->view_max = 1680.0f;
    work->f30 = 3;
    return task;
}
void field_destroy(Task *task)
{
    FieldState *work;

    work = task->work;
    B_8C2EDF68.field_task = 0;
    if (work->pos_data != 0) {
        sys_free(work->pos_data);
    }
    work->pos_data = 0;
}
void field_turn_to(Task *task, float angle, int frames)
{
    FieldState *work;
    float d;

    work = task->work;
    work->state = 6;
    work->turn_frames = frames;
    work->turn_t = 0;
    work->f48 = 1;
    d = angle * 1680.0f / 1344.0f - task->rot.y;
    if (d > 840.0f) {
        d -= 1680.0f;
    } else if (d < -840.0f) {
        d += 1680.0f;
    }
    work->turn_step = d / frames;
    task->update = field_st_turning;
}
void field_st_load_panorama(Task *task)
{
    FieldState *work;
    char name[16];
    char *archive;
    int i;
    int k;
    int afs;

    work = task->work;
    if (work->pano_name == 0) {
        return;
    }
    strcpy(name, work->pano_name);
    archive = work->archive;
    work->state = 2;
    B_8C2EDFA8 = 0;
    if ((work->f68 & 1) == 0) {
        if (work->f30 == 0) {
            util_073504(name, 90);
        }
        afs = afs_find_by_name(archive);
        if (afs < 0) {
            B_8C2EDFA8 = tex_slot_load_file(archive, name, 22);
        } else {
            B_8C2EDFA8 = tex_slot_load_afs(afs, work->afs_index, 22);
        }
        if (work->f30 == 0) {
            file_065c90(B_8C2EDFA8, 5);
        }
    }
    util_073504(name, 80);
    util_07354e(name, D_8C079324);
    k = script_06754e() + 15;
    for (i = 0; i < B_8C2F049C[k]; i++) {
        if (strcmp(B_8C2F0428[k][i], name) == 0) {
            break;
        }
    }
    if (i == B_8C2F049C[k]) {
        work->pos_index = 0xFFFF;
    } else {
        work->pos_index = i;
    }
    k = script_06754e() + 22;
    work->pos_data = B_8C2F0428[k][work->pos_index];
    script_067498();
    ((FieldObj *)task->obj)->f5C = 0;
    task->update = field_st_fade_in_setup;
}
void field_st_fade_in_setup(Task *task)
{
    int i;
    FieldState *work;

    work = task->work;
    if ((work->f68 & 1) == 0 && file_load_done(B_8C2EDFA8) == 0) {
        return;
    }
    if (work->f30 == 0) {
        field_set_view_range(task, 0, 1344);
    } else {
        field_set_view_range(task, 142, 306);
    }
    work->q.x = 0.0f;
    work->q.f14 = 0;
    work->q.hits = 0;
    work->f48 = 1;
    work->f4C = -1;
    for (i = 0; i < 4; i++) {
        work->f50[i] = -1;
    }
    if (B_8C2EDF68.battle_task != 0) {
        ((FieldObj *)B_8C2EDF68.battle_task->obj)->f5C = 0;
        task_kill(B_8C2EDF68.battle_task);
        B_8C2EDF68.battle_task = 0;
        overlay_hide();
    }
    if (work->f68 & 1) {
        task->update = field_st_fade_in;
        work->f04 = 0.0f;
    } else {
        script_0674b0();
        ((FieldObj *)task->obj)->f5C = 1;
        work->state = 4;
        task->update = field_st_main;
    }
    work->f68 = 0;
}
void field_st_fade_in(Task *task)
{
    unsigned int c;
    FieldState *work;

    work = task->work;
    work->f04 += 1.0f / D_8C08B1FC;
    ((FieldObj *)task->obj)->f5C = 1;
    if (work->f04 >= 1.0f) {
        work->f04 = 1.0f;
        script_0674b0();
        work->state = 4;
        task->update = field_st_main;
    }
    c = (unsigned int)(work->f04 * 255.0f) << 24 | 0xFFFFFF;
    objdraw_04e0f4(c);
}
void field_find_hotspot(Task *task)
{
    FieldState *work;
    int prev;

    work = task->work;
    prev = work->q.cur;
    work->q.x = task->rot.y * 1344.0f / 1680.0f - 160.0f;
    work->q.hits = 0;
    work->q.f14 = 0;
    work->q.cur = 0;
    work->q.sel = 0;
    work->q.f1A = 0;
    field_hotspot_test(work->pos_data, &work->q, work->f4C);
    if (work->q.hits == 0) {
        return;
    }
    if (work->f48 == 1) {
        work->q.cur = work->q.sel;
        work->f48 = 0;
    } else {
        work->q.cur = prev;
    }
    work->f1C = work->q.cur;
    se_play(7);
    task->update = field_st_zoom;
    ((FieldObj *)task->obj)->f4C = 0.0f;
}
void field_draw_hotspot(Task *task)
{
    FieldState *work;
    PosHotspot *from;
    PosHotspot *to;
    Vec3f p0;
    Vec3f p1;
    Vec3f s0;
    Vec3f s1;
    Vec3f pos;
    Vec3f size;

    work = task->work;
    from = &work->pos_data->spot[work->q.cur];
    to = &work->pos_data->spot[work->f1C];
    p0.x = ((float)(from->w / 2 + from->x) - work->q.x) * 2.0f;
    p0.y = (from->h / 2 + from->y) * 2;
    p0.z = -5.0f;
    s0.x = from->w * 2;
    s0.y = from->h * 2;
    s0.z = 1.0f;
    p1.x = ((float)(to->w / 2 + to->x) - work->q.x) * 2.0f;
    p1.y = (to->h / 2 + to->y) * 2;
    p1.z = 0.0f;
    s1.x = to->w * 2;
    s1.y = to->h * 2;
    s1.z = 1.0f;
    if (p0.x > 2688.0f) {
        p0.x -= 2688.0f;
    }
    if (p0.x < 0.0f) {
        p0.x += 2688.0f;
    }
    if (p1.x > 2688.0f) {
        p1.x -= 2688.0f;
    }
    if (p1.x < 0.0f) {
        p1.x += 2688.0f;
    }
    pos.x = p1.x * work->zoom + p0.x * (1.0f - work->zoom);
    pos.y = p1.y * work->zoom + p0.y * (1.0f - work->zoom);
    pos.z = p1.z * work->zoom + p0.z * (1.0f - work->zoom);
    size.x = s1.x * work->zoom + s0.x * (1.0f - work->zoom);
    size.y = s1.y * work->zoom + s0.y * (1.0f - work->zoom);
    size.z = s1.z * work->zoom + s0.z * (1.0f - work->zoom);
    field_draw(176, pos, size);
    work->zoom += 0.125f;
    if (work->zoom >= 1.0f) {
        task->update = field_st_idle;
        work->q.cur = work->f1C;
        work->turn_frames = 0;
    }
}
void field_st_turning(Task *task)
{
    FieldState *work;

    work = task->work;
    if (work->turn_t == work->turn_frames) {
        task->update = field_st_idle;
        if (work->state == 7) {
            work->state = 1;
        } else {
            work->state = 4;
        }
        return;
    }
    task->rot.y += work->turn_step;
    if (task->rot.y < 0.0f) {
        task->rot.y += 1680.0f;
    }
    if (task->rot.y > 1680.0f) {
        task->rot.y -= 1680.0f;
    }
    work->turn_t++;
}
void field_draw_cursor(FieldState *work, float alpha)
{
    unsigned short *str;
    int half;
    int i;
    int cur;
    int x;
    int y;
    unsigned int color;
    int unused;
    float z;
    unsigned short code;
    unsigned int alpha_bits;
    int rect[4];

    cur = work->q.cur;
    alpha_bits = (unsigned int)(alpha * 255.0f) << 24;
    for (i = 0; i < 4; i++) {
        if (work->f50[i] == cur) {
            str = script_get_string(script_0674ba(), work->f58[i]);
            break;
        }
    }
    if (i == 4) {
        str = (unsigned short *)work->pos_data->spot[cur].label;
    }
    if (*str == 0x4981) {
        work->f60 = 1;
        str++;
    } else {
        work->f60 = 0;
    }
    code = *str;
    str++;
    if (code == 0x7B81) {
        color = 0xFFFF33;
    } else if (code == 0x7C81) {
        color = 0x88FF88;
    } else if (code == 0x8181) {
        color = 0xFFFFFF;
    } else {
        color = 0xFFFFFF;
        str--;
    }
    half = strlen((char *)str) / 2;
    x = 320 - half / 2 * 24;
    y = 42;
    z = -1.0f;
    print_text_small(str, x, y, 0, color | alpha_bits);
    rect[0] = x - 8;
    rect[1] = y - 4;
    rect[2] = half * 24 + x + 8;
    rect[3] = y + 28;
    color = (unsigned int)(alpha * 204.0f) << 24 | 0x010101;
    menu_059384(rect, z - 2.5f, 7, color, alpha_bits | 0xFFFFFF);
}
void field_st_zoom(Task *task)
{
    FieldState *work;
    float t;
    Vec3f pos;
    Vec3f size;
    PosHotspot *spot;
    float x;
    float y;
    float w;
    float h;

    work = task->work;
    ((FieldObj *)task->obj)->f4C += 0.0859375f;
    if (((FieldObj *)task->obj)->f4C >= 0.6875f) {
        task->update = field_st_idle;
    }
    t = ((FieldObj *)task->obj)->f4C / 0.6875f;
    if (t > 1.0f) {
        t = 1.0f;
    }
    field_draw_cursor(work, t);
    spot = &work->pos_data->spot[work->q.cur];
    w = spot->w;
    h = spot->h;
    x = spot->x;
    y = spot->y;
    pos.x = (w / 2.0f + x - work->q.x) * 2.0f;
    pos.y = (h / 2.0f + y) * 2.0f;
    pos.z = 0.0f;
    size.x = w * 2.0f;
    size.y = h * 2.0f;
    size.z = 1.0f;
    if (pos.x > 2688.0f) {
        pos.x -= 2688.0f;
    }
    if (pos.x < 0.0f) {
        pos.x += 2688.0f;
    }
    field_draw(((FieldObj *)task->obj)->f4C * 255.0f, pos, size);
}
void field_st_idle(Task *task)
{
    FieldState *work;
    Vec3f pos;
    Vec3f size;
    PosHotspot *spot;
    float x;
    float y;
    float w;
    float h;
    int d;

    work = task->work;
    switch (work->state) {
    case 2:
        work->state = 4;
        task->update = field_st_load_panorama;
        return;
    case 5:
        ((FieldObj *)task->obj)->f5C = 0;
        return;
    case 4:
        return;
    case 1:
        work->state = 0;
        task->update = field_st_main;
        return;
    }
    work->turn_frames++;
    if (B_8C2EF608.cur->pressed & 2) {
        task->update = field_st_main;
        se_play(10);
        return;
    }
    if (B_8C2EF608.cur->pressed & 4) {
        work->state = 3;
        work->q.f1A = 0;
        return;
    }
    if (B_8C2EF608.cur->pressed & 0x400) {
        work->state = 3;
        work->q.f1A = 1;
        return;
    }
    field_draw_cursor(work, 1.0f);
    if (B_8C2EF608.cur->repeat & 0x40) {
        work->f1C = movie_072e0e(work->q.hits, work->q.cur, -1);
        if (work->f1C != work->q.cur) {
            work->zoom = 0.0f;
            task->update = field_draw_hotspot;
            se_play(11);
        }
    } else if (B_8C2EF608.cur->repeat & 0x80) {
        work->f1C = movie_072e0e(work->q.hits, work->q.cur, 1);
        if (work->f1C != work->q.cur) {
            work->zoom = 0.0f;
            task->update = field_draw_hotspot;
            se_play(11);
        }
    }
    if (work->f60 == 1) {
        d = njSin((float)(work->turn_frames * 8) * 65536.0f / 360.0f) * 3.0f + 3.0f;
    } else {
        d = 0;
    }
    if (gamedata_04cb14(work->pos_index, work->q.cur) == 1) {
        d = 0;
    }
    spot = &work->pos_data->spot[work->q.cur];
    w = spot->w + d;
    h = spot->h + d;
    x = spot->x - d / 2;
    y = spot->y - d / 2;
    pos.x = (w / 2.0f + x - work->q.x) * 2.0f;
    pos.y = (h / 2.0f + y) * 2.0f;
    pos.z = 0.0f;
    size.x = w * 2.0f;
    size.y = h * 2.0f;
    size.z = 1.0f;
    if (pos.x > 2688.0f) {
        pos.x -= 2688.0f;
    }
    if (pos.x < 0.0f) {
        pos.x += 2688.0f;
    }
    field_draw(176, pos, size);
}
void field_st_main(Task *task)
{
    FieldState *work;
    float speed;

    work = task->work;
    if (work->state == 4) {
        return;
    }
    if (work->state == 5) {
        ((FieldObj *)task->obj)->f5C = 0;
        return;
    }
    if (work->state == 1) {
        work->state = 0;
    }
    if (work->state == 0) {
        if (B_8C2EF608.cur->pressed & 0x200) {
            se_play(0x81);
            menu_create(work);
            work->state = 4;
            return;
        }
        if (B_8C2EF608.cur->pressed & 8) {
            se_play(0x81);
            menu3_0632e0(work);
            work->state = 4;
            return;
        }
    }
    if (work->state == 2) {
        work->state = 4;
        task->update = field_st_load_panorama;
        return;
    }
    speed = 0.0f;
    {
        int stick;
        int mag;

        stick = B_8C2EF608.cur->f_020;
        mag = abs(stick);
        if (mag > 127) {
            mag = 127;
        }
        if (mag > 12) {
            speed = (mag - 12) * 12.0f / 115.0f + 2.0f;
            if (stick < 0) {
                speed *= -1.0f;
            }
            if (B_8C2EF608.cur->held & 0x10000) {
                speed *= 2.0f;
            }
            if (B_8C2EF608.cur->held & 2) {
                speed *= 0.5f;
            }
        } else {
            if (B_8C2EF608.cur->held & 0x40) {
                speed = -8.0f;
            }
            if (B_8C2EF608.cur->held & 0x80) {
                speed = 8.0f;
            }
            if (B_8C2EF608.cur->held & 0x10000) {
                speed *= 2.0f;
            }
        }
    }
    if (speed) {
        work->f48 = 1;
    }
    task->rot.y += speed;
    if (work->view_max < 1680.0f) {
        if (task->rot.y > work->view_max) {
            task->rot.y = work->view_max;
        }
        if (task->rot.y < work->view_min) {
            task->rot.y = work->view_min;
        }
    } else {
        if (task->rot.y < 0.0f) {
            task->rot.y += 1680.0f;
        }
        if (task->rot.y > 1680.0f) {
            task->rot.y -= 1680.0f;
        }
    }
    if ((g_options & 1) == 0) {
        int unused0;
        float s;
        int x;
        int y;
        int z;
        int unused1;
        unsigned int c0;
        unsigned int c1;

        x = 580;
        y = 430;
        z = -10;
        s = njCos((float)(B_8C555CE8 << 3) * 65536.0f / 360.0f);
        switch (work->f30) {
        case 0:
            if (speed == 0.0f) {
                s = s * 32.0f + 128.0f;
                c0 = c1 = (int)((int)s << 16 | 0xFF000000) | (unsigned int)s << 8 | (unsigned int)s;
            } else if (speed < 0.0f) {
                c0 = 0xFFFFFFFF;
                c1 = 0xFF808080;
            } else {
                c0 = 0xFF808080;
                c1 = 0xFFFFFFFF;
            }
            ((FieldObj *)sprite_create_child_a(6, 24, x - 20, y, z, c0)->obj)->f60 = 64;
            ((FieldObj *)sprite_create_child_a(6, 24, x + 20, y, z, c1)->obj)->f60;
            break;
        case 1:
            sprite_create_c(26, x, (s * 4.0f - 16.0f) / 2.0f + y, z);
            break;
        }
    }
    if (B_8C2EF608.cur->pressed & 2) {
        work->state = 3;
        work->q.f1A = 2;
        return;
    }
    if (B_8C2EF608.cur->pressed & 4) {
        field_find_hotspot(task);
    } else if ((B_8C2EF608.cur->pressed & 0x400) && work->f30 == 0) {
        float ang;

        ang = task->rot.y * 1344.0f / 1680.0f + 672.0f;
        if (ang >= 1344.0f) {
            ang -= 1344.0f;
        }
        field_turn_to(task, ang, 16);
        work->state = 7;
        se_play(8);
    }
    if (movie_state(0) == 2) {
        ((FieldObj *)task->obj)->f5C = 0;
    } else {
        ((FieldObj *)task->obj)->f5C = 1;
    }
}
void field_draw(unsigned char alpha, Vec3f pos, Vec3f size)
{
    Vec3f rect[2];
    SpriteDraw sd;
    float fa;
    int x;
    int y;
    int z;
    int w;
    int h;
    FieldState *work;
    PosHotspot *spot;
    unsigned int mask;
    int n;
    int i;
    int unused;
    int sx;
    int sy;
    float k;
    Task *t;
    float pulse;

    memset(&sd, 0, sizeof(SpriteDraw));
    w = size.x;
    h = size.y;
    pos.x = x = (int)pos.x - w / 2;
    pos.y = y = (int)pos.y - h / 2;
    z = -8;
    rect[0].x = 0.0f;
    rect[0].y = 0.0f;
    rect[0].z = z;
    rect[1].x = x;
    rect[1].y = 480.0f;
    rect[1].z = z;
    draw_rect_color(rect, 0, 0, 0, alpha);
    rect[0].x = x + w;
    rect[0].y = 0.0f;
    rect[0].z = z;
    rect[1].x = 640.0f;
    rect[1].y = 480.0f;
    rect[1].z = z;
    draw_rect_color(rect, 0, 0, 0, alpha);
    rect[0].x = x;
    rect[0].y = 0.0f;
    rect[0].z = z;
    rect[1].x = x + w;
    rect[1].y = y;
    rect[1].z = z;
    draw_rect_color(rect, 0, 0, 0, alpha);
    rect[0].x = x;
    rect[0].y = y + h;
    rect[0].z = z;
    rect[1].x = x + w;
    rect[1].y = 480.0f;
    rect[1].z = z;
    draw_rect_color(rect, 0, 0, 0, alpha);
    njUnitMatrix(sd.m);
    sd.f50 = 1;
    sd.slot = 21;
    sd.f5C = 1;
    sd.sx = 1.0f;
    sd.sy = 1.0f;
    sd.sz = 1.0f;
    fa = alpha;
    sd.alpha = fa / 256.0f;
    sd.f84 = 0.0f;
    sd.frame = 0;
    sd.fA0 = 0.0f;
    D_8C08B200.w = w;
    D_8C08B200.h = h;
    D_8C08B200.x = 0;
    D_8C08B200.y = 0;
    size.x = size.y = 1.0f;
    B_8C17A600[sd.slot].rect[sd.frame] = &D_8C08B200;
    pos.z = -10.0f;
    sprite_draw(&sd, 0.0f, pos, size);
    work = B_8C2EDF68.field_task->work;
    pulse = njCos((int)((float)(B_8C555CE8 << 2) * 65536.0f / 360.0f)) * 0.1f + 1.0f;
    mask = work->q.hits;
    n = 0;
    if (mask != 0) {
        for (i = 0; i < 16; i++) {
            if ((1 << i) & mask) {
                spot = &work->pos_data->spot[i];
                sx = ((float)(spot->w / 2 + spot->x) - work->q.x) * 2.0f;
                if (sx > 2688) {
                    sx -= 2688;
                }
                if (sx < 0) {
                    sx += 2688;
                }
                sy = (spot->h / 2 + spot->y) * 2;
                if (i == work->q.cur) {
                    if (work->q.cur != work->f1C) {
                        if (work->zoom >= 0.5f) {
                            k = (work->zoom - 0.5f) * 2.0f;
                        } else {
                            k = 0.0f;
                        }
                    } else {
                        k = 0.0f;
                    }
                } else if (i == work->f1C) {
                    k = 1.0f - work->zoom;
                } else {
                    k = 1.0f;
                }
                t = sprite_create_b(23, sx, sy, -3.0f, k, pulse, pulse);
                t->rot.z = (int)((float)(B_8C555CE8 % 360) * 65536.0f / 360.0f);
            }
        }
    }
}
void field_hotspot_test(PosFile *pos, HotspotQuery *q, unsigned int mask)
{
    PosHotspot *p;
    float fx;
    int count;
    unsigned int i;
    short d;
    short unused;
    unsigned int hits;
    int best;
    short sel;

    p = pos->spot;
    fx = q->x + 160.0f;
    if (fx < 0.0f) {
        fx += 1344.0f;
    }
    if (fx > 1344.0f) {
        fx -= 1344.0f;
    }
    count = pos->count;
    hits = 0;
    best = 99999;
    for (i = 0; i < count; i++) {
        if ((1 << i) & mask) {
            d = abs((float)(p->x + p->w / 2) - fx);
            if (d >= 672.0f) {
                d = 1344.0f - d;
            }
            if (best > d) {
                best = d;
                sel = i;
            }
            if (d < 120) {
                hits |= 1 << i;
            }
        }
        p++;
    }
    q->hits = hits;
    q->sel = sel;
}
int field_049e96(void)
{
    Task *task;
    FieldState *work;

    task = B_8C2EDF68.field_task;
    if (task == 0) {
        return;
    }
    work = task->work;
    return work->state;
}
void field_049ec6(void)
{
    Task *task;
    FieldState *work;

    task = B_8C2EDF68.field_task;
    if (task == 0) {
        return;
    }
    script_067498();
    work = task->work;
    work->state = 2;
    task->update = field_st_load_panorama;
}
void field_049f0c(void)
{
    Task *task;
    FieldState *work;

    task = B_8C2EDF68.field_task;
    if (task == 0) {
        return;
    }
    work = task->work;
    work->state = 4;
}
int func_8c049f38(void)
{
    Task *task;
    FieldState *work;

    task = B_8C2EDF68.field_task;
    if (task == 0) {
        return;
    }
    if (task->update == field_st_load_panorama || task->update == field_st_fade_in_setup) {
        return 1;
    }
    return 0;
}
Task *title_create(void)
{
    Task *task;
    int mode;
    void *buf;

    sys_067168(0, 2);
    buf = sys_malloc(0x4000);
    syCfgInit(buf);
    syCfgGetSoundMode(&mode);
    if (mode == 0) {
        sound_06f920(1);
    } else {
        sound_06f920(0);
    }
    njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
    task = task_create(0, 80, title_update, 0, 9, 0, 3, 0);
    B_8C2EDFAC = task->work;
    memset(B_8C2EDFAC, 0, 80);
    B_8C2EDFAC->buf = buf;
    task->user_int = 0;
    return task;
}
void field_04a05c(Task *task)
{
    tex_slot_free(26);
    tex_slot_free(27);
    tex_slot_free(29);
    field_04a14c(0);
    task_kill(B_8C2EDFAC->task[0]);
    task_kill(B_8C2EDFAC->task[1]);
    task_kill(B_8C2EDFAC->task[2]);
    srand(syTmrGetCount());
    B_8C555CFC &= ~2;
    syCfgExit();
    sys_free(B_8C2EDFAC->buf);
    sys_07077c(1);
    master_047f9c(4);
    task->update = field_04a118;
}
void field_04a118(Task *task)
{
    if (master_047fac() == 0) {
        task_kill(task);
        script_system_create();
    }
}
void field_04a14c(int on)
{
    if (B_8C2EDFAC->task[0] != 0) {
        ((FieldObj *)B_8C2EDFAC->task[0]->obj)->f5C = on;
    }
    if (B_8C2EDFAC->task[2] != 0) {
        ((FieldObj *)B_8C2EDFAC->task[2]->obj)->f5C = on;
    }
    if (B_8C2EDFAC->task[1] != 0) {
        ((FieldObj *)B_8C2EDFAC->task[1]->obj)->f5C = on;
    }
}
void field_04a1a8(void)
{
    int i;
    unsigned int color;
    int x;
    int y;
    int z;
    float s;

    x = 320;
    y = 312;
    z = -30;
    for (i = 0; i < 3; i++) {
        if (i == B_8C2EDFAC->menu[0]) {
            color = ((int)(njCos((float)(B_8C555CE8 * 6) * 65536.0f / 360.0f) * 63.0f) + 192) << 24 | 0xFFFFFF;
            s = 1.0f;
        } else {
            color = 0xFF505050;
            s = 0.8f;
        }
        sprite_create_child(26, i, x, y, z + 1, color, 1.0f, s);
        y += 32;
    }
}
/* NEAR: one difference left. At case 14 (0x8C04AA30) the original reloads &B_8C2EDFAC from a new
 * pool word into r3 instead of using r2 from the switch head (as every other case does); the
 * rest of case 14 follows from that register choice. Tried: case order (7 after 9, 14 before 13
 * fixed those), early break in case 1, assignment-in-condition in case 7. */
void title_update(Task *task)
{
    Task *t0;
    Task *t1;
    Task *t2;
    int n;
    int unused;
    int x;
    int y;
    int z;
    int rect[4];
    unsigned int col;
    int mask;

    t0 = B_8C2EDFAC->task[0];
    t1 = B_8C2EDFAC->task[1];
    t2 = B_8C2EDFAC->task[2];
    switch (task->user_int) {
    case 0:
        B_8C2EDFAC->mask = tex_slot_load_afs(8, 10, 29);
        file_065b90(B_8C2EDFAC->mask, 1);
        B_8C2EDFAC->mask |= mask = tex_slot_load_afs(8, 12, 26);
        file_065b90(mask, 1);
        load_pos_file(D_8C08D2A0, 27);
        task->user_int = 1;
        break;
    case 1:
        if (file_load_done(B_8C2EDFAC->mask) != 1) {
            break;
        }
        sprite_anim_bind(D_8C079328, D_8C079330, 26);
        t0 = task_create(0, 0, 0, 0, 1, 26, 3, 0);
        B_8C2EDFAC->task[0] = t0;
        ((FieldObj *)t0->obj)->f5C = 0;
        t0->pos.x = 64.0f;
        t0->pos.y = 64.0f;
        t0->pos.z = -50.0f;
        sprite_set_frame(t0, 10);
        t2 = task_create(0, 0, 0, 0, 1, 26, 3, 0);
        B_8C2EDFAC->task[2] = t2;
        ((FieldObj *)t2->obj)->f5C = 0;
        ((FieldObj *)t2->obj)->f4C = 0.5f;
        t2->pos.x = t0->pos.x;
        t2->pos.y = t0->pos.y;
        t2->pos.z = t0->pos.z - 5.0f;
        sprite_set_frame(t2, 11);
        t1 = task_create(0, 0, 0, 0, 1, 29, 3, 0);
        B_8C2EDFAC->task[1] = t1;
        ((FieldObj *)t1->obj)->f5C = 0;
        t1->scale.x = 2.5f;
        t1->scale.y = 2.5f;
        t1->scale.z = 0.0f;
        ((FieldObj *)t1->obj)->f40 = 0.4f;
        ((FieldObj *)t1->obj)->f44 = 0.4f;
        ((FieldObj *)t1->obj)->f48 = 0.4f;
        t1->pos.z = -60.0f;
        B_8C2EDFAC->menu[0] = 1;
        B_8C2EDFAC->fade_color = 0;
        B_8C2EDFAC->fade = 0.0f;
        if (sys_0707a4() & 1) {
            task->user_int = 6;
        } else {
            task->user_int = 3;
            sys_07077c(1);
        }
        break;
    case 2:
        break;
    case 3:
        if ((B_8C2EF608.cur->held & 0x10) && (B_8C2EF608.cur->held & 0x20)) {
            movie_play_afs(0, 14, 1, D_8C079338);
        } else {
            movie_play_afs(0, 14, 4, D_8C079344);
        }
        movie_07257e(0, 0);
        movie_07271c(0, 1);
        movie_0726b4(0, 1);
        task->user_int = 4;
        break;
    case 4:
        if (movie_is_playing(0) == 2) {
            if (B_8C2EF608.cur->pressed & 0x60E) {
                task->user_int = 5;
                B_8C2EDFAC->fade = 0.0f;
            }
        } else if (movie_is_playing(0) == 0) {
            task->user_int = 6;
            B_8C2EDFAC->fade = 1.0f;
        }
        break;
    case 5:
        B_8C2EDFAC->fade += 0.05f;
        if (B_8C2EDFAC->fade >= 1.0f) {
            B_8C2EDFAC->fade = 1.0f;
            movie_0726b4(0, 0);
            movie_0725d2(0);
            task->user_int = 6;
        }
        movie_07267c(0, -(B_8C2EDFAC->fade * 300.0f));
        break;
    case 6:
        field_04a14c(1);
        B_8C2EDFAC->fade -= 0.05f;
        if (B_8C2EDFAC->fade <= 0.0f) {
            B_8C2EDFAC->fade = 0.0f;
            task->user_int = 8;
        }
        break;
    case 8:
        B_8C2EDFAC->timer = 750;
        task->user_int = 9;
    case 9:
        x = 320;
        y = 344;
        z = -10;
        col = ((int)(njCos((float)(B_8C555CE8 * 6) * 65536.0f / 360.0f) * 63.0f) + 180) << 24 | 0xB0B0B0;
        sprite_create_child_a(26, 3, x, y, z + 1, col);
        sprite_create_child_a(26, 9, 444.0f, 424.0f, z + 1, 0xFFFFFFFF);
        if ((B_8C2EF608.cur->pressed & 8) && (B_8C2EF608.cur->held & 0x606) != 0x606) {
            se_play(53);
            B_8C555CFC &= ~2;
            task->user_int = 10;
        } else {
            if (B_8C2EDFAC->timer-- == 0) {
                task->user_int = 7;
            }
        }
        break;
    case 7:
        if (B_8C2EDFAC->fade == 1.0f) {
            task->user_int = 3;
            B_8C2EDFAC->fade = 0.0f;
            field_04a14c(0);
        } else {
            if ((B_8C2EDFAC->fade += 0.125f) > 1.0f) {
                B_8C2EDFAC->fade = 1.0f;
            }
        }
        break;
    case 10:
        if (save_vmu_info(0) == 1 || save_vmu_info(1) == 1) {
            B_8C2EDFAC->menu[0] = 1;
        } else {
            B_8C2EDFAC->menu[0] = 0;
        }
        task->user_int = 11;
        break;
    case 11:
        n = 3;
        menu_05890c(&B_8C2EDFAC->menu[0], 3, 0, n - 1);
        field_04a1a8();
        if ((B_8C2EF608.cur->pressed & 8) || (B_8C2EF608.cur->pressed & 4)) {
            switch (B_8C2EDFAC->menu[0]) {
            case 0:
                se_play(44);
                task->user_int = 14;
                B_8C2EDFAC->fade = 1.0f;
                B_8C2EDFAC->fade_color = 0xFFFFFF;
                break;
            case 1:
                se_play(0x81);
                task->user_int = 13;
                B_8C2EDFAC->save_state = -1;
                break;
            case 2:
                se_play(0x81);
                B_8C2EDFAC->menu[4] = B_8C2EDF68.f10;
                task->update = title_04af84;
                break;
            }
        } else if (B_8C2EF608.cur->pressed & 2) {
            task->user_int = 8;
            B_8C555CFC |= 2;
        }
        break;
    case 14:
        if (B_8C2EDFAC->fade <= 0.0f) {
            B_8C2EDFAC->fade = 0.0f;
            task->update = field_04a05c;
        } else {
            int r[4];
            int c;

            c = (int)B_8C2EDFAC->fade << 24 | 0xFFFFFF;
            B_8C2EDFAC->fade -= 0.05f;
            if (B_8C2EDFAC->fade < 0.0f) {
                B_8C2EDFAC->fade = 0.0f;
            }
            ((FieldObj *)t1->obj)->f40 = B_8C2EDFAC->fade;
            ((FieldObj *)t1->obj)->f44 = B_8C2EDFAC->fade;
            ((FieldObj *)t1->obj)->f48 = B_8C2EDFAC->fade;
            ((FieldObj *)t2->obj)->f40 = B_8C2EDFAC->fade;
            ((FieldObj *)t2->obj)->f44 = B_8C2EDFAC->fade;
            ((FieldObj *)t2->obj)->f48 = B_8C2EDFAC->fade;
            ((FieldObj *)t0->obj)->f40 = B_8C2EDFAC->fade;
            ((FieldObj *)t0->obj)->f44 = B_8C2EDFAC->fade;
            ((FieldObj *)t0->obj)->f48 = B_8C2EDFAC->fade;
        }
        break;
    case 13:
        if (B_8C2EDFAC->save_state < 0) {
            saveload_create(&B_8C2EDFAC->save_state, 0);
            B_8C2EDFAC->save_state = 0;
        } else if (B_8C2EDFAC->save_state != 0) {
            if (B_8C2EDFAC->save_state == 2) {
                short a;
                short b;

                saveload_05eb74(B_8C2EF3EC, &a, &b);
                sys_067168(a, b);
                se_play(44);
                task->user_int = 14;
                B_8C2EDFAC->fade = 1.0f;
                B_8C2EDFAC->fade_color = 0xFFFFFF;
            } else {
                task->user_int = 11;
            }
        }
        break;
    }
    if (B_8C2EDFAC->fade != 0.0f) {
        int c;

        c = ((int)(B_8C2EDFAC->fade * 255.0f) << 24) + B_8C2EDFAC->fade_color;
        rect[0] = 0;
        rect[1] = 0;
        rect[2] = 640;
        rect[3] = 480;
        draw_rect_4color(rect, 0.0f, c, c, c, c);
    }
    B_8C2EDFAC->frame++;
    if (t2 != 0) {
        ((FieldObj *)t2->obj)->f4C = njCos((float)(B_8C2EDFAC->frame * 3) * 65536.0f / 360.0f) * 0.15f + 0.35f;
    }
}
/* NEAR 28: register allocation only. From rect.y1 on the original reuses r3 (just used for w)
 * where ours keeps it and takes r1/r0; later loads swap r2/r3. A Rect struct (instead of
 * int[4]) fixed the y0 reuse. Tried: y1/x1 operand orders, statement order. Not a file-head
 * effect (same result as the first function of a file). */
void title_04acc4(void)
{
    int i;
    int unused;
    int x;
    int y;
    int w;
    int h;
    int z;
    int n;
    int dy;
    int sel;
    IRect rect;
    unsigned int col[8];
    unsigned int c1;
    unsigned int c0;

    n = 2;
    dy = 20;
    sel = B_8C2EDFAC->menu[1];
    w = 300;
    h = n * dy + 10;
    x = 320 - w / 2;
    y = 384 - h / 2;
    z = -20;
    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = x + w;
    rect.y1 = y + h;
    menu_059338(&rect, z - 2, 1, 0xFF010101);
    y += 2;
    for (i = 0; i < 8; i++) {
        col[i] = 0xFF505050;
    }
    col[sel] = ((int)(njCos((float)(B_8C555CE8 * 6) * 65536.0f / 360.0f) * 63.0f) + 192) << 24 | 0xFFFFFF;
    sprite_create_child_a(26, 5, x, y, z + 1, col[0]);
    sprite_create_child_a(26, 8, x + 80, y + dy, z + 1, col[1]);
    if (B_8C2EDFAC->menu[4]) {
        c1 = 0xFF505050;
        c0 = 0xFFFFFFFF;
    } else {
        c1 = 0xFFFFFFFF;
        c0 = 0xFF505050;
    }
    sprite_create_child_a(26, 6, x + 112, y, z, c1);
    sprite_create_child_a(26, 7, x + 208, y, z, c0);
    if (n > 2) {
        for (i = 2; i < n; i++) {
            draw_ascii_string(D_8C08B218[i], x, i * dy + y, z, col[i]);
        }
    }
}
void title_04af84(Task *task)
{
    int n;
    int mode;

    n = 2;
    if (menu_05890c(&B_8C2EDFAC->menu[1], 3, 0, n - 1) == 0) {
        switch (B_8C2EDFAC->menu[1]) {
        case 0:
            menu_05890c(&B_8C2EDFAC->menu[4], 4, 0, 1);
            break;
        }
        sound_06f920(B_8C2EDFAC->menu[4]);
    }
    field_04a1a8();
    title_04acc4();
    if (B_8C2EF608.cur->pressed & 4) {
        switch (B_8C2EDFAC->menu[1]) {
        case 3:
            break;
        case 4:
            break;
        case 0:
            break;
        case 2:
            se_play(0x81);
            task->update = title_04b32c;
            break;
        case 1:
            se_play(0x81);
            field_04a14c(0);
            task->update = title_04b0c8;
            break;
        }
    } else if (B_8C2EF608.cur->pressed & 2) {
        syCfgGetSoundMode(&mode);
        if (mode == 0) {
            if (B_8C2EDF68.f10 == 0) {
                syCfgSetSoundMode(1);
            }
        } else if (B_8C2EDF68.f10 == 1) {
            syCfgSetSoundMode(0);
        }
        task->update = title_update;
        se_play(0x82);
    }
}
void title_04b0c8(Task *task)
{
    TextDesc desc;
    int lw;
    int pad;

    if (B_8C2EF608.cur->pressed & 2) {
        se_play(0x82);
        task->update = title_04af84;
        field_04a14c(1);
        return;
    }
    desc.x = 116.0f;
    desc.y = 192.0f;
    desc.z = -10.0f;
    desc.f0C = 1;
    desc.color = 0xFFFFFFFF;
    desc.scale = 1.0f;
    lw = 18;
    pad = 8;
    {
        IRect r;

        r.x0 = desc.x - pad;
        r.y0 = desc.y - pad;
        r.x1 = desc.x + lw * 24 + pad;
        r.y1 = desc.y + pad + 48.0f;
        menu_059338(&r, -20.0f, 1, 0xC0020202);
    }
    print_text_wrapped_desc(D_8C08B214[0], &desc, lw);
    {
        float q[8];

        q[0] = 0.0f;
        q[1] = 0.0f;
        q[2] = 640.0f;
        q[3] = 480.0f;
        q[4] = q[5] = 0.0f;
        q[6] = 1.0f;
        q[7] = 1.0f;
        draw_sprite_uv_c(q, 27, -90.0f, 0xFFFFFFFF);
    }
}
void title_04b23c(void)
{
    int i;
    int k;
    int cnt;
    int x;
    int y;
    int z;
    int off;

    k = B_8C2EDFAC->menu[2] * 2 + 2;
    cnt = B_8C2F049C[k];
    x = 64;
    y = 64;
    z = -20;
    draw_ascii_string(D_8C08B220[B_8C2EDFAC->menu[2]], x, y, z, 0xFFFFFFFF);
    y += 24;
    menu_058c00(x, y + B_8C2EDFAC->menu[3] * 24, 192, 24);
    off = B_8C2EDFAC->f20[3] - B_8C2EDFAC->menu[3];
    for (i = 0; i < 14; i++) {
        if (i + off >= cnt) {
            break;
        }
        draw_ascii_string(B_8C2F0428[k][i + off], x, i * 24 + y, z, 0xFFFFFFFF);
    }
}
void title_04b32c(Task *task)
{
    int n;
    int v;
    int name;
    int afs;
    char *str;

    field_04a14c(0);
    n = 6;
    v = B_8C2EDFAC->menu[2];
    if (menu_05890c(&B_8C2EDFAC->menu[2], 4, 0, n - 1) == 0) {
        n = B_8C2F049C[B_8C2EDFAC->menu[2] * 2 + 2];
        menu_0589e4(&B_8C2EDFAC->menu[3], &B_8C2EDFAC->f20[3], 32, 16, 0, 13, 0, n - 1);
    }
    if (movie_is_playing(0) == 0) {
        title_04b23c();
    }
    if (v != B_8C2EDFAC->menu[2]) {
        B_8C2EDFAC->menu[3] = 0;
        B_8C2EDFAC->f20[3] = 0;
    }
    if (movie_is_playing(0) == 0) {
        if (B_8C2EF608.cur->pressed & 4) {
            name = B_8C2EDFAC->menu[2] * 3 + 13;
            v = B_8C2EDFAC->menu[2] * 2 + 2;
            str = B_8C2F0428[v][B_8C2EDFAC->f20[3]];
            afs = afs_find_by_name(name);
            if (afs < 0) {
                movie_play_file(0, name, str);
            } else {
                movie_play_afs(0, afs, B_8C2EDFAC->f20[3], str);
            }
            movie_07257e(0, 0);
            movie_07271c(0, 1);
        } else if (B_8C2EF608.cur->pressed & 2) {
            task->update = title_04af84;
            field_04a14c(1);
        }
    }
}
