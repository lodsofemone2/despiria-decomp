/* script_get_string.c -- translation unit script_get_string (script), 0x8C06810C-0x8C06E638, 156 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md.
 * The 0x37C counters are an int array (work[]): constant-index elements reuse a register that
 * already holds the scaled index (portrait_load `work[1] = ...` adds r3 = 4). */
/* link: islands */

#include "types.h"
#include "task.h"

/* the message-window descriptor (0x48 bytes), templates at D_8C08BE30 */
typedef struct MsgWinDesc {
    float x;                     /* 0x00 */
    float y;                     /* 0x04 */
    char pad08[0x34 - 0x08];
    int vertical;                /* 0x34 */
    char pad38[0x3C - 0x38];
    void *text;                  /* 0x3C */
    char pad40[0x48 - 0x40];
} MsgWinDesc;

/* one glyph quad for a typed-text object (32 bytes) */
typedef struct Glyph {
    float x0;                    /* 0x00 */
    float y0;                    /* 0x04 */
    float x1;                    /* 0x08 */
    float y1;                    /* 0x0C */
    float uv[4];                 /* 0x10: font_glyph_uv */
} Glyph;

typedef struct GlyphObj {
    char pad00[0x64];
    Glyph g;                     /* 0x64 */
} GlyphObj;

typedef struct Rect {
    int x, y, w, h;
} Rect;

/* the field task's work (g_field_task->work) */
typedef struct FieldWork {
    int state;                   /* 0x00 */
    char pad04[0x24 - 0x04];
    char *map_name;              /* 0x24 */
    int map_file;                /* 0x28 */
    int map_entry;               /* 0x2C */
    int f30;                     /* 0x30 */
    char pad34[0x48 - 0x34];
    int nav_set;                 /* 0x48 */
    unsigned int nav_mask;       /* 0x4C */
    short link_a[4];             /* 0x50 */
    short link_b[4];             /* 0x58 */
    char pad60[0x68 - 0x60];
    unsigned int f68;            /* 0x68 */
} FieldWork;

typedef struct MasterGlobals {
    int state;                   /* 0x00 8C2EDF68 g_master_state */
    Task *field_task;            /* 0x04 g_field_task */
    Task *battle_task;           /* 0x08 */
    unsigned int movie_flags;    /* 0x0C 8C2EDF74 */
} MasterGlobals;

extern MasterGlobals B_8C2EDF68;

/* portrait placement (12 bytes), presets at D_8C08C004 */
typedef struct PortraitPos {
    short x;                     /* 0x00 */
    short y;                     /* 0x02 */
    float sx;                    /* 0x04 */
    float sy;                    /* 0x08 */
} PortraitPos;

/* work of the portrait fade-out task (script_06cb5a) */
typedef struct FadeWork {
    int pad00;
    Task **owner;                /* 0x04 */
    int pad08;
    int alpha;                   /* 0x0C: percent */
    int frames;                  /* 0x10 */
} FadeWork;

/* sprite parameters of a portrait effect (FxWork.u.spr) */
typedef struct FxSprite {
    short w, h;                  /* 0x00 */
    short cx, cy;                /* 0x04 */
    short u, v;                  /* 0x08 */
    short uw, vh;                /* 0x0C */
    short slot;                  /* 0x10 */
    short f12;                   /* 0x12 */
} FxSprite;

/* portrait effect work, script_06c53c */
typedef struct FxWork {
    int pad00[2];
    int f08;                     /* 0x08 */
    union {
        FxSprite spr;            /* 0x0C: types 1, 2 */
        struct {
            int x, y;            /* 0x0C: type 3 (move) */
            int dx, dy;          /* 0x14 */
            int f1c;             /* 0x1C */
        } mv;
    } u;
    int f20;                     /* 0x20 */
    int f24;                     /* 0x24 */
    int f28;                     /* 0x28 */
    int f2c;                     /* 0x2C */
    int f30;                     /* 0x30 */
    int ang[5];                  /* 0x34 */
} FxWork;

/* g_tex_slots (40 bytes each) */
typedef struct TexSlotS {
    int f00, f04, f08;
    FxSprite *spr;               /* 0x0C */
    int f10, f14;
    int nspr;                    /* 0x18 */
    int pad1c[3];
} TexSlotS;

extern TexSlotS g_tex_slots[];

/* story flags, game variables and item counts: g_story_flags (0x8C2EF084) */
typedef struct GdFlags {
    unsigned char story[256];    /* 0x000 */
    int gvars[8];                /* 0x100 */
    int items[144];              /* 0x120 */
    unsigned int mode_bits;      /* 0x360: g_mode_bits */
    int playtime;                /* 0x364 */
    int f368;                    /* 0x368 */
    unsigned short bits[64];     /* 0x36C */
} GdFlags;

extern GdFlags g_story_flags;

/* one party character record (62 bytes), menu_b_8C2EDFB0.chars[] */
typedef struct GdChar {
    short id;                    /* 0x00 */
    short f02, f04, f06;
    short hpmax;                 /* 0x08 */
    short hp;                    /* 0x0A */
    short mpmax;                 /* 0x0C */
    short mp;                    /* 0x0E */
    short f10[21];
    short f3a;                   /* 0x3A */
    short f3c;
} GdChar;

/* the game data (menu_b_8C2EDFB0), see src/gamedata */
typedef struct GameData {
    int f00;                     /* 0x00 */
    short level;                 /* 0x04 */
    short f06, f08, f0a, f0c;
    short f0e;                   /* 0x0E */
    short f10, f12;
    unsigned int exp;            /* 0x14 */
    int money;                   /* 0x18 */
    short f1c, f1e, f20, f22;
    unsigned char found[9];      /* 0x24 */
    char pad2d;
    unsigned short count;        /* 0x2E */
    short party[6];              /* 0x30 */
    short reserve[2];            /* 0x3C */
    unsigned char dict[150];     /* 0x40 */
    GdChar chars[66];            /* 0xD6 */
} GameData;

extern GameData menu_b_8C2EDFB0;

/* message layouts (8 bytes), D_8C08BEC0 */
typedef struct MsgLayout {
    short x;                     /* 0x00 */
    short y;                     /* 0x02 */
    short style;                 /* 0x04: index into D_8C08BE30 */
    short flags;                 /* 0x06: 1 = no wait, 2 = centred */
} MsgLayout;

/* the same templates as read by script_label_show (direction as a short) */
typedef struct LabelDesc {
    int pad00[13];
    short vertical;              /* 0x34 */
    short pad36;
    int pad38[4];
} LabelDesc;

/* popup_text_create's argument */
typedef struct PopupText {
    char *text;                  /* 0x00 */
    short win;                   /* 0x04 */
    short vertical;              /* 0x06 */
} PopupText;

extern MsgWinDesc D_8C08BE30[];
extern char D_8C08BFC0[];
extern char D_8C08BFCB[];
extern Task *B_8C386560;         /* item message icon task */
extern Rect B_8C386564;          /* item message box */
extern int B_8C386574;           /* icon texture load mask */
extern Task *g_task_list;
extern int D_8C08BFD8[];         /* button masks for sc_check_button */
extern int B_8C2EF3EC;           /* save slot */
extern int B_8C386578;           /* save menu result */
extern int B_8C38657C;           /* load menu result */
extern Rect B_8C386580;          /* choice box */
extern char *B_8C386590;         /* saved field position */
extern int B_8C386594;
extern float B_8C386598;
extern int B_8C38659C;
extern char B_8C3865A0[];        /* position file buffer */
extern int B_8C446DA0;           /* position file load mask */
extern char **script_b_8C2F0428[]; /* map names per area */
extern int script_b_8C446DA4;    /* portrait texture load mask */
extern int script_b_8C446DA8;    /* portrait: replacing / map flip */
extern u32 g_flash_color;
extern float g_flash_alpha;
extern PortraitPos D_8C08C004[]; /* portrait presets */
extern char **B_8C2F042C[];      /* movie names per area */
extern int sc_b_8C2EBA28;        /* encounter set for the movie */
extern int B_8C2EBA24;
extern int B_8C2EBA2C;
extern int D_8C08BE14[];         /* encounter base per area */
extern int B_8C446DAC;           /* movie_wait: frames to wait */
extern int B_8C446DB0;           /* wait_movie: frames to wait */
extern int B_8C446DB4;           /* background model load mask */
extern short g_memory_roster[];
extern unsigned int menu_b_8C555CE8;  /* frame counter (random seed) */
extern int battle_b_8C2EB9E0;    /* battle id */
extern int B_8C2EBA30;
extern int B_8C2EBA34;
extern Task *B_8C446DB8;         /* shop task */
extern int g_synth_done;
extern int B_8C446DC4;           /* level-up done */
extern int g_money;
extern short gamedata_b_8C2EDFBE;
extern char D_8C07A8B0[];        /* stat change format */
extern int B_8C446DC8;           /* party menu result */
extern int g_soft_reset;
extern int battle_b_8C446DCC;     /* AI log count */
extern int B_8C2EB9C4;           /* battle AI state */
extern int B_8C2EB9C8;
extern int battle_b_8C2EB9D0;
extern int B_8C2EB9D4;
extern int battle_b_8C2EB9D8;    /* enemy group */
extern void *B_8C2EB9DC;         /* enemy message text */
/* AI candidate lists (-1 terminated) and their lengths: one struct at 8C452950 */
typedef struct AiLists {
    short l950[6];
    short l95c[3];
    short l962[3];
    short l968[7];
    short l976[7];
    short l984[7];
    short l992[7];
    short n9a0;
    short n9a2;
    short n9a4;
    short n9a6;
    short n9a8;
} AiLists;
extern AiLists battle_b_8C452950;
extern char *D_8C08C058[];       /* AI command names (from 130) */
extern char *D_8C08C244[];       /* AI error messages */
extern short B_8C2EC6F8;         /* battle turn */
typedef struct AiState {
    unsigned int flags[2];       /* 8C2EBA38: 64 flags */
    unsigned char vars[16];      /* 8C2EBA40 */
} AiState;

extern AiState B_8C2EBA38;
extern int B_8C452A34;           /* AI iterator: position */
extern int B_8C452A38;           /* target set */
extern int B_8C452A3C;           /* mode */
extern char D_8C08BFB0[];        /* 12-byte placeholder text prefix */
extern char D_8C08BFBC[];        /* its 4-byte replacement */
extern MsgLayout D_8C08BEC0[];

typedef struct Rgba8 {
    unsigned char r, g, b, a;
} Rgba8;

/* a model object (Task.obj) */
typedef struct ObjWork {
    char pad00[0x4C];
    float alpha;                 /* 0x4C */
    int kind;                    /* 0x50 */
    int pad54[2];
    int f5c;                     /* 0x5C */
    int f60;                     /* 0x60 */
    Rgba8 col;                   /* 0x64 */
    float sx;                    /* 0x68 */
    float sy;                    /* 0x6C */
    float f70;                   /* 0x70 */
    char pad74[0xA0 - 0x74];
    float fa0;                   /* 0xA0 */
    short fa4;                   /* 0xA4 */
} ObjWork;

/* the choice menu task's work (0x40 bytes) */
typedef struct ChoiceWork {
    short x;                     /* 0x00 */
    short y;                     /* 0x02 */
    int width;                   /* 0x04: widest item, characters */
    void *items[10];             /* 0x08 */
    short count;                 /* 0x30 */
    short sel;                   /* 0x32 */
    short cancel;                /* 0x34: 1 = B cancels */
    short pad36;
    float anim;                  /* 0x38: box open 0..1 */
} ChoiceWork;

/* print_text_desc's descriptor */
typedef struct TextDesc {
    float x;                     /* 0x00 */
    float y;                     /* 0x04 */
    float z;                     /* 0x08 */
    int f0c;                     /* 0x0C */
    u32 col;                     /* 0x10 */
    int f14;                     /* 0x14 */
} TextDesc;

typedef struct MsgWin {
    Task *task;                  /* 0x00 */
    Task *task2;                 /* 0x04 */
} MsgWin;

/* work of a message-window move effect (script_06ca88) */
typedef struct MsgFxWork {
    MsgWin *win;                 /* 0x00 */
    int f04;
    int count;                   /* 0x08 */
    int dx;                      /* 0x0C */
    int dy;                      /* 0x10 */
} MsgFxWork;

/* SC01 file header: offsets from the file start */
typedef struct ScHeader {
    char magic[4];               /* 0x00 'SC01' */
    int code;                    /* 0x04 */
    int f08;                     /* 0x08 */
    int labels;                  /* 0x0C */
    int str_index;               /* 0x10 */
    int str_data;                /* 0x14 */
} ScHeader;

/* battle-AI command log entry (32 bytes), B_8C446DD0 */
typedef struct AiLog {
    short cmd;                   /* 0x00 */
    char name[14];               /* 0x02 */
    short args[4];               /* 0x10 */
    short res[4];                /* 0x18 */
} AiLog;

extern AiLog B_8C446DD0[];

/* a battle-AI candidate (8 bytes): lists of 9 filled by battle_ai_06e334 / sound_06e542 */
typedef struct AiCand {
    int id;                      /* 0x00: -1 ends the list */
    float d;                     /* 0x04 */
} AiCand;

extern AiCand sc_b_8C4529AC[];   /* AI iterator candidates */

