/* master_create.c -- translation unit master_create (master), 0x8C047CE0-0x8C0481CC, 12 functions.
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