/* battle unit (0x194 bytes), battle_0327ce */
typedef struct BtlUnit {
    char pad000[0x0C];
    short f0c, f0e, f10;         /* 0x00C */
    short pad012[6];
    short f1e, f20, f22;         /* 0x01E */
    short pad024[55];
    short f92;                   /* 0x092 */
    short pad094[20];
    short fbc;                   /* 0x0BC */
    short pad0be[19];
    short fe4;                   /* 0x0E4 */
    short pad0e6;
    short fe8;                   /* 0x0E8 */
    short pad0ea[11];
    short f100, f102, f104, f106; /* 0x100 */
} BtlUnit;

/* enemy table entry (44 bytes), *battle_b_8C6F4888 */
typedef struct EnemyData {
    char pad00[0x12];
    short f12;                   /* 0x12 */
    short f14;                   /* 0x14 */
    short f16;
    short f18;                   /* 0x18 */
    short f1a;                   /* 0x1A */
    short f1c;                   /* 0x1C */
    char pad1e[0x2C - 0x1E];
} EnemyData;

/* ability table entry (88 bytes), *g_abidata */
typedef struct AbiData {
    char pad00[0x14];
    short f14;                   /* 0x14 */
    short f16;                   /* 0x16 */
    char pad18[0x3A - 0x18];
    short f3a;                   /* 0x3A */
    short pad3c[2];
    short f40;                   /* 0x40 */
    short f42;                   /* 0x42 */
    char pad44[0x54 - 0x44];
    short f54;                   /* 0x54 */
    short pad56;
} AbiData;

extern EnemyData *battle_b_8C6F4888;
extern AbiData *g_abidata;

/* script context (0x4CC bytes), include/script.h ScriptCtx */
typedef struct Script {
    short event;                 /* 0x000 */
    short entry;                 /* 0x002 */
    struct ScHeader *file;       /* 0x004: the loaded SC01 file */
    short *pc;                   /* 0x008 */
    void *labels;                /* 0x00C */
    unsigned short *code;        /* 0x010 */
    void *f014;                  /* 0x014 */
    unsigned short *str_index;   /* 0x018 */
    unsigned short *str_data;    /* 0x01C */
    int var[10];                 /* 0x020: v9 = command result */
    char pad048[0x60 - 0x48];
    int args[64];                /* 0x060 */
    int argc;                    /* 0x160 */
    int flags;                   /* 0x164: bit0 wait, bit1 yield */
    short f168;                  /* 0x168 */
    short f16a[2];
    short f16e[257];             /* 0x16E */
    int f370;                    /* 0x370 */
    unsigned int cmd_step;       /* 0x374 */
    unsigned short area;         /* 0x378 */
    short pad37a;
    int work[4];                 /* 0x37C: per-command counters, [0] wait */
    Task *portrait[8];           /* 0x38C */
    MsgWin msgwin[8];            /* 0x3AC */
    Task *bg;                    /* 0x3EC: background model */
    Task *choice;                /* 0x3F0 */
    Task *fade;                  /* 0x3F4: screen fade task */
    Task *letterbox;             /* 0x3F8 */
    struct { short x, y; } slot_pos[50]; /* 0x3FC: 1/256 of the map */
    int ctx_param;               /* 0x4C4 */
    int f4c8;                    /* 0x4C8 */
} Script;

typedef struct PadState {
    int pad00;
    int held;                    /* 0x04 */
    int pad08;
    int buttons;                 /* 0x0C: pressed this frame */
    int pad10;
    int repeat;                  /* 0x14 */
} PadState;

/* g_pad: a struct member (the original reloads its pool address at every access) */
typedef struct PadGlobals {
    PadState *cur;               /* 8C2EF608 g_pad */
} PadGlobals;

extern PadGlobals B_8C2EF608;

void task_kill(Task *task);
Task *task_create(int prio, int size, int a, int b, int c, int d, int e, int f);
void gd_var_set(int var, int value);
int gamedata_04d200(void);
Task *party_menu_create(int *result);
void gd_money_add(int n);
void gd_exp_add(int n);
void gamedata_04c1a8(int a);
int gamedata_04ccac(int a);
Task *shop_create(int shop, int rate);
Task *synth_create(int *result);
void exp_popup_show(int n);
int levelup_create(int *result);
void levelup_051780(Vec3f *pos, char *s, unsigned int col, int frames);
void levelup_051488(void);
int sprintf(char *buf, const char *fmt, ...);
int abs(int n);
int gd_var_get(int var);
int gd_item_get(int item);
void gd_item_set(int item, int n);
void srand(unsigned int seed);
void text_measure(void *text, int *w, int *h);
void *msgwin_create(MsgWinDesc *desc);
int msgwin_is_done(void *win);
void script_06cbcc(MsgWin *win);
char *util_074088(int id);
int script_06ccca(char *s);
void script_06cc3c(short w, short h, short *pos);
int tex_slot_load_afs(int afs, int entry, int slot);
int file_load_done(int mask);
int se_play(short id);
void se_play_on(short id, int ch);
void se_stop_all(void);
void se_stop(short id);
void bgm_play(int id, int ch);
void bgm_stop(int ch);
void bgm_volume_fade(int ch, int vol, int frames);
void bgm_set_volume(int ch, int vol);
void sound_06ee1c(short ch, int a, int b);
void sound_06ee54(short ch, int a, int b);
void sound_06ee98(short ch, int a, int b);
void sound_06ef06(short ch, int a, int b);
void sound_06ef5c(short ch, int a, int b);
void sound_06efb0(short ch, int a, int b);
void objdraw_04e0f4(unsigned int c);
void letterbox_open(Task *t, int frames, int a, int b);
void letterbox_close(Task *t, int frames);
void gd_item_add(int item, int n);
void print_text_c(char *s, int x, int y, int a, int col);
void menu_0593d4(int *rect, int a, u32 c0, u32 c1, u32 c2, u32 c3);
void script_067ffc(Script *sc);
void sys_071a00(int a);
void field_0478b4(Task *t);
unsigned int color_rgba_to_argb(unsigned int c);
int print_text_wrapped_center(void *s, int x, int y, int a, int b, unsigned int col, int width);
void menu_059338(Rect *rect, float z, int style, unsigned int col);
int font_glyph_uv(int font, char *p, Glyph *g);
void field_04785c(Task *t);
void sc_wait_button(Script *sc);
Task *saveload_create(int *result, int mode);
void saveload_05eb74(int slot, short *event, short *entry);
unsigned long strlen(const char *s);
int script_06cc90(short *s);
void menu_059414(int *rect, float z, int style, u32 col, float scale);
void print_text_desc(void *s, TextDesc *desc);
int random_range(int lo, int hi);
void field_049ec6(void);
void tex_upload_from_file(char *buf, int type, int slot, int b);
char *strcpy(char *dst, const char *src);
void util_073504(char *s, char c);
int afs_find_by_name(int id);
int file_load_name(int afs, char *name, void *dest, int size, int param);
int file_load_afs(int afs, int entry, void *dest, int size, int param);
int script_06cd00(unsigned int area);
int util_0734bc(char *s);
int script_06cd34(int slot);
int script_06cd48(int slot);
void script_06cc10(Task **t);
int tex_slot_load_file(int file, char *name, int slot);
void file_065b90(int mask, int a);
void file_065bc4(int mask, int a);
void movie_07271c(int a, int b);
int tex_slot_width(int slot);
void tex_slot_free(int slot);
void sys_066494(int slot);
void script_06cb5a(Task *t);
int movie_play_file(int ch, int file, char *name);
int movie_play_afs(int ch, int afs, int entry, char *name);
void movie_0726b4(int ch, int a);
void movie_0726e8(int ch, int a);
int movie_is_playing(int ch);
int movie_state(int ch);
void movie_07257e(int ch, int a);
int movie_0724f0(int ch);
int encounter_050f84(int id);
int script_06cd1e(unsigned int area);
void field_turn_to(Task *t, float angle, int speed);
int field_049e96(void);
void fade_set_rect(Task *t, float *rect);
void fade_retarget(Task *t, int frames, int r, int g, int b, int a);
int model_slot_load0(int id, int a);
Task *model_create(float scale, int a, Vec3f pos);
void model_slot_free(int slot);
int gamedata_04be04(int id);
int gamedata_04c25a(int slot);
void gamedata_04bd34(int slot, int id);
int gamedata_04c00a(void);
unsigned int util_0730f0(unsigned int a, unsigned int b, float t);
void sys_070584(int a, int b);
FxWork *script_06c53c(Task *t, int type);
int util_073780(int n);
int rand(void);
float njCos(int ang);
float njSin(int ang);
void script_06ca88(Task *t);
void script_bg_update(Task *t);
void script_06c6f0(Task *t);
void script_portrait_update(Task *t);
void script_06cb16(Task *t);
void *file_load_get_ptr(int mask);
void script_0676e0(Script *sc);
void script_ctx_init(Script *sc, int id);
void script_free(Script *sc);
void script_run(Script *sc);
void battle_ai_06ced2(void);
int battle_ai_load(Script *sc);
void battle_ai_update(Task *t);
void battle_ai_destroy(Task *t);
int sound_06e65a(int id);
int sound_06e682(int id);
int sound_06e740(int id);
int sound_06e768(int id, int i);
int sound_06e7bc(int i);
int util_074382(int c, int grp);
int sound_06e638(int id);
int battle_ai_06e334(int set, AiCand *dst);
void sound_06e542(int mode, AiCand *list);
void util_073b74(int a, int b, AiCand *pos);
void sound_06e918(int kind);
void sound_06e940(int tgt, int a);
int sound_06e902(void);
void sound_06e92c(int x);
int sound_06e6a4(int i);
int sound_06e6e0(int i);
int sound_06e71c(int i);
void error_report(int level, char *msg);
BtlUnit *battle_0327ce(int unit);
int util_074738(int group, int i);
int util_074708(int group, int i);
int util_074254(int idx);
int util_074312(int c);
short util_074338(int c);
int battle_0399c8(int i, int state);
void battle_ai_06d3d4(Script *sc, short *list);
int sound_06e832(int i);
void movie_072e7e(int src, Rgba8 *col);
void popup_text_create(PopupText *pt, int x, int y);
void field_046334(int a, int b, int c, int d, int e, int f);

void *script_get_string(Script *sc, int i)
{
    return sc->str_data + sc->str_index[i];
}

/* NEAR 7: case 2 `sc->work[0]--`: the original loads sc into r0 once (offset in r2, value in r3)
 * and stores through `add r0,r1`; ours puts sc in r3 and the offset in r0. ~35 forms tried
 * (fix/pool-placement list + fix2/script: (&x[0])[0]--, (*sc).work[0]--, work[(int)0], (void)x--,
 * -= 1U, -= (char)1, x = (int)(x - 1U) and other casts (all NEAR 34), x = -1 + x, volatile work[],
 * braced case 2, empty else / inverted if). Same family as battle_02dbd0's `f_085[2] |= 1`. */
void script_msg_show(Script *sc, int str, int layout, int win, int x, int y)
{
    MsgWinDesc desc;
    MsgLayout *lay;
    int flags;
    int w;
    int h;

    lay = &D_8C08BEC0[layout];
    flags = lay->flags;
    switch (sc->cmd_step) {
    case 0:
        desc = D_8C08BE30[lay->style];
        desc.text = script_get_string(sc, str);
        if (flags & 2) {
            text_measure(desc.text, &w, &h);
            if (desc.vertical == 1) {
                h = w;
                w = 1;
            }
            desc.x = lay->x - w * 24 / 2;
            desc.y = lay->y - h * 24 / 2;
        } else if (x != -1) {
            desc.x = x;
            desc.y = y;
        } else {
            desc.x = lay->x;
            desc.y = lay->y;
        }
        if (sc->msgwin[win].task) {
            script_06cbcc(&sc->msgwin[win]);
        }
        sc->msgwin[win].task = msgwin_create(&desc);
        if (flags & 1) {
            sc->flags = 2;
        } else {
            sc->flags = 3;
            sc->cmd_step = 1;
        }
        break;
    case 1:
        if (msgwin_is_done(sc->msgwin[win].task) == 1) {
            sc->cmd_step = 2;
            sc->work[0] = 45;
        }
        sc->flags |= 2;
        break;
    case 2:
        if (sc->work[0] > 0) {
            sc->work[0]--;
        }
        if (B_8C2EF608.cur->buttons & 6) {
            script_06cbcc(&sc->msgwin[win]);
            sc->flags ^= 1;
        } else if (sc->work[0] == 0 && (B_8C2EF608.cur->held & 2)) {
            script_06cbcc(&sc->msgwin[win]);
            sc->flags ^= 1;
        }
        sc->flags |= 2;
    }
}

void sc_msg(Script *sc)
{
    int win;

    if (sc->argc > 2) {
        win = sc->args[2];
    } else {
        win = 0;
    }
    script_msg_show(sc, sc->args[0], sc->args[1], win, -1, -1);
}

void sc_msg_at(Script *sc)
{
    int win;

    if (sc->argc > 4) {
        win = sc->args[4];
    } else {
        win = 0;
    }
    script_msg_show(sc, sc->args[2], sc->args[3], win, sc->args[0], sc->args[1]);
}

void sc_nop41(Script *sc)
{
}

void script_label_show(Script *sc, int str, int layout, int win, int x, int y)
{
    LabelDesc desc;
    PopupText pt;
    MsgLayout *lay;
    int w;
    int h;
    int i;
    char *p;

    lay = &D_8C08BEC0[layout];
    desc = ((LabelDesc *)D_8C08BE30)[lay->style];
    lay = &D_8C08BEC0[layout];
    pt.text = script_get_string(sc, str);
    pt.win = win;
    pt.vertical = desc.vertical;
    if (x == -1) {
        x = lay->x;
        y = lay->y;
    }
    p = pt.text;
    for (i = 0; i < 12; i++) {
        if (*p++ != D_8C08BFB0[i]) {
            break;
        }
    }
    if (i == 12) {
        p = pt.text;
        for (i = 0; i < 4; i++) {
            *p++ = D_8C08BFBC[i];
        }
    }
    if (lay->flags & 2) {
        text_measure(pt.text, &w, &h);
        if (pt.vertical == 1) {
            h = w;
            w = 1;
        }
        x -= w * 24 / 2;
        y -= h * 24 / 2;
    }
    popup_text_create(&pt, x, y);
}

void sc_label(Script *sc)
{
    script_label_show(sc, sc->args[0], sc->args[1], sc->args[2], -1, -1);
}

void sc_label_at(Script *sc)
{
    script_label_show(sc, sc->args[2], sc->args[3], sc->args[4], sc->args[0], sc->args[1]);
}

void sc_label_box(Script *sc)
{
    field_046334(sc->args[4], sc->args[5], sc->args[6], sc->args[7], sc->args[8], sc->args[9]);
    script_label_show(sc, sc->args[2], sc->args[3], 8, sc->args[0], sc->args[1]);
}

void sc_nop42(Script *sc)
{
}
Task *func_8c06871a(int *pos, int src)
{
    Task *t;
    ObjWork *w;
    Rgba8 col;

    movie_072e7e(src, &col);
    t = task_create(0, 116, 0, 0, 7, 0, 3, 0);
    ((ObjWork *)t->obj)->f5c = 1;
    w = t->obj;
    w->col.r = col.r;
    w->col.g = col.g;
    w->col.b = col.b;
    w->col.a = col.a;
    t->pos.x = pos[0];
    t->pos.y = pos[1];
    t->pos.z = -5.0f;
    w->sx = pos[2];
    w->sy = pos[3];
    w->f70 = 0.0f;
    return t;
}
/* NEAR: register rotation off by one from `sc->work[2] = pos[0]` on (r1/r2 swapped through the
 * rest of the function); tried a Pos16 struct, *pos, separate len/f380 assignment, len forms */
void script_item_message(Script *sc, int used)
{
    u32 col;
    int item;
    char *text;
    int se;
    short pos[2];
    int len;

    item = sc->args[0];
    if (used == 0) {
        text = D_8C08BFC0;
        se = 3;
    } else {
        text = D_8C08BFCB;
        se = 24;
    }
    switch (sc->cmd_step) {
    case 0:
        sc->work[0] = 30;
        sc->flags = 1;
        len = sc->work[1] = script_06ccca(util_074088(item));
        len += script_06ccca(text);
        script_06cc3c(len, 1, pos);
        sc->work[2] = pos[0];
        sc->work[1] = pos[0] + sc->work[1] * 24;
        sc->work[3] = 346;
        B_8C386574 = tex_slot_load_afs(2, item, 28);
        B_8C386564.x = pos[0] - 4;
        B_8C386564.y = sc->work[3] - 4;
        B_8C386564.w = len * 24 + 8;
        B_8C386564.h = 32;
        sc->cmd_step = 1;
        break;
    case 1:
        if (file_load_done(B_8C386574) == 1) {
            B_8C386560 = task_create(0, 0, 0, 0, 1, 28, 3, 0);
            B_8C386560->pos.x = 192.0f;
            B_8C386560->pos.y = 88.0f;
            B_8C386560->pos.z = 0.0f;
            B_8C386560->scale.x = 2.0f;
            B_8C386560->scale.y = 2.0f;
            B_8C386560->scale.z = 0.0f;
            ((ObjWork *)B_8C386560->obj)->f5c = 1;
            se_play(se);
            if (sc->argc == 2) {
                gd_item_add(item, sc->args[1]);
            }
            sc->cmd_step = 2;
        }
        break;
    case 2:
        if (--sc->work[0] == 0) {
            sc->cmd_step = 3;
        }
        break;
    case 3:
        if (B_8C2EF608.cur->buttons & 6) {
            sc->flags ^= 1;
            task_kill(B_8C386560);
        }
    }
    if (sc->cmd_step >= 2) {
        print_text_c(util_074088(item), sc->work[2], sc->work[3], 1, 0xFFFF8080);
        print_text_c(text, sc->work[1], sc->work[3], 1, -1);
        col = 0xB0010101;
        menu_0593d4(&B_8C386564.x, 1, col, col, col, col);
    }
    sc->flags |= 2;
}

void sc_item_get_msg(Script *sc)
{
    script_item_message(sc, 0);
}

void sc_item_used_msg(Script *sc)
{
    script_item_message(sc, 1);
}
/* NEAR 11: open problem 1 (`t != g_task_list`: original pool address in r1, local in r3); the
 * struct-member form of g_task_list changes nothing; t/next as block-scoped locals of the -2
 * branch (NEAR 11), `if (t != head) do { } while ((t = next) != head)` (NEAR 32) */
void sc_msg_close(Script *sc)
{
    int unused0;
    int a;
    int n;
    int i;
    int unused1;
    Task *t;
    Task *next;

    n = sc->argc;
    if (n == 0) {
        script_06cbcc(&sc->msgwin[0]);
        return;
    }
    for (i = 0; i < n; i++) {
        a = sc->args[i];
        if (a == -1) {
            script_067ffc(sc);
            sys_071a00(6);
            return;
        }
        if (a == -2) {
            i++;
            for (t = g_task_list->next; t != g_task_list; t = next) {
                next = t->next;
                if (t->obj == 0) {
                    continue;
                }
                if (((ObjWork *)t->obj)->kind == 8) {
                    t->update = field_0478b4;
                    t->f_03C = 1.0f / sc->args[i];
                    t->user_int = sc->args[i];
                }
            }
            sc->f370 = sc->args[i] + 1;
            sc->flags |= 2;
            return;
        }
        script_06cbcc(&sc->msgwin[a]);
    }
}

void sc_nop44(Script *sc)
{
}

void sc_nop45(Script *sc)
{
}

void sc_nop48(Script *sc)
{
    int unused;
    int a;

    a = sc->args[0];
}
void sc_msg_typed(Script *sc)
{
    int zero;
    int width;
    unsigned int col;
    int lines;
    Rect rect;
    void *text;
    struct { short x, y; } pos;
    int unused;

    zero = 0;
    text = script_get_string(sc, sc->args[0]);
    width = sc->args[1];
    col = color_rgba_to_argb(sc->args[2]);
    switch (sc->cmd_step) {
    case 0:
        sc->flags = 1;
        lines = (script_06ccca(text) - 1) / width + 1;
        script_06cc3c(width, lines, &pos.x);
        sc->work[1] = lines;
        sc->work[2] = pos.x;
        sc->work[3] = pos.y;
        sc->cmd_step = 1;
        break;
    case 1:
        sc_wait_button(sc);
    }
    print_text_wrapped_center(text, sc->work[2], sc->work[3], 0, zero, col, width);
    sc->flags |= 2;
    rect.x = sc->work[2] - 8;
    rect.y = sc->work[3] - 8;
    rect.w = sc->work[2] + width * 24 + 8;
    rect.h = sc->work[3] + sc->work[1] * 24 + 8;
    col = 0xC0020202;
    menu_059338(&rect, -5.0f, 1, col);
}

void sc_text_draw(Script *sc)
{
    Task *t;
    Glyph g;
    GlyphObj *obj;
    int size;
    int font;
    int delay;
    char *p;

    p = script_get_string(sc, sc->args[2]);
    size = 36;
    font = sc->args[3];
    g.x0 = sc->args[0];
    g.y0 = sc->args[1];
    g.y1 = g.y0 + size;
    for (delay = 0; *p; p += 2) {
        if (font_glyph_uv(font, p, &g) == 1) {
            g.x1 = g.x0 + size;
            t = task_create(0, 0, (int)field_04785c, 0, 8, 30, 3, 0);
            obj = t->obj;
            obj->g = g;
            t->user_int = delay;
            t->pos.z = -9.0f;
        }
        delay += sc->args[4];
        g.x0 += size;
    }
    sc->f370 = delay;
    sc->flags |= 2;
}
void sc_nop5a(Script *sc)
{
}

void sc_goto_event(Script *sc)
{
    sc->event = sc->args[0];
    sc->entry = sc->args[1];
    sc->flags = 0x22;
}

void sc_wait_button(Script *sc)
{
    if (B_8C2EF608.cur->buttons & 6) {
        sc->flags ^= 1;
    } else {
        sc->flags |= 1;
    }
    sc->flags |= 2;
}
void sc_check_button(Script *sc)
{
    if (sc->argc > 1) {
        if (B_8C2EF608.cur->held & D_8C08BFD8[sc->args[0]]) {
            sc->var[9] = 1;
            return;
        }
    } else {
        if (B_8C2EF608.cur->repeat & D_8C08BFD8[sc->args[0]]) {
            sc->var[9] = 1;
            return;
        }
    }
    sc->var[9] = 0;
}

void sc_save_menu(Script *sc)
{
    switch (sc->cmd_step) {
    case 0:
        B_8C386578 = 0;
        B_8C2EF3EC = sc->args[0];
        saveload_create(&B_8C386578, 1);
        sc->flags |= 1;
        sc->cmd_step = 1;
        break;
    case 1:
        if (B_8C386578) {
            sc->flags ^= 1;
        }
    }
    sc->flags |= 2;
}

void sc_load_menu(Script *sc)
{
    switch (sc->cmd_step) {
    case 0:
        B_8C38657C = 0;
        saveload_create(&B_8C38657C, 0);
        sc->flags |= 1;
        sc->cmd_step = 1;
        break;
    case 1:
        if (B_8C38657C) {
            if (B_8C38657C == 2) {
                saveload_05eb74(B_8C2EF3EC, &sc->event, &sc->entry);
                sc->flags = 0x22;
            } else {
                sc->flags ^= 1;
            }
        }
        break;
    }
    sc->flags |= 2;
}

void sc_nop5e(Script *sc)
{
}
void sc_choice_begin(Script *sc)
{
    Task *task;
    ChoiceWork *w;
    int i;

    task = sc->choice;
    if (task != 0) {
        task_kill(task);
    }
    task = task_create(1, 64, 0, 0, 9, 0, 3, 0);
    sc->choice = task;
    w = task->work;
    w->x = 0;
    w->y = 0;
    for (i = 0; i < 10; i++) {
        w->items[i] = 0;
    }
    w->count = 0;
    w->sel = 0;
    w->cancel = 0;
}
void sc_choice_add(Script *sc)
{
    Task *task;
    ChoiceWork *w;
    int unused;
    int i;

    if ((task = sc->choice) == 0) {
        return;
    }
    w = task->work;
    for (i = 0; i < sc->argc; i++) {
        if (w->count >= 10) {
            return;
        }
        w->items[w->count++] = script_get_string(sc, sc->args[i]);
    }
}
void sc_choice_run(Script *sc)
{
    Task *task;
    int unused;
    ChoiceWork *w;
    int i;
    u32 col;
    u32 selcol;
    int len;
    int maxw;
    int z;
    int old;
    TextDesc desc;
    struct { short x, y; } pos;

    maxw = 0;
    if ((task = sc->choice) != 0) {
        w = task->work;
        switch (sc->cmd_step) {
        case 0:
            for (i = 0; i < w->count; i++) {
                len = script_06cc90(w->items[i]);
                if (maxw < len) {
                    maxw = len;
                }
            }
            script_06cc3c(maxw, w->count, &pos.x);
            w->width = maxw;
            w->x = pos.x;
            w->y = pos.y;
            w->anim = 0.0f;
            if (sc->args[0] >= 1000) {
                w->cancel = 1;
                sc->args[0] -= 1000;
            }
            w->sel = sc->args[0] - 1;
            sc->flags |= 1;
            sc->cmd_step = 1;
            /* one comma expression: a SET_RECT-style macro in the original */
            B_8C386580.x = pos.x - 4, B_8C386580.y = pos.y - 4,
                B_8C386580.w = maxw * 24 + 8, B_8C386580.h = w->count * 24 + 8;
        case 1:
            if (w->anim < 1.0f) {
                break;
            }
            old = w->sel;
            if (B_8C2EF608.cur->repeat & 0x10) {
                w->sel--;
            }
            if (B_8C2EF608.cur->repeat & 0x20) {
                w->sel++;
            }
            if (w->sel >= w->count) {
                w->sel = 0;
            } else if (w->sel < 0) {
                w->sel = w->count - 1;
            }
            if (old != w->sel) {
                se_play(0x80);
            }
            selcol = 0xFFFFFFFF;
            if (B_8C2EF608.cur->buttons & 6) {
                if (B_8C2EF608.cur->buttons & 2) {
                    if (w->cancel == 1) {
                        sc->var[9] = 0;
                        sc->work[0] = 0;
                        se_play(0x82);
                    } else {
                        break;
                    }
                } else {
                    sc->var[9] = w->sel + 1;
                    se_play(0x81);
                    sc->work[0] = 22;
                }
                sc->cmd_step = 2;
            }
            break;
        case 2:
            if (sc->work[0]-- == 0) {
                sc->flags ^= 1;
                task_kill(task);
                sc->choice = 0;
            }
            if ((sc->work[0] >> 2) & 1) {
                selcol = 0xFFFFFFFF;
            } else {
                selcol = 0xFF808080;
            }
            break;
        }
        col = 0xC0010101;
        if (w->anim < 1.0f) {
            w->anim += 1.0f / 6.0f;
            if (w->anim >= 1.0f) {
                w->anim = 1.0f;
            }
        }
        z = -5;
        menu_059414(&B_8C386580.x, z - 2, 1, col, w->anim);
        if (w->anim == 1.0f) {
            desc.x = w->x;
            desc.y = w->y;
            desc.z = z;
            desc.f0c = 0;
            desc.col = 0xFFFFFFFF;
            for (i = 0; i < w->count; i++) {
                if (i == w->sel) {
                    col = selcol;
                } else {
                    col = 0xFF808080;
                }
                desc.x = w->x + (w->width - (int)strlen(w->items[i]) / 2) * 24 / 2;
                desc.y = w->y + i * 24;
                desc.col = col;
                print_text_desc(w->items[i], &desc);
            }
        }
        sc->flags |= 2;
    }
}
void sc_set_area(Script *sc)
{
    if (sc->args[0] < 0) {
        sc->var[9] = (sc->area - 1) / 2;
    } else {
        sc->area = sc->args[0] * 2 + 1;
    }
}

void sc_random(Script *sc)
{
    int lo;
    int hi;

    switch (sc->argc) {
    case 1:
        lo = 0;
        hi = sc->args[0];
        break;
    case 2:
        lo = sc->args[0];
        hi = sc->args[1];
        break;
    default:
        lo = -32768;
        hi = 32767;
    }
    sc->var[9] = random_range(lo, hi);
}

void sc_push_field_pos(Script *sc)
{
    Task *t;
    FieldWork *w;

    t = B_8C2EDF68.field_task;
    w = t->work;
    B_8C386590 = w->map_name;
    B_8C38659C = w->f30;
    B_8C386594 = w->map_file;
    B_8C386598 = t->rot.y;
}

void sc_pop_field_pos(Script *sc)
{
    Task *t;
    FieldWork *w;

    t = B_8C2EDF68.field_task;
    w = t->work;
    w->f30 = B_8C38659C;
    w->map_name = B_8C386590;
    w->map_file = B_8C386594;
    t->rot.y = B_8C386598;
    field_049ec6();
    sc->flags |= 2;
}

void sc_nav_mask_dirs(Script *sc)
{
    FieldWork *w;
    unsigned int mask;
    int i;

    w = B_8C2EDF68.field_task->work;
    mask = 0;
    for (i = 0; i < sc->argc; i++) {
        mask |= 1 << sc->args[i];
    }
    w->nav_mask = ~mask;
    w->nav_set = 1;
}

void sc_nav_set_links(Script *sc)
{
    int i;
    int unused;
    FieldWork *w;

    w = B_8C2EDF68.field_task->work;
    for (i = 0; i < sc->argc / 2; i++) {
        w->link_a[i] = sc->args[i * 2];
        w->link_b[i] = sc->args[(int)(i * 2 + 1)];
    }
}

void sc_set_slot_pos(Script *sc)
{
    int i;
    int slot;
    int unused0;
    int unused1;
    int z;

    for (i = 0; i < sc->argc; ) {
        slot = sc->args[i++];
        sc->slot_pos[slot].x = sc->args[i++];
        sc->slot_pos[slot].y = sc->args[i++];
        z = sc->args[i++];
    }
}

void sc_set_ctx_param(Script *sc)
{
    sc->ctx_param = sc->args[0];
}

void sc_wait_field_ready(Script *sc)
{
    FieldWork *w;

    w = B_8C2EDF68.field_task->work;
    if (w->state == 4) {
        sc->flags = 2;
    } else {
        sc->flags = 3;
    }
}

void sc_apply_pos(Script *sc)
{
    Task *t;
    FieldWork *w;

    tex_upload_from_file(B_8C3865A0, 5, 22, 0);
    t = B_8C2EDF68.field_task;
    t->rot.y = sc->args[0] * 1.25f;
    field_049ec6();
    w = t->work;
    w->f68 |= 1;
    sc->flags = 2;
}

void sc_wait_load(Script *sc)
{
    sc->flags = 3;
    if (!file_load_done(B_8C446DA0)) {
        return;
    }
    B_8C446DA0 = 0;
    sc->flags ^= 1;
}

void sc_load_pos(Script *sc)
{
    FieldWork *w;
    char buf[16];
    int idx;

    w = B_8C2EDF68.field_task->work;
    w->map_name = script_b_8C2F0428[sc->area][sc->args[0]];
    w->f30 = 0;
    w->map_file = script_06cd00(sc->area) + 1;
    w->map_entry = sc->args[0];
    strcpy(buf, w->map_name);
    util_073504(buf, 90);
    idx = afs_find_by_name(w->map_file);
    if (idx < 0) {
        B_8C446DA0 = file_load_name(w->map_file, buf, B_8C3865A0, 0, 0);
    } else {
        B_8C446DA0 = file_load_afs(idx, w->map_entry, B_8C3865A0, 0, 0);
    }
}

void script_069bd8(Script *sc, int entry, int rot)
{
    Task *t;
    FieldWork *w;

    t = B_8C2EDF68.field_task;
    w = t->work;
    w->map_name = script_b_8C2F0428[sc->area][entry];
    w->map_file = script_06cd00(sc->area) + 1;
    w->map_entry = entry;
    t->rot.y = rot * 1.25f;
    field_049ec6();
}

/* `switch (slot)` with one case + default (not if/else) and `else` after the break-ending
 * then-block in case 0 */
void script_portrait_load(Script *sc, PortraitPos *pos)
{
    Task *t;
    FieldWork *w;
    short tslot;
    short file;
    int slot;
    float fade;
    char *name;
    int unused;
    int afs;

    w = B_8C2EDF68.field_task->work;
    switch (slot = sc->args[1]) {
    case 6:
        switch (sc->cmd_step) {
        case 0: {
            name = script_b_8C2F0428[sc->area][sc->args[0]];
            script_b_8C446DA8 = 0;
            if (util_0734bc(name) == 65) {
                if (w->f30 == 1) {
                    script_b_8C446DA8 = 1;
                }
                w->f30 = 0;
            } else {
                if (w->f30 == 0) {
                    script_b_8C446DA8 = 1;
                }
                w->f30 = 1;
            }
            if (script_b_8C446DA8 == 0) {
                script_069bd8(sc, sc->args[0], sc->args[2]);
                break;
            } else {
                g_flash_color = 0xFF000000;
                g_flash_alpha = 0.0f;
                sc->work[1] = 12;
                sc->cmd_step = 1;
                sc->flags |= 1;
            }
            break;
        }
        case 1:
            if (sc->work[1]-- == 0) {
                g_flash_alpha = 1.0f;
                script_069bd8(sc, sc->args[0], sc->args[2]);
                sc->work[1] = 12;
                movie_07271c(0, 0);
                sc->cmd_step = 3;
            } else {
                g_flash_alpha = -(sc->work[1] * (1.0f / 12.0f)) + 1.0f;
            }
            break;
        case 3:
            if (--sc->work[1] == 0) {
                g_flash_alpha = 0.0f;
                sc->flags ^= 1;
            } else {
                g_flash_alpha = sc->work[1] * (1.0f / 12.0f);
            }
            break;
        }
        break;
    default:
        tslot = script_06cd34(slot);
        switch (sc->cmd_step) {
        case 0:
            if (sc->portrait[slot]) {
                script_06cc10(&sc->portrait[slot]);
                script_b_8C446DA8 = 1;
            } else {
                script_b_8C446DA8 = 0;
            }
            file = script_06cd00(sc->area);
            if ((afs = afs_find_by_name(file)) < 0) {
                script_b_8C446DA4 = tex_slot_load_file(file, script_b_8C2F0428[sc->area][sc->args[0]], tslot);
            } else {
                script_b_8C446DA4 = tex_slot_load_afs(afs, sc->args[0], tslot);
                if (afs == 23) {
                    file_065b90(script_b_8C446DA4, 1);
                }
                if (afs == 17) {
                    file_065b90(script_b_8C446DA4, 1);
                }
                if (afs == 21) {
                    file_065b90(script_b_8C446DA4, 1);
                }
                if (afs == 11) {
                    file_065b90(script_b_8C446DA4, 1);
                }
                if (afs == 19) {
                    file_065b90(script_b_8C446DA4, 1);
                }
            }
            if (slot == 3) {
                file_065bc4(script_b_8C446DA4, 1);
            }
            sc->cmd_step = 1;
            sc->flags |= 1;
            break;
        case 1:
            if (file_load_done(script_b_8C446DA4) == 1) {
                t = task_create(0, 76, 0, 0, 1, tslot, 3, 0);
                ((ObjWork *)t->obj)->f5c = 1;
                sc->portrait[slot] = t;
                t->scale.x = pos->sx;
                t->scale.y = pos->sy;
                t->pos.x = pos->x;
                t->pos.y = pos->y;
                t->pos.z = script_06cd48(slot);
                if (script_b_8C446DA8) {
                    sc->flags ^= 1;
                    break;
                }
                if (sc->argc >= 4) {
                    switch (sc->args[3]) {
                    case 0:
                        sc->flags ^= 1;
                        break;
                    case 1:
                        sc->work[0] = 0;
                        sc->work[1] = sc->args[4];
                        ((ObjWork *)t->obj)->alpha = 0.0f;
                        sc->cmd_step = 2;
                        break;
                    case 2:
                        ((ObjWork *)t->obj)->alpha = sc->args[4] * 0.01f;
                        sc->flags ^= 1;
                        break;
                    }
                } else {
                    sc->work[0] = 0;
                    sc->work[1] = 100;
                    ((ObjWork *)t->obj)->alpha = 0.0f;
                    sc->cmd_step = 2;
                }
            }
            break;
        case 2:
            t = sc->portrait[slot];
            if (++sc->work[0] == 6.0f) {
                sc->flags ^= 1;
                fade = sc->work[1] / 100.0f;
            } else {
                fade = sc->work[0] * (sc->work[1] / 100.0f) / 6.0f;
            }
            ((ObjWork *)t->obj)->alpha = fade;
        }
    }
    sc->flags |= 2;
}
void sc_portrait_preset(Script *sc)
{
    script_portrait_load(sc, &D_8C08C004[sc->args[2]]);
}

void sc_portrait_at(Script *sc)
{
    PortraitPos pp;

    pp.x = sc->args[0];
    pp.y = sc->args[1];
    pp.sx = 1.7f;
    pp.sy = 1.7f;
    sc->argc = 3;
    sc->args[6] = sc->args[0];
    sc->args[7] = sc->args[1];
    sc->args[8] = sc->args[3];
    sc->args[0] = sc->args[2];
    sc->args[1] = sc->args[3];
    sc->args[3] = sc->args[5];
    script_portrait_load(sc, &pp);
    sc->args[0] = sc->args[6];
    sc->args[1] = sc->args[7];
    sc->args[3] = sc->args[8];
}

void sc_portrait_show(Script *sc)
{
    Task *t;
    int slot;
    int tslot;
    PortraitPos *p;
    float fade;

    slot = sc->args[1];
    tslot = script_06cd34(slot);
    switch (sc->cmd_step) {
    case 0:
        if (sc->portrait[slot]) {
            script_06cc10(&sc->portrait[slot]);
        }
        t = task_create(0, 76, 0, 0, 1, script_06cd34(sc->args[0]), 3, 0);
        ((ObjWork *)t->obj)->f5c = 1;
        sc->portrait[slot] = t;
        p = &D_8C08C004[sc->args[2]];
        t->scale.x = p->sx;
        t->scale.y = p->sy;
        t->pos.x = p->x;
        t->pos.y = p->y;
        t->pos.z = script_06cd48(slot);
        if (sc->argc >= 4) {
            switch (sc->args[3]) {
            case 0:
                break;
            case 1:
                sc->work[0] = 0;
                sc->work[1] = sc->args[4];
                ((ObjWork *)t->obj)->alpha = 0.0f;
                sc->cmd_step = 1;
                sc->flags |= 1;
                break;
            case 2:
                ((ObjWork *)t->obj)->alpha = sc->args[4] * 0.01f;
                break;
            }
        }
        break;
    case 1:
        t = sc->portrait[slot];
        if (++sc->work[0] == 8.0f) {
            sc->flags ^= 1;
            fade = sc->work[1] / 100.0f;
        } else {
            fade = sc->work[0] * (sc->work[1] / 100.0f) / 8.0f;
        }
        ((ObjWork *)t->obj)->alpha = fade;
        break;
    }
    sc->flags |= 2;
}

void sc_portrait_anim(Script *sc)
{
    Task *t;
    Task *nt;
    int slot;
    int tslot;
    int unused0;
    int unused1;
    float frames;
    FadeWork *aw;

    slot = sc->args[0];
    tslot = script_06cd34(slot);
    if (sc->args[1] == 4) {
        frames = 5.0f;
    } else {
        frames = 6.0f;
    }
    if ((t = sc->portrait[slot]) == 0) {
        return;
    }
    switch (sc->cmd_step) {
    case 0:
        if (sc->argc >= 2) {
            switch (sc->args[1]) {
            case 4:
                sc->work[2] = tex_slot_width(tslot);
                sc->work[3] = t->pos.x + t->scale.x * sc->work[2] / 2.0f;
            case 3:
                sc->work[0] = frames;
                sc->work[1] = ((ObjWork *)t->obj)->alpha * 100.0f;
                sc->cmd_step = 1;
                sc->flags |= 1;
                break;
            default:
                script_06cc10(&sc->portrait[slot]);
                ((ObjWork *)t->obj)->f5c = 0;
                tex_slot_free(script_06cd34(slot));
                return;
            }
        } else {
            if (slot == 3) {
                sys_066494(33);
                nt = task_create(0, 76, (int)script_06cb5a, 0, 1, 33, 3, 0);
                sc->portrait[7] = nt;
                ((ObjWork *)nt->obj)->f5c = ((ObjWork *)t->obj)->f5c;
                ((ObjWork *)nt->obj)->f60 = ((ObjWork *)t->obj)->f60;
                ((ObjWork *)nt->obj)->alpha = ((ObjWork *)t->obj)->alpha;
                nt->scale.x = t->scale.x;
                nt->scale.y = t->scale.y;
                nt->pos.x = t->pos.x;
                nt->pos.y = t->pos.y;
                nt->pos.z = t->pos.z - 0.5f;
                aw = nt->work;
                aw->owner = &sc->portrait[7];
                aw->alpha = ((ObjWork *)t->obj)->alpha * 100.0f / 5.0f;
                aw->frames = 11;
                script_06cc10(&sc->portrait[slot]);
                tex_slot_free(script_06cd34(slot));
                return;
            } else {
                sc->work[0] = 6;
                sc->work[1] = ((ObjWork *)t->obj)->alpha * 100.0f;
                sc->cmd_step = 1;
                sc->flags |= 1;
            }
        }
    case 1:
        if (--sc->work[0] < 0) {
            ((ObjWork *)t->obj)->alpha = 0.0f;
            ((ObjWork *)t->obj)->f5c = 0;
            script_06cc10(&sc->portrait[slot]);
            tex_slot_free(script_06cd34(slot));
            sc->flags &= ~1;
        } else {
            ((ObjWork *)t->obj)->alpha = (float)sc->work[0] * sc->work[1] * 0.01f / frames;
        }
        sc->flags |= 2;
        if (sc->args[1] == 4) {
            t->scale.x *= 1.4f;
            t->pos.x = sc->work[3] - sc->work[2] * t->scale.x / 2.0f;
        }
    }
}

void sc_play_movie_wait(Script *sc)
{
    FieldWork *w;
    int unused;
    int file;
    int afs;
    char *name;

    w = B_8C2EDF68.field_task->work;
    switch (sc->cmd_step) {
    case 0:
        sc_b_8C2EBA28 = 0;
        file = script_06cd00(sc->area) + 2;
        name = B_8C2F042C[sc->area][sc->args[0]];
        if ((afs = afs_find_by_name(file)) < 0) {
            movie_play_file(0, file, name);
        } else {
            movie_play_afs(0, afs, sc->args[0], name);
        }
        if (sc->argc == 2) {
            if (sc->args[1] & 2) {
                movie_0726b4(0, 1);
            }
            if (sc->args[1] & 4) {
                movie_0726e8(0, 0);
            }
        }
        sc->flags = 1;
        sc->cmd_step = 1;
        break;
    case 1:
        if (!movie_is_playing(0)) {
            w->state = 5;
            sc->cmd_step = 3;
        } else if (movie_state(0) == 2) {
            movie_07257e(0, 0);
            movie_07271c(0, 1);
            sc->cmd_step = 2;
            B_8C446DAC = 4;
        }
        break;
    case 2:
        if (B_8C446DAC-- == 0) {
            w->state = 5;
            sc->cmd_step = 3;
        }
        break;
    case 3:
        if (movie_0724f0(0) == 0) {
            sc->flags ^= 1;
            if (sc->argc != 2 || (sc->args[1] & 1) == 0) {
                if (B_8C2EDF68.field_task) {
                    ((ObjWork *)B_8C2EDF68.field_task->obj)->f5c = 1;
                }
                w->state = 4;
            }
        }
        break;
    }
    sc->flags |= 2;
}

void sc_play_movie(Script *sc)
{
    int file;
    int afs;
    char *name;
    int e;

    if (sc->argc == 2 && sc->args[1] == 1) {
        B_8C2EBA24 = e = D_8C08BE14[script_06cd1e(sc->area)] + sc->args[0];
        sc_b_8C2EBA28 = encounter_050f84(e);
    } else {
        sc_b_8C2EBA28 = 0;
    }
    B_8C2EBA2C = 0;
    file = script_06cd00(sc->area) + 2;
    name = B_8C2F042C[sc->area][sc->args[0]];
    if ((afs = afs_find_by_name(file)) < 0) {
        movie_play_file(0, file, name);
    } else {
        movie_play_afs(0, afs, sc->args[0], name);
    }
    sc->flags |= 2;
}

void sc_wait_movie(Script *sc)
{
    FieldWork *w;

    w = B_8C2EDF68.field_task->work;
    switch (sc->cmd_step) {
    case 0:
        if (!movie_is_playing(0)) {
            w->state = 5;
            sc->cmd_step = 2;
        } else if (movie_state(0) == 2) {
            movie_07257e(0, 0);
            movie_07271c(0, 1);
            B_8C446DB0 = 3;
            sc->cmd_step = 1;
        }
        sc->flags |= 1;
        break;
    case 1:
        if (B_8C446DB0-- == 0) {
            w->state = 5;
            sc->cmd_step = 2;
        }
        break;
    case 2:
        if (movie_0724f0(0) == 0) {
            sc->flags ^= 1;
        }
        break;
    }
    sc->flags |= 2;
}

void sc_nop7b(Script *sc)
{
}

void sc_field_cmd(Script *sc)
{
    Task *t;

    t = B_8C2EDF68.field_task;
    switch (sc->cmd_step) {
    case 0:
        field_turn_to(t, sc->args[0], 16);
        if (sc->argc == 1) {
            sc->flags |= 1;
            sc->cmd_step = 1;
        }
        break;
    case 1:
        if (field_049e96() == 4) {
            sc->flags ^= 1;
        }
    }
    sc->flags |= 2;
}

void sc_screen_rect(Script *sc)
{
    int unused;
    float rect[4];

    rect[0] = sc->args[0];
    rect[1] = sc->args[1];
    rect[2] = sc->args[2];
    rect[3] = sc->args[3];
    fade_set_rect(sc->fade, rect);
}

void sc_screen_tint(Script *sc)
{
    Rgba8 col;
    int frames;
    int z;

    movie_072e7e(sc->args[1], &col);
    frames = sc->args[0];
    if (frames >= 1000) {
        frames -= 1000;
    } else {
        sc->f370 = frames + 1;
    }
    fade_retarget(sc->fade, frames, col.r, col.g, col.b, col.a);
    if (sc->argc >= 3) {
        z = sc->args[2];
        if (z == 6) {
            z = script_06cd48(8);
        } else if (z == 10) {
            z = script_06cd48(1) - 9;
        } else {
            z = script_06cd48(z);
        }
    } else {
        z = -60;
    }
    z += 10;
    sc->fade->pos.z = z;
    sc->flags |= 2;
}

void sc_bg_load_show(Script *sc)
{
    int id;
    int mind;
    Vec3f pos;
    Task *t;
    int slot;

    id = sc->args[0];
    switch (sc->cmd_step) {
    case 0:
        if (sc->bg) {
            task_kill(sc->bg);
        }
        B_8C446DB4 = model_slot_load0(id, 0);
        sc->flags |= 1;
        sc->cmd_step = 1;
        break;
    case 1:
        if (file_load_done(B_8C446DB4) == 1) {
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            t = sc->bg = model_create(1.0f, 0, pos);
            ((ObjWork *)t->obj)->alpha = 0.0f;
            sc->work[0] = 20;
            sc->cmd_step = 2;
        }
        break;
    case 2:
        t = sc->bg;
        ((ObjWork *)t->obj)->alpha += 0.05f;
        if (((ObjWork *)t->obj)->alpha >= 1.0f) {
            ((ObjWork *)t->obj)->alpha = 1.0f;
            sc->flags ^= 1;
            if (sc->argc >= 2 && sc->args[1] == 1) {
            } else {
                mind = gamedata_04be04(id);
                if (gamedata_04c25a(mind) == 1) {
                    gamedata_04bd34(mind, id);
                    if ((slot = gamedata_04c00a()) >= 0) {
                        g_memory_roster[slot] = mind;
                    }
                }
            }
        }
    }
    sc->flags |= 2;
}

void sc_bg_fade(Script *sc)
{
    Task *t;
    u32 c;

    t = sc->bg;
    if (t == 0) {
        return;
    }
    switch (sc->cmd_step) {
    case 0:
        sc->work[0] = 20;
        sc->flags |= 1;
        if (sc->argc >= 1) {
            sc->cmd_step = 2;
            t->f_03C = 0.0f;
            ((ObjWork *)t->obj)->f60 |= 8;
            break;
        } else {
            sc->cmd_step = 1;
        }
    case 1:
        ((ObjWork *)t->obj)->alpha -= 0.05f;
        if (((ObjWork *)t->obj)->alpha <= 0.0f) {
            ((ObjWork *)t->obj)->alpha = 0.0f;
            model_slot_free(0);
            task_kill(t);
            sc->bg = 0;
            sc->flags &= ~1;
            sys_070584(0, -1);
        }
        break;
    case 2:
        t->f_03C += 1.0f / 60.0f;
        if (t->f_03C >= 1.0f) {
            t->f_03C = 1.0f;
            sc->cmd_step = 1;
        }
        c = util_0730f0(0, 0xFFFFFF, t->f_03C);
        sys_070584(c, ~c);
        break;
    }
    sc->flags |= 2;
}

void sc_portrait_fx(Script *sc)
{
    FxWork *fx;
    int type;
    FxSprite *sp;
    int tslot;
    Task *pt;
    ObjWork *ow;
    int slot;

    type = sc->args[0];
    slot = sc->args[1];
    if (sc->portrait[slot] == 0) {
        return;
    }
    switch (type) {
    case 0:
        break;
    case 1:
    case 2:
        fx = script_06c53c(sc->portrait[slot], type);
        fx->f08 = sc->args[2];
        sp = &fx->u.spr;
        tslot = script_06cd34(slot);
        sp->w = sp->h = 256;
        sp->cx = sp->cy = 128;
        sp->u = sp->v = 0;
        sp->uw = sp->vh = 255;
        sp->slot = tslot;
        sp->f12 = 0;
        g_tex_slots[tslot].spr = sp;
        g_tex_slots[tslot].nspr = 1;
        g_tex_slots[tslot].spr->slot = tslot;
        fx->f20 = sc->args[4];
        switch (type) {
        case 1:
            fx->f24 = util_073780(3);
            fx->f28 = util_073780(3);
            fx->f2c = util_073780(3);
            fx->f30 = util_073780(3);
            fx->ang[0] = rand() % 360;
            fx->ang[1] = rand() % 360;
            fx->ang[2] = rand() % 360;
            fx->ang[3] = rand() % 360;
            fx->ang[4] = rand() % 360;
            break;
        case 2:
            fx->f24 = rand() % 3 + 2;
            fx->f28 = 0;
            fx->f2c = 0;
            break;
        }
        break;
    case 3:
        fx = script_06c53c(sc->portrait[slot], type);
        pt = sc->portrait[slot];
        fx->u.mv.x = pt->pos.x;
        fx->u.mv.y = pt->pos.y;
        fx->u.mv.dx = sc->args[2];
        fx->u.mv.dy = sc->args[3];
        fx->u.mv.f1c = 0;
        fx->f20 = 0;
        break;
    case 4:
        if ((pt = sc->portrait[slot]) != 0 && pt->update == 0) {
            ((ObjWork *)pt->obj)->f60 |= 32;
            ow = pt->obj;
            ow->fa0 = sc->args[2];
            ow->fa4 = sc->args[3];
        }
        break;
    case 5:
        if ((pt = sc->portrait[slot]) != 0) {
            ((ObjWork *)pt->obj)->f60 &= ~32;
            ow = pt->obj;
            ow->fa0 = 0.0f;
        }
        break;
    }
}

void sc_set_option(Script *sc)
{
    int opt;
    int val;

    opt = sc->args[0];
    val = sc->args[1];
    if (opt == 6) {
        if (val == 0) {
            B_8C2EDF68.movie_flags |= 1;
        } else {
            B_8C2EDF68.movie_flags &= ~1;
        }
    } else if (opt == 7) {
        movie_07271c(0, val);
    }
}

void sc_set_bg_color(Script *sc)
{
    objdraw_04e0f4(color_rgba_to_argb(sc->args[0]));
}

void sc_window_fx(Script *sc)
{
    int v;

    if (sc->args[1] == 1) {
        if (sc->args[0] == 0) {
            v = sc->args[3];
        } else {
            v = sc->args[4];
        }
        letterbox_open(sc->letterbox, sc->args[2], sc->args[3], v);
    } else {
        letterbox_close(sc->letterbox, sc->args[2]);
    }
    sc->f370 = sc->args[2];
    sc->flags |= 2;
}

void sc_portrait_alpha(Script *sc)
{
    Task *t;
    int slot;
    float frac;

    slot = sc->args[0];
    if ((t = sc->portrait[slot]) == 0) {
        return;
    }
    switch (sc->cmd_step) {
    case 0:
        if (sc->argc >= 3) {
            sc->work[0] = sc->args[2];
            sc->work[1] = ((ObjWork *)t->obj)->alpha * 100.0f;
            sc->work[2] = 0;
            sc->cmd_step = 1;
            sc->flags |= 1;
        } else {
            ((ObjWork *)t->obj)->alpha = sc->args[1] / 100.0f;
            return;
        }
    case 1:
        sc->work[2]++;
        if (sc->work[2] < sc->work[0]) {
            frac = (float)sc->work[2] / sc->work[0];
            ((ObjWork *)t->obj)->alpha = (((float)sc->args[1] - sc->work[1]) * frac + sc->work[1]) / 100.0f;
        } else {
            ((ObjWork *)t->obj)->alpha = sc->args[1] / 100.0f;
            sc->flags ^= 1;
        }
    }
    sc->flags |= 2;
}

void sc_se_play(Script *sc)
{
    int h;

    switch (sc->argc) {
    case 1:
        h = se_play(sc->args[0]);
        break;
    case 2:
        h = se_play(sc->args[0]);
        sound_06ee1c(h, sc->args[1], 0);
        break;
    case 3:
        h = sc->args[2];
        se_play_on(sc->args[0], h);
        sound_06ee1c(sc->args[2], sc->args[1], 0);
        break;
    case 4:
        h = sc->args[2];
        se_play_on(sc->args[0], h);
        sound_06ee1c(sc->args[2], sc->args[1], sc->args[3]);
    }
    sc->var[9] = h;
}

void sc_bgm_play(Script *sc)
{
    int ch;

    if (sc->argc == 1) {
        ch = 0;
    } else {
        ch = sc->args[1];
    }
    bgm_play(sc->args[0], ch);
    if (sc->argc == 3) {
        bgm_set_volume(ch, sc->args[2]);
    } else {
        bgm_set_volume(ch, 255);
    }
}

void sc_se_stop(Script *sc)
{
    if (sc->argc != 0) {
        se_stop(sc->args[0]);
    } else {
        se_stop_all();
    }
}

void sc_bgm_stop(Script *sc)
{
    int i;

    if (sc->argc == 0) {
        for (i = 0; i < 2; i++) {
            bgm_stop(i);
        }
    } else {
        bgm_stop(sc->args[0]);
    }
}

void sc_bgm_fade(Script *sc)
{
    int frames;

    if (sc->argc <= 2) {
        frames = 0;
    } else {
        frames = sc->args[2];
    }
    bgm_volume_fade(sc->args[0], sc->args[1], frames);
}

void sc_se_param(Script *sc)
{
    int h;
    int zero;

    zero = 0;
    h = sc->args[0];
    switch (sc->argc) {
    case 4:
        sound_06ef06(h, sc->args[3], zero);
    case 3:
        sound_06ef5c(h, sc->args[2] - 128, zero);
    case 2:
        sound_06efb0(h, sc->args[1] << 8, zero);
        break;
    }
}

void sc_se_pan_vol(Script *sc)
{
    int h;
    int zero;

    zero = 0;
    h = sc->args[0];
    switch (sc->args[1]) {
    case 0:
        sound_06ee54(h, sc->args[2], sc->args[3]);
        break;
    case 1:
        sound_06ee98(h, sc->args[2] << 8, sc->args[3] << 8);
        break;
    }
}

void sc_check_items(Script *sc)
{
    int i;
    int have;
    int want;

    want = sc->args[0];
    for (i = 1; i < sc->argc; i++) {
        if (gd_item_get(sc->args[i])) {
            have = 1;
        } else {
            have = 0;
        }
        if (have != want) {
            sc->var[9] = 0;
            return;
        }
    }
    sc->var[9] = 1;
    return;
}

void sc_set_items(Script *sc)
{
    int i;

    for (i = 0; i < sc->argc; i += 2) {
        gd_item_set(sc->args[i], sc->args[(int)(i + 1)]);
    }
}

void script_06bbdc(Script *sc)
{
    int i;

    for (i = 0; i < sc->argc; i += 2) {
        gd_item_add(sc->args[i], sc->args[(int)(i + 1)]);
    }
    if (i == 2) {
        sc->var[9] = gd_item_get(sc->args[0]);
    }
}

void sc_add_items(Script *sc)
{
    script_06bbdc(sc);
}

void sc_add_item1(Script *sc)
{
    sc->argc = 2;
    sc->args[1] = 0;
    script_06bbdc(sc);
}

void script_06bc90(Script *sc, int want)
{
    int i;
    int set;

    for (i = 0; i < sc->argc; i += 2) {
        set = g_story_flags.story[sc->args[i]] & (1 << sc->args[(int)(i + 1)]);
        if (set) {
            set = 1;
        } else {
            set = 0;
        }
        if (set != want) {
            sc->var[9] = 0;
            return;
        }
    }
    sc->var[9] = 1;
    return;
}

void sc_check_flags_set(Script *sc)
{
    script_06bc90(sc, 1);
}

void sc_check_flags_clear(Script *sc)
{
    script_06bc90(sc, 0);
}

void sc_set_flags(Script *sc)
{
    int i;

    for (i = 0; i < sc->argc; i += 2) {
        g_story_flags.story[sc->args[i]] |= 1 << sc->args[(int)(i + 1)];
    }
}

void sc_clear_flags(Script *sc)
{
    int i;

    for (i = 0; i < sc->argc; i += 2) {
        g_story_flags.story[sc->args[i]] &= ~(1 << sc->args[(int)(i + 1)]);
    }
}

void sc_nopa8(Script *sc)
{
}

void sc_set_gvars(Script *sc)
{
    int i;

    for (i = 0; i < sc->argc; i += 2) {
        gd_var_set(sc->args[i], sc->args[(int)(i + 1)]);
    }
}
void sc_get_gvars(Script *sc)
{
    int i;
    int v;

    v = 9;
    for (i = 0; i < sc->argc; i++, v--) {
        sc->var[v] = gd_var_get(sc->args[i]);
    }
}

void sc_start_battle(Script *sc)
{
    srand(menu_b_8C555CE8);
    battle_b_8C2EB9E0 = sc->args[0];
    B_8C2EBA30 = 1;
    B_8C2EBA34 = 0;
    B_8C2EDF68.state = 1;
    sc->flags = 2;
}

void sc_shop(Script *sc)
{
    int rate;

    switch (sc->cmd_step) {
    case 0:
        if (sc->argc == 2) {
            rate = sc->args[1];
        } else {
            rate = 100;
        }
        B_8C446DB8 = shop_create(sc->args[0], rate);
        sc->cmd_step = 1;
        sc->flags |= 1;
        break;
    case 1:
        if (B_8C446DB8->user_ptr) {
            task_kill(B_8C446DB8);
            sc->flags ^= 1;
        }
    }
    sc->flags |= 2;
}

void sc_synthesis_menu(Script *sc)
{
    Task *t;

    switch (sc->cmd_step) {
    case 0:
        t = synth_create(&g_synth_done);
        sc->cmd_step = 1;
        sc->flags |= 1;
        break;
    case 1:
        if (g_synth_done) {
            sc->flags ^= 1;
        }
    }
    sc->flags |= 2;
}

void sc_yield(Script *sc)
{
    int unused;

    sc->flags |= 2;
}

void sc_set_mode_bits(Script *sc)
{
    g_story_flags.mode_bits |= sc->args[0];
}

void sc_clear_mode_bits(Script *sc)
{
    g_story_flags.mode_bits &= ~sc->args[0];
}

void sc_add_money(Script *sc)
{
    gd_money_add(sc->args[0]);
}

void sc_get_money(Script *sc)
{
    sc->var[9] = g_money;
}

void sc_cmd_b7(Script *sc)
{
    gamedata_04c1a8(sc->args[0]);
}

void sc_bitflag16(Script *sc)
{
    int idx;
    int bit;

    idx = sc->args[0];
    bit = sc->args[1];
    if (idx < 0 || idx >= 64) {
        return;
    }
    switch (sc->args[2]) {
    case 0:
        g_story_flags.bits[idx] |= 1 << bit;
        break;
    case 1:
        g_story_flags.bits[idx] &= ~(1 << bit);
        break;
    }
}

void sc_gain_exp(Script *sc)
{
    int n;

    switch (sc->cmd_step) {
    case 0:
        n = sc->args[0];
        if (n < 0) {
            n = 0;
        } else if (n > 999) {
            n = 999;
        }
        gd_exp_add(n);
        exp_popup_show(n);
        if (levelup_create(&B_8C446DC4)) {
            sc->flags = 3;
            sc->cmd_step = 1;
        }
        break;
    case 1:
        if (B_8C446DC4) {
            sc->flags ^= 1;
        }
        sc->flags |= 2;
        break;
    }
}

void sc_change_stat(Script *sc)
{
    char buf[8];
    Vec3f pos;
    int n;
    u32 col;

    switch (sc->cmd_step) {
    case 0:
        n = gamedata_04ccac(sc->args[0]);
        if (gamedata_b_8C2EDFBE == 0) {
            gamedata_b_8C2EDFBE = 1;
        }
        if (n < 0) {
            n = abs(n);
            col = 0xFFFF7070;
        } else {
            col = 0xFF70FF70;
        }
        sprintf(buf, D_8C07A8B0, n);
        pos.x = 256.0f;
        pos.y = 240.0f;
        pos.z = -10.0f;
        levelup_051780(&pos, buf, col, 40);
        sc->flags = 1;
        sc->work[0] = 40;
        sc->cmd_step = 1;
        break;
    case 1:
        if (sc->work[0]-- == 0) {
            sc->flags ^= 1;
            levelup_051488();
        }
    }
    sc->flags |= 2;
}

void sc_party_menu(Script *sc)
{
    int mode;
    int i;
    int c;
    Task *t;

    mode = sc->args[0];
    if (mode == 0) {
        menu_b_8C2EDFB0.f0e = gamedata_04d200();
        menu_b_8C2EDFB0.f00 = 0;
        for (i = 0; i < menu_b_8C2EDFB0.count; i++) {
            if ((c = menu_b_8C2EDFB0.party[i]) >= 0 && menu_b_8C2EDFB0.chars[c].f3a == 0) {
                menu_b_8C2EDFB0.chars[c].hp = menu_b_8C2EDFB0.chars[c].hpmax;
                menu_b_8C2EDFB0.chars[c].mp = menu_b_8C2EDFB0.chars[c].mpmax;
            }
        }
        return;
    }
    switch (sc->cmd_step) {
    case 0:
        t = party_menu_create(&B_8C446DC8);
        sc->cmd_step = 1;
        sc->flags |= 1;
        break;
    case 1:
        if (B_8C446DC8) {
            sc->flags ^= 1;
        }
    }
    sc->flags |= 2;
}

void sc_counter_op(Script *sc)
{
    int i;
    FieldWork *w;

    switch (sc->args[0]) {
    case 0:
        menu_b_8C2EDFB0.count++;
        break;
    case 2:
        w = B_8C2EDF68.field_task->work;
        w->f30 = 3;
        break;
    case 1:
        for (i = 0; i < 64; i++) {
            g_story_flags.bits[i] = 0;
        }
        break;
    case 3:
        sc->var[9] = menu_b_8C2EDFB0.count;
        break;
    case 4:
        g_soft_reset = 1;
        break;
    case 5:
        for (i = 0; i < 64; i++) {
            g_story_flags.bits[i] = 0xFFFF;
        }
        break;
    }
}

void sc_nopc8(Script *sc)
{
}

void sc_nopc9(Script *sc)
{
}

void sc_nopca(Script *sc)
{
}

void sc_nopcb(Script *sc)
{
}

FxWork *script_06c53c(Task *t, int type)
{
    int unused;
    FxWork *w;
    TaskFunc fn;

    switch (type) {
    case 0:
        fn = script_06ca88;
        break;
    case 1:
        ((ObjWork *)t->obj)->f60 |= 16;
        fn = script_bg_update;
        break;
    case 2:
        fn = script_06c6f0;
        break;
    case 3:
        fn = script_portrait_update;
        break;
    case 4:
    case 5:
        break;
    case 6:
        fn = script_06cb16;
        break;
    }
    t->update = fn;
    w = t->work;
    t->user_int = 0;
    return w;
}

void script_portrait_update(Task *t)
{
    FxWork *w;
    int unused;
    float x0;
    float y0;
    float sp;
    float amp;
    int ang;

    w = t->work;
    x0 = w->u.mv.x;
    y0 = w->u.mv.y;
    sp = w->u.mv.dx + rand() % 2;
    amp = w->u.mv.dy;
    if (w->f20 < 100) {
        w->f20 += 5;
        if (w->f20 >= 100) {
            w->f20 = 100;
        }
    }
    amp *= w->f20 / 100.0f;
    ang = (w->u.mv.f1c += sp) * 65536.0f / 360.0f;
    t->pos.x = x0 + njCos(ang) * amp;
    t->pos.y = y0 + njSin(ang) * amp;
}

void script_06c6f0(Task *t)
{
    FxWork *w;
    int unused;
    ObjWork *ow;

    w = t->work;
    ow = t->obj;
    if (w->f2c != 0) {
        w->f2c -= 2;
        if (w->f2c <= 0) {
            w->f2c = 0;
            w->f24 = w->f28;
            ow->fa0 += w->f24;
        } else {
            ow->fa0 += w->f28 + ((float)w->f24 - w->f28) * w->f2c / 100.0f;
        }
    } else {
        ow->fa0 += w->f24;
        if (ow->fa0 > 10000.0f || ow->fa0 < 0.0f) {
            w->f2c = 100;
            w->f28 = -w->f24;
        }
    }
    ((ObjWork *)t->obj)->alpha = w->f20 * 0.01f;
    t->pos.x = 320.0f;
    t->pos.y = 240.0f;
}

void script_bg_update(Task *t)
{
    int unused0;
    FxWork *w;
    FxSprite *sp;
    int unused1;
    int unused2;
    int unused3;
    int unused4;
    int base;
    int amp;

    w = t->work;
    ((ObjWork *)t->obj)->alpha = w->f20 * 0.01f;
    t->pos.x = 320.0f;
    t->pos.y = 240.0f;
    sp = &w->u.spr;
    w->ang[0] += w->f24;
    w->ang[1] += w->f28;
    w->ang[2] += w->f2c;
    w->ang[3] += w->f30;
    w->ang[4]++;
    base = 80;
    amp = 60;
    sp->u = njCos(w->ang[0] * 65536.0f / 360.0f) * (base + njCos((w->ang[4] + 270) * 65536.0f / 360.0f) * amp) + 0.0f;
    sp->v = njSin(w->ang[1] * 65536.0f / 360.0f) * (base + njCos((w->ang[4] + 180) * 65536.0f / 360.0f) * amp) + 0.0f;
    sp->uw = njCos(w->ang[2] * 65536.0f / 360.0f) * (base + njCos((w->ang[4] + 90) * 65536.0f / 360.0f) * amp) + 255.0f;
    sp->vh = njSin(w->ang[3] * 65536.0f / 360.0f) * (base + njCos(w->ang[4] * 65536.0f / 360.0f) * amp) + 255.0f;
}

void script_06ca88(Task *t)
{
    Task *mt;
    MsgFxWork *w;
    MsgWin *win;

    w = t->work;
    win = w->win;
    if (win->task == 0) {
        win->task2 = 0;
        task_kill(t);
        return;
    }
    if (--w->count == 0) {
        script_06cbcc(win);
        return;
    }
    mt = win->task;
    mt->pos.x = w->dx * 0.1f + mt->pos.x;
    mt->pos.y = w->dy * 0.1f + mt->pos.y;
}

void script_06cb16(Task *t)
{
    ((ObjWork *)t->obj)->alpha -= 1.0f / 6.0f;
    if (((ObjWork *)t->obj)->alpha <= 0.0f) {
        ((ObjWork *)t->obj)->alpha = 0.0f;
    } else { /* RESIDUE: empty else { } -- its bra is a pool dump point */
        /* empty else (macro residue?): its `bra` is the dump point that takes script_06ca88's
         * 0.1f and this function's 1/6 pool */
    }
}

void script_06cb5a(Task *t)
{
    int unused;
    FadeWork *w;

    w = t->work;
    if (w->frames > 0) {
        w->frames--;
        return;
    }
    ((ObjWork *)t->obj)->alpha -= w->alpha / 100.0f;
    if (((ObjWork *)t->obj)->alpha <= 0.0f) {
        ((ObjWork *)t->obj)->alpha = 0.0f;
        script_06cc10(w->owner);
    }
}

void script_06cbcc(MsgWin *win)
{
    if (win->task) {
        task_kill(win->task);
        win->task = 0;
    }
    if (win->task2) {
        task_kill(win->task2);
        win->task2 = 0;
    }
}

void script_06cc10(Task **t)
{
    if (*t) {
        task_kill(*t);
        *t = 0;
    }
}

void script_06cc3c(short w, short h, short *pos)
{
    pos[0] = (640 - w * 24) / 2;
    pos[1] = (480 - h * 24) / 2;
}

int script_06cc90(short *s)
{
    short *p;
    int n;

    n = 0;
    p = s;
    for (;;) {
        if (*p++ == 0) {
            break;
        }
        n++;
    }
    return n;
}

int script_06ccca(char *s)
{
    int n;

    n = 0;
    for (;;) {
        if (*s == 0) {
            break;
        }
        s += 2;
        n++;
    }
    return n;
}

int script_06cd00(unsigned int area)
{
    return (area - 1) / 2 * 3 + 11;
}

int script_06cd1e(unsigned int area)
{
    return (area - 1) / 2;
}

int script_06cd34(int slot)
{
    return slot + 27;
}

int script_06cd48(int slot)
{
    return slot * -20;
}

void script_06cd64(Script *sc)
{
    sc->f168 = sc->code[1];
    sc->pc = sc->f16e;
}

void battle_ai_update(Task *t)
{
    ScHeader *hdr;
    Script *sc;
    char *base;
    int unused;
    int mask;

    mask = t->user_int;
    if (mask) {
        if (file_load_done(mask) == 1) {
            hdr = file_load_get_ptr(mask);
            sc = t->work;
            sc->file = hdr;
            sc->pc = sc->f16e;
            base = (char *)hdr;
            sc->labels = (void *)(base + hdr->labels);
            sc->code = (unsigned short *)(base + hdr->code);
            sc->f014 = (void *)(base + hdr->f08);
            sc->str_index = (unsigned short *)(base + hdr->str_index);
            sc->str_data = (unsigned short *)(base + hdr->str_data);
            t->update = 0;
        }
    }
}

void battle_ai_destroy(Task *t)
{
    Script *sc;

    sc = t->work;
    script_0676e0(sc);
}

Task *battle_ai_create(int a, int id)
{
    Script *sc;
    Task *t;
    int unused;

    t = task_create(1, 0x4CC, (int)battle_ai_update, (int)battle_ai_destroy, 9, 0, 3, 0);
    sc = t->work;
    script_ctx_init(sc, 999);
    sc->event = id;
    sc->argc = a;
    t->user_int = battle_ai_load(sc);
    return t;
}

/* NEAR: `list[n] = -1`: the original materialises -1 before the pool address of the list
 * (ours after), which shifts the register rotation; tried 0xFFFF, (short)-1 */
void battle_ai_06ced2(void)
{
    int i;
    int n;
    int lim;
    int c;
    int grp;
    int id;
    int cntA;
    int cntB;

    B_8C2EB9C4 = 0;
    B_8C2EB9C8 = 0;
    battle_b_8C2EB9D0 = 0;
    B_8C2EB9D4 = 0;
    B_8C2EB9DC = 0;
    id = battle_b_8C2EB9D8;
    n = 0;
    grp = sound_06e740(id);
    for (i = 0; i < 5; i++) {
        if ((c = sound_06e768(id, i)) >= 0 && util_074382(c, grp) == 1) {
            battle_b_8C452950.l950[n++] = c;
        }
    }
    battle_b_8C452950.l950[n] = -1;
    battle_b_8C452950.n9a0 = n;
    cntA = cntB = 0;
    n = 0;
    for (i = lim = sound_06e65a(id) + 5; i < lim + 8; i++) {
        if (sound_06e7bc(i) == 1) {
            battle_b_8C452950.l968[n++] = i;
            battle_b_8C452950.l984[cntA++] = i;
        }
    }
    battle_b_8C452950.l968[n] = -1;
    battle_b_8C452950.n9a6 = n;
    n = 0;
    for (i = lim = sound_06e682(id) + 5; i < lim + 8; i++) {
        if (sound_06e7bc(i) == 1) {
            battle_b_8C452950.l976[n++] = i;
            battle_b_8C452950.l992[cntB++] = i;
        }
    }
    battle_b_8C452950.l976[n] = -1;
    battle_b_8C452950.n9a8 = n;
    n = 0;
    for (i = lim = sound_06e65a(id) + 1; i < lim + 2; i++) {
        if (sound_06e7bc(i) == 1) {
            battle_b_8C452950.l95c[n++] = i;
            battle_b_8C452950.l984[cntA++] = i;
        }
    }
    battle_b_8C452950.l95c[n] = -1;
    battle_b_8C452950.n9a2 = n;
    n = 0;
    for (i = lim = sound_06e682(id) + 1; i < lim + 2; i++) {
        if (sound_06e7bc(i) == 1) {
            battle_b_8C452950.l962[n++] = i;
            battle_b_8C452950.l992[cntB++] = i;
        }
    }
    battle_b_8C452950.l962[n] = -1;
    battle_b_8C452950.n9a4 = n;
    battle_b_8C452950.l984[cntA] = -1;
    battle_b_8C452950.l992[cntB] = -1;
}

void battle_ai_06d18c(Task *t)
{
    Script *sc;

    sc = t->work;
    script_06cd64(sc);
    battle_ai_06ced2();
    battle_b_8C446DCC = 0;
    script_run(sc);
    B_8C446DD0[battle_b_8C446DCC].name[0] = 'E';
    B_8C446DD0[battle_b_8C446DCC].name[1] = 'N';
    B_8C446DD0[battle_b_8C446DCC].name[2] = 'D';
}

int battle_ai_load(Script *sc)
{
    int mask;
    int unused0;
    int unused1;
    int unused2;
    int unused3;
    int id;

    if (sc->file) {
        script_free(sc);
    }
    id = sc->event;
    if (sc->argc) {
        id += 128;
    }
    mask = file_load_afs(5, id, 0, 0, 0);
    return mask;
}

void battle_ai_pre_cmd(Script *sc, int cmd)
{
    int i;
    char *p;

    if (battle_b_8C446DCC >= 1498) {
        return;
    }
    B_8C446DD0[battle_b_8C446DCC].cmd = sc->f168;
    p = D_8C08C058[cmd - 130];
    for (i = 0; i < 14; i++) {
        B_8C446DD0[battle_b_8C446DCC].name[i] = *p++;
        if (*p == 0) {
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        B_8C446DD0[battle_b_8C446DCC].args[i] = sc->args[i];
    }
}

/* EQUIV: the original dumps this function's second pool (battle_b_8C446DCC, B_8C446DE8) after
 * its own rts; ours defers it to battle_ai_06d3d4's while-entry bra (06d3d4 +8 bytes, everything
 * after shifts by -2: the sc_ai_* bsr EQUIVs). Tried: for/goto loop forms in 06d3d4, trailing
 * `return;` (dead epilogue, NEAR 8), if/else around the body (NEAR 33), const data in between. */
void battle_ai_post_cmd(Script *sc, int cmd)
{
    int i;
    char *p;

    if (battle_b_8C446DCC >= 1498) {
        return;
    }
    B_8C446DD0[battle_b_8C446DCC].cmd = sc->f168;
    p = D_8C08C058[cmd - 130];
    for (i = 0; i < 4; i++) {
        B_8C446DD0[battle_b_8C446DCC].res[i] = sc->var[9 - i];
    }
    battle_b_8C446DCC++;
}

void battle_ai_06d3d4(Script *sc, short *list)
{
    int c;
    int last;
    int n;
    int unused;

    n = 0;
    while ((c = *list++) != -1) {
        if (sound_06e638(c)) {
            n++;
            last = c;
        }
    }
    if (n) {
        sc->var[9] = sound_06e638(last);
        sc->var[8] = last;
        sc->var[7] = n;
    } else {
        sc->var[9] = 0;
    }
}

void battle_ai_06d44a(Script *sc, int a, int b)
{
    int res;
    int d;
    AiCand list[9];

    res = battle_ai_06e334(b, list);
    sound_06e542(a, list);
    util_073b74(0, res, list);
    d = list[0].d;
    if (d < 0) {
        d = -d;
    }
    sc->var[9] = d;
    sc->var[8] = list[0].id;
}

void sc_ai_random_candidate(Script *sc)
{
    int n;
    short *p;
    short *list;

    p = list = battle_b_8C452950.l950;
    n = 0;
    while (*p++ != -1) {
        n++;
    }
    sc->var[9] = list[rand() % n];
}

void sc_ai_candidates(Script *sc)
{
    int n;
    short *p;
    short *list;

    switch (sc->args[0]) {
    case 0:
        p = list = battle_b_8C452950.l95c;
        break;
    case 1:
        p = list = battle_b_8C452950.l962;
        break;
    case 2:
        p = list = battle_b_8C452950.l968;
        break;
    case 3:
        p = list = battle_b_8C452950.l976;
        break;
    }
    n = 0;
    while (*p++ != -1) {
        n++;
    }
    if (n == 0) {
        sc->var[9] = -1;
    } else {
        sc->var[9] = list[rand() % n];
    }
}

void sc_ai_do_action(Script *sc)
{
    int v;
    int x;
    int kind;
    int tgt;
    char *err;

    err = 0;
    kind = sc->args[0];
    tgt = sc->args[1];
    sound_06e918(kind);
    sound_06e940(tgt, sc->args[3]);
    v = sc->args[2];
    x = sound_06e902();
    if (v >= 100) {
        switch (v) {
        case 100:
            break;
        case 101:
            x = sound_06e65a(x);
            break;
        case 105:
            x = sound_06e682(x);
            break;
        default:
            break;
        }
    } else {
        x = v;
    }
    sound_06e92c(x);
    switch (kind) {
    case 1:
        if (tgt < 0 || tgt >= 3) {
            err = D_8C08C244[1];
        }
        break;
    case 6:
        if (tgt < 0 || tgt >= 3) {
            err = D_8C08C244[2];
        }
        break;
    case 2:
        if (tgt < 0) {
            err = D_8C08C244[3];
        }
        break;
    case 3:
        if (tgt < 0) {
            err = D_8C08C244[5];
        }
        break;
    case 7:
    case 8:
    case 5:
    case 4:
        break;
    default:
        err = D_8C08C244[0];
    }
    if (err) {
        error_report(3, err);
    }
}

void sc_ai_get_unit_a(Script *sc)
{
    int unused;
    int idx;

    idx = sc->args[0];
    if (idx < 100) {
        sc->var[9] = sound_06e6a4(idx);
        sc->var[8] = idx;
    } else {
        battle_ai_06d44a(sc, 0, idx);
    }
}

void sc_ai_get_unit_b(Script *sc)
{
    int unused;
    int idx;

    idx = sc->args[0];
    if (idx < 100) {
        sc->var[9] = sound_06e6a4(idx);
        sc->var[8] = idx;
    } else {
        battle_ai_06d44a(sc, 1, idx);
    }
}

void sc_ai_get_unit_c(Script *sc)
{
    int unused;
    int idx;

    idx = sc->args[0];
    if (idx < 100) {
        sc->var[9] = sound_06e6e0(idx);
        sc->var[8] = idx;
    } else {
        battle_ai_06d44a(sc, 2, idx);
    }
}

void sc_ai_get_unit_d(Script *sc)
{
    int unused;
    int idx;

    idx = sc->args[0];
    if (idx < 100) {
        sc->var[9] = sound_06e6e0(idx);
        sc->var[8] = idx;
    } else {
        battle_ai_06d44a(sc, 3, idx);
    }
}

void sc_ai_get_unit_e(Script *sc)
{
    int unused;
    int idx;

    idx = sc->args[0];
    if (idx < 100) {
        sc->var[9] = sound_06e71c(idx);
        sc->var[8] = idx;
    } else {
        battle_ai_06d44a(sc, 4, idx);
    }
}

void sc_ai_pick_target(Script *sc)
{
    int mode;
    int n;
    int x;
    int i;

    x = sound_06e902();
    mode = sc->args[0];
    switch (mode) {
    case 102:
        x = sound_06e65a(x) + 1;
        n = 2;
        break;
    case 103:
        x = sound_06e65a(x) + 5;
        n = 8;
        break;
    case 106:
        x = sound_06e682(x) + 1;
        n = 2;
        break;
    case 107:
        x = sound_06e682(x) + 5;
        n = 8;
        break;
    default:
        n = 0;
    }
    for (i = 0; i < n; i++, x++) {
        if (battle_0327ce(x)->fe8 == 0) {
            sc->var[9] = x;
            return;
        }
    }
    sc->var[9] = -1;
}

void sc_ai_query_value(Script *sc)
{
    int mode;
    int v;
    int x;
    int unused;

    x = sound_06e902();
    mode = sc->args[0];
    switch (mode) {
    case 102:
        v = battle_b_8C452950.n9a2;
        break;
    case 103:
        v = battle_b_8C452950.n9a6;
        break;
    case 104:
        v = battle_b_8C452950.n9a2 + battle_b_8C452950.n9a6;
        break;
    case 106:
        v = battle_b_8C452950.n9a4;
        break;
    case 107:
        v = battle_b_8C452950.n9a8;
        break;
    case 108:
        v = battle_b_8C452950.n9a4 + battle_b_8C452950.n9a8;
        break;
    }
    sc->var[9] = v;
}

void sc_ai_enemy_stat(Script *sc)
{
    int idx;
    EnemyData *e;
    int v;

    idx = util_074738(battle_b_8C2EB9E0, sc->args[0]);
    if (idx == -1) {
        sc->var[9] = -1;
        return;
    }
    e = &battle_b_8C6F4888[idx];
    switch (sc->args[1]) {
    case 0:
        v = e->f18;
        break;
    case 1:
        v = e->f1a;
        break;
    case 2:
        v = e->f1c;
        break;
    case 3:
        v = e->f14;
        break;
    case 4:
        v = e->f12;
        break;
    default:
        v = -1;
        break;
    }
    sc->var[9] = v;
}

void sc_ai_skill_info(Script *sc)
{
    AbiData *a;
    int id;
    int v;

    id = sc->args[0];
    if (id == -1) {
        v = -1;
    } else {
        a = &g_abidata[id];
        switch (sc->args[1]) {
        case 0:
            v = a->f14;
            break;
        case 1:
            v = a->f16;
            break;
        case 3:
            v = a->f40;
            break;
        case 2:
            v = a->f3a;
            break;
        case 4:
            v = a->f42;
            break;
        case 5:
            v = a->f54;
            break;
        }
    }
    sc->var[9] = v;
}

void sc_ai_enemy_type(Script *sc)
{
    int idx;

    if ((idx = util_074708(battle_b_8C2EB9E0, sc->args[0])) == -1) {
        sc->var[9] = idx;
    } else {
        sc->var[9] = util_074254(idx);
    }
}

void sc_ai_select_target(Script *sc)
{
    int mode;
    int x;

    mode = sc->args[0];
    if (mode >= 100) {
        switch (mode) {
        case 100:
            x = sound_06e902();
            break;
        case 101:
            x = sound_06e65a(sound_06e902());
            break;
        case 105:
            x = sound_06e682(sound_06e902());
            break;
        case 102:
            battle_ai_06d3d4(sc, battle_b_8C452950.l95c);
            return;
        default:
            x = sound_06e902();
        }
    } else {
        x = mode;
    }
    sc->var[9] = sound_06e638(x);
    sc->var[8] = x;
}

void sc_ai_unit_stat(Script *sc)
{
    int unused0;
    int unused1;
    BtlUnit *u;

    u = battle_0327ce(sc->args[0]);
    if (u == 0) {
        sc->var[9] = -1;
        return;
    }
    if (u->fe8 == 0) {
        sc->var[9] = -1;
        return;
    }
    switch (sc->args[1]) {
    case 0:
        sc->var[9] = u->f1e;
        break;
    case 1:
        sc->var[9] = u->f20;
        break;
    case 2:
        sc->var[9] = u->f22;
        break;
    case 3:
        sc->var[9] = u->f104;
        break;
    case 4:
        sc->var[9] = u->f106;
        break;
    case 5:
        sc->var[9] = u->fe4;
        break;
    case 6:
        sc->var[9] = u->fbc;
        break;
    case 7:
        sc->var[9] = u->f0c;
        break;
    case 8:
        sc->var[9] = u->f0e;
        break;
    case 9:
        sc->var[9] = u->f10;
        break;
    case 10:
        sc->var[9] = u->f100;
        break;
    case 11:
        sc->var[9] = u->f102;
        break;
    case 12:
        sc->var[9] = u->f92;
        break;
    }
}

void sc_ai_find_unit(Script *sc)
{
    int found;
    int c;
    int best;
    int v;
    short *p;

    p = battle_b_8C452950.l950;
    best = -1;
    for (;;) {
        c = *p++;
        if (c == -1) {
            break;
        }
        if (util_074312(c) == sc->args[1]) {
            v = util_074338(c);
            if (v > best) {
                best = v;
                found = c;
            }
        }
    }
    if (best >= 0) {
        sc->var[9] = 1;
        sc->var[8] = found;
    } else {
        sc->var[9] = 0;
    }
}

void sc_ai_count_state(Script *sc)
{
    int i;
    int n;
    int state;

    state = sc->args[0];
    if (state == 100) {
        sc->var[9] = battle_b_8C452950.n9a0;
        return;
    }
    n = 0;
    for (i = 0; i < 5; i++) {
        if (battle_0399c8(i, state) == 1) {
            n++;
        }
    }
    sc->var[9] = n;
}

void sc_ai_get_turn(Script *sc)
{
    sc->var[9] = B_8C2EC6F8;
}

void sc_ai_set_message(Script *sc)
{
    B_8C2EB9DC = script_get_string(sc, sc->args[0]);
}

void sc_ai_flag_set(Script *sc)
{
    int b;
    int w;
    int n;

    if ((n = sc->args[0]) > 63) {
        return;
    }
    if (n < 0) {
        error_report(3, D_8C08C244[7]);
    }
    w = n / 32;
    b = n % 32;
    B_8C2EBA38.flags[w] |= 1 << b;
}

void sc_ai_flag_clear(Script *sc)
{
    int b;
    int w;
    int n;

    if ((n = sc->args[0]) > 63) {
        return;
    }
    if (n < 0) {
        error_report(3, D_8C08C244[7]);
    }
    w = n / 32;
    b = n % 32;
    B_8C2EBA38.flags[w] &= ~(1 << b);
}

void sc_ai_flag_test(Script *sc)
{
    int b;
    int w;
    int n;

    if ((n = sc->args[0]) > 63) {
        return;
    }
    if (n < 0) {
        error_report(3, D_8C08C244[7]);
    }
    w = n / 32;
    b = n % 32;
    if (B_8C2EBA38.flags[w] & (1 << b)) {
        sc->var[9] = 1;
    } else {
        sc->var[9] = 0;
    }
}

void sc_ai_var_set(Script *sc)
{
    int n;

    if ((n = sc->args[0]) > 15) {
        return;
    }
    if (n < 0) {
        error_report(3, D_8C08C244[6]);
    }
    B_8C2EBA38.vars[n] = sc->args[1];
}

void sc_ai_var_get(Script *sc)
{
    int n;

    if ((n = sc->args[0]) > 15) {
        return;
    }
    if (n < 0) {
        error_report(3, D_8C08C244[6]);
    }
    sc->var[9] = B_8C2EBA38.vars[n];
}

void sc_ai_iter_begin(Script *sc)
{
    int res;
    int i;
    int lo;
    int n;

    B_8C452A34 = 0;
    B_8C452A38 = sc->args[0];
    B_8C452A3C = sc->args[1];
    if (B_8C452A3C == 5) {
        n = 0;
        lo = sound_06e65a(battle_b_8C2EB9D8) + 1;
        if (B_8C452A38 == 102 || B_8C452A38 == 104) {
            for (i = lo; i < lo + 2; i++) {
                if (sound_06e832(i) == 1) {
                    sc_b_8C4529AC[n++].id = i;
                }
            }
        }
        lo += 4;
        if (B_8C452A38 == 103 || B_8C452A38 == 104) {
            for (i = lo; i < lo + 8; i++) {
                if (sound_06e832(i) == 1) {
                    sc_b_8C4529AC[n++].id = i;
                }
            }
        }
        sc_b_8C4529AC[n].id = -1;
    } else {
        res = battle_ai_06e334(B_8C452A38, sc_b_8C4529AC);
        sound_06e542(B_8C452A3C, sc_b_8C4529AC);
        util_073b74(0, res, sc_b_8C4529AC);
    }
}

void sc_ai_iter_reset(Script *sc)
{
    B_8C452A34 = 0;
}

void sc_ai_iter_next(Script *sc)
{
    int d;

    d = sc_b_8C4529AC[B_8C452A34].d;
    if (d < 0) {
        d = -d;
    }
    sc->var[9] = d;
    sc->var[8] = sc_b_8C4529AC[B_8C452A34].id;
    B_8C452A34++;
}

int battle_ai_06e334(int set, AiCand *dst)
{
    int i;
    int n;

    n = 1;
    if (set == 100) {
        dst->id = battle_b_8C2EB9D8;
        dst++;
    } else if (set == 101) {
        dst->id = sound_06e65a(battle_b_8C2EB9D8);
        dst++;
    } else if (set == 105) {
        dst->id = sound_06e682(battle_b_8C2EB9D8);
        dst++;
    } else if (set == 120) {
        n = 0;
        for (i = 0; ; ) {
            if (battle_b_8C452950.l950[i] == -1) {
                break;
            }
            dst->id = battle_b_8C452950.l950[i++];
            dst++;
            n++;
        }
    } else {
        n = 0;
        if (set == 102 || set == 104) {
            for (i = 0; ; ) {
                if (battle_b_8C452950.l95c[i] == -1) {
                    break;
                }
                dst->id = battle_b_8C452950.l95c[i++];
                dst++;
                n++;
            }
        }
        if (set == 103 || set == 104) {
            for (i = 0; ; ) {
                if (battle_b_8C452950.l968[i] == -1) {
                    break;
                }
                dst->id = battle_b_8C452950.l968[i++];
                dst++;
                n++;
            }
        }
        if (set == 106 || set == 108) {
            for (i = 0; ; ) {
                if (battle_b_8C452950.l962[i] == -1) {
                    break;
                }
                dst->id = battle_b_8C452950.l962[i++];
                dst++;
                n++;
            }
        }
        if (set == 107 || set == 108) {
            for (i = 0; ; ) {
                if (battle_b_8C452950.l976[i] == -1) {
                    break;
                }
                dst->id = battle_b_8C452950.l976[i++];
                dst++;
                n++;
            }
        }
    }
    dst->id = -1;
    return n;
}

void sound_06e542(int mode, AiCand *list)
{
    int unused0;
    int id;
    int unused1;
    int unused2;
    int unused3;

    for (; (id = list->id) != -1; list++) {
        switch (mode) {
        case 0:
            list->d = -sound_06e6a4(id);
            break;
        case 1:
            list->d = sound_06e6a4(id);
            break;
        case 2:
            list->d = -sound_06e6e0(id);
            break;
        case 3:
            list->d = sound_06e6e0(id);
            break;
        case 4:
            list->d = -sound_06e71c(id);
            break;
        case 6:
            list->d = -util_074338(id);
            break;
        }
    }
}
