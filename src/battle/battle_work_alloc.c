/* battle_work_alloc.c -- translation unit battle_work_alloc (battle), 0x8C02C1D4-0x8C03C480, 128 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */
/* link: battle_st_turn_start */

#include "types.h"
#include "task.h"
#include "pad.h"
#include "gamedata.h"

/* include/battle.h with the fields this file names (proposals: 0x074 name, 0x0E4 s16) */
#define BATTLE_UNIT_COUNT 6

/* BattleUnit: 0x194 bytes. NOTES.md (6 x 0x194 at 8C2EBCEC); Rust battle.rs / docs/battle_scene.md (reserve arrays 8C2EC850, 8C2ED1C8) */
typedef struct BattleUnit {
    /* 0x000 */ s32 f_000;                       /* (b) ld 1, st 18; also 2-byte */
    /* 0x004 */ s16 hp;                          /* (a) asm 2 */
    /* 0x006 */ s16 mp;                          /* (a) asm 2 */
    /* 0x008 */ s16 hp_max;                      /* (a) asm 2 */
    /* 0x00A */ s16 mp_max;                      /* (a) asm 2 */
    /* 0x00C */ s16 f_00C;                       /* (b) ld 2, st 3 */
    /* 0x00E */ s16 f_00E;                       /* (b) ld 2, st 4 */
    /* 0x010 */ s16 f_010;                       /* (b) ld 2, st 4 */
    /* 0x012 */ s16 f_012;                       /* (b) ld 3, st 2 */
    /* 0x014 */ s16 f_014;                       /* (b) ld 3, st 2 */
    /* 0x016 */ s16 f_016;                       /* (b) ld 3, st 2 */
    /* 0x018 */ s16 f_018;                       /* (b) ld 5, st 4 */
    /* 0x01A */ s16 f_01A;                       /* (b) ld 5, st 5 */
    /* 0x01C */ s16 f_01C;                       /* (b) ld 7, st 6 */
    /* 0x01E */ s16 atk;                         /* (a) effective; asm 2 */
    /* 0x020 */ s16 def;                         /* (a) effective; asm 2 */
    /* 0x022 */ s16 spd;                         /* (a) effective; asm 2 */
    /* 0x024 */ f32 anim_speed;                  /* (a) asm 4 */
    /* 0x028 */ s16 bleed_turns;                 /* (a) no asm access seen */
    /* 0x02A */ s16 confuse_turns;               /* (a) no asm access seen */
    /* 0x02C */ s16 stun_turns;                  /* (a) no asm access seen */
    /* 0x02E */ s16 swap_seal_turns;             /* (a) no asm access seen */
    /* 0x030 */ s16 f_030;                       /* (b) st 9; sign? */
    /* 0x032 */ u8 unk_032[2];                   /* (-) */
    /* 0x034 */ s16 f_034;                       /* (b) ld 4, st 4 */
    /* 0x036 */ u8 unk_036[2];                   /* (-) */
    /* 0x038 */ s32 phase;                       /* (a) asm 4 */
    /* 0x03C */ s32 state;                       /* (a) asm 4 */
    /* 0x040 */ s16 pending_hit;                 /* (a) asm 2 */
    /* 0x042 */ s16 pending_kind;                /* (a) asm 2 */
    /* 0x044 */ s16 heal_amount;                 /* (a) asm 2 */
    /* 0x046 */ s16 f_046;                       /* (b) ld 5, st 5 */
    /* 0x048 */ s16 hit_damage;                  /* (a) asm 2 */
    /* 0x04A */ s16 delta_atk;
    /* 0x04C */ s16 delta_def;
    /* 0x04E */ s16 delta_spd;
    /* 0x050 */ s16 crit_rate;
    /* 0x052 */ s16 delta_052;
    /* 0x054 */ s16 delta_054;
    /* 0x056 */ s16 action_id;                   /* (a) asm 2 */
    /* 0x058 */ f32 hit_timer;                   /* (a) asm 4 */
    /* 0x05C */ f32 hit_step;                    /* (a) asm 4 */
    /* 0x060 */ f32 action_timer;                /* (a) asm 4 */
    /* 0x064 */ f32 action_step;                 /* (a) asm 4 */
    /* 0x068 */ s16 f_068;                       /* (b) ld 16, st 2 */
    /* 0x06A */ u8 unk_06A[2];                   /* (-) */
    /* 0x06C */ s32 f_06C;                       /* (b) ld 3, st 4 */
    /* 0x070 */ s32 f_070;                       /* (b) ld 4, st 5 */
    /* 0x074 */ char name[17];                   /* unit name (memcpy 18 bytes from MindDef) */
    /* 0x085 */ s8 f_085;                        /* (b) st 9; sign? */
    /* 0x086 */ s8 f_086;                        /* (b) st 6; sign? */
    /* 0x087 */ s8 f_087;                        /* (b) ld 4, st 7 */
    /* 0x088 */ s16 f_088;                       /* (b) ld 1, st 3 */
    /* 0x08A */ u8 unk_08A[6];                   /* (-) */
    /* 0x090 */ s16 guarding;                    /* (a) asm 2 */
    /* 0x092 */ s16 rank;                        /* (a) asm 2 */
    /* 0x094 */ s16 f_094;                       /* (b) ld 24, st 11 */
    /* 0x096 */ u8 unk_096[2];                   /* (-) */
    /* 0x098 */ u32 status;                      /* (a) asm 4 */
    /* 0x09C */ s32 f_09C;                       /* (b) ld 6, st 22 */
    /* 0x0A0 */ s16 mind_model[2];               /* field Minds' model ids (battle_load_party) */
    /* 0x0A4 */ s16 roster_model[6];             /* Memory roster model ids (battle_load_party) */
    /* 0x0B0 */ s16 abilities[5];                /* (a) asm 2 */
    /* 0x0BA */ s16 f_0BA;                       /* (b) ld 118, st 35 */
    /* 0x0BC */ s16 element;                     /* (a) asm 2 */
    /* 0x0BE */ s16 f_0BE;                       /* (b) st 3; sign? */
    /* 0x0C0 */ s16 f_0C0;                       /* (b) ld 3, st 11 */
    /* 0x0C2 */ s16 index;                       /* (a) asm 2 */
    /* 0x0C4 */ s16 pos_slot;                    /* (a) asm 2 */
    /* 0x0C6 */ s16 poison_dose;                 /* (a) asm 2 */
    /* 0x0C8 */ s16 f_0C8;                       /* (b) ld 1, st 9 */
    /* 0x0CA */ s16 f_0CA;                       /* (b) ld 3, st 13 */
    /* 0x0CC */ u8 unk_0CC[2];                   /* (-) */
    /* 0x0CE */ s16 swap_slot;
    /* 0x0D0 */ s16 f_0D0;
    /* 0x0D2 */ s16 swap_mind;
    /* 0x0D4 */ s16 f_0D4;
    /* 0x0D6 */ u8 unk_0D6[2];                   /* (-) */
    /* 0x0D8 */ s32 exp;                         /* (a) asm 4 */
    /* 0x0DC */ s32 money;                       /* (a) asm 4 */
    /* 0x0E0 */ s32 f_0E0;                       /* (b) ld 3, st 4 */
    /* 0x0E4 */ s16 f_0E4;                       /* st 2 (battle_030020) */
    /* 0x0E6 */ s16 mood;                        /* (a) asm 2 */
    /* 0x0E8 */ s16 f_0E8;                       /* (b) st 30; sign? */
    /* 0x0EA */ u8 unk_0EA[2];                   /* (-) */
    /* 0x0EC */ f32 f_0EC;                       /* (b) st 4 */
    /* 0x0F0 */ f32 f_0F0;                       /* (b) st 4 */
    /* 0x0F4 */ f32 f_0F4;                       /* (b) st 4 */
    /* 0x0F8 */ f32 f_0F8;                       /* (b) ld 2, st 5 */
    /* 0x0FC */ f32 f_0FC;                       /* (b) ld 2, st 6 */
    /* 0x100 */ s16 f_100;                       /* (b) ld 5, st 4 */
    /* 0x102 */ s16 f_102;                       /* (b) ld 5, st 6 */
    /* 0x104 */ s16 f_104;                       /* (b) ld 7, st 5 */
    /* 0x106 */ s16 stat_resist;                 /* (a) asm 2 */
    /* 0x108 */ s16 sealed_ability;              /* (a) asm 2 */
    /* 0x10A */ s16 f_10A;                       /* (b) ld 19, st 3 */
    /* 0x10C */ s16 hud_alpha;                   /* (a) asm 2 */
    /* 0x10E */ s8 f_10E;                        /* (b) ld 1 */
    /* 0x10F */ s8 f_10F;                        /* (b) ld 1 */
    /* 0x110 */ f32 hud_t;                       /* (a) asm 4 */
    /* 0x114 */ s16 icon_x;                      /* (a) asm 2 */
    /* 0x116 */ s16 icon_y;                      /* (a) asm 2 */
    /* 0x118 */ s16 f_118;                       /* (b) ld 1 */
    /* 0x11A */ s16 hit_delay;                   /* (a) asm 2 */
    /* 0x11C */ s16 f_11C;                       /* (b) ld 1, st 3 */
    /* 0x11E */ s16 f_11E;                       /* (b) ld 2, st 6 */
    /* 0x120 */ s16 cheer;                       /* (a) asm 2 */
    /* 0x122 */ s8 f_122;                        /* (b) ld 5, st 4 */
    /* 0x123 */ u8 unk_123[1];                   /* (-) */
    /* 0x124 */ f32 tint[3];                     /* (a) no asm access seen */
    /* 0x130 */ s32 tint_class;                  /* (a) asm 4 */
    /* 0x134 */ u8 unk_134[36];                  /* (-) */
    /* 0x158 */ s16 status_anim;                 /* (a) no asm access seen */
    /* 0x15A */ u8 unk_15A[8];                   /* (-) */
    /* 0x162 */ s16 f_162;                       /* (b) st 2; sign? */
    /* 0x164 */ s16 no_guard;                    /* (a) asm 2 */
    /* 0x166 */ s16 rage;                        /* (a) asm 2 */
    /* 0x168 */ s16 power_down;                  /* (a) asm 2 */
    /* 0x16A */ s16 morale_mark;                 /* (a) asm 2 */
    /* 0x16C */ s16 redirect;                    /* (a) asm 2 */
    /* 0x16E */ s16 f_16E;                       /* (b) ld 7, st 3 */
    /* 0x170 */ s16 f_170;                       /* (b) ld 1 */
    /* 0x172 */ s16 f_172;                       /* (b) ld 1 */
    /* 0x174 */ s16 f_174;                       /* (b) ld 2, st 5 */
    /* 0x176 */ u8 unk_176[2];                   /* (-) */
    /* 0x178 */ f32 mp_drain;                    /* (a) asm 4 */
    /* 0x17C */ f32 mp_drain_step;               /* (a) asm 4 */
    /* 0x180 */ s16 hit_se;                      /* (a) asm 2 */
    /* 0x182 */ s16 death_se[2];                 /* (a) asm 2 */
    /* 0x186 */ u8 unk_186[2];                   /* (-) */
    /* 0x188 */ f32 lunge;                       /* (a) asm 4 */
    /* 0x18C */ s16 f_18C;                       /* (b) ld 2, st 1 */
    /* 0x18E */ s16 f_18E;                       /* (b) ld 28, st 12; also 1-byte */
    /* 0x190 */ s32 f_190;                       /* (b) ld 13, st 15 */
} BattleUnit;

/* BattleWork: 0x320 bytes. battle_work_alloc: task_create(4, 0x320, 0, 0); work pointer stored at 8C2EBCE8 */
typedef struct BattleWork {
    /* 0x000 */ s32 entries[200];                /* (c) 100 x 8-byte {s32 id, key} list: idx*8 + base (battle.c), party_get_member / util_073b74 sort buffer; asm 4 */
} BattleWork;


/* from src/battle/battle_03264a.c */

Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);

extern BattleWork *g_battle_work;

/* battle task work area (0x2C bytes), battle_start */
typedef struct BattleTask {
    f32   fade;                  /* 0x00 */
    f32   fade_step;             /* 0x04 */
    Task *task_08;               /* 0x08 */
    Task *task_0c;               /* 0x0C */
    Task *task_10[2];            /* 0x10 */
    Task *task_18;               /* 0x18 */
    Task *task_1c;               /* 0x1C */
    Task *task_20[2];            /* 0x20 */
    s32   f_28;                  /* 0x28 */
} BattleTask;

/* master globals (8C2EDF68, src/master/master_create.c) */
typedef struct MasterGlobals {
    int state;                  /* 0x00 g_master_state */
    Task *field_task;           /* 0x04 g_field_task */
    Task *battle_task;          /* 0x08 */
    unsigned int movie_flags;   /* 0x0C g_movie_flags */
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int load_mask;              /* 0x24 */
} MasterGlobals;
extern MasterGlobals B_8C2EDF68;

/* task object (task->obj) */
typedef struct TaskObj {
    char pad00[0x40];
    float f40;                  /* 0x40: position */
    float f44;
    float f48;
    float f4C;                  /* 0x4C */
    char pad50[0x0C];
    int f5C;                    /* 0x5C */
    char pad60[0x24];
    float f84;                  /* 0x84 */
    char pad88[0x0C];
    int f94;                    /* 0x94 */
    char pad98[4];
    int f9C;                    /* 0x9C */
    float fA0;                  /* 0xA0 */
} TaskObj;

extern BattleUnit g_battle_units[6];
extern BattleUnit g_battle_reserve_enemy[6];

/* turn order entry (battle_b_8C2EC74C[]), ended by who == 6 */
typedef struct TurnEntry {
    s16   spd;
    s16   who;
} TurnEntry;
extern TurnEntry battle_b_8C2EC74C[7];

/* battle message box rectangle (battle_d_8C08AD4C) */
typedef struct BattleBox {
    s16   x, y, w, h;
    s16   e;
} BattleBox;
extern BattleBox battle_d_8C08AD4C[];

/* message window definition (72 bytes) passed to msgwin_create */
typedef struct MsgWinDef {
    f32   x;                     /* 0x00 */
    u8    unk_04[56];
    char *text;                  /* 0x3C */
    u8    unk_40[8];
} MsgWinDef;
extern MsgWinDef D_8C078E20;

/* battle debug menu entry (D_8C08A7B0[6]) */
typedef struct BattleDebugItem {
    s32   value;
    char *name;
    s32   min;
    s32   max;
} BattleDebugItem;
extern BattleDebugItem D_8C08A7B0[];
extern Vec3f battle_d_8C08A81C[];              /* enemy camera targets by Mind count */
extern s32 D_8C08A818;
extern Vec3f B_8C2EC784;                       /* camera target */
extern s32 D_8C08A810;                         /* debug menu on */
extern s32 D_8C08A814;                         /* debug menu cursor */
extern char D_8C078E68[];                      /* ">" */
extern char D_8C078E6C[];                      /* "%s %d" */

/* battle camera task work */
typedef struct BattleCamWork {
    f32   phase;                 /* 0x00 */
    f32  *blend;                 /* 0x04 */
} BattleCamWork;

/* game data block (menu_b_8C2EDFB0), only what this file touches */
typedef struct BtlGameData {
    u8    unk_00[0xD6];
    MindRecord minds[66];        /* 0xD6: g_minds */
} BtlGameData;
extern BtlGameData menu_b_8C2EDFB0;

/* Mind / enemy definition record (80 bytes), util_b_8C6F4884[] */
typedef struct MindDef {
    s16   id;                    /* 0x00 */
    char  name[18];              /* 0x02 */
    s16   atk;                   /* 0x14 */
    s16   def;                   /* 0x16 */
    s16   spd;                   /* 0x18 */
    s16   hp;                    /* 0x1A */
    s16   mp;                    /* 0x1C */
    s16   resist[2];             /* 0x1E */
    s16   f22;                   /* 0x22 */
    s16   abilities[5];          /* 0x24 */
    s16   eq[12];                /* 0x2E */
    s16   f46;                   /* 0x46 */
    s16   f48;                   /* 0x48 */
    s16   exp;                   /* 0x4A */
    u16   money;                 /* 0x4C */
    s16   pad4e;
} MindDef;
extern MindDef *util_b_8C6F4884;

/* stat block (util_074b42 / util_074bf6) */
typedef struct GdStats {
    s16   atk, def, spd, hp, mp, f0a, f0c;
} GdStats;

void *memcpy(void *, const void *, unsigned int);
void *memset(void *, int, unsigned int);
int rand(void);

void battle_st_init(Task *task);
void battle_destroy(Task *task);
void movie_07257e(int a, int b);
void tex_slot_free(int slot);
void gfx_frame_setup(void);
void tex_slot_upload(int slot, int w, int h);
void sprite_anim_bind(void *a, void *b, int slot);
void battle_03c452(void);
void battle_045948(void);
void battle_02e3b4(void);
void battle_vars_reset(void);
void battle_02d768(void);
void battle_st_setup(Task *task);
void overlay_show(int n);
void bgm_stop(int a);
void task_kill(Task *task);
void model_slots_free_all(void);
void tex_slots_free_dynamic(void);
int movie_0724f0(int a);
void movie_07271c(int a, int b);
void tex_slot_free(int slot);
/* enemy definition record (92 bytes), battle_b_8C6F4880[] (despiria-viewer battle.rs EnemyDef) */
typedef struct EnemyDef {
    s16   id;                    /* 0x00 */
    char  name[18];              /* 0x02 */
    s16   atk;                   /* 0x14 */
    s16   def;                   /* 0x16 */
    s16   spd;                   /* 0x18 */
    s16   hp;                    /* 0x1A */
    s16   resist[2];             /* 0x1C */
    s16   n_parts;               /* 0x20 */
    s16   parts[6];              /* 0x22 */
    s16   f_2E[2];               /* 0x2E */
    s16   pool[8];               /* 0x32 */
    u16   exp;                   /* 0x42 */
    s32   money;                 /* 0x44 */
    u8    unk_48[2];
    s16   drops[3];              /* 0x4A */
    s8    f_50;                  /* 0x50 */
    u8    unk_51;
    s8    attack0;               /* 0x52 */
    s8    attack1;
    s8    attack2;
    s8    bgm;                   /* 0x55 */
    s8    rank;                  /* 0x56 */
    u8    unk_57;
    s16   death_se;              /* 0x58 */
    s16   death_se2;             /* 0x5A */
} EnemyDef;
extern EnemyDef *battle_b_8C6F4880;
extern s16 battle_b_8C2EDB4E;                  /* enemy id (s16 copy) */
s32 battle_ai_create(int kind, int id);
s32 battle_rand_percent(s32 lo, s32 hi);
void battle_030eac(BattleUnit *src);
unsigned int strlen(const char *);
int battle_032ae0(int n, char *buf);
s16 battle_032a42(char c);
int sprintf(char *, const char *, ...);
char *strcat(char *, const char *);
void srand(unsigned int seed);
int timer_count(void);
int battle_032480(short kind);
int battle_033ed0(s16 who, s16 side, s16 v);
float battle_03408e(s16 pct);
s16 battle_0348f0(s16 v);
s16 battle_034960(s16 a, s16 b);
extern s8 D_8C08A88C[4][4];                    /* element multiplier x10 */
extern s8 D_8C08A89C[4][4];                    /* element hit rate % */
s16 battle_03c1bc(void);
void battle_034acc(s16 kind, s16 target);
void battle_035a28(s16 kind, s16 side, s16 abil);
extern s16 B_8C2EC83E;
extern s16 battle_d_8C08AC08[][3];             /* target rows */
u8 battle_03c0fe(s16 who, s16 id);
int battle_039ce6(int side);
extern BattleUnit *battle_b_8C2EC790[];      /* target units, 0-ended */
void battle_0387a8(BattleUnit *u);
s16 battle_03bf4e(s16 id);
s16 battle_034840(s16 v);
s16 battle_034708(BattleUnit *t, s16 v, s16 item);
/* ability definition record (g_abidata, 88 bytes) */
typedef struct AbilDef {
    u8    unk_00[20];
    s16   category;              /* 0x14: 0 damage, 1 heal, 2 status */
    s16   kind;                  /* 0x16: effect */
    u8    unk_18[34];
    s16   f_3A;                  /* 0x3A: action kind for battle_034acc/035a28 */
    s16   f_3C;                  /* 0x3C: hit delay class / se (battle_03bf4e) */
    s16   mp_cost;               /* 0x3E */
    s16   hit;                   /* 0x40: hit % */
    s16   power;                 /* 0x42 */
    s16   d_atk;                 /* 0x44: stat change amounts */
    s16   d_def;
    s16   d_spd;
    s16   d_4A;
    s16   d_4C;
    s16   f_4E;
    s16   f_50;
    s16   f_52;
    s16   element;               /* 0x54 */
    u8    f_56;
    u8    grp;                   /* 0x57: target group */
} AbilDef;
extern AbilDef *g_abidata;
int battle_03c370(int elem);
void battle_03c2ec(int cls, BattleUnit *u);
void battle_03c35c(int cls, BattleUnit *u);
/* item record (80 bytes), g_itemdata[] */
typedef struct BtlItemDef {
    u8    unk_00[0x40];
    s16   abil;                  /* 0x40: ability used */
    s16   unk_42;
    s16   power;                 /* 0x44 */
    u8    unk_46[10];
} BtlItemDef;
extern BtlItemDef *g_itemdata;
/* enemy action / attack record (44 bytes), battle_b_8C6F4888[]: [0] bare hands, [75 + item id] weapons */
typedef struct EnemyAct {
    u8    unk_00[18];
    s16   power;                 /* 0x12 */
    s16   hit;                   /* 0x14: hit % */
    s16   ailment;               /* 0x16: status code (battle_03aec2) */
    s16   f_18;
    s16   effect;                /* 0x1A */
    s16   target;                /* 0x1C: 13 = group */
    s16   d_atk;                 /* 0x1E */
    s16   d_def;                 /* 0x20 */
    s16   d_spd;                 /* 0x22 */
    s16   f_24;
    s16   f_26;
    s16   delay;                 /* 0x28 */
    u8    f_2A;
    u8    grp;                   /* 0x2B: target group */
} EnemyAct;
extern EnemyAct *battle_b_8C6F4888;

void battle_load_party(void);
void battle_load_enemies(void);
Task *battle_02e2ae(f32 *blend);
int util_0746d4(int a);
void sound_06f1fc(int a, int b);
void bgm_volume_fade(int a, int b, int c);
void battle_st_load(Task *task);
void battle_st_intro(Task *task);
void battle_st_round_start(Task *task);
void battle_st_turn_start(Task *task);
void battle_st_first_turn(Task *task);
void battle_st_next_turn(Task *task);
void battle_st_main(Task *task);
void battle_st_gameover(Task *task);
void battle_st_victory(Task *task);
void battle_st_escape(Task *task);
void battle_swap_failed_msg(BattleUnit *u);
void battle_draw_bar(s16 x, s16 y, s16 w, s16 h, s16 e, u32 c0, u32 c1, u32 c2, u32 c3);
void battle_03b29c(s16 a, s16 b);
void battle_0336ac(char *s, s16 x, s16 y, s16 w, s16 h);
void battle_status_effects_update(BattleUnit *u);
int battle_03c480(void);
int battle_03fbbc(int who);
void battle_043960(int who);
void battle_confused_msg(char *name);
void text_measure(char *s, int *len, int *width);
int msgwin_create(MsgWinDef *def);
int menu_05890c(int *p, int a, int b, int c);
void njPrint(unsigned int loc, const char *fmt, ...);
void battle_set_anim_speed(int a, int b);
u32 battle_02d950(int kind);
float crt_075164(float a);
void battle_02dbd0(Task *task);
void battle_02e028(Task *task);
void battle_02e098(Task *task);
s16 battle_032ba8(s8 dir, s16 cur, s16 side, s16 mode);
s16 battle_032f14(s8 dir, s16 cur, s16 side, s16 mode);
BattleUnit *battle_02ff8e(int cur);
s16 battle_033280(s8 dir, s16 cur, s16 side, s16 mode);
int util_074498(int id);
void util_074b42(GdStats *b, s16 *eq);
void util_074bf6(GdStats *b);
float battle_03a340(s16 a, s16 b, s16 c);
s16 battle_032418(s16 cur);
s16 text_center_x(char *s, s16 x, s16 w, s16 h);
void print_text(char *s, int x, int y, int a);
void battle_03bb14(s16 x, s16 y, s16 who);
void battle_0451de(int anim, int frame, float x, float y, float z, float sx, float sy, float rot, float a);
int anim_frame_count(int anim, int a);
int se_play(short se);
int tex_slot_load_afs(int dir, int file, int slot);
int model_slot_load0(int model, int slot);
int file_load_done(int handle);
s16 battle_party_slot_unit(s16 slot);
Task *battle_alua_create(BattleUnit *unit, Vec3f pos);
Task *battle_mind_create(BattleUnit *unit, int slot, int flag, Vec3f pos);
Task *battle_enemy_create(BattleUnit *unit);
Task *battle_enemy_model_create(BattleUnit *unit, int slot, int flag, Vec3f pos);

extern Task *battle_b_8C2EBCE4;
/* two 4-byte records cleared by battle_start (B_8C2EBA38) */
typedef struct BattleSlot4 {
    s32   v;
} BattleSlot4;
extern BattleSlot4 B_8C2EBA38[2];
extern s8 B_8C2EBA40[16];
extern u8 D_8C078DE8[];
extern u8 D_8C078DF0[];
extern u8 D_8C078DF8[];
extern Vec3f g_battle_pos_rows[];
extern Vec3f battle_b_8C2EC6B0[];             /* target cursor positions */
extern s32 battle_b_8C2EC77C;
extern s32 battle_b_8C2EC780;
extern u8 D_8C08A780[];
extern Vec3f battle_b_8C2EC6FC[4];          /* model positions, from D_8C08A780 */
extern Task *B_8C2EC744;
extern s32 B_8C2EC72C;                        /* load handles (24 bytes cleared by battle_start) */
extern s32 B_8C2EC730;                        /* background texture */
extern s32 B_8C2EC734;                        /* enemy models */
extern s32 B_8C2EC738;
extern s32 B_8C2EC73C;                        /* Mind models */
extern s32 B_8C2EC740;
extern s16 B_8C2EC6F8;
extern f32 battle_b_8C2EC76C;
extern f32 B_8C2EC770;
extern f32 B_8C2EC774;
extern s32 B_8C2EDB5C;
extern s32 B_8C2EDB60;
extern u32 g_options;
extern s32 B_8C2EC778;
extern s32 D_8C08C2A0;
extern BattleUnit g_battle_reserve_party[6];
extern char D_8C078E08[];                      /* SJIS "swap failed!" */
extern BattleUnit *battle_b_8C2EC748;          /* unit acting this turn */
extern char B_8C2EC7B2[];
extern s8 battle_b_8C2EDB5B;
extern s8 B_8C2EDB5A;
extern s16 battle_b_8C2EC7B0;
extern s8 battle_b_8C2EC7FA;
extern s32 battle_b_8C2EC7FC;                  /* cursor anim frame */
extern s32 battle_b_8C2EC800;                  /* target cursor */
extern s16 B_8C2EC7AC;
extern s16 battle_b_8C2EC7AE;
extern s32 battle_b_8C2EC804[6];
extern f32 battle_b_8C2EC81C;                   /* target cursor scale */
extern f32 battle_b_8C2EC820;                   /* target cursor rotation */
extern s16 battle_b_8C2EC824;                   /* target chosen */
extern BattleUnit *B_8C2EC828;
extern BattleUnit *B_8C2EC830;
extern s16 battle_b_8C2EC834;
extern BattleUnit *B_8C2EC838;
extern s16 battle_b_8C2EC83C;
extern s16 battle_b_8C2EC82C;                   /* target side */
extern s16 g_battle_targets[];
extern BattleBox battle_d_8C08AD58[];
extern s16 battle_b_8C2EC664;
extern s16 battle_b_8C2EBA50;
extern s32 battle_b_8C2EB9E0;
extern s16 battle_b_8C2EB9BC;
extern s8 B_8C2EC768;

Task *battle_work_alloc(void)
{
    Task *task;

    task = task_create(4, 0x320, 0, 0, 9, 0, 3, 0);
    if (task == 0) {
        return 0;
    }
    g_battle_work = task->work;
    return task;
}
Task *battle_start(void)
{
    Task *task;
    BattleTask *w;
    s32 i;

    battle_b_8C2EBCE4 = task = task_create(3, 44, battle_st_init, battle_destroy, 9, 0, 3, 0);
    if (task == 0) {
        return 0;
    }
    w = task->work;
    w->fade = 0.0f;
    w->fade_step = 1.0f;
    w->task_08 = 0;
    w->task_0c = 0;
    w->task_18 = 0;
    w->task_1c = 0;
    w->f_28 = 0;
    for (i = 0; i < 2; i++) {
        w->task_10[i] = 0;
        w->task_20[i] = 0;
    }
    movie_07257e(0, 1);
    for (i = 0; i < 2; i++) {
        B_8C2EBA38[i].v = 0;
    }
    for (i = 0; i < 16; i++) {
        B_8C2EBA40[i] = 0;
    }
    tex_slot_free(8);
    gfx_frame_setup();
    tex_slot_upload(8, 0x400, 0x200);
    sprite_anim_bind(D_8C078DE8, D_8C078DF0, 8);
    memcpy(battle_b_8C2EC6FC, D_8C08A780, 48);
    battle_03c452();
    battle_045948();
    battle_02e3b4();
    battle_vars_reset();
    battle_02d768();
    B_8C2EC744 = battle_work_alloc();
    memset(&B_8C2EC72C, 0, 24);
    B_8C2EC6F8 = 0;
    battle_b_8C2EC76C = 0.0f;
    B_8C2EC770 = 0.02f;
    B_8C2EC774 = 0.0f;
    B_8C2EDB5C = 0;
    if (g_options & 4) {
        B_8C2EDB60 = 1;
    } else {
        B_8C2EDB60 = 0;
    }
    B_8C2EC778 = rand();
    return task;
}
void battle_st_init(Task *task)
{
    BattleTask *w;
    s32 unused[4];

    w = task->work;
    if (D_8C08C2A0 == 1) {
        return;
    }
    overlay_show(8);
    w->fade = 0.0f;
    w->fade_step = 1.0f / 90.0f;
    task->update = battle_st_setup;
    return;
}
void battle_st_fadeout(Task *task)
{
    BattleTask *w;
    s32 i;

    w = task->work;
    if (w->fade >= 1.0f) {
        bgm_stop(0);
        task_kill(task);
    }
    w->fade += w->fade_step;
    task_kill(w->task_1c);
    for (i = 0; i < 2; i++) {
        task_kill(w->task_20[i]);
    }
}
void battle_destroy(Task *task)
{
    BattleTask *w;
    s32 i;
    Task *t;

    w = task->work;
    task_kill(w->task_08);
    task_kill(w->task_0c);
    for (i = 0; i < 2; i++) {
        task_kill(w->task_10[i]);
    }
    task_kill(w->task_18);
    task_kill(w->task_1c);
    for (i = 0; i < 2; i++) {
        task_kill(w->task_20[i]);
    }
    for (i = 3; i < 6; i++) {
        task_kill((Task *)g_battle_units[i].f_190);
    }
    for (i = 0; i < 6; i++) {
        task_kill((Task *)g_battle_reserve_enemy[i].f_190);
    }
    task_kill(B_8C2EC744);
    model_slots_free_all();
    tex_slots_free_dynamic();
    B_8C2EDF68.state = 3;
    if (movie_0724f0(0) == 1) {
        movie_07257e(0, 0);
        movie_07271c(0, 1);
    } else {
        t = task_create(4, 0, 0, 0, 1, 8, 3, 0);
        ((TaskObj *)t->obj)->f5C = 1;
        B_8C2EDF68.battle_task = t;
    }
    if (B_8C2EDF68.field_task != 0) {
        ((TaskObj *)B_8C2EDF68.field_task->obj)->f5C = 1;
    }
    battle_b_8C2EB9BC = 0;
    B_8C2EC768 = 0;
}
void battle_st_setup(Task *task)
{
    BattleTask *w;

    w = task->work;
    if (B_8C2EDF68.field_task != 0) {
        ((TaskObj *)B_8C2EDF68.field_task->obj)->f5C = 0;
        tex_slot_free(22);
        tex_slot_free(23);
        tex_slot_free(24);
    }
    battle_load_party();
    battle_load_enemies();
    w->task_08 = battle_02e2ae(&w->fade);
    bgm_stop(0);
    bgm_stop(1);
    sound_06f1fc(util_0746d4(battle_b_8C2EB9E0), 2);
    bgm_volume_fade(2, 255, 0);
    w->fade += w->fade_step;
    task->update = battle_st_load;
    B_8C2EC774 = 0.0f;
}
void battle_st_load(Task *task)
{
    BattleTask *w;
    Vec3f pos;

    w = task->work;
    w->fade += w->fade_step;
    if (B_8C2EC774 == 0.0f) {
        battle_b_8C2EC77C = battle_b_8C2EC780 = 0;
        tex_slot_free(36);
        B_8C2EC730 = tex_slot_load_afs(3, battle_b_8C2EB9E0, 36);
        if (battle_b_8C2EB9E0 == 42) {
            sprite_anim_bind(D_8C078DE8, D_8C078DF8, 36);
        } else {
            sprite_anim_bind(D_8C078DE8, D_8C078DF8, 36);
        }
        battle_b_8C2EC77C++;
        if (g_battle_units[4].f_0BA == 1) {
            B_8C2EC734 = model_slot_load0(g_battle_units[3].mind_model[0], 0);
            battle_b_8C2EC77C++;
        }
        if (g_battle_units[5].f_0BA == 1) {
            B_8C2EC738 = model_slot_load0(g_battle_units[3].mind_model[1], 1);
            battle_b_8C2EC77C++;
        }
        if (g_battle_units[1].f_0BA == 1) {
            B_8C2EC73C = model_slot_load0(g_battle_units[0].mind_model[0], 2);
            battle_b_8C2EC77C++;
        }
        if (g_battle_units[2].f_0BA == 1) {
            B_8C2EC740 = model_slot_load0(g_battle_units[0].mind_model[1], 3);
            battle_b_8C2EC77C++;
        }
        B_8C2EC774 += B_8C2EC770;
        if (w->task_0c != 0) {
            w->task_0c = 0;
        }
    }
    if (w->task_1c == 0) {
        w->task_1c = battle_alua_create(&g_battle_units[0], g_battle_pos_rows[battle_party_slot_unit(0)]);
    }
    if (g_battle_units[1].f_0BA == 1) {
        if (w->task_20[0] == 0) {
            if (file_load_done(B_8C2EC73C) == 1) {
                    pos.x = battle_b_8C2EC6FC[2].x;
                    pos.y = battle_b_8C2EC6FC[2].y;
                    pos.z = battle_b_8C2EC6FC[2].z;
                    w->task_20[0] = battle_mind_create(&g_battle_units[1], 2, 0, pos);
                    g_battle_units[1].f_0EC = g_battle_pos_rows[battle_party_slot_unit(1)].x;
                    g_battle_units[1].f_0F0 = g_battle_pos_rows[battle_party_slot_unit(1)].y;
                    g_battle_units[1].f_0F4 = g_battle_pos_rows[battle_party_slot_unit(1)].z;
                    battle_b_8C2EC780++;
            }
        }
    }
    if (g_battle_units[2].f_0BA == 1) {
        if (w->task_20[1] == 0) {
            if (file_load_done(B_8C2EC740) == 1) {
                    pos.x = battle_b_8C2EC6FC[3].x;
                    pos.y = battle_b_8C2EC6FC[3].y;
                    pos.z = battle_b_8C2EC6FC[3].z;
                    w->task_20[1] = battle_mind_create(&g_battle_units[2], 3, 0, pos);
                    g_battle_units[2].f_0EC = g_battle_pos_rows[battle_party_slot_unit(2)].x;
                    g_battle_units[2].f_0F0 = g_battle_pos_rows[battle_party_slot_unit(2)].y;
                    g_battle_units[2].f_0F4 = g_battle_pos_rows[battle_party_slot_unit(2)].z;
                    battle_b_8C2EC780++;
            }
        }
    }
    if (w->task_0c == 0) {
        if (file_load_done(B_8C2EC730) == 1) {
                w->task_0c = battle_enemy_create(&g_battle_units[3]);
                battle_b_8C2EC780++;
        }
    }
    if (g_battle_units[4].f_0BA == 1) {
        if (w->task_10[0] == 0) {
            if (file_load_done(B_8C2EC734) == 1) {
                    pos.x = battle_b_8C2EC6FC[0].x;
                    pos.y = battle_b_8C2EC6FC[0].y;
                    pos.z = battle_b_8C2EC6FC[0].z;
                    w->task_10[0] = battle_enemy_model_create(&g_battle_units[4], 0, 0, pos);
                    battle_b_8C2EC780++;
            }
        }
    }
    if (g_battle_units[5].f_0BA == 1) {
        if (w->task_10[1] == 0) {
            if (file_load_done(B_8C2EC738) == 1) {
                    pos.x = battle_b_8C2EC6FC[1].x;
                    pos.y = battle_b_8C2EC6FC[1].y;
                    pos.z = battle_b_8C2EC6FC[1].z;
                    w->task_10[1] = battle_enemy_model_create(&g_battle_units[5], 1, 0, pos);
                    battle_b_8C2EC780++;
            }
        }
    }
    if (file_load_done(B_8C2EC72C) == 1) {
        if (battle_b_8C2EC77C == battle_b_8C2EC780 && w->fade >= 1.0f && w->task_0c != 0) {
            if (B_8C2EC774 > 1.0f) {
                task->update = battle_st_intro;
                w->fade = 0.0f;
                B_8C2EC774 = 0.0f;
            } else {
                B_8C2EC774 += B_8C2EC770;
            }
        }
    }
}
void battle_st_intro(Task *task)
{
    task->update = battle_st_round_start;
}
void battle_st_round_start(Task *task)
{
    B_8C2EC768 = 0;
    task->update = battle_st_turn_start;
}
void battle_st_turn_start(Task *task)
{
    BattleUnit *u;
    s32 i;

    if (g_battle_units[3].state == 5) {
        return;
    }
    u = g_battle_units;
    for (i = 0; i < 6; i++, u++) {
        if (u->hp > 0) {
            u->state = 0;
            u->phase = 0;
        }
    }
    g_battle_units[0].f_000 = 0;
    g_battle_units[1].f_000 = 0;
    g_battle_units[2].f_000 = 0;
    if (B_8C2EC768 == 0) {
        task->update = battle_st_first_turn;
        B_8C2EC768 = 1;
    } else {
        task->update = battle_st_next_turn;
    }
}
void battle_st_first_turn(Task *task)
{
    s32 i;
    int j;
    int n;
    TurnEntry tmp;

    n = 0;
    for (i = 0; i < 6; i++) {
        g_battle_units[i].f_0C0 = 0;
        g_battle_units[i].f_0CA = 0;
        g_battle_units[i].f_0C8 = 0;
        g_battle_units[i].f_034 = 2;
    }
    if (g_battle_units[0].spd >= g_battle_units[3].spd) {
        battle_b_8C2EC74C[n].spd = g_battle_units[0].spd;
        battle_b_8C2EC74C[n].who = 0;
        n++;
        battle_b_8C2EC74C[n].spd = g_battle_units[3].spd;
        battle_b_8C2EC74C[n].who = 3;
        n++;
    } else {
        battle_b_8C2EC74C[n].spd = g_battle_units[3].spd;
        battle_b_8C2EC74C[n].who = 3;
        n++;
        battle_b_8C2EC74C[n].spd = g_battle_units[0].spd;
        battle_b_8C2EC74C[n].who = 0;
        n++;
    }
    if (g_battle_units[1].f_0BA == 1 && !(g_battle_units[1].status & 1)) {
        battle_b_8C2EC74C[n].spd = g_battle_units[1].spd;
        battle_b_8C2EC74C[n].who = 1;
        n++;
    }
    if (g_battle_units[2].f_0BA == 1 && !(g_battle_units[2].status & 1)) {
        battle_b_8C2EC74C[n].spd = g_battle_units[2].spd;
        battle_b_8C2EC74C[n].who = 2;
        n++;
    }
    if (g_battle_units[4].f_0BA == 1 && !(g_battle_units[4].status & 1)) {
        battle_b_8C2EC74C[n].spd = g_battle_units[4].spd;
        battle_b_8C2EC74C[n].who = 4;
        n++;
    }
    if (g_battle_units[5].f_0BA == 1 && !(g_battle_units[5].status & 1)) {
        battle_b_8C2EC74C[n].spd = g_battle_units[5].spd;
        battle_b_8C2EC74C[n].who = 5;
        n++;
    }
    for (i = 2; i < n; i++) {
        for (j = n - 1; j > i; j--) {
            if (battle_b_8C2EC74C[j - 1].spd < battle_b_8C2EC74C[j].spd) {
                tmp.spd = battle_b_8C2EC74C[j].spd;
                tmp.who = battle_b_8C2EC74C[j].who;
                battle_b_8C2EC74C[j].spd = battle_b_8C2EC74C[j - 1].spd;
                battle_b_8C2EC74C[j].who = battle_b_8C2EC74C[j - 1].who;
                battle_b_8C2EC74C[j - 1].spd = tmp.spd;
                battle_b_8C2EC74C[j - 1].who = tmp.who;
            }
        }
    }
    battle_b_8C2EC74C[n].spd = 0;
    battle_b_8C2EC74C[n].who = 6;
    battle_b_8C2EC664 = 0;
    task->update = battle_st_main;
    g_battle_units[0].f_000 = 0;
    g_battle_units[1].f_000 = 0;
    g_battle_units[2].f_000 = 0;
    battle_b_8C2EBA50 = 1;
    B_8C2EC6F8++;
}
void battle_st_next_turn(Task *task)
{
    s32 i;
    int j;
    int n;
    TurnEntry tmp;

    n = 0;
    for (i = 0; i < 6; i++) {
        g_battle_units[i].f_0C0 = 0;
        g_battle_units[i].f_0CA = 0;
        g_battle_units[i].action_step = 0.0f;
        g_battle_units[i].action_timer = 0.0f;
        g_battle_units[i].f_0C8 = 0;
        g_battle_units[i].f_034 = 2;
    }
    battle_b_8C2EC74C[n].spd = g_battle_units[0].spd;
    battle_b_8C2EC74C[n].who = 0;
    n++;
    battle_b_8C2EC74C[n].spd = g_battle_units[3].spd;
    battle_b_8C2EC74C[n].who = 3;
    n++;
    if (g_battle_units[1].f_0BA == 1 && !(g_battle_units[1].status & 1)) {
        battle_b_8C2EC74C[n].spd = g_battle_units[1].spd;
        battle_b_8C2EC74C[n].who = 1;
        n++;
    }
    if (g_battle_units[2].f_0BA == 1 && !(g_battle_units[2].status & 1)) {
        battle_b_8C2EC74C[n].spd = g_battle_units[2].spd;
        battle_b_8C2EC74C[n].who = 2;
        n++;
    }
    if (g_battle_units[4].f_0BA == 1 && !(g_battle_units[4].status & 1)) {
        battle_b_8C2EC74C[n].spd = g_battle_units[4].spd;
        battle_b_8C2EC74C[n].who = 4;
        n++;
    }
    if (g_battle_units[5].f_0BA == 1 && !(g_battle_units[5].status & 1)) {
        battle_b_8C2EC74C[n].spd = g_battle_units[5].spd;
        battle_b_8C2EC74C[n].who = 5;
        n++;
    }
    for (i = 0; i < n; i++) {
        for (j = n - 1; j > i; j--) {
            if (battle_b_8C2EC74C[j - 1].spd < battle_b_8C2EC74C[j].spd) {
                tmp.spd = battle_b_8C2EC74C[j].spd;
                tmp.who = battle_b_8C2EC74C[j].who;
                battle_b_8C2EC74C[j].spd = battle_b_8C2EC74C[j - 1].spd;
                battle_b_8C2EC74C[j].who = battle_b_8C2EC74C[j - 1].who;
                battle_b_8C2EC74C[j - 1].spd = tmp.spd;
                battle_b_8C2EC74C[j - 1].who = tmp.who;
            }
        }
    }
    battle_b_8C2EC74C[n].spd = 0;
    battle_b_8C2EC74C[n].who = 6;
    battle_b_8C2EC664 = 0;
    battle_b_8C2EBA50 = 1;
    task->update = battle_st_main;
    g_battle_units[0].f_000 = 0;
    g_battle_units[1].f_000 = 0;
    g_battle_units[2].f_000 = 0;
    B_8C2EC6F8++;
}
/* NEAR 60 (cut after battle_swap_failed_msg): instructions identical; the literal pool after the
 * draw_bar block is dumped two instructions later than in the ROM (pool timing, cf. battle_st_load
 * where nested ifs fixed the same symptom; nesting the outer if here made it worse). */
void battle_st_main(Task *task)
{
    BattleUnit *enemy;
    s32 i;

    B_8C2EC778++;
    if (g_battle_units[0].status & 1) {
        task->update = battle_st_gameover;
    }
    if (g_battle_units[3].status & 1) {
        task->update = battle_st_victory;
        g_battle_units[0].f_122 = 0;
        for (i = 3; i < 6; i++) {
            if (g_battle_units[i].status & 1) {
                g_battle_units[0].f_122++;
            }
        }
        for (i = 0; i < 6; i++) {
            if (g_battle_reserve_enemy[i].status & 1) {
                g_battle_units[0].f_122++;
            }
        }
    }
    enemy = &g_battle_units[3];
    if (enemy->state == 15) {
        task->update = battle_st_escape;
    }
    if (battle_b_8C2EC74C[battle_b_8C2EC664].who != 6 && battle_b_8C2EC664 >= 0 && battle_b_8C2EC664 < 6) {
        battle_b_8C2EC748 = &g_battle_units[battle_b_8C2EC74C[battle_b_8C2EC664].who];
        if (battle_b_8C2EC748->phase == 2 && battle_b_8C2EC748->state != 19) {
            if (battle_b_8C2EC748->state != 14) {
                battle_swap_failed_msg(battle_b_8C2EC748);
            }
            battle_draw_bar(battle_d_8C08AD4C[0].x, battle_d_8C08AD4C[0].y, battle_d_8C08AD4C[0].w, battle_d_8C08AD4C[0].h,
                            battle_d_8C08AD4C[0].e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
            battle_03b29c(4, 0);
            battle_0336ac(battle_b_8C2EC748->name, battle_d_8C08AD4C[0].x, battle_d_8C08AD4C[0].y + 12,
                          battle_d_8C08AD4C[0].w, 24);
            battle_0336ac(B_8C2EC7B2, battle_d_8C08AD4C[0].x, battle_d_8C08AD4C[0].y + 36, battle_d_8C08AD4C[0].w, 24);
        } else {
            battle_b_8C2EC76C = 0.0f;
            if (!battle_b_8C2EDB5B && !B_8C2EDB5A && !battle_b_8C2EC7B0) {
                battle_status_effects_update(battle_b_8C2EC748);
            }
        }
    }
    if (battle_b_8C2EC664 >= 0 && battle_b_8C2EC664 < 7) {
        switch (battle_b_8C2EC74C[battle_b_8C2EC664].who) {
        case 0:
            if (battle_03c480() == 1) {
                battle_b_8C2EC748->f_000 = 0;
            }
            if (battle_b_8C2EC748->phase == 0) {
                battle_b_8C2EC748->f_000 = 1;
                battle_b_8C2EC748->phase = 1;
            }
            break;
        case 1:
            if (battle_03fbbc(1) == 1) {
                battle_b_8C2EC748->f_000 = 0;
            }
            if (battle_b_8C2EC748->phase == 0) {
                battle_b_8C2EC748->f_000 = 1;
                battle_b_8C2EC748->phase = 1;
            }
            break;
        case 2:
            if (battle_03fbbc(2) == 1) {
                battle_b_8C2EC748->f_000 = 0;
            }
            if (battle_b_8C2EC748->phase == 0) {
                battle_b_8C2EC748->f_000 = 1;
                battle_b_8C2EC748->phase = 1;
            }
            break;
        case 3:
            battle_043960(3);
            break;
        case 4:
            battle_043960(4);
            break;
        case 5:
            battle_043960(5);
            break;
        case 6:
        default:
            battle_b_8C2EC76C = 0.0f;
            task->update = battle_st_turn_start;
            break;
        }
    } else {
        battle_b_8C2EC76C = 0.0f;
        task->update = battle_st_turn_start;
    }
    B_8C2EDB5C++;
}
void battle_02d768(void)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        memset(&g_battle_units[i], 0, 0x190);
    }
    for (i = 0; i < 6; i++) {
        memset(&g_battle_reserve_party[i], 0, 0x190);
    }
    for (i = 0; i < 6; i++) {
        memset(&g_battle_reserve_enemy[i], 0, 0x190);
    }
}
void battle_swap_failed_msg(BattleUnit *u)
{
    if (battle_b_8C2EC76C >= 1.0f) {
        return;
    }
    if (!u->f_086) {
        battle_b_8C2EC76C += 0.02f;
    } else {
        battle_b_8C2EC76C += 0.005f;
    }
    if (u->status & 2) {
        if (!u->f_086) {
            battle_confused_msg(u->name);
        } else if (u->state == 11) {
            battle_0336ac(D_8C078E08, 0, 312, 640, 24);
        } else {
            battle_confused_msg(u->name);
        }
    }
}
void battle_02d8d2(char *text)
{
    int len;
    int width;
    MsgWinDef def;

    def = D_8C078E20;
    text_measure(text, &len, &width);
    def.x = 320 - len * 24 / 2;
    def.text = text;
    msgwin_create(&def);
    return;
}
u32 battle_02d950(int kind)
{
    u32 bit;

    switch (kind) {
    case 1:
        bit = 0x8;
        break;
    case 2:
        bit = 0x2;
        break;
    case 3:
        bit = 0x10;
        break;
    case 4:
        bit = 0x4;
        break;
    case 5:
        bit = 0x200;
        break;
    case 6:
        bit = 0x400;
        break;
    case 7:
        bit = 0x8000;
        break;
    case 8:
        bit = 0x10000;
        break;
    case 9:
        bit = 0x100;
        break;
    default:
        bit = 0;
        break;
    }
    return bit;
}
void battle_02d9ec(void)
{
    s32 n;
    s32 x;
    s32 y;
    s32 i;
    BattleDebugItem *item;

    if (g_pad_work.cur->pressed & 8) {
        D_8C08A810 ^= 1;
    }
    if (D_8C08A810) {
        n = 6;
        x = 12;
        y = (30 - n) / 2;
        menu_05890c(&D_8C08A814, 3, 0, n - 1);
        item = &D_8C08A7B0[D_8C08A814];
        menu_05890c(&item->value, 4, item->min, item->max);
        njPrint(((x - 1) << 16) | (y + D_8C08A814), D_8C078E68);
        for (i = 0; i < n; i++) {
            item = &D_8C08A7B0[i];
            njPrint((x << 16) | (y + i), D_8C078E6C, item->name, item->value);
            switch (i) {
            case 6:
                battle_set_anim_speed(2, item->value);
                break;
            case 7:
                battle_set_anim_speed(1, item->value);
                break;
            case 0:
                g_battle_units[0].status = battle_02d950(item->value);
                break;
            case 1:
                g_battle_units[1].status = battle_02d950(item->value);
                break;
            case 2:
                g_battle_units[2].status = battle_02d950(item->value);
                break;
            case 3:
                g_battle_units[3].status = battle_02d950(item->value);
                break;
            case 4:
                g_battle_units[4].status = battle_02d950(item->value);
                break;
            case 5:
                g_battle_units[5].status = battle_02d950(item->value);
                break;
            }
        }
    }
}
/* NEAR 77 (as the first function of a file; 82+ after battle_02d9ec): (1) the ROM compiles
 * `obj->f4C += c` with obj = task->obj at the same offset 0x4C as `mov.l @(28),r3; mov #76,r0;
 * mov.l @(r0,r3),r2; mov #76,r0`, ours folds the shared 76 (`mov.l @(28),r0; mov #76,r2`), 4 bytes
 * shorter; (2) `f_087 |= 1` is `mov.b @(r0,r3),r0; or #1,r0; add r3,r1; mov.b r0,@r1` in the ROM
 * (looks like a char bitfield or u8 field; neither a cast to u8 nor a bitfield reproduced it). */
void battle_02dbd0(Task *task)
{
    TaskObj *obj;
    float frac;
    float *w;
    s32 unused0;
    int i;
    int n;
    s32 unused1;

    obj = task->obj;
    frac = obj->f84 - (float)(int)obj->f84;
    w = task->work;
    i = 0;
    n = 0;
    if (battle_b_8C2EB9BC == 0) {
        ((TaskObj *)task->obj)->f4C += 1.0f / 10.0f;
        if (((TaskObj *)task->obj)->f4C > 1.0f) {
            ((TaskObj *)task->obj)->f4C = 1.0f;
        }
    } else {
        ((TaskObj *)task->obj)->f4C -= 1.0f / 20.0f;
        if (((TaskObj *)task->obj)->f4C < 0.0f) {
            ((TaskObj *)task->obj)->f4C = 0.0f;
        }
    }
    if (g_battle_units[4].f_0BA == 1 && !(g_battle_units[4].status & 1)) {
        n++;
    }
    if (g_battle_units[5].f_0BA == 1 && !(g_battle_units[5].status & 1)) {
        n++;
    }
    if (g_battle_units[3].f_088 != n) {
        if (((TaskObj *)task->obj)->f40 > battle_d_8C08A81C[n].x) {
            ((TaskObj *)task->obj)->f40 -= 1.0f / 50.0f;
            if (((TaskObj *)task->obj)->f40 <= battle_d_8C08A81C[n].x) {
                ((TaskObj *)task->obj)->f40 = battle_d_8C08A81C[n].x;
            }
        } else if (((TaskObj *)task->obj)->f40 < battle_d_8C08A81C[n].x) {
            ((TaskObj *)task->obj)->f40 += 1.0f / 50.0f;
            if (((TaskObj *)task->obj)->f40 >= battle_d_8C08A81C[n].x) {
                ((TaskObj *)task->obj)->f40 = battle_d_8C08A81C[n].x;
            }
        } else {
            g_battle_units[3].f_087 |= 1;
        }
        if (((TaskObj *)task->obj)->f44 > battle_d_8C08A81C[n].y) {
            ((TaskObj *)task->obj)->f44 -= 1.0f / 50.0f;
            if (((TaskObj *)task->obj)->f44 <= battle_d_8C08A81C[n].y) {
                ((TaskObj *)task->obj)->f44 = battle_d_8C08A81C[n].y;
            }
        } else if (((TaskObj *)task->obj)->f44 < battle_d_8C08A81C[n].y) {
            ((TaskObj *)task->obj)->f44 += 1.0f / 50.0f;
            if (((TaskObj *)task->obj)->f44 >= battle_d_8C08A81C[n].y) {
                ((TaskObj *)task->obj)->f44 = battle_d_8C08A81C[n].y;
            }
        } else {
            g_battle_units[3].f_087 |= 2;
        }
        if (((TaskObj *)task->obj)->f48 > battle_d_8C08A81C[n].z) {
            ((TaskObj *)task->obj)->f48 -= 1.0f / 50.0f;
            if (((TaskObj *)task->obj)->f48 <= battle_d_8C08A81C[n].z) {
                ((TaskObj *)task->obj)->f48 = battle_d_8C08A81C[n].z;
            }
        } else if (((TaskObj *)task->obj)->f48 < battle_d_8C08A81C[n].z) {
            ((TaskObj *)task->obj)->f48 += 1.0f / 50.0f;
            if (((TaskObj *)task->obj)->f48 >= battle_d_8C08A81C[n].z) {
                ((TaskObj *)task->obj)->f48 = battle_d_8C08A81C[n].z;
            }
        } else {
            g_battle_units[3].f_087 |= 4;
        }
        if (g_battle_units[3].f_087 == 7) {
            g_battle_units[3].f_088 = n;
            g_battle_units[3].f_087 = 0;
        }
    }
    if (D_8C08A818) {
        obj->fA0 += crt_075164(*w) * 4.0f;
        *w += 0.005f;
        if (*w >= 65536.0f) {
            *w = 0.0f;
        }
    }
}
void battle_02e028(Task *task)
{
    TaskObj *obj;
    float frac;
    BattleCamWork *w;
    s32 unused;

    obj = task->obj;
    frac = obj->f84 - (float)(int)obj->f84;
    w = task->work;
    if (obj->fA0 < 1000.0f) {
        obj->fA0 = *w->blend * *w->blend * 1000.0f;
    } else {
        task->update = battle_02dbd0;
    }
}
void battle_02e098(Task *task)
{
    TaskObj *obj;
    float frac;
    BattleCamWork *w;
    s32 unused;
    float t;

    obj = task->obj;
    frac = obj->f84 - (float)(int)obj->f84;
    w = task->work;
    if ((t = *w->blend) > 1.0f) {
        t = 1.0f;
    }
    obj->fA0 = (1.0f - t) * (1.0f - t) * 1000.0f;
    if (((TaskObj *)task->obj)->f40 > B_8C2EC784.x) {
        ((TaskObj *)task->obj)->f40 -= 1.0f / 25.0f;
        if (((TaskObj *)task->obj)->f40 < 1.0f / 25.0f) {
            ((TaskObj *)task->obj)->f40 = 0.0f;
        }
    } else if (((TaskObj *)task->obj)->f40 < B_8C2EC784.x) {
        ((TaskObj *)task->obj)->f40 += 1.0f / 25.0f;
        if (((TaskObj *)task->obj)->f40 > 1.0f) {
            ((TaskObj *)task->obj)->f40 = 1.0f;
        }
    }
    if (((TaskObj *)task->obj)->f44 > B_8C2EC784.y) {
        ((TaskObj *)task->obj)->f44 -= 1.0f / 25.0f;
        if (((TaskObj *)task->obj)->f44 < 1.0f / 25.0f) {
            ((TaskObj *)task->obj)->f44 = 0.0f;
        }
    } else if (((TaskObj *)task->obj)->f44 < B_8C2EC784.y) {
        ((TaskObj *)task->obj)->f44 += 1.0f / 25.0f;
        if (((TaskObj *)task->obj)->f44 > 1.0f) {
            ((TaskObj *)task->obj)->f44 = 1.0f;
        }
    }
    if (((TaskObj *)task->obj)->f48 > B_8C2EC784.z) {
        ((TaskObj *)task->obj)->f48 -= 1.0f / 25.0f;
        if (((TaskObj *)task->obj)->f48 < 1.0f / 25.0f) {
            ((TaskObj *)task->obj)->f48 = 0.0f;
        }
    } else if (((TaskObj *)task->obj)->f48 < B_8C2EC784.z) {
        ((TaskObj *)task->obj)->f48 += 1.0f / 25.0f;
        if (((TaskObj *)task->obj)->f48 > 1.0f) {
            ((TaskObj *)task->obj)->f48 = 1.0f;
        }
    }
}
Task *battle_02e2ae(f32 *blend)
{
    Task *t;
    TaskObj *obj;
    BattleCamWork *w;

    t = task_create(4, 8, battle_02e028, 0, 1, 8, 3, 0);
    if (t == 0) {
        return 0;
    }
    ((TaskObj *)t->obj)->f5C = 1;
    t->pos.z = -200.0f;
    obj = t->obj;
    obj->f94 = 160;
    obj->f9C = 240;
    w = t->work;
    w->blend = blend;
    B_8C2EC784.x = ((TaskObj *)t->obj)->f40;
    B_8C2EC784.y = ((TaskObj *)t->obj)->f44;
    B_8C2EC784.z = ((TaskObj *)t->obj)->f48;
    return t;
}
void battle_02e388(Task *task)
{
    task->update = battle_02e098;
    bgm_volume_fade(2, 0, 2000);
}
void battle_02e3b4(void)
{
    s32 i;

    battle_b_8C2EC7FA = 0;
    battle_b_8C2EC7FC = 0;
    battle_b_8C2EC800 = 0;
    B_8C2EC7AC = 0;
    battle_b_8C2EC7AE = 0;
    battle_b_8C2EC7B0 = 0;
    for (i = 0; i < 6; i++) {
        battle_b_8C2EC804[i] = 0;
    }
}
/* NEAR 2 (file from battle_02e3b4): the final `if (mode != 0)` loads mode into r1 in the ROM, r3 here
 * (tried `if (mode)`, other forms of the preceding condition, print_text returning int). */
s32 battle_02e41c(s32 mode, s32 who)
{
    BattleUnit *u;
    s16 target;
    s16 dir;
    s16 x;
    s16 alt;

    u = &g_battle_units[who];
    dir = 1;
    alt = 0;
    if (g_pad_work.cur->held & 0x10000) {
        alt = 0;
    }
    if (battle_b_8C2EC7FA == 0) {
        switch (mode) {
        case 0:
            break;
        case 1:
            battle_b_8C2EC800 = battle_party_slot_unit(0);
            battle_b_8C2EC82C = 0;
            break;
        case 2:
            battle_b_8C2EC800 = battle_party_slot_unit(3);
            battle_b_8C2EC82C = 1;
            break;
        case 3:
            battle_b_8C2EC800 = battle_party_slot_unit(0);
            battle_b_8C2EC82C = 0;
            break;
        case 4:
            battle_b_8C2EC800 = battle_party_slot_unit(1);
            battle_b_8C2EC82C = 0;
            break;
        case 6:
            battle_b_8C2EC800 = battle_party_slot_unit(3);
            battle_b_8C2EC82C = 1;
            break;
        case 7:
            battle_b_8C2EC800 = battle_party_slot_unit(4);
            battle_b_8C2EC82C = 1;
            break;
        }
        battle_b_8C2EC800 = battle_032ba8(0, battle_b_8C2EC800, battle_b_8C2EC82C, mode);
        battle_b_8C2EC7FA = 1;
        battle_b_8C2EC824 = 0;
        battle_b_8C2EC81C = 1.2f;
        battle_b_8C2EC820 = 0.0f;
    }
    if (++battle_b_8C2EC7FC > anim_frame_count(18, 0) - 1) {
        battle_b_8C2EC7FC = 0;
    }
    battle_0451de(18, battle_b_8C2EC7FC, battle_b_8C2EC6B0[battle_b_8C2EC800].x + 48.0f,
                  battle_b_8C2EC6B0[battle_b_8C2EC800].y, -1.0f, battle_b_8C2EC81C, battle_b_8C2EC81C,
                  battle_b_8C2EC820, 1.0f);
    if (battle_b_8C2EC824) {
        battle_b_8C2EC81C -= 0.1f;
        battle_b_8C2EC820 += 6553.0f;
        if (battle_b_8C2EC81C < 0.5f) {
            u->state = 10;
            if (who == 0) {
                u->f_046 = battle_b_8C2EC800;
                g_battle_targets[0] = battle_032418(battle_b_8C2EC800);
                g_battle_targets[1] = -1;
            } else {
                B_8C2EC828 = battle_02ff8e(battle_b_8C2EC800);
                B_8C2EC828->f_046 = battle_b_8C2EC800;
                g_battle_targets[0] = battle_032418(battle_b_8C2EC800);
                g_battle_targets[1] = -1;
            }
            se_play(0x81);
            battle_b_8C2EC7FA = 0;
            battle_b_8C2EC7B0 = 0;
            return 1;
        }
    } else {
        if (mode == 0) {
            if (alt) {
                if (g_pad_work.cur->held & 0x20) {
                    battle_b_8C2EC800 += 3;
                    dir = 0;
                    se_play(0x80);
                }
                if (g_pad_work.cur->held & 0x10) {
                    battle_b_8C2EC800 -= 3;
                    dir = 0;
                    se_play(0x80);
                }
            } else {
                if (g_pad_work.cur->pressed & 0x20) {
                    battle_b_8C2EC800 += 3;
                    dir = 0;
                    se_play(0x80);
                }
                if (g_pad_work.cur->pressed & 0x10) {
                    battle_b_8C2EC800 -= 3;
                    dir = 0;
                    se_play(0x80);
                }
            }
        }
        if (alt) {
            if (g_pad_work.cur->held & 0x80) {
                se_play(0x80);
                battle_b_8C2EC800++;
                dir = 0;
            }
            if (g_pad_work.cur->held & 0x40) {
                se_play(0x80);
                battle_b_8C2EC800--;
                dir = 1;
            }
        } else {
            if (g_pad_work.cur->pressed & 0x80) {
                se_play(0x80);
                battle_b_8C2EC800++;
                dir = 0;
            }
            if (g_pad_work.cur->pressed & 0x40) {
                se_play(0x80);
                battle_b_8C2EC800--;
                dir = 1;
            }
        }
        switch (mode) {
        case 1:
            if (battle_b_8C2EC800 < 3) {
                battle_b_8C2EC800 = 5;
            }
            if (battle_b_8C2EC800 >= 6) {
                battle_b_8C2EC800 = 3;
            }
            break;
        case 2:
            if (battle_b_8C2EC800 < 0) {
                battle_b_8C2EC800 = 2;
            }
            if (battle_b_8C2EC800 >= 3) {
                battle_b_8C2EC800 = 0;
            }
            break;
        case 0:
            if (battle_b_8C2EC800 < 0) {
                battle_b_8C2EC800 = 5;
            }
            if (battle_b_8C2EC800 >= 6) {
                battle_b_8C2EC800 = 0;
            }
            break;
        case 3:
            if (battle_b_8C2EC800 != battle_party_slot_unit(0)) {
                battle_b_8C2EC800 = battle_party_slot_unit(0);
            }
            break;
        case 6:
            if (battle_b_8C2EC800 != battle_party_slot_unit(3)) {
                battle_b_8C2EC800 = battle_party_slot_unit(3);
            }
            break;
        case 4:
            if (battle_b_8C2EC800 == battle_party_slot_unit(0)) {
                if (dir == 0) {
                    battle_b_8C2EC800++;
                } else {
                    battle_b_8C2EC800--;
                }
            }
            break;
        case 7:
            if (battle_b_8C2EC800 == battle_party_slot_unit(3)) {
                if (dir == 0) {
                    battle_b_8C2EC800++;
                } else {
                    battle_b_8C2EC800--;
                }
            }
            break;
        }
        battle_b_8C2EC800 = battle_032ba8(dir, battle_b_8C2EC800, battle_b_8C2EC82C, mode);
        battle_b_8C2EC800 = battle_032f14(dir, battle_b_8C2EC800, battle_b_8C2EC82C, mode);
        if (g_pad_work.cur->pressed & 4) {
            B_8C2EC828 = battle_02ff8e(battle_b_8C2EC800);
            if (B_8C2EC828->hp > 0 && B_8C2EC828->f_0BA == 1) {
                battle_b_8C2EC824 = 1;
            } else {
                se_play(0x83);
            }
        }
        if (g_pad_work.cur->pressed & 2) {
            se_play(0x82);
            battle_b_8C2EC7FA = 0;
            battle_b_8C2EC7B0 = 0;
            return 2;
        }
        target = battle_032418(battle_b_8C2EC800);
        if (!(g_battle_units[target].status & 1) && (g_battle_units[target].f_0BA & 1)) {
            battle_draw_bar(battle_d_8C08AD58[0].x, battle_d_8C08AD58[0].y, battle_d_8C08AD58[0].w,
                            battle_d_8C08AD58[0].h, battle_d_8C08AD58[0].e, 0x80000000, 0x80000000,
                            0x08000000, 0x08000000);
            battle_03b29c(5, 0);
            x = text_center_x(g_battle_units[target].name, 0, battle_d_8C08AD58[0].w, 24);
            print_text(g_battle_units[target].name, battle_d_8C08AD58[0].x + x,
                       battle_d_8C08AD58[0].y + 12, 1);
            if (mode != 0) {
                battle_03bb14(battle_d_8C08AD58[0].x + 110, battle_d_8C08AD58[0].y + 36, target);
            }
        }
    }
    battle_b_8C2EC7B0 = 1;
    return 0;
}
/* NEAR 2: same r1/r3 difference as battle_02e41c at the final `if (mode != 0)` (also tried
 * `0 != mode`, unprototyped print_text / battle_03bb14). */
s32 battle_02eb2a(s32 mode, s32 who)
{
    BattleUnit *u;
    s16 target;
    s16 dir;
    s16 x;
    s16 alt;

    u = &g_battle_units[who];
    dir = 1;
    alt = 0;
    if (g_pad_work.cur->held & 0x10000) {
        alt = 0;
    }
    if (battle_b_8C2EC7FA == 0) {
        switch (mode) {
        case 0:
            break;
        case 1:
            battle_b_8C2EC800 = battle_party_slot_unit(0);
            battle_b_8C2EC834 = 0;
            break;
        case 2:
            battle_b_8C2EC800 = battle_party_slot_unit(3);
            battle_b_8C2EC834 = 1;
            break;
        case 3:
            battle_b_8C2EC800 = battle_party_slot_unit(0);
            battle_b_8C2EC834 = 0;
            break;
        case 4:
            battle_b_8C2EC800 = battle_party_slot_unit(1);
            battle_b_8C2EC834 = 0;
            break;
        case 6:
            battle_b_8C2EC800 = battle_party_slot_unit(3);
            battle_b_8C2EC834 = 1;
            break;
        case 7:
            battle_b_8C2EC800 = battle_party_slot_unit(4);
            battle_b_8C2EC834 = 1;
            break;
        }
        battle_b_8C2EC800 = battle_032ba8(0, battle_b_8C2EC800, battle_b_8C2EC834, mode);
        battle_b_8C2EC7FA = 1;
        battle_b_8C2EC824 = 0;
        battle_b_8C2EC81C = 1.2f;
        battle_b_8C2EC820 = 0.0f;
    }
    if (++battle_b_8C2EC7FC > anim_frame_count(18, 0) - 1) {
        battle_b_8C2EC7FC = 0;
    }
    battle_0451de(18, battle_b_8C2EC7FC, battle_b_8C2EC6B0[battle_b_8C2EC800].x + 48.0f,
                  battle_b_8C2EC6B0[battle_b_8C2EC800].y, -1.0f, battle_b_8C2EC81C, battle_b_8C2EC81C,
                  battle_b_8C2EC820, 1.0f);
    if (battle_b_8C2EC824) {
        battle_b_8C2EC81C -= 0.1f;
        battle_b_8C2EC820 += 6553.0f;
        if (battle_b_8C2EC81C < 0.5f) {
            B_8C2EC830 = battle_02ff8e(battle_b_8C2EC800);
            if (who == 0) {
                u->f_046 = battle_b_8C2EC800;
                g_battle_targets[0] = battle_032418(battle_b_8C2EC800);
                g_battle_targets[1] = -1;
            } else {
                B_8C2EC830->f_046 = battle_b_8C2EC800;
                g_battle_targets[0] = battle_032418(battle_b_8C2EC800);
                g_battle_targets[1] = -1;
            }
            battle_b_8C2EC7FA = 0;
            se_play(0x81);
            battle_b_8C2EC7B0 = 0;
            return 1;
        }
    } else {
        if (mode == 0) {
            if (alt) {
                if (g_pad_work.cur->held & 0x20) {
                    battle_b_8C2EC800 += 3;
                    se_play(0x80);
                }
                if (g_pad_work.cur->held & 0x10) {
                    battle_b_8C2EC800 -= 3;
                    se_play(0x80);
                }
            } else {
                if (g_pad_work.cur->pressed & 0x20) {
                    battle_b_8C2EC800 += 3;
                    se_play(0x80);
                }
                if (g_pad_work.cur->pressed & 0x10) {
                    battle_b_8C2EC800 -= 3;
                    se_play(0x80);
                }
            }
        }
        if (alt) {
            if (g_pad_work.cur->held & 0x80) {
                se_play(0x80);
                battle_b_8C2EC800++;
                dir = 0;
            }
            if (g_pad_work.cur->held & 0x40) {
                se_play(0x80);
                battle_b_8C2EC800--;
                dir = 1;
            }
        } else {
            if (g_pad_work.cur->pressed & 0x80) {
                se_play(0x80);
                battle_b_8C2EC800++;
                dir = 0;
            }
            if (g_pad_work.cur->pressed & 0x40) {
                se_play(0x80);
                battle_b_8C2EC800--;
                dir = 1;
            }
        }
        switch (mode) {
        case 3:
            if (battle_b_8C2EC800 != battle_party_slot_unit(0)) {
                battle_b_8C2EC800 = battle_party_slot_unit(0);
            }
            break;
        case 1:
            if (battle_b_8C2EC800 < 3) {
                battle_b_8C2EC800 = 5;
            }
            if (battle_b_8C2EC800 >= 6) {
                battle_b_8C2EC800 = 3;
            }
            break;
        case 2:
            if (battle_b_8C2EC800 < 0) {
                battle_b_8C2EC800 = 2;
            }
            if (battle_b_8C2EC800 >= 3) {
                battle_b_8C2EC800 = 0;
            }
            break;
        case 0:
            if (battle_b_8C2EC800 < 0) {
                battle_b_8C2EC800 = 5;
            }
            if (battle_b_8C2EC800 >= 6) {
                battle_b_8C2EC800 = 0;
            }
            break;
        }
        battle_b_8C2EC800 = battle_032f14(dir, battle_b_8C2EC800, battle_b_8C2EC834, mode);
        if (g_pad_work.cur->pressed & 4) {
            battle_b_8C2EC824 = 1;
        }
        if (g_pad_work.cur->pressed & 2) {
            se_play(0x82);
            battle_b_8C2EC7FA = 0;
            battle_b_8C2EC7B0 = 0;
            return 2;
        }
        target = battle_032418(battle_b_8C2EC800);
        battle_draw_bar(battle_d_8C08AD58[0].x, battle_d_8C08AD58[0].y, battle_d_8C08AD58[0].w,
                        battle_d_8C08AD58[0].h, battle_d_8C08AD58[0].e, 0x80000000, 0x80000000,
                        0x08000000, 0x08000000);
        battle_03b29c(5, 0);
        if (g_battle_units[target].f_0BA == 1) {
            x = text_center_x(g_battle_units[target].name, 0, battle_d_8C08AD58[0].w, 24);
            print_text(g_battle_units[target].name, battle_d_8C08AD58[0].x + x,
                       battle_d_8C08AD58[0].y + 12, 1);
            if (mode != 0) {
                battle_03bb14(battle_d_8C08AD58[0].x + 110, battle_d_8C08AD58[0].y + 36, target);
            }
        }
    }
    battle_b_8C2EC7B0 = 1;
    return 0;
}
s32 battle_02f122(s32 mode, s32 who)
{
    s32 i;
    s32 k;
    s32 n;

    if (!battle_b_8C2EC7FA) {
        battle_b_8C2EC7FA = 1;
        battle_b_8C2EC824 = 0;
        battle_b_8C2EC81C = 1.2f;
        battle_b_8C2EC820 = 0.0f;
    }
    if (mode == 0) {
        n = 6;
    } else {
        n = 3;
    }
    for (i = 0; i < n; i++) {
        switch (mode) {
        case 1:
            if (battle_b_8C2EC804[i] > anim_frame_count(18, 0) - 1) {
                battle_b_8C2EC804[i] = 0;
            }
            if (!(g_battle_units[i].status & 1) && g_battle_units[i].f_0BA) {
                battle_b_8C2EC804[i]++;
                if (battle_b_8C2EC804[i] > anim_frame_count(18, 0) - 1) {
                    battle_b_8C2EC804[i] = 0;
                }
                battle_0451de(18, battle_b_8C2EC804[i], battle_b_8C2EC6B0[battle_party_slot_unit(i)].x + 48.0f,
                              battle_b_8C2EC6B0[battle_party_slot_unit(i)].y, -1.0f, battle_b_8C2EC81C,
                              battle_b_8C2EC81C, battle_b_8C2EC820, 1.0f);
            }
            break;
        case 2:
            if (!(g_battle_units[i + 3].status & 1) && g_battle_units[i + 3].f_0BA) {
                battle_b_8C2EC804[i]++;
                if (battle_b_8C2EC804[i] > anim_frame_count(18, 0) - 1) {
                    battle_b_8C2EC804[i] = 0;
                }
                battle_0451de(18, battle_b_8C2EC804[i], battle_b_8C2EC6B0[battle_party_slot_unit(i + 3)].x + 48.0f,
                              battle_b_8C2EC6B0[battle_party_slot_unit(i + 3)].y, -1.0f, battle_b_8C2EC81C,
                              battle_b_8C2EC81C, battle_b_8C2EC820, 1.0f);
            }
            break;
        case 0:
            if (!(g_battle_units[i].status & 1) && g_battle_units[i].f_0BA) {
                battle_b_8C2EC804[i]++;
                if (battle_b_8C2EC804[i] > anim_frame_count(18, 0) - 1) {
                    battle_b_8C2EC804[i] = 0;
                }
                battle_0451de(18, battle_b_8C2EC804[i], battle_b_8C2EC6B0[battle_party_slot_unit(i)].x + 48.0f,
                              battle_b_8C2EC6B0[battle_party_slot_unit(i)].y, -1.0f, battle_b_8C2EC81C,
                              battle_b_8C2EC81C, battle_b_8C2EC820, 1.0f);
            }
            break;
        case 5:
            if (i != 0 && !(g_battle_units[i].status & 1) && g_battle_units[i].f_0BA) {
                battle_b_8C2EC804[i]++;
                if (battle_b_8C2EC804[i] > anim_frame_count(18, 0) - 1) {
                    battle_b_8C2EC804[i] = 0;
                }
                battle_0451de(18, battle_b_8C2EC804[i], battle_b_8C2EC6B0[battle_party_slot_unit(i)].x + 48.0f,
                              battle_b_8C2EC6B0[battle_party_slot_unit(i)].y, -1.0f, battle_b_8C2EC81C,
                              battle_b_8C2EC81C, battle_b_8C2EC820, 1.0f);
            }
            break;
        case 8:
            if (i + 3 != 3 && !(g_battle_units[i + 3].status & 1) && g_battle_units[i + 3].f_0BA) {
                battle_b_8C2EC804[i]++;
                if (battle_b_8C2EC804[i] > anim_frame_count(18, 0) - 1) {
                    battle_b_8C2EC804[i] = 0;
                }
                battle_0451de(18, battle_b_8C2EC804[i], battle_b_8C2EC6B0[battle_party_slot_unit(i + 3)].x + 48.0f,
                              battle_b_8C2EC6B0[battle_party_slot_unit(i + 3)].y, -1.0f, battle_b_8C2EC81C,
                              battle_b_8C2EC81C, battle_b_8C2EC820, 1.0f);
            }
            break;
        }
    }
    if (battle_b_8C2EC824) {
        battle_b_8C2EC81C -= 0.1f;
        battle_b_8C2EC820 += 6553.0f;
        if (battle_b_8C2EC81C < 0.5f) {
            k = 0;
            for (i = 0; i < n; i++) {
                switch (mode) {
                case 1:
                    if (!(g_battle_units[i].status & 1) && g_battle_units[i].f_0BA) {
                        g_battle_targets[k] = i;
                        k++;
                    }
                    break;
                case 2:
                    if (!(g_battle_units[i + 3].status & 1) && g_battle_units[i + 3].f_0BA) {
                        g_battle_targets[k] = i + 3;
                        k++;
                    }
                    break;
                case 0:
                    if (!(g_battle_units[i].status & 1) && g_battle_units[i].f_0BA) {
                        g_battle_targets[k] = i;
                        k++;
                    }
                    break;
                case 5:
                    if (i != 0 && !(g_battle_units[i].status & 1) && g_battle_units[i].f_0BA) {
                        g_battle_targets[k] = i;
                        k++;
                    }
                    break;
                case 8:
                    if (i + 3 != 3 && !(g_battle_units[i + 3].status & 1) && g_battle_units[i + 3].f_0BA) {
                        g_battle_targets[k] = i + 3;
                        k++;
                    }
                    break;
                }
            }
            g_battle_targets[k] = -1;
            se_play(0x81);
            battle_b_8C2EC7B0 = 0;
            battle_b_8C2EC7FA = 0;
            return 1;
        }
    } else {
        if (g_pad_work.cur->pressed & 4) {
            battle_b_8C2EC824 = 1;
        }
        if (g_pad_work.cur->pressed & 2) {
            se_play(0x82);
            battle_b_8C2EC7B0 = 0;
            battle_b_8C2EC7FA = 0;
            return 2;
        }
    }
    battle_b_8C2EC7B0 = 1;
    return 0;
}
/* NEAR 2: same r1/r3 difference as battle_02e41c at the final `if (mode != 0)`. */
s32 battle_02f8b0(s32 mode, s32 who)
{
    BattleUnit *u;
    s16 target;
    s16 dir;
    s16 x;
    s16 alt;

    u = &g_battle_units[who];
    dir = 1;
    alt = 0;
    if (g_pad_work.cur->held & 0x10000) {
        alt = 0;
    }
    if (battle_b_8C2EC7FA == 0) {
        switch (mode) {
        case 0:
            break;
        case 1:
            battle_b_8C2EC800 = battle_party_slot_unit(0);
            battle_b_8C2EC83C = 0;
            break;
        case 2:
            battle_b_8C2EC800 = battle_party_slot_unit(3);
            battle_b_8C2EC83C = 1;
            break;
        case 3:
            battle_b_8C2EC800 = battle_party_slot_unit(0);
            battle_b_8C2EC83C = 0;
            break;
        case 4:
            battle_b_8C2EC800 = battle_party_slot_unit(1);
            battle_b_8C2EC83C = 0;
            break;
        case 6:
            battle_b_8C2EC800 = battle_party_slot_unit(3);
            battle_b_8C2EC83C = 1;
            break;
        case 7:
            battle_b_8C2EC800 = battle_party_slot_unit(4);
            battle_b_8C2EC83C = 1;
            break;
        }
        battle_b_8C2EC800 = battle_033280(0, battle_b_8C2EC800, battle_b_8C2EC83C, mode);
        battle_b_8C2EC7FA = 1;
        battle_b_8C2EC824 = 0;
        battle_b_8C2EC81C = 1.2f;
        battle_b_8C2EC820 = 0.0f;
    }
    if (++battle_b_8C2EC7FC > anim_frame_count(18, 0) - 1) {
        battle_b_8C2EC7FC = 0;
    }
    battle_0451de(18, battle_b_8C2EC7FC, battle_b_8C2EC6B0[battle_b_8C2EC800].x + 48.0f,
                  battle_b_8C2EC6B0[battle_b_8C2EC800].y, -1.0f, battle_b_8C2EC81C, battle_b_8C2EC81C,
                  battle_b_8C2EC820, 1.0f);
    if (battle_b_8C2EC824) {
        battle_b_8C2EC81C -= 0.1f;
        battle_b_8C2EC820 += 6553.0f;
        if (battle_b_8C2EC81C < 0.5f) {
            u->state = 10;
            if (who == 0) {
                u->f_046 = battle_b_8C2EC800;
                g_battle_targets[0] = battle_032418(battle_b_8C2EC800);
                g_battle_targets[1] = -1;
            } else {
                B_8C2EC838 = battle_02ff8e(battle_b_8C2EC800);
                B_8C2EC838->f_046 = battle_b_8C2EC800;
                g_battle_targets[0] = battle_032418(battle_b_8C2EC800);
                g_battle_targets[1] = -1;
            }
            se_play(0x81);
            battle_b_8C2EC7FA = 0;
            battle_b_8C2EC7B0 = 0;
            return 1;
        }
    } else {
        if (mode == 0) {
            if (alt) {
                if (g_pad_work.cur->held & 0x20) {
                    battle_b_8C2EC800 += 3;
                    dir = 0;
                    se_play(0x80);
                }
                if (g_pad_work.cur->held & 0x10) {
                    battle_b_8C2EC800 -= 3;
                    dir = 0;
                    se_play(0x80);
                }
            } else {
                if (g_pad_work.cur->pressed & 0x20) {
                    battle_b_8C2EC800 += 3;
                    dir = 0;
                    se_play(0x80);
                }
                if (g_pad_work.cur->pressed & 0x10) {
                    battle_b_8C2EC800 -= 3;
                    dir = 0;
                    se_play(0x80);
                }
            }
        }
        if (alt) {
            if (g_pad_work.cur->held & 0x80) {
                se_play(0x80);
                battle_b_8C2EC800++;
                dir = 0;
            }
            if (g_pad_work.cur->held & 0x40) {
                se_play(0x80);
                battle_b_8C2EC800--;
                dir = 1;
            }
        } else {
            if (g_pad_work.cur->pressed & 0x80) {
                se_play(0x80);
                battle_b_8C2EC800++;
                dir = 0;
            }
            if (g_pad_work.cur->pressed & 0x40) {
                se_play(0x80);
                battle_b_8C2EC800--;
                dir = 1;
            }
        }
        switch (mode) {
        case 1:
            if (battle_b_8C2EC800 < 3) {
                battle_b_8C2EC800 = 5;
            }
            if (battle_b_8C2EC800 >= 6) {
                battle_b_8C2EC800 = 3;
            }
            break;
        case 2:
            if (battle_b_8C2EC800 < 0) {
                battle_b_8C2EC800 = 2;
            }
            if (battle_b_8C2EC800 >= 3) {
                battle_b_8C2EC800 = 0;
            }
            break;
        case 0:
            if (battle_b_8C2EC800 < 0) {
                battle_b_8C2EC800 = 5;
            }
            if (battle_b_8C2EC800 >= 6) {
                battle_b_8C2EC800 = 0;
            }
            break;
        case 3:
            if (battle_b_8C2EC800 != battle_party_slot_unit(0)) {
                battle_b_8C2EC800 = battle_party_slot_unit(0);
            }
            break;
        case 6:
            if (battle_b_8C2EC800 != battle_party_slot_unit(3)) {
                battle_b_8C2EC800 = battle_party_slot_unit(3);
            }
            break;
        case 4:
            if (battle_b_8C2EC800 == battle_party_slot_unit(0)) {
                if (dir == 0) {
                    battle_b_8C2EC800++;
                } else {
                    battle_b_8C2EC800--;
                }
            }
            break;
        case 7:
            if (battle_b_8C2EC800 == battle_party_slot_unit(3)) {
                if (dir == 0) {
                    battle_b_8C2EC800++;
                } else {
                    battle_b_8C2EC800--;
                }
            }
            break;
        }
        battle_b_8C2EC800 = battle_033280(dir, battle_b_8C2EC800, battle_b_8C2EC83C, mode);
        if (g_pad_work.cur->pressed & 4) {
            B_8C2EC838 = battle_02ff8e(battle_b_8C2EC800);
            if (B_8C2EC838->status & 1) {
                battle_b_8C2EC824 = 1;
            } else {
                se_play(0x83);
            }
        }
        if (g_pad_work.cur->pressed & 2) {
            se_play(0x82);
            battle_b_8C2EC7FA = 0;
            battle_b_8C2EC7B0 = 0;
            return 2;
        }
        target = battle_032418(battle_b_8C2EC800);
        if ((g_battle_units[target].status & 1) && (g_battle_units[target].f_0BA & 1)) {
            battle_draw_bar(battle_d_8C08AD58[0].x, battle_d_8C08AD58[0].y, battle_d_8C08AD58[0].w,
                            battle_d_8C08AD58[0].h, battle_d_8C08AD58[0].e, 0x80000000, 0x80000000,
                            0x08000000, 0x08000000);
            battle_03b29c(5, 0);
            x = text_center_x(g_battle_units[target].name, 0, battle_d_8C08AD58[0].w, 24);
            print_text(g_battle_units[target].name, battle_d_8C08AD58[0].x + x,
                       battle_d_8C08AD58[0].y + 12, 1);
            if (mode != 0) {
                battle_03bb14(battle_d_8C08AD58[0].x + 110, battle_d_8C08AD58[0].y + 36, target);
            }
        }
    }
    battle_b_8C2EC7B0 = 1;
    return 0;
}
BattleUnit *battle_02ff8e(int cur)
{
    switch (cur) {
    case 0:
        return &g_battle_units[4];
    case 1:
        return &g_battle_units[3];
    case 2:
        return &g_battle_units[5];
    case 3:
        return &g_battle_units[1];
    case 4:
        return &g_battle_units[0];
    case 5:
        return &g_battle_units[2];
    }
}
void battle_02fff6(s16 *a, s16 *b)
{
    s16 t;
    s16 unused;

    t = *a;
    *a = *b;
    *b = t;
}
void battle_030020(BattleUnit *u, s16 id, s16 slot, s16 kind)
{
    GdStats st;
    s32 i;
    s16 idx;
    s16 unused;

    if (!kind) {
        for (i = 0; i < 66; i++) {
            if (menu_b_8C2EDFB0.minds[i].id == id) {
                idx = i;
                break;
            }
        }
        memset(u->abilities, -1, 10);
        memcpy(u->name, util_b_8C6F4884[id].name, 18);
        memcpy(u->abilities, menu_b_8C2EDFB0.minds[idx].abilities, 10);
        u->rank = util_074498(menu_b_8C2EDFB0.minds[idx].id) + 1;
        u->status = menu_b_8C2EDFB0.minds[idx].dead;
        u->hp_max = menu_b_8C2EDFB0.minds[idx].hp_max;
        u->mp_max = menu_b_8C2EDFB0.minds[idx].mp_max;
        u->hp = menu_b_8C2EDFB0.minds[idx].hp;
        u->mp = menu_b_8C2EDFB0.minds[idx].mp;
        u->f_018 = menu_b_8C2EDFB0.minds[idx].atk;
        u->f_01A = menu_b_8C2EDFB0.minds[idx].def;
        u->f_01C = menu_b_8C2EDFB0.minds[idx].spd;
        u->pending_kind = 0;
        u->f_000 = 0;
        u->f_09C = 0;
        u->f_0BA = 1;
        u->f_0C0 = 0;
        u->pos_slot = battle_party_slot_unit(slot);
        u->index = slot;
        u->poison_dose = 0;
        u->f_094 = 0;
        u->f_085 = 0;
        u->f_086 = 0;
        u->f_087 = 0;
        u->sealed_ability = -1;
        u->element = util_b_8C6F4884[menu_b_8C2EDFB0.minds[idx].id].f48;
        u->f_0BE = util_b_8C6F4884[menu_b_8C2EDFB0.minds[idx].id].f46;
        u->f_10A = util_b_8C6F4884[menu_b_8C2EDFB0.minds[idx].id].f22;
        u->f_100 = menu_b_8C2EDFB0.minds[idx].resist[0];
        u->f_102 = menu_b_8C2EDFB0.minds[idx].resist[1];
        u->f_00C = u->f_018;
        u->f_00E = u->f_01A;
        u->f_010 = u->f_01C;
        u->atk = u->f_018;
        u->def = u->f_01A;
        u->spd = u->f_01C;
        u->f_0E4 = 0;
        u->f_0E8 = 1;
        u->f_0F8 = 88.0f - battle_03a340(u->hp_max - u->hp, u->hp_max, 88);
        u->f_0FC = 88.0f - battle_03a340(u->mp_max - u->mp, u->mp_max, 88);
    } else {
        memset(u->abilities, -1, 10);
        memcpy(u->name, util_b_8C6F4884[id].name, 18);
        memcpy(u->abilities, util_b_8C6F4884[id].abilities, 10);
        u->hp_max = util_b_8C6F4884[id].hp;
        u->mp_max = util_b_8C6F4884[id].mp;
        u->f_018 = util_b_8C6F4884[id].atk;
        u->f_01A = util_b_8C6F4884[id].def;
        u->f_01C = util_b_8C6F4884[id].spd;
        u->pending_kind = 0;
        u->f_000 = 0;
        u->status = 0;
        u->f_09C = 0;
        u->f_0BA = 1;
        u->f_0C0 = 0;
        u->pos_slot = battle_party_slot_unit(slot);
        u->index = slot;
        u->poison_dose = 0;
        u->exp = util_b_8C6F4884[id].exp;
        u->money = util_b_8C6F4884[id].money;
        u->f_094 = 0;
        u->f_085 = 0;
        u->f_086 = 0;
        u->f_087 = 0;
        u->sealed_ability = -1;
        u->element = util_b_8C6F4884[id].f48;
        u->f_0BE = util_b_8C6F4884[id].f46;
        u->f_10A = util_b_8C6F4884[id].f22;
        u->rank = util_074498(id) + 1;
        util_074b42(&st, util_b_8C6F4884[id].eq);
        u->f_018 += st.atk;
        u->f_01A += st.def;
        u->f_01C += st.spd;
        u->hp_max += st.hp;
        u->mp_max += st.mp;
        if (u->hp_max > 999) {
            u->hp_max = 999;
        }
        if (u->mp_max > 999) {
            u->mp_max = 999;
        }
        u->f_100 = util_b_8C6F4884[id].resist[0];
        u->f_102 = util_b_8C6F4884[id].resist[1];
        u->f_104 = u->f_100;
        u->stat_resist = u->f_102;
        u->f_00C = u->f_018;
        u->f_00E = u->f_01A;
        u->f_010 = u->f_01C;
        util_074bf6(&st);
        u->atk = u->f_00C;
        u->def = u->f_00E;
        u->spd = u->f_010;
        u->hp = u->hp_max;
        u->mp = u->mp_max;
        u->f_0E4 = 0;
        u->f_0E8 = 1;
        u->f_0F8 = 88.0f - battle_03a340(u->hp_max - u->hp, u->hp_max, 88);
        u->f_0FC = 88.0f - battle_03a340(u->mp_max - u->mp, u->mp_max, 88);
    }
    u->f_11C = 0;
    u->f_11E = 0;
    u->cheer = 0;
}
/* part 2 declarations (battle_load_party .. battle_035a28) */
void gamedata_04d1be(GdStats *out);
void gamedata_04d10a(s16 *out);
void gamedata_04d31a(s16 *equip, GdStats *base, GdStats *out);
char *strcpy(char *, const char *);
void battle_03372c(BattleUnit *u);
extern Vec3f D_8C08A738[6];                    /* default party/enemy positions */
extern s16 g_alua_level;                       /* 8C2EDFB4 */
extern s32 menu3_b_8C2EDFC4;                   /* 8C2EDFC4 exp */
extern u32 B_8C2EDFB0;                         /* 8C2EDFB0 status flags */
extern s16 gamedata_b_8C2EDFBE;                /* 8C2EDFBE hp */
extern s16 B_8C2EDFCC;
extern u16 g_memory_size;
extern s16 g_memory_roster[6];
extern s16 g_field_minds[2];
extern MindRecord g_minds[66];
extern s16 battle_b_8C2EDB58;                  /* party roster size in battle */

void battle_load_party(void)
{
    s32 i;
    s32 j;
    BattleUnit *unit;
    s16 equip[4];
    GdStats base;
    GdStats total;
    s16 a;
    s16 b;
    s16 sum;

    memcpy(g_battle_pos_rows, D_8C08A738, 72);
    memcpy(battle_b_8C2EC6B0, D_8C08A738, 72);
    battle_b_8C2EC6B0[0].y += 28.0f;
    battle_b_8C2EC6B0[2].y += 28.0f;
    gamedata_04d1be(&base);
    gamedata_04d10a(equip);
    gamedata_04d31a(equip, &base, &total);
    unit = g_battle_units;
    strcpy(unit->name, "\x83\x41\x83\x8B\x81\x5B\x83\x41"); /* "Alua" (SJIS katakana) */
    unit->rank = g_alua_level;
    unit->exp = menu3_b_8C2EDFC4;
    unit->hp_max = total.hp;
    unit->status = B_8C2EDFB0;
    unit->hp = gamedata_b_8C2EDFBE;
    unit->f_00C = base.atk;
    unit->f_00E = base.def;
    unit->f_010 = base.spd;
    unit->f_018 = total.atk;
    unit->f_01A = total.def;
    unit->f_01C = total.spd;
    unit->f_000 = 0;
    unit->pending_kind = 0;
    unit->f_09C = 0;
    unit->f_0BA = 1;
    unit->f_0C0 = 0;
    unit->pos_slot = battle_party_slot_unit(0);
    unit->index = 0;
    unit->poison_dose = 0;
    unit->f_094 = 0;
    unit->f_085 = 0;
    unit->f_086 = 0;
    unit->f_087 = 0;
    unit->f_0E8 = 1;
    unit->f_100 = total.f0a;
    unit->f_102 = total.f0c;
    battle_b_8C2EDB58 = g_memory_size;
    unit->sealed_ability = -1;
    unit->f_11C = 0;
    unit->f_11E = 0;
    unit->element = -1;
    unit->f_0BE = -1;
    unit->no_guard = 0;
    unit->f_190 = 0;
    unit->action_id = B_8C2EDFCC;
    if (unit->action_id == -1) {
        unit->action_id = 0;
    } else {
        unit->action_id += 75;
    }
    if (equip[3] == 59) {
        g_battle_units[0].f_11E = 1;
    } else {
        g_battle_units[0].f_11E = 0;
    }
    if (equip[3] == 57) {
        g_battle_units[0].cheer = 1;
    } else {
        g_battle_units[0].cheer = 0;
    }
    unit->f_0F8 = -battle_03a340(unit->hp_max - unit->hp, unit->hp_max, 88) + 88.0f;
    battle_03372c(unit);
    for (i = 1; i < 3; i++) {
        g_battle_units[i].f_0BA = 0;
    }
    for (i = 0; i < battle_b_8C2EDB58; i++) {
        if (g_memory_roster[i] == -1) {
            unit->roster_model[i] = -1;
        } else {
            unit->roster_model[i] = g_minds[g_memory_roster[i]].id;
        }
    }
    for (; i < 6; i++) {
        unit->roster_model[i] = -1;
    }
    for (i = 0; i < 2; i++) {
        if (g_field_minds[i] == -1) {
            unit->mind_model[i] = -1;
        } else {
            unit->mind_model[i] = g_minds[g_field_minds[i]].id;
        }
    }
    for (i = 0; i < 2; i++) {
        if (unit->mind_model[i] == -1) {
            continue;
        }
        for (j = 0; j < 6; j++) {
            if (unit->mind_model[i] == unit->roster_model[j]) {
                unit->roster_model[j] = -1;
                break;
            }
        }
    }
    for (i = 1; i < 3; i++) {
        g_battle_units[i].f_190 = 0;
    }
    for (i = 0; i < 6; i++) {
        g_battle_reserve_party[i].f_190 = 0;
    }
    for (i = 1, j = 0; j < 2; i++, j++) {
        if (unit->mind_model[j] != -1) {
            battle_030020(&g_battle_units[i], unit->mind_model[j], i, 0);
            battle_03372c(&g_battle_units[i]);
        } else {
            g_battle_units[i].f_0BA = 0;
            g_battle_units[i].f_0E8 = 0;
        }
    }
    for (i = 0; i < battle_b_8C2EDB58; i++) {
        g_battle_reserve_party[i].f_0BA = 0;
    }
    for (i = 0; i < 6; i++) {
        if (unit->roster_model[i] != -1) {
            battle_030020(&g_battle_reserve_party[i], unit->roster_model[i], i, 0);
            battle_03372c(&g_battle_reserve_party[i]);
        } else {
            g_battle_reserve_party[i].f_0E8 = 0;
        }
    }
    a = 0;
    b = 0;
    sum = 0;
    if (g_battle_units[1].f_0BA == 1 && !(g_battle_units[1].status & 1)) {
        a = 43;
        b = (float)g_battle_units[1].def / 255.0f * 57.0f;
        sum += (a + b) / 2 * 120 / 100;
    }
    if (g_battle_units[2].f_0BA == 1 && !(g_battle_units[2].status & 1)) {
        a = 43;
        b = (float)g_battle_units[2].def / 255.0f * 57.0f;
        sum += (a + b) / 2 * 120 / 100;
    }
    if (sum > 120) {
        sum = 120;
    }
    if (sum < 0) {
        sum = 0;
    }
    unit->f_0FC = sum;
    unit->f_10A = sum;
}
void battle_030eac(BattleUnit *src)
{
    s32 i;
    s32 j;
    BattleUnit *u;
    s16 a;
    s16 b;
    s16 sum;

    u = &g_battle_units[3];
    memcpy(u->name, battle_b_8C6F4880[battle_b_8C2EB9E0].name, 18);
    u->rank = battle_b_8C6F4880[battle_b_8C2EB9E0].rank;
    u->death_se[0] = battle_b_8C6F4880[battle_b_8C2EB9E0].death_se;
    u->death_se[1] = battle_b_8C6F4880[battle_b_8C2EB9E0].death_se2;
    u->hp_max = src->hp_max + battle_b_8C6F4880[battle_b_8C2EB9E0].hp;
    if (u->hp_max > 999) {
        u->hp_max = 999;
    }
    u->hp = u->hp_max;
    u->f_018 = src->f_00C + battle_b_8C6F4880[battle_b_8C2EB9E0].atk;
    u->f_01A = src->f_00E + battle_b_8C6F4880[battle_b_8C2EB9E0].def;
    u->f_01C = src->f_010 + battle_b_8C6F4880[battle_b_8C2EB9E0].spd;
    if (u->f_018 > 255) {
        u->f_018 = 255;
    }
    if (u->f_01A > 255) {
        u->f_01A = 255;
    }
    if (u->f_01C > 255) {
        u->f_01C = 255;
    }
    u->atk = src->atk + battle_b_8C6F4880[battle_b_8C2EB9E0].atk;
    u->def = src->def + battle_b_8C6F4880[battle_b_8C2EB9E0].def;
    u->spd = src->spd + battle_b_8C6F4880[battle_b_8C2EB9E0].spd;
    if (u->atk > 255) {
        u->atk = 255;
    }
    if (u->def > 255) {
        u->def = 255;
    }
    if (u->spd > 255) {
        u->spd = 255;
    }
    u->f_100 = src->f_100 + battle_b_8C6F4880[battle_b_8C2EB9E0].resist[0];
    u->f_102 = src->f_102 + battle_b_8C6F4880[battle_b_8C2EB9E0].resist[1];
    u->f_104 = src->f_100 + battle_b_8C6F4880[battle_b_8C2EB9E0].resist[0];
    u->stat_resist = src->f_102 + battle_b_8C6F4880[battle_b_8C2EB9E0].resist[1];
    if (u->f_100 > 99) {
        u->f_100 = 99;
    }
    if (u->f_102 > 99) {
        u->f_102 = 99;
    }
    if (u->f_104 > 99) {
        u->f_104 = 99;
    }
    if (u->stat_resist > 99) {
        u->stat_resist = 99;
    }
    for (i = 0; i < 2; i++) {
        u->mind_model[i] = src->mind_model[i];
    }
    for (i = 0; i < 6; i++) {
        u->roster_model[i] = src->roster_model[i];
    }
    for (i = 4; i < 6; i++) {
        g_battle_units[i].f_190 = 0;
    }
    for (i = 0; i < 6; i++) {
        g_battle_reserve_enemy[i].f_190 = 0;
    }
    u->f_088 = -1;
    for (i = 4, j = 0; j < 2; i++, j++) {
        u = &g_battle_units[i];
        if (g_battle_units[3].mind_model[j] != -1) {
            battle_030020(u, g_battle_units[3].mind_model[j], i, 1);
            u->hp_max = g_battle_units[i - 3].hp_max;
            u->mp_max = g_battle_units[i - 3].mp_max;
            u->abilities[0] = g_battle_units[i - 3].abilities[0];
            u->abilities[1] = g_battle_units[i - 3].abilities[1];
            u->abilities[2] = g_battle_units[i - 3].abilities[2];
            u->abilities[3] = g_battle_units[i - 3].abilities[3];
            u->abilities[4] = g_battle_units[i - 3].abilities[4];
            u->f_100 = g_battle_units[i - 3].f_100;
            u->f_102 = g_battle_units[i - 3].f_102;
            u->f_104 = g_battle_units[i - 3].f_104;
            u->stat_resist = g_battle_units[i - 3].stat_resist;
            u->f_00C = g_battle_units[i - 3].f_00C;
            u->f_00E = g_battle_units[i - 3].f_00E;
            u->f_010 = g_battle_units[i - 3].f_010;
            u->f_012 = g_battle_units[i - 3].f_012;
            u->f_014 = g_battle_units[i - 3].f_014;
            u->f_016 = g_battle_units[i - 3].f_016;
            u->f_018 = g_battle_units[i - 3].f_018;
            u->f_01A = g_battle_units[i - 3].f_01A;
            u->f_01C = g_battle_units[i - 3].f_01C;
            u->atk = g_battle_units[i - 3].atk;
            u->def = g_battle_units[i - 3].def;
            u->spd = g_battle_units[i - 3].spd;
            u->hp = u->hp_max;
            u->mp = u->mp_max;
            u->status = 0;
            u->f_190 = battle_ai_create(1, g_battle_units[3].mind_model[j]);
        } else {
            u->hp = 0;
            u->mp = 0;
            u->hp_max = 0;
            u->mp_max = 0;
            u->f_0BA = 0;
            u->f_0E8 = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        u = &g_battle_reserve_enemy[i];
        if (g_battle_units[3].roster_model[i] != -1) {
            battle_030020(u, g_battle_units[3].roster_model[i], -1, 1);
            u->hp_max = g_battle_reserve_party[i].hp_max;
            u->mp_max = g_battle_reserve_party[i].mp_max;
            u->abilities[0] = g_battle_reserve_party[i].abilities[0];
            u->abilities[1] = g_battle_reserve_party[i].abilities[1];
            u->abilities[2] = g_battle_reserve_party[i].abilities[2];
            u->abilities[3] = g_battle_reserve_party[i].abilities[3];
            u->abilities[4] = g_battle_reserve_party[i].abilities[4];
            u->f_100 = g_battle_reserve_party[i].f_100;
            u->f_102 = g_battle_reserve_party[i].f_102;
            u->f_104 = g_battle_reserve_party[i].f_104;
            u->stat_resist = g_battle_reserve_party[i].stat_resist;
            u->f_00C = g_battle_reserve_party[i].f_00C;
            u->f_00E = g_battle_reserve_party[i].f_00E;
            u->f_010 = g_battle_reserve_party[i].f_010;
            u->f_012 = g_battle_reserve_party[i].f_012;
            u->f_014 = g_battle_reserve_party[i].f_014;
            u->f_016 = g_battle_reserve_party[i].f_016;
            u->f_018 = g_battle_reserve_party[i].f_018;
            u->f_01A = g_battle_reserve_party[i].f_01A;
            u->f_01C = g_battle_reserve_party[i].f_01C;
            u->atk = g_battle_reserve_party[i].atk;
            u->def = g_battle_reserve_party[i].def;
            u->spd = g_battle_reserve_party[i].spd;
            u->hp = u->hp_max;
            u->mp = u->mp_max;
            u->status = 0;
        } else {
            u->hp = 0;
            u->mp = 0;
            u->hp_max = 0;
            u->mp_max = 0;
            u->f_0E8 = 0;
        }
        g_battle_reserve_enemy[i].f_0BA = 0;
    }
    u = &g_battle_units[3];
    a = 0;
    b = 0;
    sum = 0;
    if (g_battle_units[4].f_0BA == 1 && !(g_battle_units[4].status & 1)) {
        a = 43;
        b = (float)g_battle_units[4].def / 255.0f * 57.0f;
        sum += (a + b) / 2 * 120 / 100;
    }
    if (g_battle_units[5].f_0BA == 1 && !(g_battle_units[5].status & 1)) {
        a = 43;
        b = (float)g_battle_units[5].def / 255.0f * 57.0f;
        sum += (a + b) / 2 * 120 / 100;
    }
    if (sum > 120) {
        sum = 120;
    }
    if (sum < 0) {
        sum = 0;
    }
    u->f_0FC = sum;
    u->f_10A = sum;
    u->pending_kind = 0;
    u->f_000 = 0;
    u->status = 0;
    u->f_09C = 0;
    u->f_0BA = 1;
    u->f_0C0 = 0;
    u->pos_slot = battle_party_slot_unit(3);
    u->index = 3;
    u->poison_dose = 0;
    u->exp = battle_b_8C6F4880[battle_b_8C2EB9E0].exp;
    u->money = (u16)battle_b_8C6F4880[battle_b_8C2EB9E0].money;
    u->f_190 = battle_ai_create(0, battle_b_8C2EDB4E);
    u->f_094 = 0;
    u->f_085 = 0;
    u->f_086 = 0;
    u->f_087 = 0;
    u->f_0E8 = 1;
    u->sealed_ability = -1;
    u->f_11C = 0;
    u->f_11E = 0;
    u->cheer = 0;
    u->element = -1;
    u->f_0BE = -1;
    u->no_guard = 0;
    u->f_122 = battle_b_8C6F4880[battle_b_8C2EB9E0].f_50;
    u->abilities[0] = battle_b_8C6F4880[battle_b_8C2EB9E0].attack0;
    u->abilities[1] = battle_b_8C6F4880[battle_b_8C2EB9E0].attack1;
    u->abilities[2] = battle_b_8C6F4880[battle_b_8C2EB9E0].attack2;
    u->hud_alpha = 0;
    u->hud_t = 0.0f;
}
/* NEAR 287: the ROM keeps &battle_b_8C6F4880 in r3 across the statements from u->hp to the
 * battle_party_slot_unit call (and r2 into the memcpy of the part pool), loading the enemy id's
 * pool address into r8; our SHC reloads it every statement. Tried: const/void* base, pointer
 * arithmetic, struct-member forms for either global, int/short id. Rest of the function matches. */
void battle_load_enemies(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 need;
    s32 have;
    s32 r;
    s16 pool[8];
    BattleUnit *u;
    s16 a;
    s16 b;
    s16 sum;

    battle_b_8C2EDB4E = battle_b_8C2EB9E0;
    if (battle_b_8C2EDB4E == 83) {
        battle_030eac(g_battle_units);
    } else {
        u = &g_battle_units[3];
        memcpy(u->name, battle_b_8C6F4880[battle_b_8C2EB9E0].name, 18);
        u->rank = battle_b_8C6F4880[battle_b_8C2EB9E0].rank;
        u->hp_max = battle_b_8C6F4880[battle_b_8C2EB9E0].hp;
        u->hp = battle_b_8C6F4880[battle_b_8C2EB9E0].hp;
        u->f_018 = battle_b_8C6F4880[battle_b_8C2EB9E0].atk;
        u->f_01A = battle_b_8C6F4880[battle_b_8C2EB9E0].def;
        u->f_01C = battle_b_8C6F4880[battle_b_8C2EB9E0].spd;
        u->pending_kind = 0;
        u->f_000 = 0;
        u->status = 0;
        u->f_09C = 0;
        u->f_0BA = 1;
        u->f_0C0 = 0;
        u->pos_slot = battle_party_slot_unit(3);
        u->index = 3;
        u->poison_dose = 0;
        u->exp = battle_b_8C6F4880[battle_b_8C2EB9E0].exp;
        u->money = battle_b_8C6F4880[battle_b_8C2EB9E0].money;
        u->f_190 = battle_ai_create(0, battle_b_8C2EDB4E);
        u->f_094 = 0;
        u->f_085 = 0;
        u->f_086 = 0;
        u->f_087 = 0;
        u->f_0E8 = 1;
        u->sealed_ability = -1;
        u->f_11C = 0;
        u->f_11E = 0;
        u->cheer = 0;
        u->element = -1;
        u->f_0BE = -1;
        u->no_guard = 0;
        u->f_100 = battle_b_8C6F4880[battle_b_8C2EB9E0].resist[0];
        u->f_102 = battle_b_8C6F4880[battle_b_8C2EB9E0].resist[1];
        u->f_104 = u->f_100;
        u->stat_resist = u->f_102;
        u->f_122 = battle_b_8C6F4880[battle_b_8C2EB9E0].f_50;
        u->abilities[0] = battle_b_8C6F4880[battle_b_8C2EB9E0].attack0;
        u->abilities[1] = battle_b_8C6F4880[battle_b_8C2EB9E0].attack1;
        u->abilities[2] = battle_b_8C6F4880[battle_b_8C2EB9E0].attack2;
        u->f_00C = u->f_018;
        u->f_00E = u->f_01A;
        u->f_010 = u->f_01C;
        u->atk = u->f_018;
        u->def = u->f_01A;
        u->spd = u->f_01C;
        u->hud_alpha = 0;
        u->hud_t = 0.0f;
        u->death_se[0] = battle_b_8C6F4880[battle_b_8C2EB9E0].death_se;
        u->death_se[1] = battle_b_8C6F4880[battle_b_8C2EB9E0].death_se2;
        battle_03372c(u);
        for (i = 0; i < 2; i++) {
            u->mind_model[i] = -1;
        }
        need = 0;
        for (i = 0; i < 6; i++) {
            u->roster_model[i] = battle_b_8C6F4880[battle_b_8C2EB9E0].parts[i];
            if (u->roster_model[i] != -1) {
                need++;
            }
        }
        if (need < battle_b_8C6F4880[battle_b_8C2EB9E0].n_parts) {
            have = 0;
            for (i = 0; i < 8; i++) {
                if (battle_b_8C6F4880[battle_b_8C2EB9E0].pool[i] != -1) {
                    have++;
                }
            }
            need = battle_b_8C6F4880[battle_b_8C2EB9E0].n_parts - need;
            memcpy(pool, battle_b_8C6F4880[battle_b_8C2EB9E0].pool, 16);
            for (i = 0; i < need; i++) {
                for (j = 0; j < 6; j++) {
                    if (u->roster_model[j] == -1) {
                        r = battle_rand_percent(0, have);
                        u->roster_model[j] = pool[r];
                        for (k = r; k < 7; k++) {
                            pool[k] = *(pool + k + 1);
                        }
                        have--;
                        break;
                    }
                }
            }
        }
        for (i = 0; i < 2; i++) {
            u->mind_model[i] = u->roster_model[i];
            u->roster_model[i] = -1;
        }
        for (i = 4; i < 6; i++) {
            g_battle_units[i].f_190 = 0;
        }
        for (i = 0; i < 6; i++) {
            g_battle_reserve_enemy[i].f_190 = 0;
        }
        u->f_088 = -1;
        for (i = 4, j = 0; j < 2; i++, j++) {
            u = &g_battle_units[i];
            if (g_battle_units[3].mind_model[j] != -1) {
                battle_030020(u, g_battle_units[3].mind_model[j], i, 1);
                battle_03372c(u);
                u->f_190 = battle_ai_create(1, g_battle_units[3].mind_model[j]);
            } else {
                u->hp = 0;
                u->mp = 0;
                u->hp_max = 0;
                u->mp_max = 0;
                u->f_0BA = 0;
                u->f_0E8 = 0;
            }
        }
        for (i = 0; i < 6; i++) {
            u = &g_battle_reserve_enemy[i];
            if (g_battle_units[3].roster_model[i] != -1) {
                battle_030020(u, g_battle_units[3].roster_model[i], -1, 1);
                battle_03372c(u);
            } else {
                u->hp = 0;
                u->mp = 0;
                u->hp_max = 0;
                u->mp_max = 0;
                u->f_0E8 = 0;
            }
            g_battle_reserve_enemy[i].f_0BA = 0;
        }
        u = &g_battle_units[3];
        a = 0;
        b = 0;
        sum = 0;
        if (g_battle_units[4].f_0BA == 1 && !(g_battle_units[4].status & 1)) {
            a = 43;
            b = (float)g_battle_units[4].def / 255.0f * 57.0f;
            sum += (a + b) / 2 * 120 / 100;
        }
        if (g_battle_units[5].f_0BA == 1 && !(g_battle_units[5].status & 1)) {
            a = 43;
            b = (float)g_battle_units[5].def / 255.0f * 57.0f;
            sum += (a + b) / 2 * 120 / 100;
        }
        if (sum > 120) {
            sum = 120;
        }
        if (sum < 0) {
            sum = 0;
        }
        u->f_0FC = sum;
        u->f_10A = sum;
        if (battle_b_8C2EDB4E == 24) {
            u->f_162 = 1;
        }
        if (battle_b_8C2EDB4E == 31) {
            u->f_162 = 1;
        }
    }
}
s16 battle_party_slot_unit(s16 slot)
{
    s16 unit;

    unit = -1;
    switch (slot) {
    case 0:
        unit = 4;
        break;
    case 1:
        unit = 3;
        break;
    case 2:
        unit = 5;
        break;
    case 3:
        unit = 1;
        break;
    case 4:
        unit = 0;
        break;
    case 5:
        unit = 2;
        break;
    }
    return unit;
}
s16 battle_032418(s16 cur)
{
    s16 slot;

    slot = -1;
    switch (cur) {
    case 0:
        slot = 4;
        break;
    case 1:
        slot = 3;
        break;
    case 2:
        slot = 5;
        break;
    case 3:
        slot = 1;
        break;
    case 4:
        slot = 0;
        break;
    case 5:
        slot = 2;
        break;
    }
    return slot;
}
int battle_032480(short kind)
{
    switch (kind) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return -1;
    case 4:
        return -1;
    case 5:
        return 0;
    case 6:
        return 1;
    case 7:
        return 2;
    case 8:
        return 3;
    case 9:
        return 4;
    case 10:
        return 5;
    case 11:
        return -1;
    case 12:
        return -1;
    case 13:
        return 3;
    case 14:
        return 4;
    case 15:
        return 5;
    case 16:
        return -1;
    case 17:
        return -1;
    case 18:
        return 0;
    case 19:
        return 1;
    case 20:
        return 2;
    case 21:
        return 3;
    case 22:
        return 4;
    case 23:
        return 5;
    case 24:
        return -1;
    case 25:
        return -1;
    default:
        return -1;
    }
}
int battle_0325b2(short kind)
{
    switch (kind) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 4:
        return 0;
    case 5:
        return 1;
    default:
        return -1;
    }
}
int battle_0325fe(short kind)
{
    switch (kind) {
    case 0:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    case 5:
        return 3;
    default:
        return -1;
    }
}
/* battle: fragment at 0x8C03264A (sample-20). */

int battle_03264a(short kind)
{
    switch (kind) {
    case 1:
        return 2;
    case 2:
        return 3;
    case 4:
        return 0;
    case 5:
        return 1;
    default:
        return -1;
    }
}
s16 text_center_x(char *s, s16 x, s16 w, s16 h)
{
    int j;
    int n;
    s16 ret;

    for (j = n = 0; s[j] != 0 && s[j + 1] != 0; j += 2, n++) {
    }
    ret = (w - (x + n) * h) / 2;
    return ret;
}
/* NEAR 12: in both while conditions the ROM loads i (r3) before s (r0) and folds the +1 as
 * s + i then @(1,r0); ours loads s first. Tried *(s + i), long/unsigned i. */
int battle_032700(char *s, int step)
{
    int i;
    int n;

    i = n = 0;
    switch (step) {
    case 1:
        while (s[i] != 0) {
            i += step;
            n++;
        }
        break;
    case 2:
        while (s[i] != 0 && s[i + 1] != 0) {
            i += step;
            n++;
        }
        break;
    }
    return n;
}
s16 battle_032774(char *s, s16 x, s16 w, s16 h)
{
    s32 n;
    s16 ret;

    for (n = 0; *s != 0; s++, n++) {
    }
    ret = (w - (x + n) * h) / 2;
    return ret;
}
/* NEAR 56 in the current file only: the ROM pads the jump table to 4 (it sits at 2 mod 4);
 * here the earlier NEAR functions (battle_load_enemies +16, battle_032700 +2) shift it.
 * Instructions are identical. */
BattleUnit *battle_0327ce(short kind)
{
    switch (kind) {
    case 0:
        return &g_battle_units[0];
    case 1:
        return &g_battle_units[1];
    case 2:
        return &g_battle_units[2];
    case 3:
        return 0;
    case 4:
        return 0;
    case 5:
        return &g_battle_reserve_party[0];
    case 6:
        return &g_battle_reserve_party[1];
    case 7:
        return &g_battle_reserve_party[2];
    case 8:
        return &g_battle_reserve_party[3];
    case 9:
        return &g_battle_reserve_party[4];
    case 10:
        return &g_battle_reserve_party[5];
    case 11:
        return 0;
    case 12:
        return 0;
    case 13:
        return &g_battle_units[3];
    case 14:
        return &g_battle_units[4];
    case 15:
        return &g_battle_units[5];
    case 16:
        return 0;
    case 17:
        return 0;
    case 18:
        return &g_battle_reserve_enemy[0];
    case 19:
        return &g_battle_reserve_enemy[1];
    case 20:
        return &g_battle_reserve_enemy[2];
    case 21:
        return &g_battle_reserve_enemy[3];
    case 22:
        return &g_battle_reserve_enemy[4];
    case 23:
        return &g_battle_reserve_enemy[5];
    case 24:
        return 0;
    case 25:
        return 0;
    }
}
int battle_032944(BattleUnit *u)
{
    switch (u->index) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 13;
    case 4:
        return 14;
    case 5:
        return 15;
    default:
        return -1;
    }
}
void battle_0329aa(int n, char *out)
{
    int i;
    int j;
    char buf[64];
    s16 c;

    battle_032ae0(n, buf);
    i = j = 0;
    while (buf[i] != 0) {
        if (i >= 64) {
            break;
        }
        c = battle_032a42(buf[i]);
        out[j] = c;
        out[j + 1] = (u16)c >> 8;
        j += 2;
        i++;
    }
}
s16 battle_032a42(char c)
{
    switch (c) {
    case '0':
        return 0x4F82;
    case '1':
        return 0x5082;
    case '2':
        return 0x5182;
    case '3':
        return 0x5282;
    case '4':
        return 0x5382;
    case '5':
        return 0x5482;
    case '6':
        return 0x5582;
    case '7':
        return 0x5682;
    case '8':
        return 0x5782;
    case '9':
        return 0x5882;
    default:
        return -1;
    }
}
int battle_032ae0(int n, char *buf)
{
    int i;
    int len;
    int tmp;

    if (n < 0) {
        return -1;
    }
    i = 0;
    do {
        buf[i++] = n % 10 + '0';
        if (i >= 64) {
            break;
        }
    } while ((n /= 10) > 0);
    buf[i] = 0;
    i = 0;
    len = strlen(buf) - 1;
    while (i < len) {
        tmp = buf[i];
        buf[i] = buf[len];
        buf[len] = tmp;
        i++;
        len--;
    }
    return 0;
}
/* NEAR 12: only the `case 4: if (units[pos] != 0)` test differs in some of the four loops (the ROM
 * builds &units[pos] in r1 and loads into r1, ours uses r2); same source in the loops that match.
 * Tried `if (units[pos])`, `!dir` (fixed the wrap tests), int/short pos, while loops. */
s16 battle_032ba8(s8 dir, s16 cur, s16 side, s16 mode)
{
    s32 n;
    s32 pos;
    char ids[6] = { 0, 1, 2, 3, 4, 5 };
    char units[6] = { 4, 3, 5, 1, 0, 2 };

    if (side == 0) {
        pos = cur;
        n = 0;
        if (!dir) {
            for (; n < 3; n++) {
                if (pos > 5) {
                    pos = 3;
                }
                if (g_battle_units[units[pos]].hp > 0) {
                    switch (mode) {
                    case 0:
                    case 2:
                    case 1:
                    case 3:
                    case 6:
                        return ids[pos];
                    case 4:
                        if (units[pos] != 0) {
                            return ids[pos];
                        }
                        break;
                    case 7:
                        if (units[pos] != 3) {
                            return ids[pos];
                        }
                        break;
                    }
                }
                pos++;
            }
        } else {
            for (; n < 3; n++) {
                if (pos < 3) {
                    pos = 5;
                }
                if (g_battle_units[units[pos]].hp > 0) {
                    switch (mode) {
                    case 0:
                    case 2:
                    case 1:
                    case 3:
                    case 6:
                        return ids[pos];
                    case 4:
                        if (units[pos] != 0) {
                            return ids[pos];
                        }
                        break;
                    case 7:
                        if (units[pos] != 3) {
                            return ids[pos];
                        }
                        break;
                    }
                }
                pos--;
            }
        }
    } else {
        pos = cur;
        n = 0;
        if (!dir) {
            for (; n < 3; n++) {
                if (pos > 2) {
                    pos = 0;
                }
                if (g_battle_units[units[pos]].hp > 0) {
                    switch (mode) {
                    case 0:
                    case 2:
                    case 1:
                    case 3:
                    case 6:
                        return ids[pos];
                    case 4:
                        if (units[pos] != 0) {
                            return ids[pos];
                        }
                        break;
                    case 7:
                        if (units[pos] != 3) {
                            return ids[pos];
                        }
                        break;
                    }
                }
                pos++;
            }
        } else {
            for (; n < 3; n++) {
                if (pos < 0) {
                    pos = 2;
                }
                if (g_battle_units[units[pos]].hp > 0) {
                    switch (mode) {
                    case 0:
                    case 2:
                    case 1:
                    case 3:
                    case 6:
                        return ids[pos];
                    case 4:
                        if (units[pos] != 0) {
                            return ids[pos];
                        }
                        break;
                    case 7:
                        if (units[pos] != 3) {
                            return ids[pos];
                        }
                        break;
                    }
                }
                pos--;
            }
        }
    }
    return -1;
}
/* NEAR 24: only the `case 4: if (units[pos] != 0)` test differs in some of the four loops (the ROM
 * builds &units[pos] in r1 and loads into r1, ours uses r2); same source in the loops that match.
 * Tried `if (units[pos])`, `!dir` (fixed the wrap tests), int/short pos, while loops. */
s16 battle_032f14(s8 dir, s16 cur, s16 side, s16 mode)
{
    s32 n;
    s32 pos;
    char ids[6] = { 0, 1, 2, 3, 4, 5 };
    char units[6] = { 4, 3, 5, 1, 0, 2 };

    if (side == 0) {
        pos = cur;
        n = 0;
        if (!dir) {
            for (; n < 3; n++) {
                if (pos > 5) {
                    pos = 3;
                }
                if (g_battle_units[units[pos]].f_0BA == 1) {
                    switch (mode) {
                    case 0:
                    case 2:
                    case 1:
                    case 3:
                    case 6:
                        return ids[pos];
                    case 4:
                        if (units[pos] != 0) {
                            return ids[pos];
                        }
                        break;
                    case 7:
                        if (units[pos] != 3) {
                            return ids[pos];
                        }
                        break;
                    }
                }
                pos++;
            }
        } else {
            for (; n < 3; n++) {
                if (pos < 3) {
                    pos = 5;
                }
                if (g_battle_units[units[pos]].f_0BA == 1) {
                    switch (mode) {
                    case 0:
                    case 2:
                    case 1:
                    case 3:
                    case 6:
                        return ids[pos];
                    case 4:
                        if (units[pos] != 0) {
                            return ids[pos];
                        }
                        break;
                    case 7:
                        if (units[pos] != 3) {
                            return ids[pos];
                        }
                        break;
                    }
                }
                pos--;
            }
        }
    } else {
        pos = cur;
        n = 0;
        if (!dir) {
            for (; n < 3; n++) {
                if (pos > 2) {
                    pos = 0;
                }
                if (g_battle_units[units[pos]].f_0BA == 1) {
                    switch (mode) {
                    case 0:
                    case 2:
                    case 1:
                    case 3:
                    case 6:
                        return ids[pos];
                    case 4:
                        if (units[pos] != 0) {
                            return ids[pos];
                        }
                        break;
                    case 7:
                        if (units[pos] != 3) {
                            return ids[pos];
                        }
                        break;
                    }
                }
                pos++;
            }
        } else {
            for (; n < 3; n++) {
                if (pos < 0) {
                    pos = 2;
                }
                if (g_battle_units[units[pos]].f_0BA == 1) {
                    switch (mode) {
                    case 0:
                    case 2:
                    case 1:
                    case 3:
                    case 6:
                        return ids[pos];
                    case 4:
                        if (units[pos] != 0) {
                            return ids[pos];
                        }
                        break;
                    case 7:
                        if (units[pos] != 3) {
                            return ids[pos];
                        }
                        break;
                    }
                }
                pos--;
            }
        }
    }
    return -1;
}
/* NEAR 18: only the `case 4: if (units[pos] != 0)` test differs in some of the four loops (the ROM
 * builds &units[pos] in r1 and loads into r1, ours uses r2); same source in the loops that match.
 * Tried `if (units[pos])`, `!dir` (fixed the wrap tests), int/short pos, while loops. */
s16 battle_033280(s8 dir, s16 cur, s16 side, s16 mode)
{
    s32 n;
    s32 pos;
    char ids[6] = { 0, 1, 2, 3, 4, 5 };
    char units[6] = { 4, 3, 5, 1, 0, 2 };

    if (side == 0) {
        pos = cur;
        n = 0;
        if (!dir) {
            for (; n < 3; n++) {
                if (pos > 5) {
                    pos = 3;
                }
                if ((g_battle_units[units[pos]].status & 1) && (g_battle_units[units[pos]].f_0BA & 1)) {
                    switch (mode) {
                    case 0:
                    case 2:
                    case 1:
                    case 3:
                    case 6:
                        return ids[pos];
                    case 4:
                        if (units[pos] != 0) {
                            return ids[pos];
                        }
                        break;
                    case 7:
                        if (units[pos] != 3) {
                            return ids[pos];
                        }
                        break;
                    }
                }
                pos++;
            }
        } else {
            for (; n < 3; n++) {
                if (pos < 3) {
                    pos = 5;
                }
                if (g_battle_units[units[pos]].status & 1) {
                    switch (mode) {
                    case 0:
                    case 2:
                    case 1:
                    case 3:
                    case 6:
                        return ids[pos];
                    case 4:
                        if (units[pos] != 0) {
                            return ids[pos];
                        }
                        break;
                    case 7:
                        if (units[pos] != 3) {
                            return ids[pos];
                        }
                        break;
                    }
                }
                pos--;
            }
        }
    } else {
        pos = cur;
        n = 0;
        if (!dir) {
            for (; n < 3; n++) {
                if (pos > 2) {
                    pos = 0;
                }
                if (g_battle_units[units[pos]].status & 1) {
                    switch (mode) {
                    case 0:
                    case 2:
                    case 1:
                    case 3:
                    case 6:
                        return ids[pos];
                    case 4:
                        if (units[pos] != 0) {
                            return ids[pos];
                        }
                        break;
                    case 7:
                        if (units[pos] != 3) {
                            return ids[pos];
                        }
                        break;
                    }
                }
                pos++;
            }
        } else {
            for (; n < 3; n++) {
                if (pos < 0) {
                    pos = 2;
                }
                if (g_battle_units[units[pos]].status & 1) {
                    switch (mode) {
                    case 0:
                    case 2:
                    case 1:
                    case 3:
                    case 6:
                        return ids[pos];
                    case 4:
                        if (units[pos] != 0) {
                            return ids[pos];
                        }
                        break;
                    case 7:
                        if (units[pos] != 3) {
                            return ids[pos];
                        }
                        break;
                    }
                }
                pos--;
            }
        }
    }
    return -1;
}
void battle_033604(char *s)
{
    memset(B_8C2EC7B2, 0, 64);
    sprintf(B_8C2EC7B2, "%s", s);
}
void battle_033630(void)
{
    memset(B_8C2EC7B2, 0, 64);
}
void battle_confused_msg(char *name)
{
    char buf[40];

    memset(buf, 0, 40);
    strcpy(buf, name);
    strcat(buf, "\x82\xCD\x81\x41\x8D\xAC\x97\x90\x82\xB5\x82\xC4\x82\xA2\x82\xE9\x81\x49"); /* "wa, konran shite iru!" */
    battle_0336ac(buf, 0, 312, 640, 24);
}
void battle_0336ac(char *s, s16 x, s16 y, s16 w, s16 h)
{
    char buf[64];
    s16 cx;

    memset(buf, 0, 64);
    strcpy(buf, s);
    cx = text_center_x(buf, 0, w, h);
    print_text(buf, x + cx, y, 1);
}
void battle_03372c(BattleUnit *u)
{
    s32 r;
    s16 da;
    s16 dd;
    s16 ds;

    srand(timer_count());
    r = battle_rand_percent(0, 100);
    da = u->f_018 - u->f_00C;
    dd = u->f_01A - u->f_00E;
    ds = u->f_01C - u->f_010;
    da = 0;
    if (r > 95) {
        u->mood = 5;
    } else if (r >= 80) {
        u->mood = 4;
    } else if (r >= 20) {
        u->mood = 3;
    } else if (r >= 5) {
        u->mood = 2;
    } else {
        u->mood = 1;
    }
    if (u->cheer) {
        u->mood++;
    }
    if (u->mood < 1) {
        u->mood = 1;
    } else if (u->mood > 5) {
        u->mood = 5;
    }
    if (u->f_100 > 99) {
        u->f_100 = 99;
    }
    if (u->f_102 > 99) {
        u->f_102 = 99;
    }
    switch (u->mood) {
    case 1:
        u->f_012 = u->f_00C * 0.8f;
        u->f_014 = u->f_00E * 0.8f;
        u->f_016 = u->f_010 * 0.8f;
        u->atk = da + u->f_012;
        u->def = dd + u->f_014;
        u->spd = ds + u->f_016;
        u->crit_rate = 0;
        u->f_104 = u->f_100 * 0.8f;
        u->stat_resist = u->f_102 * 0.8f;
        break;
    case 2:
        u->f_012 = u->f_00C * 0.9f;
        u->f_014 = u->f_00E * 0.9f;
        u->f_016 = u->f_010 * 0.9f;
        u->atk = da + u->f_012;
        u->def = dd + u->f_014;
        u->spd = ds + u->f_016;
        u->crit_rate = 5;
        u->f_104 = u->f_100 * 0.9f;
        u->stat_resist = u->f_102 * 0.9f;
        break;
    case 3:
        u->f_012 = u->f_00C * 1.0f;
        u->f_014 = u->f_00E * 1.0f;
        u->f_016 = u->f_010 * 1.0f;
        u->atk = da + u->f_012;
        u->def = dd + u->f_014;
        u->spd = ds + u->f_016;
        u->crit_rate = 10;
        u->f_104 = u->f_100 * 1.0f;
        u->stat_resist = u->f_102 * 1.0f;
        break;
    case 4:
        u->f_012 = u->f_00C * 1.1f;
        u->f_014 = u->f_00E * 1.1f;
        u->f_016 = u->f_010 * 1.1f;
        u->atk = da + u->f_012;
        u->def = dd + u->f_014;
        u->spd = ds + u->f_016;
        u->crit_rate = 25;
        u->f_104 = u->f_100 * 1.1f;
        u->stat_resist = u->f_102 * 1.1f;
        break;
    case 5:
        u->f_012 = u->f_00C * 1.2f;
        u->f_014 = u->f_00E * 1.2f;
        u->f_016 = u->f_010 * 1.2f;
        u->atk = da + u->f_012;
        u->def = dd + u->f_014;
        u->spd = ds + u->f_016;
        u->crit_rate = 34;
        u->f_104 = u->f_100 * 1.2f;
        u->stat_resist = u->f_102 * 1.2f;
        break;
    }
    if (u->f_012 > 255) {
        u->f_012 = 255;
    }
    if (u->f_014 > 255) {
        u->f_014 = 255;
    }
    if (u->f_016 > 255) {
        u->f_016 = 255;
    }
    if (u->atk > 255) {
        u->atk = 255;
    }
    if (u->def > 255) {
        u->def = 255;
    }
    if (u->spd > 255) {
        u->spd = 255;
    }
    if (u->f_104 > 99) {
        u->f_104 = 99;
    }
    if (u->stat_resist > 99) {
        u->stat_resist = 99;
    }
}
void battle_033cca(s16 hp, s16 max, s16 pct, s16 *a, s16 *b, s16 *c)
{
    s16 lim;

    if (hp > 0) {
        lim = max * pct / 100;
        if (hp <= lim) {
            *a = 1;
            *b = 1;
        } else {
            *a = 1;
            *b = 1;
            *c = 1;
        }
    }
}
void battle_033d36(BattleUnit *u, int action)
{
    switch (action) {
    case 0:
        u->state = 0;
        break;
    case 1:
        u->state = 10;
        break;
    case 3:
        u->state = 11;
        break;
    case 4:
        u->state = 14;
        break;
    case 6:
        u->state = 3;
        break;
    case 7:
        u->state = 8;
        break;
    case 2:
        u->state = 1;
        break;
    case 5:
        u->state = 13;
        break;
    case 8:
        u->state = 23;
        break;
    case 9:
        u->state = 27;
        break;
    }
}
void battle_033dd4(s16 *out, s16 kind)
{
    *out = battle_032480(kind);
}
int battle_033e00(s16 a, s16 b)
{
    s16 chance;
    s16 roll;
    s16 d;

    d = a - b;
    if (d >= 30) {
        chance = 950;
    } else if (d >= 20) {
        chance = 950;
    } else if (d >= 10) {
        chance = 900;
    } else if (d >= 0) {
        chance = 900;
    } else if (d >= -10) {
        chance = 900;
    } else if (d >= -20) {
        chance = 850;
    } else if (d >= -30) {
        chance = 850;
    } else {
        chance = 800;
    }
    if ((roll = battle_rand_percent(0, 1000)) < chance) {
        return 1;
    }
    return 0;
}
int battle_033ed0(s16 who, s16 side, s16 v)
{
    float f;
    float t;

    f = 0.0f;
    if (side == 0) {
        if (side != 1 && side != 2) {
            if (!(g_battle_units[1].status & 1) && g_battle_units[1].f_0BA == 1) {
                f += (float)(g_battle_units[1].def / 255) * 0.2f + 0.15f;
            }
            if (!(g_battle_units[2].status & 1) && g_battle_units[2].f_0BA == 1) {
                f += (float)(g_battle_units[2].def / 255) * 0.2f + 0.15f;
            }
            if (g_battle_units[0].no_guard) {
                f = 0.0f;
            }
        }
    } else if (side == 3) {
        if (side != 4 && side != 5) {
            if (!(g_battle_units[4].status & 1) && g_battle_units[4].f_0BA == 1) {
                f += (float)(g_battle_units[4].def / 255) * 0.2f + 0.15f;
            }
            if (!(g_battle_units[5].status & 1) && g_battle_units[5].f_0BA == 1) {
                f += (float)(g_battle_units[5].def / 255) * 0.2f + 0.15f;
            }
            if (g_battle_units[3].no_guard) {
                f = 0.0f;
            }
        }
    } else {
        f = 0.0f;
    }
    t = v * f;
    return t;
}
float battle_03408e(s16 pct)
{
    float f;
    s16 r;

    f = 1.0f;
    if (pct > 0) {
        if ((r = battle_rand_percent(0, 100)) < pct) {
            f = 1.25f;
        }
    }
    return f;
}
s16 battle_0340e0(BattleUnit *a, BattleUnit *t)
{
    s16 dmg;
    float crit;
    float base;
    float x;
    float tdef;
    s16 unused;
    s16 d;
    s16 equip[4];
    int el;

    dmg = 0;
    base = 0.0f;
    crit = battle_03408e(a->crit_rate);
    el = battle_03c370(t->element);
    if (crit > 1.0f) {
        t->hit_se = 0xB1;
        if (t->index != 0 && t->index != 3) {
            battle_03c2ec(7, t);
        } else if (t->index == 3) {
            battle_03c35c(7, t);
        }
    } else {
        t->hit_se = 37;
        if (t->index != 0 && t->index != 3) {
            battle_03c2ec(el, t);
        } else if (t->index == 3) {
            battle_03c35c(el, t);
        }
    }
    gamedata_04d10a(equip);
    if (equip[0] < 0) {
        base = battle_b_8C6F4888->power;
    } else {
        base = g_itemdata[equip[0]].power + battle_b_8C6F4888[equip[0] + 75].power;
    }
    x = base * (a->atk / 255.0f) * crit;
    d = battle_033ed0(a->index, t->index, x);
    x -= d;
    tdef = t->def;
    dmg = ((1.0f - tdef / 255.0f) * 0.75f + 0.25f) * x;
    dmg = battle_0348f0(dmg);
    if (dmg < 1) {
        dmg = 1;
    }
    if (dmg > 255) {
        dmg = 255;
    }
    return dmg;
}
s16 battle_0342ec(BattleUnit *a, BattleUnit *t, EnemyAct *atk)
{
    s16 dmg;
    float crit;
    float base;
    float x;
    float tdef;
    s16 unused;
    s16 d;
    int el;

    dmg = 0;
    crit = battle_03408e(a->crit_rate);
    el = battle_03c370(t->element);
    if (crit > 1.0f) {
        t->hit_se = 0xB1;
        if (t->index != 0 && t->index != 3) {
            battle_03c2ec(7, t);
        } else if (t->index == 3) {
            battle_03c35c(7, t);
        }
    } else {
        t->hit_se = 37;
        if (t->index != 0 && t->index != 3) {
            battle_03c2ec(el, t);
        } else if (t->index == 3) {
            battle_03c35c(el, t);
        }
    }
    base = atk->power;
    x = base * (a->atk / 255.0f) * crit;
    tdef = t->def;
    d = battle_033ed0(a->index, t->index, x);
    x -= d;
    dmg = ((1.0f - tdef / 255.0f) * 0.75f + 0.25f) * x;
    dmg = battle_0348f0(dmg);
    if (dmg < 1) {
        dmg = 1;
    }
    if (dmg > 255) {
        dmg = 255;
    }
    return dmg;
}
s16 battle_034490(BattleUnit *a, BattleUnit *t, AbilDef *abil)
{
    float pw;
    float aatk;
    float tdef;
    float mul;
    float x;
    float crit;
    s32 unused0;
    s16 dmg;
    s16 unused1;
    s16 d;
    s16 unused2;
    int el;

    pw = abil->power;
    aatk = a->atk;
    tdef = t->def;
    mul = battle_034960(abil->element, t->element) / 10.0f;
    el = battle_03c370(t->element);
    battle_03c2ec(el, t);
    if (t->index != 0 && t->index != 3) {
        if (mul == 1.5f) {
            battle_03c2ec(5, t);
        } else if (mul == 0.5f) {
            battle_03c2ec(6, t);
        }
    }
    crit = battle_03408e(a->crit_rate);
    if (crit > 1.0f) {
        t->hit_se = 0xB1;
        if (t->index != 0 && t->index != 3) {
            battle_03c2ec(7, t);
        } else if (t->index == 3) {
            battle_03c35c(7, t);
        }
    } else {
        t->hit_se = 37;
        if (t->index == 3) {
            battle_03c35c(el, t);
        }
    }
    x = aatk / 255.0f * pw * mul * crit;
    d = battle_033ed0(a->index, t->index, x);
    x -= d;
    dmg = ((1.0f - tdef / 255.0f) * 0.75f + 0.25f) * x;
    dmg = battle_0348f0(dmg);
    if (dmg < 1) {
        dmg = 1;
    }
    if (dmg > 255) {
        dmg = 255;
    }
    return dmg;
}
s16 battle_034696(BattleUnit *a, AbilDef *abil)
{
    float aatk;
    float pw;
    s16 dmg;

    aatk = a->atk;
    pw = abil->power;
    dmg = aatk / 255.0f * pw;
    dmg = battle_0348f0(dmg);
    if (dmg < 1) {
        dmg = 1;
    }
    if (dmg > 999) {
        dmg = 999;
    }
    return dmg;
}
s16 battle_034708(BattleUnit *t, s16 v, s16 item)
{
    float fv;
    float mul;
    s16 dmg;
    int el;

    fv = v;
    mul = battle_034960(g_abidata[g_itemdata[item].abil].element, t->element) / 10.0f;
    el = battle_03c370(t->element);
    battle_03c2ec(el, t);
    if (t->index != 0 && t->index != 3) {
        if (mul == 1.5f) {
            battle_03c2ec(5, t);
        } else if (mul == 0.5f) {
            battle_03c2ec(6, t);
        }
    }
    dmg = fv * mul * 0.5019608f;
    t->hit_se = 37;
    dmg = battle_0348f0(dmg);
    if (dmg < 1) {
        dmg = 1;
    }
    if (dmg > 255) {
        dmg = 255;
    }
    return dmg;
}
s16 battle_034840(s16 v)
{
    float fv;
    s16 dmg;

    fv = v;
    dmg = fv * 0.5019608f;
    dmg = battle_0348f0(dmg);
    if (dmg < 1) {
        dmg = 1;
    }
    if (dmg > 999) {
        dmg = 999;
    }
    return dmg;
}
s16 battle_0348a0(BattleUnit *a)
{
    s16 dmg;

    dmg = a->atk / 10;
    dmg = battle_0348f0(dmg);
    if (dmg < 1) {
        dmg = 1;
    }
    if (dmg > 255) {
        dmg = 255;
    }
    return dmg;
}
s16 battle_0348f0(s16 v)
{
    s16 r;
    s16 ret;
    int sign;

    r = v / 10 + 1;
    ret = 0;
    r = battle_rand_percent(0, r);
    sign = battle_rand_percent(0, 2);
    if (sign) {
        ret = v + r;
    } else {
        ret = v - r;
    }
    return ret;
}
s16 battle_034960(s16 a, s16 b)
{
    a -= 12;
    b -= 12;
    if (a < 0) {
        return 10;
    }
    if (b < 0) {
        return 10;
    }
    if (a > 3) {
        return 10;
    }
    if (b > 3) {
        return 10;
    }
    return D_8C08A88C[a][b];
}
s16 battle_0349cc(s16 a, s16 b)
{
    a -= 12;
    b -= 12;
    if (a < 0) {
        return 100;
    }
    if (b < 0) {
        return 100;
    }
    if (a > 3) {
        return 100;
    }
    if (b > 3) {
        return 100;
    }
    return D_8C08A89C[a][b];
}
void battle_034a40(BattleUnit *u, s16 a, s16 item)
{
    if (u->status & 2) {
        a = battle_rand_percent(0, 2);
        g_battle_targets[0] = battle_03c1bc();
        g_battle_targets[1] = -1;
    }
    battle_034acc(g_abidata[g_itemdata[item].abil].f_3A, a);
}
/* NEAR 11: in the final loop the ROM builds &battle_b_8C2EC790[k] in r2 and the unit address in
 * r3, ours in r3/r1. Tried g_battle_units + i, `>= 6`, `< 6` with swapped branches, a struct. */
void battle_034acc(s16 kind, s16 target)
{
    s32 k;
    s32 n;
    s32 idx;

    n = 0;
    if (target == 0) {
        switch (kind) {
        case 3:
            g_battle_targets[n++] = 0;
            idx = 1;
            for (k = 0; k < 2; k++) {
                if (g_battle_units[idx].f_0BA == 1 && !(g_battle_units[idx].status & 1)) {
                    g_battle_targets[n++] = idx;
                }
                idx++;
            }
            g_battle_targets[n] = -1;
            break;
        case 2:
            idx = 1;
            for (k = 0; k < 2; k++) {
                if (g_battle_units[idx].f_0BA == 1 && !(g_battle_units[idx].status & 1)) {
                    g_battle_targets[n++] = idx;
                }
                idx++;
            }
            if (n == 0) {
                g_battle_targets[n++] = 0;
            }
            g_battle_targets[n] = -1;
            break;
        case 13:
            g_battle_targets[n++] = 3;
            idx = 4;
            for (k = 0; k < 2; k++) {
                if (g_battle_units[idx].f_0BA == 1 && !(g_battle_units[idx].status & 1)) {
                    g_battle_targets[n++] = idx;
                }
                idx++;
            }
            g_battle_targets[n] = -1;
            break;
        case 12:
            idx = 4;
            for (k = 0; k < 2; k++) {
                if (g_battle_units[idx].f_0BA == 1 && !(g_battle_units[idx].status & 1)) {
                    g_battle_targets[n++] = idx;
                }
                idx++;
            }
            if (n == 0) {
                g_battle_targets[n++] = 3;
            }
            g_battle_targets[n] = -1;
            break;
        default:
            break;
        }
    } else {
        switch (kind) {
        case 3:
            g_battle_targets[n++] = 3;
            idx = 4;
            for (k = 0; k < 2; k++) {
                if (g_battle_units[idx].f_0BA == 1 && !(g_battle_units[idx].status & 1)) {
                    g_battle_targets[n++] = idx;
                }
                idx++;
            }
            g_battle_targets[n] = -1;
            break;
        case 2:
            idx = 4;
            for (k = 0; k < 2; k++) {
                if (g_battle_units[idx].f_0BA == 1 && !(g_battle_units[idx].status & 1)) {
                    g_battle_targets[n++] = idx;
                }
                idx++;
            }
            if (n == 0) {
                g_battle_targets[n++] = 3;
            }
            g_battle_targets[n] = -1;
            break;
        case 13:
            g_battle_targets[n++] = 0;
            idx = 1;
            for (k = 0; k < 2; k++) {
                if (g_battle_units[idx].f_0BA == 1 && !(g_battle_units[idx].status & 1)) {
                    g_battle_targets[n++] = idx;
                }
                idx++;
            }
            g_battle_targets[n] = -1;
            break;
        case 12:
            idx = 1;
            for (k = 0; k < 2; k++) {
                if (g_battle_units[idx].f_0BA == 1 && !(g_battle_units[idx].status & 1)) {
                    g_battle_targets[n++] = idx;
                }
                idx++;
            }
            if (n == 0) {
                g_battle_targets[n++] = 0;
            }
            g_battle_targets[n] = -1;
            break;
        default:
            break;
        }
    }
    k = 0;
    while (g_battle_targets[k] != -1) {
        if (g_battle_targets[k] < 0) {
            k++;
        } else if (g_battle_targets[k] > 5) {
            k++;
        } else {
            battle_b_8C2EC790[k] = &g_battle_units[g_battle_targets[k]];
            battle_b_8C2EC790[k]->f_046 = battle_party_slot_unit(g_battle_targets[k]);
            k++;
        }
    }
    battle_b_8C2EC790[k] = 0;
}
/* NEAR 31: `poison_dose < hit_damage` (effect 20) allocates r2/r1 in the ROM, r3/r2 here (the
 * ascending-vs-descending order of Open problem 1); the rest is the pool placed 4 bytes apart.
 * Tried the swapped compare and !(>=). Nested ifs (index test, then status) fixed the reloads. */
void battle_034fd8(BattleUnit *user, s16 mode, s16 item)
{
    s32 k;
    s32 unused[4];
    float pw;
    AbilDef *ab;

    k = 0;
    pw = g_abidata[g_itemdata[item].abil].power;
    ab = &g_abidata[g_itemdata[item].abil];
    for (; battle_b_8C2EC790[k] != 0; k++) {
        battle_b_8C2EC790[k]->hit_se = 37;
        switch (mode) {
        case 1:
            if (ab->kind == 10) {
                battle_b_8C2EC790[k]->pending_kind = 1;
                if (battle_b_8C2EC790[k]->hp > 0) {
                    battle_b_8C2EC790[k]->heal_amount = battle_034840(pw);
                } else {
                    battle_b_8C2EC790[k]->heal_amount = 0;
                }
            } else if (ab->kind == 11) {
                battle_b_8C2EC790[k]->pending_kind = 2;
                if (battle_b_8C2EC790[k]->hp > 0) {
                    battle_b_8C2EC790[k]->heal_amount = battle_034840(pw);
                } else {
                    battle_b_8C2EC790[k]->heal_amount = 0;
                }
            } else if (ab->kind == 12) {
                battle_b_8C2EC790[k]->pending_kind = 3;
            } else if (ab->kind == 15) {
                battle_b_8C2EC790[k]->pending_kind = 16;
            } else if (ab->kind == 14) {
                battle_b_8C2EC790[k]->pending_kind = 7;
                if (battle_b_8C2EC790[k]->hp > 0) {
                    battle_b_8C2EC790[k]->heal_amount = 0;
                } else {
                    battle_b_8C2EC790[k]->heal_amount = 1;
                }
            }
            break;
        case 2:
        case 10:
            if (ab->kind == 20) {
                battle_b_8C2EC790[k]->pending_hit = -1;
                battle_b_8C2EC790[k]->hit_damage = battle_034708(battle_b_8C2EC790[k], pw, item);
                if (battle_b_8C2EC790[k]->index != 0 && battle_b_8C2EC790[k]->index != 3) {
                    if (!(battle_b_8C2EC790[k]->status & 8) && !(user->status & 1) && battle_b_8C2EC790[k]->poison_dose < battle_b_8C2EC790[k]->hit_damage) {
                        battle_b_8C2EC790[k]->poison_dose = battle_b_8C2EC790[k]->hit_damage;
                        battle_b_8C2EC790[k]->f_09C = 16;
                        battle_b_8C2EC790[k]->sealed_ability = -1;
                        battle_b_8C2EC7AE = 1;
                        battle_b_8C2EC790[k]->f_0C8 = 1;
                    }
                }
            } else if (ab->kind == 23) {
                battle_b_8C2EC790[k]->pending_hit = -1;
                battle_b_8C2EC790[k]->hit_damage = battle_034708(battle_b_8C2EC790[k], pw, item);
                if (battle_b_8C2EC790[k]->index != 0 && battle_b_8C2EC790[k]->index != 3) {
                    if (!(battle_b_8C2EC790[k]->status & 8) && !(battle_b_8C2EC790[k]->status & 1) && !(battle_b_8C2EC790[k]->status & 2) && !(battle_b_8C2EC790[k]->status & 0x10)) {
                        battle_b_8C2EC790[k]->f_09C = 4;
                        battle_b_8C2EC7AE = 1;
                        battle_0387a8(battle_b_8C2EC790[k]);
                    }
                }
            } else if (ab->kind == 21) {
                battle_b_8C2EC790[k]->pending_hit = -1;
                battle_b_8C2EC790[k]->hit_damage = battle_034708(battle_b_8C2EC790[k], pw, item);
                if (!(battle_b_8C2EC790[k]->status & 8) && !(battle_b_8C2EC790[k]->status & 1) && !(battle_b_8C2EC790[k]->status & 0x10)) {
                    battle_b_8C2EC7AE = 1;
                    battle_b_8C2EC790[k]->f_09C = 2;
                    battle_b_8C2EC790[k]->confuse_turns = 0;
                    battle_b_8C2EC790[k]->sealed_ability = -1;
                }
            } else if (ab->kind == 22) {
                if (!(battle_b_8C2EC790[k]->status & 1)) {
                    battle_b_8C2EC790[k]->pending_hit = -1;
                    battle_b_8C2EC790[k]->hit_damage = battle_034708(battle_b_8C2EC790[k], pw, item);
                    if (battle_b_8C2EC790[k]->index != 0 && battle_b_8C2EC790[k]->index != 3) {
                        battle_b_8C2EC7AE = 1;
                        battle_b_8C2EC790[k]->f_09C = 8;
                        battle_b_8C2EC790[k]->stun_turns = 0;
                        battle_b_8C2EC790[k]->sealed_ability = -1;
                    }
                }
            } else if (ab->kind == 40) {
                battle_b_8C2EC790[k]->pending_kind = 4;
                battle_b_8C2EC790[k]->delta_atk = ab->d_atk;
            } else if (ab->kind == 41) {
                battle_b_8C2EC790[k]->pending_kind = 5;
                battle_b_8C2EC790[k]->delta_def = ab->d_def;
            } else if (ab->kind == 42) {
                battle_b_8C2EC790[k]->pending_kind = 6;
                battle_b_8C2EC790[k]->delta_spd = ab->d_spd;
            } else if (ab->kind == 43) {
                battle_b_8C2EC790[k]->pending_kind = 8;
                battle_b_8C2EC790[k]->delta_052 = ab->d_4A;
            } else if (ab->kind == 44) {
                battle_b_8C2EC790[k]->pending_kind = 9;
                battle_b_8C2EC790[k]->delta_054 = ab->d_4C;
            } else if (ab->kind == 30) {
                battle_b_8C2EC790[k]->pending_kind = 4;
                battle_b_8C2EC790[k]->delta_atk = ab->d_atk;
            } else if (ab->kind == 31) {
                battle_b_8C2EC790[k]->pending_kind = 5;
                battle_b_8C2EC790[k]->delta_def = ab->d_def;
            } else if (ab->kind == 32) {
                battle_b_8C2EC790[k]->pending_kind = 6;
                battle_b_8C2EC790[k]->delta_spd = ab->d_spd;
            } else if (ab->kind == 33) {
                battle_b_8C2EC790[k]->pending_kind = 8;
                battle_b_8C2EC790[k]->delta_052 = ab->d_4A;
            } else if (ab->kind == 34) {
                battle_b_8C2EC790[k]->pending_kind = 9;
                battle_b_8C2EC790[k]->delta_054 = ab->d_4C;
            } else {
                battle_b_8C2EC790[k]->pending_hit = -1;
                battle_b_8C2EC790[k]->hit_damage = battle_034708(battle_b_8C2EC790[k], pw, item);
            }
            break;
        case 4:
            if (ab->kind == 55) {
                user->pending_kind = 14;
            } else if (ab->kind == 56) {
                user->pending_kind = 15;
            }
            break;
        case 11:
        case 12:
        case 13:
            if (ab->kind == 35) {
                battle_b_8C2EC790[k]->pending_kind = 12;
                if (battle_b_8C2EC790[k]->hp > 0) {
                    battle_b_8C2EC790[k]->delta_atk = ab->d_atk;
                    battle_b_8C2EC790[k]->delta_def = ab->d_def;
                    battle_b_8C2EC790[k]->delta_spd = ab->d_spd;
                } else {
                    battle_b_8C2EC790[k]->delta_atk = 0;
                }
            } else if (ab->kind == 30) {
                battle_b_8C2EC790[k]->pending_kind = 4;
                if (battle_b_8C2EC790[k]->hp > 0) {
                    battle_b_8C2EC790[k]->delta_atk = ab->d_atk;
                } else {
                    battle_b_8C2EC790[k]->delta_atk = 0;
                }
            } else if (ab->kind == 31) {
                battle_b_8C2EC790[k]->pending_kind = 5;
                if (battle_b_8C2EC790[k]->hp > 0) {
                    battle_b_8C2EC790[k]->delta_def = ab->d_def;
                } else {
                    battle_b_8C2EC790[k]->delta_def = 0;
                }
            } else if (ab->kind == 32) {
                battle_b_8C2EC790[k]->pending_kind = 6;
                if (battle_b_8C2EC790[k]->hp > 0) {
                    battle_b_8C2EC790[k]->delta_spd = ab->d_spd;
                } else {
                    battle_b_8C2EC790[k]->delta_spd = 0;
                }
            } else if (ab->kind == 33) {
                battle_b_8C2EC790[k]->pending_kind = 8;
                if (battle_b_8C2EC790[k]->hp > 0) {
                    battle_b_8C2EC790[k]->delta_052 = ab->d_4A;
                } else {
                    battle_b_8C2EC790[k]->delta_052 = 0;
                }
            } else if (ab->kind == 34) {
                battle_b_8C2EC790[k]->pending_kind = 9;
                if (battle_b_8C2EC790[k]->hp > 0) {
                    battle_b_8C2EC790[k]->delta_054 = ab->d_4C;
                } else {
                    battle_b_8C2EC790[k]->delta_054 = 0;
                }
            } else if (ab->kind == 12) {
                battle_b_8C2EC790[k]->pending_kind = 3;
            } else if (ab->kind == 15) {
                battle_b_8C2EC790[k]->pending_kind = 16;
            }
            break;
        default:
            break;
        }
        battle_b_8C2EC790[k]->hit_delay = battle_03bf4e(ab->f_3C);
    }
}

void battle_035990(BattleUnit *u, s16 abil, s16 side)
{
    int r;

    B_8C2EC83E = side;
    if (u->status & 2) {
        r = battle_rand_percent(0, 3);
        if (r > 0) {
            side = 1;
        } else {
            side = 0;
        }
        g_battle_targets[0] = battle_03c1bc();
        g_battle_targets[1] = -1;
    }
    battle_035a28(g_abidata[abil].f_3A, side, abil);
}
/* NEAR 17: around the two battle_039ce6 calls the ROM keeps &B_8C2EC83E in r3 and takes r2 for
 * the call (ours r3), and the final loop has battle_034acc's r2/r3 store order. Same pool-address
 * reuse as battle_load_enemies (defining the global in this file does not change it). */
void battle_035a28(s16 kind, s16 side, s16 abil)
{
    s32 k;
    s32 n;
    s32 idx;
    s16 row;

    k = n = 0;
    if (side == 0) {
        switch (kind) {
        case 3:
            row = (u8)battle_03c0fe(1, abil);
            for (k = 0; k < 3; k++) {
                if (g_battle_units[battle_d_8C08AC08[row][k]].f_0BA == 1 && !(g_battle_units[battle_d_8C08AC08[row][k]].status & 1)) {
                    g_battle_targets[n++] = battle_d_8C08AC08[row][k];
                }
            }
            g_battle_targets[n] = -1;
            break;
        case 2:
            idx = 1;
            for (k = 0; k < 2; k++) {
                if (g_battle_units[idx].f_0BA == 1 && !(g_battle_units[idx].status & 1)) {
                    g_battle_targets[n++] = idx;
                }
                idx++;
            }
            g_battle_targets[n] = -1;
            break;
        case 13:
            row = (u8)battle_03c0fe(1, abil);
            row += 4;
            for (k = 0; k < 3; k++) {
                if (g_battle_units[battle_d_8C08AC08[row][k]].f_0BA == 1 && !(g_battle_units[battle_d_8C08AC08[row][k]].status & 1)) {
                    g_battle_targets[n++] = battle_d_8C08AC08[row][k];
                }
            }
            g_battle_targets[n] = -1;
            break;
        case 12:
            idx = 4;
            for (k = 0; k < 2; k++) {
                if (g_battle_units[idx].f_0BA == 1 && !(g_battle_units[idx].status & 1)) {
                    g_battle_targets[n++] = idx;
                }
                idx++;
            }
            g_battle_targets[n] = -1;
            break;
        case 21:
            break;
        default:
            if (g_abidata[abil].category == 0 && B_8C2EC83E == side) {
                battle_039ce6(k);
            }
            break;
        }
    } else {
        switch (kind) {
        case 3:
            row = (u8)battle_03c0fe(1, abil);
            row += 4;
            for (k = 0; k < 3; k++) {
                if (g_battle_units[battle_d_8C08AC08[row][k]].f_0BA == 1 && !(g_battle_units[battle_d_8C08AC08[row][k]].status & 1)) {
                    g_battle_targets[n++] = battle_d_8C08AC08[row][k];
                }
            }
            g_battle_targets[n] = -1;
            break;
        case 2:
            idx = 4;
            for (k = 0; k < 2; k++) {
                if (g_battle_units[idx].f_0BA == 1 && !(g_battle_units[idx].status & 1)) {
                    g_battle_targets[n++] = idx;
                }
                idx++;
            }
            g_battle_targets[n] = -1;
            break;
        case 13:
            row = (u8)battle_03c0fe(1, abil);
            for (k = 0; k < 3; k++) {
                if (g_battle_units[battle_d_8C08AC08[row][k]].f_0BA == 1 && !(g_battle_units[battle_d_8C08AC08[row][k]].status & 1)) {
                    g_battle_targets[n++] = battle_d_8C08AC08[row][k];
                }
            }
            g_battle_targets[n] = -1;
            break;
        case 12:
            idx = 1;
            for (k = 0; k < 2; k++) {
                if (g_battle_units[idx].f_0BA == 1 && !(g_battle_units[idx].status & 1)) {
                    g_battle_targets[n++] = idx;
                }
                idx++;
            }
            g_battle_targets[n] = -1;
            break;
        case 21:
            break;
        default:
            if (g_abidata[abil].category == 0 && B_8C2EC83E == side) {
                battle_039ce6(k);
            }
            break;
        }
    }
    k = 0;
    while (g_battle_targets[k] != -1) {
        if (g_battle_targets[k] < 0) {
            k++;
        } else if (g_battle_targets[k] > 5) {
            k++;
        } else {
            battle_b_8C2EC790[k] = &g_battle_units[g_battle_targets[k]];
            battle_b_8C2EC790[k]->f_046 = battle_party_slot_unit(g_battle_targets[k]);
            k++;
        }
    }
    battle_b_8C2EC790[k] = 0;
}
/* part 3 declarations */

extern BattleUnit *battle_b_8C2EC790[];        /* targets of the action, NULL-terminated */
int battle_033e00(s16 a, s16 b);
s16 battle_034490(BattleUnit *caster, BattleUnit *t, AbilDef *ab);
s16 battle_034696(BattleUnit *caster, AbilDef *ab);
void battle_03c3f4(int a);
s16 battle_03bf4e(s16 a);
void battle_03bbd0(BattleUnit *t, int category, int kind);
void battle_0373b4(BattleUnit *t, BattleUnit *caster, AbilDef *ab);
s32 battle_rand_percent(s32 lo, s32 hi);
void battle_gauge_anim(f32 *g, s16 v, s16 max, int a, int b);

s16 battle_0348a0(BattleUnit *u);
void battle_0387a8(BattleUnit *u);
char *strcpy(char *, const char *);
extern char D_8C078EE0[];
extern char D_8C078EE4[];
extern char D_8C078EE8[];
extern char D_8C078EEC[];
extern char D_8C078EF0[];
extern char D_8C078EF4[];
extern char D_8C078EF8[];
extern char D_8C078EFC[];
extern char D_8C078F00[];
extern char D_8C078F04[];
extern char D_8C078F08[];
extern char D_8C078F0C[];
extern char D_8C078F10[];
extern char D_8C078F14[];
extern char D_8C078F18[];
extern char D_8C078F1C[];
extern char D_8C078F20[];
extern char D_8C078F24[];
extern char D_8C078F2C[];
extern char D_8C078F34[];
extern char D_8C078F38[];
extern char D_8C078F40[];
extern char D_8C078F48[];
extern char D_8C078F50[];
extern char D_8C078F58[];
extern char D_8C078F60[];
extern char D_8C078F68[];
extern char D_8C078F70[];
extern char D_8C078F78[];
extern char D_8C078F80[];
extern char D_8C078F88[];
extern char D_8C078F94[];
extern char D_8C078F9C[];
s16 battle_0349cc(s16 a, s16 b);
int battle_03c370(int elem);
void battle_03c2ec(int cls, BattleUnit *u);
extern AbilDef *g_abidata;
void *memcpy(void *, const void *, unsigned int);
extern s16 battle_b_8C2EDB58;                   /* party roster size */
int battle_0325b2(short kind);
BattleUnit *battle_0327ce(s16 who);
extern char *D_8C08A8AC[];                      /* status message strings */
s16 battle_039f10(s16 idx);
extern s16 B_8C2EC840;                         /* line step x (+1/-1) */
extern s16 B_8C2EC842;                         /* line step y */
extern s16 B_8C2EC844;                         /* |dx| */
extern s16 B_8C2EC846;                         /* |dy| */
extern s16 B_8C2EC848;                         /* error term */
extern s32 D_8C08A8EC[];                       /* EXP needed per level */
typedef struct Rect {
    int x0, y0, x1, y1;
} Rect;
void draw_rect_4color(Rect *rect, float z, int c0, int c1, int c2, int c3);
extern EnemyAct *battle_b_8C6F4888;
extern s16 battle_d_8C08AC08[][3];             /* enemy target groups */
u8 battle_03c0fe(s16 who, s16 act);
void gamedata_04c1a8(int id);
s16 battle_0342ec(BattleUnit *a, BattleUnit *t, EnemyAct *act);
int battle_03aec2(s16 code);
/* window bar rectangle (12 bytes) */
typedef struct BattleBar {
    s16   x, y, w, h;
    s16   e;
    s16   pad;
} BattleBar;
typedef struct BarColors {
    u32   c0, c1, c2, c3;
} BarColors;
extern BarColors battle_d_8C08A85C[2];         /* [0] frame, [1] fill */
extern BattleBar battle_d_8C08AA7C[];
extern BattleBar battle_b_8C2EBA70[2];
void draw_window_frame_inset(Rect *r, int a, float z, int c);
void print_text_c(char *s, int x, int y, int a, int c);
char *strcat(char *, const char *);
int battle_032700(char *s, int n);
extern u32 D_8C08AC38[2];                      /* reward text colours */
typedef struct Rgb8 {
    u8    r, g, b;
} Rgb8;
extern Rgb8 D_8C08AC40[];                      /* colour per ability category */
/* hit animation timing record (28 bytes), battle_b_8C6F488C[] */
typedef struct HitAnim {
    u8    unk_00[18];
    s16   f_12;
    s16   f_14;
    s16   f_16;
    s16   delay;                 /* 0x18 */
    s16   f_1A;
} HitAnim;
extern HitAnim *battle_b_8C6F488C;
extern char D_8C078FA4[];
void battle_03bf78(char *s, f32 x, f32 y, f32 sc, f32 r, f32 g, f32 b, f32 a, s16 shadow);
void draw_color_quad_f(char *s, f32 x, f32 y, f32 sc, f32 r, f32 g, f32 b, f32 a);
extern s16 D_8C08AC4A[][3];
extern Vec3f D_8C08AC7C[];                     /* Mind tint colours by class */
extern Vec3f D_8C08ACDC[];                     /* enemy tint colours by class */
extern s16 B_8C2EC7F2;                         /* turn-wait flags (battle_03c3f4) */
extern s16 B_8C2EC7F4;
extern s16 B_8C2EC7F6;
extern s16 B_8C2EC7F8;
/* NEAR 23 (as file head): entry spill/zero use r3/r2 where the ROM uses r2/r1, and one i reload uses r2 for r1 -- register state from the real predecessor (battle_035a28 if same file), untested */
void battle_036058(BattleUnit *caster, AbilDef *ab)
{
    s32 i;
    s32 roll;
    s32 chance;
    s32 chance2;
    s32 unused60;
    s32 thr;
    s32 rnd;
    s32 powered;
    s16 hit;
    s16 hit2;
    s32 unused40;
    s16 *atk;
    s32 unused24[3];
    s32 j;
    s32 n;
    s32 k;
    s16 models[3];
    void *work;

    powered = 0;
    for (i = 0; battle_b_8C2EC790[i] != 0; i++) {
        battle_b_8C2EC790[i]->hit_se = 37;
        roll = battle_rand_percent(0, 100);
        switch (ab->category) {
        case 0:
            hit = battle_033e00(caster->spd, battle_b_8C2EC790[i]->spd);
            if (hit) {
                battle_b_8C2EC790[i]->pending_hit = -1;
                battle_b_8C2EC790[i]->hit_damage = battle_034490(caster, battle_b_8C2EC790[i], ab);
            } else {
                battle_b_8C2EC790[i]->pending_hit = -1;
                battle_b_8C2EC790[i]->hit_damage = -1;
            }
            if (battle_b_8C2EC790[i]->hit_damage > 0 && caster->element == 14 && !powered
                && battle_b_8C2EC790[i]->hp - battle_b_8C2EC790[i]->hit_damage > 0) {
                if (battle_b_8C2EC790[i]->index == 0) {
                    atk = &battle_b_8C2EC790[i]->f_012;
                } else {
                    atk = &battle_b_8C2EC790[i]->atk;
                }
                if (*atk > 0) {
                    thr = caster->rank * 100 / 65;
                    rnd = battle_rand_percent(0, 100);
                    if (rnd < thr) {
                        battle_b_8C2EC790[i]->power_down = 10000;
                        battle_03c3f4(1);
                        powered = 1;
                    }
                }
            }
            break;
        case 1:
            if (ab->kind == 10) {
                battle_b_8C2EC790[i]->pending_kind = 1;
                if (battle_b_8C2EC790[i]->hp > 0) {
                    battle_b_8C2EC790[i]->heal_amount = battle_034696(caster, ab);
                } else {
                    battle_b_8C2EC790[i]->heal_amount = 0;
                }
                caster->f_0E4++;
            } else if (ab->kind == 12) {
                battle_b_8C2EC790[i]->pending_kind = 3;
                if (battle_b_8C2EC790[i]->hp > 0) {
                    battle_b_8C2EC790[i]->heal_amount = 1;
                } else {
                    battle_b_8C2EC790[i]->heal_amount = 0;
                }
            } else if (ab->kind == 15) {
                battle_b_8C2EC790[i]->pending_kind = 16;
                if (battle_b_8C2EC790[i]->hp > 0) {
                    battle_b_8C2EC790[i]->heal_amount = 1;
                } else {
                    battle_b_8C2EC790[i]->heal_amount = 0;
                }
            } else if (ab->kind == 14) {
                battle_b_8C2EC790[i]->pending_kind = 7;
                if (battle_b_8C2EC790[i]->hp > 0) {
                    battle_b_8C2EC790[i]->heal_amount = 0;
                } else {
                    battle_b_8C2EC790[i]->heal_amount = 1;
                }
            }
            break;
        case 2:
            if (ab->kind == 13) {
                battle_b_8C2EC790[i]->pending_kind = 10;
                if (battle_b_8C2EC790[i]->hp > 0) {
                    battle_b_8C2EC790[i]->heal_amount = 1;
                } else {
                    battle_b_8C2EC790[i]->heal_amount = 0;
                }
            } else {
            chance = ab->d_4C - battle_b_8C2EC790[i]->stat_resist;
            chance2 = ab->d_4A - battle_b_8C2EC790[i]->f_104;
            if (chance <= 0) {
                chance = 100;
            }
            if (ab->kind == 52) {
                work = battle_b_8C2EBCE4->work;
                if (battle_b_8C2EC790[i]->index != 0 && battle_b_8C2EC790[i]->index != 3) {
                    roll = 100;
                }
                if (roll < ab->hit) {
                    memset(models, -1, 6);
                    n = 0;
                    if (battle_b_8C2EC790[i]->index == 3) {
                        if (!(g_battle_units[4].status & 1) && battle_b_8C2EC790[i]->mind_model[0] != -1) {
                            models[n++] = battle_b_8C2EC790[i]->mind_model[0];
                        }
                        if (!(g_battle_units[5].status & 1) && battle_b_8C2EC790[i]->mind_model[1] != -1) {
                            models[n++] = battle_b_8C2EC790[i]->mind_model[1];
                        }
                    } else {
                        if (!(g_battle_units[1].status & 1) && battle_b_8C2EC790[i]->mind_model[0] != -1) {
                            models[n++] = battle_b_8C2EC790[i]->mind_model[0];
                        }
                        if (!(g_battle_units[2].status & 1) && battle_b_8C2EC790[i]->mind_model[1] != -1) {
                            models[n++] = battle_b_8C2EC790[i]->mind_model[1];
                        }
                    }
                    if (models[0] != -1) {
                        k = battle_rand_percent(0, n);
                        for (j = 0; j < 2; j++) {
                            if (battle_b_8C2EC790[i]->mind_model[j] == models[k]) {
                                battle_b_8C2EC790[i]->swap_mind = j;
                                break;
                            }
                        }
                        if (battle_b_8C2EC790[i]->swap_mind != 0 && battle_b_8C2EC790[i]->swap_mind != 1) {
                            break;
                        }
                        for (j = 0; j < 6; j++) {
                            if (battle_b_8C2EC790[i]->roster_model[j] == -1) {
                                battle_b_8C2EC790[i]->swap_slot = j;
                                break;
                            }
                        }
                        if (battle_b_8C2EC790[i]->index == 3) {
                            battle_b_8C2EC790[i]->swap_mind += 4;
                        } else {
                            battle_b_8C2EC790[i]->swap_mind += 1;
                        }
                        battle_b_8C2EC790[i]->f_070 = battle_b_8C2EC790[i]->state;
                        battle_b_8C2EC790[i]->f_06C = battle_b_8C2EC790[i]->phase;
                        battle_b_8C2EC790[i]->state = 19;
                        battle_b_8C2EC790[i]->heal_amount = 1;
                    } else {
                        battle_b_8C2EC790[i]->pending_hit = -1;
                        battle_b_8C2EC790[i]->hit_damage = battle_034490(caster, battle_b_8C2EC790[i], ab);
                    }
                } else {
                    battle_b_8C2EC790[i]->heal_amount = 0;
                    battle_b_8C2EC790[i]->pending_kind = 17;
                    battle_b_8C2EC790[i]->f_070 = battle_b_8C2EC790[i]->state;
                    battle_b_8C2EC790[i]->f_06C = battle_b_8C2EC790[i]->phase;
                    battle_b_8C2EC790[i]->state = 19;
                }
            } else if (ab->kind == 35) {
                battle_b_8C2EC790[i]->pending_kind = 12;
                if (roll < ab->hit) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->delta_atk = ab->d_atk;
                        battle_b_8C2EC790[i]->delta_def = ab->d_def;
                        battle_b_8C2EC790[i]->delta_spd = ab->d_spd;
                    } else {
                        battle_b_8C2EC790[i]->delta_atk = 0;
                    }
                } else {
                    battle_b_8C2EC790[i]->delta_atk = 0;
                }
            } else if (ab->kind == 30) {
                battle_b_8C2EC790[i]->pending_kind = 4;
                if (roll < ab->hit) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->delta_atk = ab->d_atk;
                    } else {
                        battle_b_8C2EC790[i]->delta_atk = 0;
                    }
                } else {
                    battle_b_8C2EC790[i]->delta_atk = 0;
                }
            } else if (ab->kind == 31) {
                battle_b_8C2EC790[i]->pending_kind = 5;
                if (roll < ab->hit) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->delta_def = ab->d_def;
                    } else {
                        battle_b_8C2EC790[i]->delta_def = 0;
                    }
                } else {
                    battle_b_8C2EC790[i]->delta_def = 0;
                }
            } else if (ab->kind == 32) {
                battle_b_8C2EC790[i]->pending_kind = 6;
                if (roll < ab->hit) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->delta_spd = ab->d_spd;
                    } else {
                        battle_b_8C2EC790[i]->delta_spd = 0;
                    }
                } else {
                    battle_b_8C2EC790[i]->delta_spd = 0;
                }
            } else if (ab->kind == 33) {
                battle_b_8C2EC790[i]->pending_kind = 8;
                if (roll < ab->hit) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->delta_052 = ab->d_4A;
                    } else {
                        battle_b_8C2EC790[i]->delta_052 = 0;
                    }
                } else {
                    battle_b_8C2EC790[i]->delta_052 = 0;
                }
            } else if (ab->kind == 34) {
                battle_b_8C2EC790[i]->pending_kind = 9;
                if (roll < ab->hit) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->delta_054 = ab->d_4C;
                    } else {
                        battle_b_8C2EC790[i]->delta_054 = 0;
                    }
                } else {
                    battle_b_8C2EC790[i]->delta_054 = 0;
                }
            } else if (ab->kind == 45) {
                battle_b_8C2EC790[i]->pending_kind = 12;
                if (roll < chance) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->delta_atk = ab->d_atk;
                        battle_b_8C2EC790[i]->delta_def = ab->d_def;
                        battle_b_8C2EC790[i]->delta_spd = ab->d_spd;
                    } else {
                        battle_b_8C2EC790[i]->delta_atk = 0;
                    }
                } else {
                    battle_b_8C2EC790[i]->delta_atk = 0;
                }
            } else if (ab->kind == 40) {
                battle_b_8C2EC790[i]->pending_kind = 4;
                if (roll < chance) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->delta_atk = ab->d_atk;
                    } else {
                        battle_b_8C2EC790[i]->delta_atk = 0;
                    }
                } else {
                    battle_b_8C2EC790[i]->delta_atk = 0;
                }
            } else if (ab->kind == 41) {
                battle_b_8C2EC790[i]->pending_kind = 5;
                if (roll < chance) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->delta_def = ab->d_def;
                    } else {
                        battle_b_8C2EC790[i]->delta_def = 0;
                    }
                } else {
                    battle_b_8C2EC790[i]->delta_def = 0;
                }
            } else if (ab->kind == 42) {
                battle_b_8C2EC790[i]->pending_kind = 6;
                if (roll < chance) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->delta_spd = ab->d_spd;
                    } else {
                        battle_b_8C2EC790[i]->delta_spd = 0;
                    }
                } else {
                    battle_b_8C2EC790[i]->delta_spd = 0;
                }
            } else if (ab->kind == 43) {
                battle_b_8C2EC790[i]->pending_kind = 8;
                if (roll < chance) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->delta_052 = ab->d_4A;
                    } else {
                        battle_b_8C2EC790[i]->delta_052 = 0;
                    }
                } else {
                    battle_b_8C2EC790[i]->delta_052 = 0;
                }
            } else if (ab->kind == 44) {
                battle_b_8C2EC790[i]->pending_kind = 9;
                if (roll < chance) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->delta_054 = ab->d_4C;
                    } else {
                        battle_b_8C2EC790[i]->delta_054 = 0;
                    }
                } else {
                    battle_b_8C2EC790[i]->delta_054 = 0;
                }
            } else if (ab->kind == 24) {
                if (roll < ab->hit) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->pending_hit = -1;
                        if (battle_b_8C2EC790[i]->index != 0 && battle_b_8C2EC790[i]->index != 3) {
                            battle_b_8C2EC790[i]->hit_damage = battle_b_8C2EC790[i]->hp - 1;
                        } else {
                            battle_b_8C2EC790[i]->hit_damage = 1;
                        }
                        battle_b_8C2EC790[i]->f_18C = 1;
                    } else {
                        battle_b_8C2EC790[i]->pending_hit = -1;
                        battle_b_8C2EC790[i]->hit_damage = -1;
                    }
                } else if (battle_b_8C2EC790[i]->index != 0 && battle_b_8C2EC790[i]->index != 3) {
                    battle_b_8C2EC790[i]->pending_hit = -1;
                    battle_b_8C2EC790[i]->hit_damage = -1;
                } else {
                    battle_b_8C2EC790[i]->pending_hit = -1;
                    battle_b_8C2EC790[i]->hit_damage = 1;
                }
            } else if (ab->kind == 50) {
                if (caster->f_162) {
                    roll = 100;
                }
                if (roll < ab->hit) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->pending_hit = -1;
                        battle_b_8C2EC790[i]->hit_damage = battle_034490(caster, battle_b_8C2EC790[i], ab);
                        caster->pending_kind = 1;
                        if (battle_b_8C2EC790[i]->guarding) {
                            if (battle_b_8C2EC790[i]->index != 0 && battle_b_8C2EC790[i]->index != 3) {
                                caster->heal_amount = battle_b_8C2EC790[i]->hit_damage / 2;
                            } else {
                                caster->heal_amount = battle_b_8C2EC790[i]->hit_damage * 70 / 100;
                            }
                            if (caster->heal_amount > battle_b_8C2EC790[i]->hp) {
                                caster->heal_amount = battle_b_8C2EC790[i]->hp;
                            }
                            if (caster->heal_amount < 1) {
                                caster->heal_amount = 1;
                            }
                        } else {
                            caster->heal_amount = battle_b_8C2EC790[i]->hit_damage;
                            if (caster->heal_amount > battle_b_8C2EC790[i]->hp) {
                                caster->heal_amount = battle_b_8C2EC790[i]->hp;
                            }
                        }
                    } else {
                        caster->pending_kind = 1;
                        caster->heal_amount = 0;
                    }
                    caster->hit_delay = battle_03bf4e(ab->f_3C);
                } else {
                    battle_b_8C2EC790[i]->pending_hit = -1;
                    battle_b_8C2EC790[i]->hit_damage = -1;
                }
            } else if (ab->kind == 51) {
                if (caster->f_162) {
                    roll = 100;
                }
                if (battle_b_8C2EC790[i]->index != 3 && battle_b_8C2EC790[i]->index != 0) {
                    roll = 100;
                }
                if (roll < ab->hit) {
                    if (battle_b_8C2EC790[i]->hp > 0) {
                        battle_b_8C2EC790[i]->pending_hit = -1;
                        battle_b_8C2EC790[i]->hit_damage = battle_034490(caster, battle_b_8C2EC790[i], ab);
                        battle_b_8C2EC790[i]->f_09C |= 0x100;
                    } else {
                        battle_b_8C2EC790[i]->pending_hit = -1;
                        battle_b_8C2EC790[i]->hit_damage = -1;
                    }
                } else {
                    battle_b_8C2EC790[i]->pending_hit = -1;
                    battle_b_8C2EC790[i]->hit_damage = -1;
                }
            } else {
                battle_0373b4(battle_b_8C2EC790[i], caster, ab);
            }
            }
            break;
        }
        battle_b_8C2EC790[i]->hit_delay = battle_03bf4e(ab->f_3C);
        battle_03bbd0(battle_b_8C2EC790[i], ab->category, ab->kind);
    }
    caster->mp -= ab->mp_cost;
    if (caster->mp < 0) {
        caster->mp = 0;
    }
    battle_gauge_anim(&caster->f_0FC, ab->mp_cost, caster->mp_max, 0, 88);
}
void battle_0373b4(BattleUnit *t, BattleUnit *caster, AbilDef *ab)
{
    s32 unused;
    s32 roll;
    s32 chance;

    chance = ab->hit - t->f_104;
    if (chance < 0) {
        chance = 0;
    }
    roll = battle_rand_percent(0, 100);
    if (t->f_162) {
        roll = 100;
    }
    switch (ab->kind) {
    case 20:
        if (roll < chance) {
            t->pending_hit = -1;
            t->hit_damage = battle_0348a0(caster);
            if (t->poison_dose < t->hit_damage) {
                if (t->index != 0 && t->index != 3) {
                    if (!(t->status & 8) && !(t->status & 1)) {
                        t->f_09C = 16;
                        t->poison_dose = t->hit_damage;
                        battle_b_8C2EC7AE = 1;
                        t->sealed_ability = -1;
                        t->f_0C8 = 1;
                    }
                } else {
                    t->pending_hit = -1;
                    t->hit_damage = battle_034490(t, t, ab);
                }
            }
        } else {
            t->pending_hit = -1;
            t->hit_damage = -1;
        }
        break;
    case 23:
        if (roll < chance) {
            if (t->index != 0 && t->index != 3) {
                if (!(t->status & 8) && !(t->status & 1) && !(t->status & 2) && !(t->status & 16)) {
                    t->pending_hit = -1;
                    t->hit_damage = battle_034490(t, t, ab);
                    battle_b_8C2EC7AE = 1;
                    t->f_09C = 4;
                    battle_0387a8(t);
                } else {
                    t->pending_hit = -1;
                    t->hit_damage = battle_034490(t, t, ab);
                }
            } else {
                t->pending_hit = -1;
                t->hit_damage = -1;
            }
        } else {
            t->pending_hit = -1;
            t->hit_damage = -1;
        }
        break;
    case 21:
        if (roll < chance) {
            if (!(t->status & 8) && !(t->status & 1) && !(t->status & 16)) {
                t->pending_hit = -1;
                t->hit_damage = battle_034490(t, t, ab);
                battle_b_8C2EC7AE = 1;
                t->f_09C = 2;
                t->confuse_turns = 0;
                t->sealed_ability = -1;
            } else {
                t->pending_hit = -1;
                t->hit_damage = battle_034490(t, t, ab);
            }
        } else {
            t->pending_hit = -1;
            t->hit_damage = -1;
        }
        break;
    case 22:
        if (roll < chance) {
            if (t->index != 0 && t->index != 3) {
                if (!(t->status & 1)) {
                    t->pending_hit = -1;
                    t->hit_damage = battle_034490(t, t, ab);
                    battle_b_8C2EC7AE = 1;
                    t->f_09C = 8;
                    t->sealed_ability = -1;
                    t->poison_dose = 0;
                    t->stun_turns = 0;
                } else {
                    t->pending_hit = -1;
                    t->hit_damage = battle_034490(t, t, ab);
                }
            } else {
                t->pending_hit = -1;
                t->hit_damage = -1;
            }
        } else {
            t->pending_hit = -1;
            t->hit_damage = -1;
        }
        break;
    }
}
void battle_037742(s16 id, char *buf)
{
    switch (id) {
    case 0:
        strcpy(buf, D_8C078EE0);
        break;
    case 1:
        strcpy(buf, D_8C078EE4);
        break;
    case 2:
        strcpy(buf, D_8C078EE8);
        break;
    case 3:
        strcpy(buf, D_8C078EEC);
        break;
    case 4:
        strcpy(buf, D_8C078EF0);
        break;
    case 5:
        strcpy(buf, D_8C078EF4);
        break;
    case 6:
        strcpy(buf, D_8C078EF8);
        break;
    case 7:
        strcpy(buf, D_8C078EFC);
        break;
    case 8:
        strcpy(buf, D_8C078F00);
        break;
    case 9:
        strcpy(buf, D_8C078F04);
        break;
    case 10:
        strcpy(buf, D_8C078F08);
        break;
    case 11:
        strcpy(buf, D_8C078F0C);
        break;
    case 12:
        strcpy(buf, D_8C078F10);
        break;
    case 13:
        strcpy(buf, D_8C078F14);
        break;
    case 14:
        strcpy(buf, D_8C078F18);
        break;
    case 15:
        strcpy(buf, D_8C078F1C);
        break;
    default:
        strcpy(buf, D_8C078F20);
        break;
    }
}
void battle_status_effects_update(BattleUnit *u)
{
    f32 x;
    f32 y;
    f32 unused;
    f32 title_y;
    u32 status;
    s32 i;
    s32 count;
    char buf[24];
    s16 cx;
    s16 e;

    x = 368.0f;
    y = 72.0f;
    unused = 0.0f;
    title_y = 48.0f;
    status = u->status;
    count = 0;
    e = battle_d_8C08AD4C[0].e;
    battle_draw_bar(x, title_y - 12.0f, 216, 12, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
    for (i = 0; i < 2; i++) {
        if (status) {
            memset(buf, 0, 24);
            if (status & 0x8) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F24);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F24, cx + x, i * 24 + y, 1);
                status &= ~0x8;
                count++;
            } else if (status & 0x2) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F2C);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F2C, cx + x, i * 24 + y, 1);
                status &= ~0x2;
                count++;
            } else if (status & 0x10) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F34);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F34, cx + x, i * 24 + y, 1);
                status &= ~0x10;
                count++;
            } else if (status & 0x4) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F38);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F38, cx + x, i * 24 + y, 1);
                status &= ~0x4;
                count++;
            } else if (status & 0x20) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F40);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F40, cx + x, i * 24 + y, 1);
                status &= ~0x20;
                count++;
            } else if (status & 0x200) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F48);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F48, cx + x, i * 24 + y, 1);
                status &= ~0x200;
                count++;
            } else if (status & 0x400) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F50);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F50, cx + x, i * 24 + y, 1);
                status &= ~0x400;
                count++;
            } else if (status & 0x800) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F58);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F58, cx + x, i * 24 + y, 1);
                status &= ~0x800;
                count++;
            } else if (status & 0x1000) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F60);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F60, cx + x, i * 24 + y, 1);
                status &= ~0x1000;
                count++;
            } else if (status & 0x2000) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F68);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F68, cx + x, i * 24 + y, 1);
                status &= ~0x2000;
                count++;
            } else if (status & 0x4000) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F70);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F70, cx + x, i * 24 + y, 1);
                status &= ~0x4000;
                count++;
            } else if (status & 0x8000) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F78);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F78, cx + x, i * 24 + y, 1);
                status &= ~0x8000;
                count++;
            } else if (status & 0x10000) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F80);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F80, cx + x, i * 24 + y, 1);
                status &= ~0x10000;
                count++;
            } else if (status & 0x20000) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F88);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F88, cx + x, i * 24 + y, 1);
                status &= ~0x20000;
                count++;
            } else if (status & 0x40000) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F94);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F94, cx + x, i * 24 + y, 1);
                status &= ~0x40000;
                count++;
            } else if (status & 0x100) {
                battle_draw_bar(x, i * 24 + y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                strcpy(buf, D_8C078F9C);
                cx = text_center_x(buf, 0, 216, 24);
                print_text(D_8C078F9C, cx + x, i * 24 + y, 1);
                status &= ~0x100;
                count++;
            }
        }
    }
    battle_draw_bar(x, count * 24 + y, 216, 12, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
    battle_draw_bar(x, title_y, 216, 24, e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
    memset(buf, 0, 24);
    strcpy(buf, u->name);
    cx = text_center_x(buf, 0, 216, 24);
    print_text(buf, cx + x, title_y, 1);
}
void battle_0387a8(BattleUnit *u)
{
    s32 i;
    s32 max;
    s32 r;
    s32 n;

    n = 0;
    for (i = 0; i < 5; i++) {
        if (u->abilities[i] != -1) {
            n++;
        }
    }
    max = n * 10;
    r = battle_rand_percent(0, max) % n;
    if (r < 0) {
        r = 0;
    }
    if (r > n) {
        r = n - 1;
    }
    u->sealed_ability = r;
}
s16 battle_038834(BattleUnit *a, BattleUnit *t, AbilDef *ab)
{
    f32 power;
    f32 mul;
    s16 dmg;
    s16 unused;
    int cls;

    dmg = 0;
    mul = battle_0349cc(ab->element, t->element) / 100.0f;
    power = ab->power * (a->atk / 255.0f) * mul;
    dmg = power * ((1.0f - t->def / 255.0f) * 0.75f + 0.25f);
    cls = battle_03c370(t->element);
    battle_03c2ec(cls, t);
    if (t->index != 0 && t->index != 3 && mul == 1.25f) {
        battle_03c2ec(5, t);
    }
    if (dmg < 1) {
        dmg = 1;
    }
    if (dmg > 255) {
        dmg = 255;
    }
    return dmg;
}
s16 battle_03894c(BattleUnit *a, AbilDef *ab)
{
    s16 v;
    f32 atk;

    atk = a->atk;
    v = ab->power * (atk / 255.0f);
    if (v < 1) {
        v = 1;
    }
    if (v > 999) {
        v = 999;
    }
    return v;
}
void battle_0389a4(BattleUnit *self, BattleUnit *a)
{
    AbilDef *ab;
    s32 i;
    s32 n;
    s32 start;
    BattleUnit *list[5];

    ab = &g_abidata[self->f_10A];
    for (i = 0; i < 6; i++) {
        if (g_battle_targets[i] == -1) {
            break;
        }
        if (g_battle_targets[i] < 0) {
            i++;
            continue;
        }
        if (g_battle_targets[i] > 5) {
            i++;
            continue;
        }
        battle_b_8C2EC790[i] = &g_battle_units[g_battle_targets[i]];
    }
    battle_b_8C2EC790[i] = 0;
    if (a->index == 0) {
        start = 0;
    } else {
        start = 3;
    }
    for (i = start, n = 0; i < start + 3; i++) {
        if (g_battle_units[i].f_0BA == 1 && !(g_battle_units[i].status & 1)) {
            list[n] = &g_battle_units[i];
            n++;
        }
    }
    list[n] = 0;
    for (i = 0; battle_b_8C2EC790[i] != 0; i++) {
        battle_b_8C2EC790[i]->hit_se = 37;
        battle_b_8C2EC790[i]->pending_hit = -1;
        battle_b_8C2EC790[i]->hit_damage = battle_038834(a, battle_b_8C2EC790[i], ab);
        battle_b_8C2EC790[i]->hit_delay = battle_03bf4e(ab->f_3C);
    }
    if (self->element == 13) {
        for (n = 0; list[n] != 0; n++) {
            list[n]->pending_kind = 1;
            list[n]->heal_amount = battle_03894c(a, ab);
            list[n]->hit_delay = battle_03bf4e(ab->f_3C);
        }
    }
}
void battle_038bdc(AbilDef *ab, BattleUnit *a)
{
    s32 i;
    s32 n;
    s32 start;
    BattleUnit *list[4];

    if (a->index == 0) {
        start = 0;
    } else {
        start = 3;
    }
    for (i = start, n = 0; i < start + 3; i++) {
        if (g_battle_units[i].f_0BA == 1 && !(g_battle_units[i].status & 1)) {
            list[n] = &g_battle_units[i];
            n++;
        }
    }
    list[n] = 0;
    for (i = 0; list[i] != 0; i++) {
        switch (ab->kind) {
        case 60:
            list[i]->pending_kind = 4;
            list[i]->hit_delay = battle_03bf4e(ab->f_3C);
            list[i]->delta_atk = ab->d_atk;
            break;
        case 61:
            list[i]->pending_kind = 5;
            list[i]->hit_delay = battle_03bf4e(ab->f_3C);
            list[i]->delta_def = ab->d_def;
            break;
        case 62:
            list[i]->pending_kind = 6;
            list[i]->hit_delay = battle_03bf4e(ab->f_3C);
            list[i]->delta_spd = ab->d_spd;
            break;
        }
    }
}
void battle_038d88(AbilDef *ab, BattleUnit *a)
{
    s32 i;
    s32 n;
    s32 start;
    BattleUnit *list[4];

    if (a->index == 0) {
        start = 0;
    } else {
        start = 3;
    }
    switch (ab->kind) {
    case 63:
        for (i = start, n = 0; i < start + 3; i++) {
            if (g_battle_units[i].f_0BA == 1 && !(g_battle_units[i].status & 1)) {
                list[n] = &g_battle_units[i];
                n++;
            }
        }
        list[n] = 0;
        for (i = 0; list[i] != 0; i++) {
            list[i]->pending_kind = 18;
            list[i]->hit_delay = 0;
        }
        break;
    case 64:
        for (i = start, n = 0; i < start + 3; i++) {
            if (g_battle_units[i].f_0BA == 1 && (g_battle_units[i].status & 1)) {
                list[n] = &g_battle_units[i];
                n++;
            }
        }
        list[n] = 0;
        for (i = 0; list[i] != 0; i++) {
            if (list[i]->index != 0 && list[i]->index != 3) {
                list[i]->pending_kind = 7;
                if (list[i]->hp > 0) {
                    list[i]->heal_amount = 0;
                } else {
                    list[i]->heal_amount = 1;
                }
            }
        }
        break;
    }
}
void battle_038f68(AbilDef *ab, BattleUnit *a)
{
    s32 i;
    s32 n;
    s32 start;
    s16 dose;
    BattleUnit *list[4];

    if (a->index == 0) {
        start = 3;
    } else {
        start = 0;
    }
    for (i = start, n = 0; i < start + 3; i++) {
        if (g_battle_units[i].f_0BA == 1 && !(g_battle_units[i].status & 1)) {
            list[n] = &g_battle_units[i];
            n++;
        }
    }
    list[n] = 0;
    for (i = 0; list[i] != 0; i++) {
        switch (ab->kind) {
        case 65:
            if (list[i]->index != 0 && list[i]->index != 3) {
                if (!(list[i]->status & 8) && !(list[i]->status & 1)) {
                    if (list[i]->hp > 0) {
                        list[i]->hit_delay = battle_03bf4e(ab->f_3C);
                        list[i]->status = 16;
                        list[i]->f_0C8 = 1;
                        list[i]->sealed_ability = -1;
                        dose = battle_0348a0(a);
                        if (list[i]->poison_dose < list[i]->hit_damage) {
                            list[i]->poison_dose = list[i]->hit_damage;
                        }
                    }
                }
            }
            break;
        case 66:
            if (!(list[i]->status & 8) && !(list[i]->status & 1) && !(list[i]->status & 16)) {
                if (list[i]->hp > 0) {
                    list[i]->hit_delay = battle_03bf4e(ab->f_3C);
                    list[i]->confuse_turns = 0;
                    list[i]->sealed_ability = -1;
                    if (list[i]->index != 0 && list[i]->index != 3) {
                        list[i]->status = 2;
                    } else {
                        list[i]->status |= 2;
                    }
                }
            }
            break;
        case 67:
            if (list[i]->index != 0 && list[i]->index != 3) {
                if (!(list[i]->status & 1)) {
                    if (list[i]->hp > 0) {
                        list[i]->hit_delay = battle_03bf4e(ab->f_3C);
                        list[i]->status = 8;
                        list[i]->sealed_ability = -1;
                        list[i]->stun_turns = 0;
                    }
                }
            }
            break;
        case 68:
            if (list[i]->index != 0 && list[i]->index != 3) {
                if (!(list[i]->status & 8) && !(list[i]->status & 1) && !(list[i]->status & 2)
                    && !(list[i]->status & 16)) {
                    if (list[i]->hp > 0) {
                        list[i]->hit_delay = battle_03bf4e(ab->f_3C);
                        list[i]->status = 4;
                        battle_0387a8(list[i]);
                    }
                }
            }
            break;
        }
    }
}
void battle_03936a(AbilDef *ab, BattleUnit *a)
{
    s32 i;
    s32 n;
    s32 unused[4];
    BattleUnit *p;
    BattleUnit *list[7];
    s16 party[7];
    s16 enemy[7];

    switch (ab->kind) {
    case 69:
        p = &g_battle_units[1];
        if (p->f_0BA == 1 && !(p->status & 1)) {
            p->f_174 = 16;
            p->f_070 = p->state;
            p->f_06C = p->phase;
            p->state = 25;
            p->mp_drain = p->mp;
            p->mp_drain_step = p->mp_drain / 30.0f;
            battle_gauge_anim(&p->f_0FC, p->mp, p->mp_max, 0, 88);
        }
        p = &g_battle_units[2];
        if (p->f_0BA == 1 && !(p->status & 1)) {
            p->f_174 = 16;
            p->f_070 = p->state;
            p->f_06C = p->phase;
            p->state = 25;
            p->mp_drain = p->mp;
            p->mp_drain_step = p->mp_drain / 30.0f;
            battle_gauge_anim(&p->f_0FC, p->mp, p->mp_max, 0, 88);
        }
        p = &g_battle_units[4];
        if (p->f_0BA == 1 && !(p->status & 1)) {
            p->f_174 = 16;
            p->f_070 = p->state;
            p->f_06C = p->phase;
            p->state = 25;
            p->mp_drain = p->mp;
            p->mp_drain_step = p->mp_drain / 30.0f;
            battle_gauge_anim(&p->f_0FC, p->mp, p->mp_max, 0, 88);
        }
        p = &g_battle_units[5];
        if (p->f_0BA == 1 && !(p->status & 1)) {
            p->f_174 = 16;
            p->f_070 = p->state;
            p->f_06C = p->phase;
            p->state = 25;
            p->mp_drain = p->mp;
            p->mp_drain_step = p->mp_drain / 30.0f;
            battle_gauge_anim(&p->f_0FC, p->mp, p->mp_max, 0, 88);
        }
        break;
    case 70:
        memcpy(party, g_battle_units[0].roster_model, 12);
        party[6] = -1;
        memcpy(enemy, g_battle_units[3].roster_model, 12);
        enemy[6] = -1;
        for (i = 0, n = 0; i < 6; i++) {
            if (g_battle_units[i].index != 0 && g_battle_units[i].index != 3) {
                if (g_battle_units[i].f_0BA == 1 && !(g_battle_units[i].status & 1)) {
                    list[n] = &g_battle_units[i];
                    n++;
                }
            }
        }
        list[n] = 0;
        for (i = 0; list[i] != 0; i++) {
            if (list[i]->index <= 2) {
                for (n = 0; n < battle_b_8C2EDB58; n++) {
                    if (party[n] == -1) {
                        break;
                    }
                }
                list[i]->swap_slot = list[i]->index;
                list[i]->f_0D0 = n;
                list[i]->f_094 = battle_0325b2(list[i]->index);
                party[n] = 1;
            }
            if (list[i]->index >= 4) {
                for (n = 0; n < 6; n++) {
                    if (enemy[n] == -1) {
                        break;
                    }
                }
                list[i]->swap_mind = list[i]->index;
                list[i]->swap_slot = n;
                enemy[n] = 1;
            }
            list[i]->action_timer = 0.0f;
            list[i]->state = 26;
        }
        break;
    case 71:
        g_battle_units[0].no_guard = 1;
        g_battle_units[3].no_guard = 1;
        break;
    }
}
void battle_0398c0(BattleUnit *self, BattleUnit *a)
{
    AbilDef *ab;
    s32 i;
    s32 unused;

    ab = &g_abidata[self->f_10A];
    for (i = 0; i < 6; i++) {
        if (g_battle_targets[i] == -1) {
            break;
        }
        if (g_battle_targets[i] < 0) {
            i++;
            continue;
        }
        if (g_battle_targets[i] > 5) {
            i++;
            continue;
        }
        battle_b_8C2EC790[i] = &g_battle_units[g_battle_targets[i]];
    }
    battle_b_8C2EC790[i] = 0;
    switch (self->element) {
    case 12:
        battle_038bdc(ab, a);
        break;
    case 13:
        battle_038d88(ab, a);
        break;
    case 14:
        battle_038f68(ab, a);
        break;
    case 15:
        battle_03936a(ab, a);
        break;
    }
}
int battle_0399c8(s16 slot, s16 who)
{
    s16 ret;
    BattleUnit *u;

    ret = 0;
    u = battle_0327ce(who);
    if (u->abilities[slot] == -1) {
        return 0;
    }
    if (u->sealed_ability == slot) {
        return 0;
    }
    if (u->mp >= g_abidata[u->abilities[slot]].mp_cost) {
        return 1;
    } else {
        return 0;
    }
}
int battle_039a78(BattleUnit *u, s16 flag)
{
    s16 cx;
    s16 ret;
    char buf[42];

    ret = 0;
    if (u->hp > 0) {
        memset(buf, 0, 40);
        ret = 1;
        switch (u->f_09C) {
        case 0x100:
            strcpy(buf, D_8C08A8AC[0]);
            break;
        case 2:
            strcpy(buf, D_8C08A8AC[1]);
            break;
        case 0x200:
            strcpy(buf, D_8C08A8AC[2]);
            break;
        case 0x400:
            strcpy(buf, D_8C08A8AC[3]);
            break;
        case 0x800:
            strcpy(buf, D_8C08A8AC[4]);
            break;
        case 0x1000:
            strcpy(buf, D_8C08A8AC[5]);
            break;
        case 0x2000:
            strcpy(buf, D_8C08A8AC[6]);
            break;
        case 0x4000:
            strcpy(buf, D_8C08A8AC[7]);
            break;
        case 0x8000:
            if (flag) {
                strcpy(buf, D_8C08A8AC[8]);
            } else {
                strcpy(buf, D_8C08A8AC[15]);
            }
            break;
        case 0x10000:
            strcpy(buf, D_8C08A8AC[9]);
            break;
        case 0x20000:
            strcpy(buf, D_8C08A8AC[10]);
            break;
        case 0x40000:
            strcpy(buf, D_8C08A8AC[11]);
            break;
        case 0x10:
            strcpy(buf, D_8C08A8AC[12]);
            break;
        case 8:
            strcpy(buf, D_8C08A8AC[13]);
            break;
        case 4:
            strcpy(buf, D_8C08A8AC[14]);
            break;
        default:
            ret = 0;
            break;
        }
    }
    if (ret) {
        cx = text_center_x(buf, 0, 640, 24);
        print_text(buf, cx, 312, 1);
    }
    return ret;
}
int battle_039ce6(int side)
{
    s16 thr;
    s16 who;
    s32 rnd;
    BattleUnit *p;

    p = 0;
    if (g_battle_targets[1] != -1) {
        return 0;
    }
    p = &g_battle_units[1];
    if (p->f_0BA == 1 && !(p->status & 1)) {
        if (p->power_down > 0) {
            return 0;
        }
    }
    p = &g_battle_units[2];
    if (p->f_0BA == 1 && !(p->status & 1)) {
        if (p->power_down > 0) {
            return 0;
        }
    }
    p = &g_battle_units[4];
    if (p->f_0BA == 1 && !(p->status & 1)) {
        if (p->power_down > 0) {
            return 0;
        }
    }
    p = &g_battle_units[5];
    if (p->f_0BA == 1 && !(p->status & 1)) {
        if (p->power_down > 0) {
            return 0;
        }
    }
    switch (g_battle_targets[side]) {
    case 0:
        p = &g_battle_units[0];
        break;
    case 3:
        p = &g_battle_units[3];
        break;
    default:
        return 0;
    }
    if (p) {
        thr = p->hp_max * 10 / 100;
        if (p->hp <= thr) {
            who = battle_039f10(p->index);
            if (who != -1) {
                rnd = battle_rand_percent(0, 100);
                if (rnd < 50) {
                    if (g_battle_units[who].status & 8) {
                        return 0;
                    }
                    if (g_battle_units[who].status & 1) {
                        return 0;
                    }
                    if (g_battle_units[who].f_0BA == 0) {
                        return 0;
                    }
                    g_battle_targets[side] = who;
                    g_battle_units[g_battle_targets[side]].redirect = 1;
                    battle_03c3f4(3);
                    return 1;
                }
            }
        }
    }
    return 0;
}
s16 battle_039f10(s16 idx)
{
    s32 i;
    s32 j;
    s32 n;
    s32 start;
    s16 list[4];
    s16 unused;
    s16 tmp;

    switch (idx) {
    case 0:
        start = 1;
        break;
    case 3:
        start = 4;
        break;
    default:
        return -1;
    }
    memset(list, -1, 6);
    n = 0;
    for (i = start; i < start + 2; i++) {
        if (!(g_battle_units[i].status & 1) && g_battle_units[i].element == 13) {
            list[n++] = g_battle_units[i].index;
        }
    }
    if (list[0] == -1) {
        return -1;
    }
    if (list[1] == -1) {
        return list[0];
    }
    for (i = 0; i < n; i++) {
        for (j = n - 1; j > i; j--) {
            if (g_battle_units[list[j]].hp > g_battle_units[list[j - 1]].hp) {
                tmp = list[j];
                list[j] = list[j - 1];
                list[j - 1] = tmp;
            }
        }
    }
    return list[0];
}
int battle_03a08c(f32 *x, f32 *y, f32 tx, f32 ty)
{
    if (!B_8C2EC7AC) {
        B_8C2EC844 = tx - *x;
        B_8C2EC846 = ty - *y;
        if (B_8C2EC844 < 0) {
            B_8C2EC840 = -1;
            B_8C2EC844 = -B_8C2EC844;
        } else {
            B_8C2EC840 = 1;
        }
        if (B_8C2EC846 < 0) {
            B_8C2EC842 = -1;
            B_8C2EC846 = -B_8C2EC846;
        } else {
            B_8C2EC842 = 1;
        }
        B_8C2EC848 = 0;
        B_8C2EC7AC = 1;
    }
    if (B_8C2EC844 >= B_8C2EC846) {
        *x += B_8C2EC840;
        B_8C2EC848 += B_8C2EC846;
        if (B_8C2EC848 >= B_8C2EC844) {
            *y += B_8C2EC842;
            B_8C2EC848 -= B_8C2EC844;
        }
    } else {
        *y += B_8C2EC842;
        if ((B_8C2EC848 += B_8C2EC844) >= B_8C2EC846) {
            *x += B_8C2EC840;
            B_8C2EC848 -= B_8C2EC846;
        }
    }
    if (*x <= tx && *y <= ty) {
        B_8C2EC7AC = 0;
        return 1;
    }
    return 0;
}
int battle_03a218(s32 exp, s16 lv, GdStats *s)
{
    memset(s, 0, 14);
    if (lv < 99 && exp >= D_8C08A8EC[lv]) {
        s->atk = battle_rand_percent(2, 5);
        s->def = battle_rand_percent(1, 4);
        s->spd = battle_rand_percent(1, 4);
        s->hp = battle_rand_percent(5, 11);
        return 1;
    }
    return 0;
}
s32 battle_03a2be(s32 lv)
{
    return D_8C08A8EC[lv];
}
void battle_draw_bar(s16 x, s16 y, s16 w, s16 h, s16 e, u32 c0, u32 c1, u32 c2, u32 c3)
{
    Rect r;

    r.x0 = x;
    r.y0 = y;
    r.x1 = x + w;
    r.y1 = y + h;
    draw_rect_4color(&r, e, c0, c1, c2, c3);
}
float battle_03a340(s16 a, s16 b, s16 c)
{
    f32 fa;
    f32 fb;
    f32 r;

    r = 0.0f;
    if (a > 0) {
        fb = b;
        fa = a;
        r = fa / fb * c;
        if (r < 1.0f) {
            r = 1.0f;
        }
    }
    return r;
}
void battle_03a39c(BattleUnit *u, s16 act)
{
    s32 i;
    s32 n;
    s32 j;
    s32 k;
    s16 grp;
    s16 side;
    s16 start;
    s16 list[5];
    EnemyAct *def;

    def = &battle_b_8C6F4888[act];
    i = n = 0;
    switch (def->target) {
    case 13:
        if (u->status & 2) {
            i = battle_rand_percent(0, 3);
            if (i > 0) {
                side = 3;
                start = 4;
            } else {
                side = 0;
                start = 1;
            }
        } else {
            side = 0;
            start = 1;
        }
        if (side == 0) {
            grp = battle_03c0fe(0, act);
            for (i = 0; i < 3; i++) {
                if (g_battle_units[battle_d_8C08AC08[grp][i]].f_0BA == 1
                    && !(g_battle_units[battle_d_8C08AC08[grp][i]].status & 1)) {
                    g_battle_targets[n++] = battle_d_8C08AC08[grp][i];
                }
            }
        } else {
            g_battle_targets[n++] = side;
            j = start;
            for (i = start; i < start + 2; i++) {
                if (g_battle_units[j].f_0BA == 1 && !(g_battle_units[j].status & 1)) {
                    g_battle_targets[n++] = j;
                }
                j++;
            }
        }
        g_battle_targets[n] = -1;
        break;
    default:
        if (u->status & 2) {
            memset(list, -1, 8);
            i = battle_rand_percent(0, 3);
            if (i > 0) {
                side = 3;
            } else {
                side = 0;
            }
            n = 0;
            for (i = side; i < side + 3; i++) {
                if (g_battle_units[i].f_0BA == 1 && !(g_battle_units[i].status & 1)) {
                    if (i != 3) {
                        list[n++] = i;
                    }
                }
            }
            if (list[0] != -1) {
                if (list[1] == -1) {
                    g_battle_targets[0] = list[0];
                } else {
                    k = battle_rand_percent(0, n);
                    g_battle_targets[0] = list[k];
                }
            }
            g_battle_targets[1] = -1;
        } else {
            battle_039ce6(i);
        }
        break;
    }
    i = 0;
    while (g_battle_targets[i] != -1) {
        if (g_battle_targets[i] < 0) {
            i++;
            continue;
        }
        if (g_battle_targets[i] > 5) {
            i++;
            continue;
        }
        battle_b_8C2EC790[i] = &g_battle_units[g_battle_targets[i]];
        battle_b_8C2EC790[i]->f_046 = battle_party_slot_unit(g_battle_targets[i]);
        i++;
    }
    battle_b_8C2EC790[i] = 0;
}
void battle_03a6e4(BattleUnit *a, EnemyAct *act)
{
    s32 i;
    s32 n;
    s32 roll;
    s32 chance;
    int cls;

    if (act->effect == 999) {
        roll = battle_rand_percent(0, 100);
        chance = act->hit;
        if (roll < chance) {
            if (battle_b_8C2EC790[0]->index == 1 || battle_b_8C2EC790[0]->index == 2) {
                gamedata_04c1a8(g_battle_units[0].mind_model[battle_b_8C2EC790[0]->index]);
                battle_b_8C2EC790[0]->state = 24;
                battle_b_8C2EC790[0]->f_094 = battle_b_8C2EC790[0]->index - 1;
            }
        }
    } else if (act->effect == 57) {
        battle_b_8C2EC790[0]->f_162 = 1;
    } else {
        n = 0;
        while (battle_b_8C2EC790[++n] != 0) {
        }
        if (n <= 0) {
            n = 1;
        }
        for (i = 0; battle_b_8C2EC790[i] != 0; i++) {
            battle_b_8C2EC790[i]->f_09C = 0;
            battle_b_8C2EC790[i]->pending_hit = -1;
            battle_b_8C2EC790[i]->hit_delay = battle_03bf4e(act->delay);
            if (battle_033e00(a->spd, battle_b_8C2EC790[i]->spd)) {
                battle_b_8C2EC790[i]->hit_damage = battle_0342ec(a, battle_b_8C2EC790[i], act) / n;
                if (battle_b_8C2EC790[i]->hit_damage < 1) {
                    battle_b_8C2EC790[i]->hit_damage = 1;
                }
                roll = battle_rand_percent(0, 100);
                chance = act->hit - battle_b_8C2EC790[i]->stat_resist;
                if (act->effect == 45) {
                    battle_b_8C2EC790[i]->pending_kind = 12;
                    if (roll < chance) {
                        if (battle_b_8C2EC790[i]->hp > 0) {
                            battle_b_8C2EC790[i]->delta_atk = act->d_atk;
                            battle_b_8C2EC790[i]->delta_def = act->d_def;
                            battle_b_8C2EC790[i]->delta_spd = act->d_spd;
                        } else {
                            battle_b_8C2EC790[i]->delta_atk = 0;
                        }
                    } else {
                        battle_b_8C2EC790[i]->delta_atk = 0;
                    }
                } else if (act->effect == 40) {
                    battle_b_8C2EC790[i]->pending_kind = 4;
                    if (roll < chance) {
                        if (battle_b_8C2EC790[i]->hp > 0) {
                            battle_b_8C2EC790[i]->delta_atk = act->d_atk;
                        } else {
                            battle_b_8C2EC790[i]->delta_atk = 0;
                        }
                    } else {
                        battle_b_8C2EC790[i]->delta_atk = 0;
                    }
                } else if (act->effect == 41) {
                    battle_b_8C2EC790[i]->pending_kind = 5;
                    if (roll < chance) {
                        if (battle_b_8C2EC790[i]->hp > 0) {
                            battle_b_8C2EC790[i]->delta_def = act->d_def;
                        } else {
                            battle_b_8C2EC790[i]->delta_def = 0;
                        }
                    } else {
                        battle_b_8C2EC790[i]->delta_def = 0;
                    }
                } else if (act->effect == 42) {
                    battle_b_8C2EC790[i]->pending_kind = 6;
                    if (roll < chance) {
                        if (battle_b_8C2EC790[i]->hp > 0) {
                            battle_b_8C2EC790[i]->delta_spd = act->d_spd;
                        } else {
                            battle_b_8C2EC790[i]->delta_spd = 0;
                        }
                    } else {
                        battle_b_8C2EC790[i]->delta_spd = 0;
                    }
                } else {
                    cls = battle_03aec2(act->ailment);
                    if (cls) {
                        roll = battle_rand_percent(0, 100);
                        chance = act->hit - battle_b_8C2EC790[i]->f_104;
                        if (chance <= 0) {
                            chance = 0;
                        }
                        if (roll < chance) {
                            switch (cls) {
                            case 2:
                                if (!(battle_b_8C2EC790[i]->status & 8) && !(battle_b_8C2EC790[i]->status & 1)
                                    && !(battle_b_8C2EC790[i]->status & 16)) {
                                    battle_b_8C2EC7AE = 1;
                                    battle_b_8C2EC790[i]->f_09C = 2;
                                    battle_b_8C2EC790[i]->confuse_turns = 0;
                                    battle_b_8C2EC790[i]->sealed_ability = -1;
                                }
                                break;
                            case 0x200:
                            case 0x400:
                                if (battle_b_8C2EC790[i]->index == 0) {
                                    if (!(battle_b_8C2EC790[i]->status & 0x400)) {
                                    if (battle_b_8C2EC790[i]->status & 0x200) {
                                        battle_b_8C2EC790[i]->f_09C &= ~0x200;
                                        battle_b_8C2EC790[i]->status &= ~0x200;
                                        battle_b_8C2EC790[i]->f_09C |= 0x400;
                                    } else {
                                        battle_b_8C2EC790[i]->f_09C |= 0x200;
                                    }
                                    battle_b_8C2EC7AE = 1;
                                    }
                                }
                                break;
                            case 0x8000:
                            case 0x10000:
                                if (battle_b_8C2EC790[i]->index == 0) {
                                    if (!(battle_b_8C2EC790[i]->status & 0x10000)) {
                                    if (battle_b_8C2EC790[i]->status & 0x8000) {
                                        battle_b_8C2EC790[i]->f_09C &= ~0x8000;
                                        battle_b_8C2EC790[i]->status &= ~0x8000;
                                        battle_b_8C2EC790[i]->f_09C |= 0x10000;
                                        battle_b_8C2EC790[i]->bleed_turns = 0;
                                    } else {
                                        battle_b_8C2EC790[i]->f_09C |= 0x8000;
                                        battle_b_8C2EC790[i]->bleed_turns = 0;
                                    }
                                    battle_b_8C2EC7AE = 1;
                                    }
                                }
                                break;
                            case 0x10:
                                if (battle_b_8C2EC790[i]->index != 0 && battle_b_8C2EC790[i]->index != 3) {
                                    if (!(battle_b_8C2EC790[i]->status & 8) && !(battle_b_8C2EC790[i]->status & 1)) {
                                        battle_b_8C2EC7AE = 1;
                                        battle_b_8C2EC790[i]->f_09C = 16;
                                        battle_b_8C2EC790[i]->sealed_ability = -1;
                                        if (battle_b_8C2EC790[i]->poison_dose < battle_b_8C2EC790[i]->hit_damage) {
                                            battle_b_8C2EC790[i]->poison_dose = battle_b_8C2EC790[i]->hit_damage;
                                        }
                                        battle_b_8C2EC790[i]->f_0C8 = 1;
                                    }
                                }
                                break;
                            case 8:
                                if (battle_b_8C2EC790[i]->index != 0 && battle_b_8C2EC790[i]->index != 3) {
                                    if (!(battle_b_8C2EC790[i]->status & 1)) {
                                        battle_b_8C2EC790[i]->f_09C = 8;
                                        battle_b_8C2EC790[i]->stun_turns = 0;
                                        battle_b_8C2EC790[i]->sealed_ability = -1;
                                    }
                                }
                                break;
                            case 4:
                                if (battle_b_8C2EC790[i]->index != 0 && battle_b_8C2EC790[i]->index != 3) {
                                    if (!(battle_b_8C2EC790[i]->status & 8) && !(battle_b_8C2EC790[i]->status & 1)
                                        && !(battle_b_8C2EC790[i]->status & 2) && !(battle_b_8C2EC790[i]->status & 16)) {
                                        battle_b_8C2EC7AE = 1;
                                        battle_b_8C2EC790[i]->f_09C = 4;
                                        battle_0387a8(battle_b_8C2EC790[i]);
                                    }
                                }
                                break;
                            default:
                                break;
                            }
                        }
                    }
                }
            } else {
                battle_b_8C2EC790[i]->hit_damage = -1;
            }
        }
    }
}
int battle_03aec2(s16 code)
{
    switch (code) {
    case 0:
        return 0;
    case 1:
        return 0x8000;
    case 2:
        return 0x200;
    case 4:
        return 4;
    case 8:
        return 2;
    case 16:
        return 8;
    case 32:
        return 0x10;
    default:
        return 0;
    }
}
void battle_03af3c(s16 who)
{
    s32 i;

    switch (who) {
    case 0:
        battle_draw_bar(battle_d_8C08AA7C[0].x, battle_d_8C08AA7C[0].y, battle_d_8C08AA7C[0].w, battle_d_8C08AA7C[0].h, battle_d_8C08AA7C[0].e,
                        battle_d_8C08A85C[0].c0, battle_d_8C08A85C[0].c1, battle_d_8C08A85C[0].c2, battle_d_8C08A85C[0].c3);
        for (i = 1; i < 3; i++) {
            battle_draw_bar(battle_d_8C08AA7C[i].x, battle_d_8C08AA7C[i].y, battle_d_8C08AA7C[i].w, battle_d_8C08AA7C[i].h, battle_d_8C08AA7C[i].e,
                            battle_d_8C08A85C[1].c0, battle_d_8C08A85C[1].c1, battle_d_8C08A85C[1].c2, battle_d_8C08A85C[1].c3);
        }
        battle_draw_bar(battle_d_8C08AA7C[30].x, battle_d_8C08AA7C[30].y, battle_d_8C08AA7C[30].w, battle_d_8C08AA7C[30].h, battle_d_8C08AA7C[30].e,
                        battle_d_8C08A85C[1].c0, battle_d_8C08A85C[1].c1, battle_d_8C08A85C[1].c2, battle_d_8C08A85C[1].c3);
        break;
    case 1:
        battle_draw_bar(battle_d_8C08AA7C[3].x, battle_d_8C08AA7C[3].y, battle_d_8C08AA7C[3].w, battle_d_8C08AA7C[3].h, battle_d_8C08AA7C[3].e,
                        battle_d_8C08A85C[0].c0, battle_d_8C08A85C[0].c1, battle_d_8C08A85C[0].c2, battle_d_8C08A85C[0].c3);
        for (i = 4; i < 7; i++) {
            battle_draw_bar(battle_d_8C08AA7C[i].x, battle_d_8C08AA7C[i].y, battle_d_8C08AA7C[i].w, battle_d_8C08AA7C[i].h, battle_d_8C08AA7C[i].e,
                            battle_d_8C08A85C[1].c0, battle_d_8C08A85C[1].c1, battle_d_8C08A85C[1].c2, battle_d_8C08A85C[1].c3);
        }
        break;
    case 2:
        battle_draw_bar(battle_d_8C08AA7C[7].x, battle_d_8C08AA7C[7].y, battle_d_8C08AA7C[7].w, battle_d_8C08AA7C[7].h, battle_d_8C08AA7C[7].e,
                        battle_d_8C08A85C[0].c0, battle_d_8C08A85C[0].c1, battle_d_8C08A85C[0].c2, battle_d_8C08A85C[0].c3);
        for (i = 8; i < 11; i++) {
            battle_draw_bar(battle_d_8C08AA7C[i].x, battle_d_8C08AA7C[i].y, battle_d_8C08AA7C[i].w, battle_d_8C08AA7C[i].h, battle_d_8C08AA7C[i].e,
                            battle_d_8C08A85C[1].c0, battle_d_8C08A85C[1].c1, battle_d_8C08A85C[1].c2, battle_d_8C08A85C[1].c3);
        }
        break;
    case 3:
        battle_draw_bar(battle_b_8C2EBA70[0].x, battle_b_8C2EBA70[0].y, battle_b_8C2EBA70[0].w, battle_b_8C2EBA70[0].h, battle_b_8C2EBA70[0].e,
                        battle_d_8C08A85C[1].c0, battle_d_8C08A85C[1].c1, battle_d_8C08A85C[1].c2, battle_d_8C08A85C[1].c3);
        battle_draw_bar(battle_b_8C2EBA70[1].x, battle_b_8C2EBA70[1].y, battle_b_8C2EBA70[1].w, battle_b_8C2EBA70[1].h, battle_b_8C2EBA70[1].e,
                        battle_d_8C08A85C[0].c0, battle_d_8C08A85C[0].c1, battle_d_8C08A85C[0].c2, battle_d_8C08A85C[0].c3);
        break;
    }
}
void battle_03b29c(s16 kind, s16 n)
{
    s32 i;
    s32 unused[4];

    switch (kind) {
    case 0:
        battle_draw_bar(battle_d_8C08AA7C[11].x, battle_d_8C08AA7C[11].y, battle_d_8C08AA7C[11].w, battle_d_8C08AA7C[11].h, battle_d_8C08AA7C[11].e,
                        battle_d_8C08A85C[0].c0, battle_d_8C08A85C[0].c1, battle_d_8C08A85C[0].c2, battle_d_8C08A85C[0].c3);
        for (i = 12; i < 18; i++) {
            battle_draw_bar(battle_d_8C08AA7C[i].x, battle_d_8C08AA7C[i].y, battle_d_8C08AA7C[i].w, battle_d_8C08AA7C[i].h, battle_d_8C08AA7C[i].e,
                            battle_d_8C08A85C[1].c0, battle_d_8C08A85C[1].c1, battle_d_8C08A85C[1].c2, battle_d_8C08A85C[1].c3);
        }
        break;
    case 1:
        battle_draw_bar(battle_d_8C08AA7C[18].x, battle_d_8C08AA7C[18].y, battle_d_8C08AA7C[18].w, battle_d_8C08AA7C[18].h, battle_d_8C08AA7C[18].e,
                        battle_d_8C08A85C[0].c0, battle_d_8C08A85C[0].c1, battle_d_8C08A85C[0].c2, battle_d_8C08A85C[0].c3);
        battle_draw_bar(battle_d_8C08AA7C[19].x, battle_d_8C08AA7C[19].y, battle_d_8C08AA7C[19].w, battle_d_8C08AA7C[19].h, battle_d_8C08AA7C[19].e,
                        battle_d_8C08A85C[1].c0, battle_d_8C08A85C[1].c1, battle_d_8C08A85C[1].c2, battle_d_8C08A85C[1].c3);
        break;
    case 2:
        battle_draw_bar(battle_d_8C08AA7C[20].x, battle_d_8C08AA7C[20].y, battle_d_8C08AA7C[20].w, battle_d_8C08AA7C[20].h, battle_d_8C08AA7C[20].e,
                        battle_d_8C08A85C[0].c0, battle_d_8C08A85C[0].c1, battle_d_8C08A85C[0].c2, battle_d_8C08A85C[0].c3);
        battle_draw_bar(battle_d_8C08AA7C[21].x, battle_d_8C08AA7C[21].y, battle_d_8C08AA7C[21].w, battle_d_8C08AA7C[21].h, battle_d_8C08AA7C[21].e,
                        battle_d_8C08A85C[1].c0, battle_d_8C08A85C[1].c1, battle_d_8C08A85C[1].c2, battle_d_8C08A85C[1].c3);
        break;
    case 3:
        battle_draw_bar(battle_d_8C08AA7C[22].x, battle_d_8C08AA7C[22].y, battle_d_8C08AA7C[22].w, battle_d_8C08AA7C[22].h, battle_d_8C08AA7C[22].e,
                        battle_d_8C08A85C[0].c0, battle_d_8C08A85C[0].c1, battle_d_8C08A85C[0].c2, battle_d_8C08A85C[0].c3);
        battle_draw_bar(battle_d_8C08AA7C[23].x, battle_d_8C08AA7C[23].y, battle_d_8C08AA7C[23].w, battle_d_8C08AA7C[23].h, battle_d_8C08AA7C[23].e,
                        battle_d_8C08A85C[1].c0, battle_d_8C08A85C[1].c1, battle_d_8C08A85C[1].c2, battle_d_8C08A85C[1].c3);
        break;
    case 4:
        battle_draw_bar(battle_d_8C08AA7C[24].x, battle_d_8C08AA7C[24].y, battle_d_8C08AA7C[24].w, battle_d_8C08AA7C[24].h, battle_d_8C08AA7C[24].e,
                        battle_d_8C08A85C[0].c0, battle_d_8C08A85C[0].c1, battle_d_8C08A85C[0].c2, battle_d_8C08A85C[0].c3);
        battle_draw_bar(battle_d_8C08AA7C[25].x, battle_d_8C08AA7C[25].y, battle_d_8C08AA7C[25].w, battle_d_8C08AA7C[25].h, battle_d_8C08AA7C[25].e,
                        battle_d_8C08A85C[2].c0, battle_d_8C08A85C[2].c1, battle_d_8C08A85C[2].c2, battle_d_8C08A85C[2].c3);
        break;
    case 5:
        battle_draw_bar(battle_d_8C08AA7C[26].x, battle_d_8C08AA7C[26].y, battle_d_8C08AA7C[26].w, battle_d_8C08AA7C[26].h, battle_d_8C08AA7C[26].e,
                        battle_d_8C08A85C[0].c0, battle_d_8C08A85C[0].c1, battle_d_8C08A85C[0].c2, battle_d_8C08A85C[0].c3);
        battle_draw_bar(battle_d_8C08AA7C[27].x, battle_d_8C08AA7C[27].y, battle_d_8C08AA7C[27].w, battle_d_8C08AA7C[27].h, battle_d_8C08AA7C[27].e,
                        battle_d_8C08A85C[2].c0, battle_d_8C08A85C[2].c1, battle_d_8C08A85C[2].c2, battle_d_8C08A85C[2].c3);
        break;
    case 6:
        battle_draw_bar(battle_d_8C08AA7C[28].x, battle_d_8C08AA7C[28].y, battle_d_8C08AA7C[28].w, battle_d_8C08AA7C[28].h, battle_d_8C08AA7C[28].e,
                        battle_d_8C08A85C[0].c0, battle_d_8C08A85C[0].c1, battle_d_8C08A85C[0].c2, battle_d_8C08A85C[0].c3);
        for (i = 0; i < n + 1; i++) {
            battle_draw_bar(battle_d_8C08AA7C[29].x, battle_d_8C08AA7C[29].y + i * 24, battle_d_8C08AA7C[29].w, battle_d_8C08AA7C[29].h, battle_d_8C08AA7C[29].e,
                            battle_d_8C08A85C[1].c0, battle_d_8C08A85C[1].c1, battle_d_8C08A85C[1].c2, battle_d_8C08A85C[1].c3);
        }
        break;
    }
}
s16 battle_03b6f4(s16 x, s16 y, s16 w, s16 h, s16 z, char *s)
{
    Rect r;
    s16 cx;
    char buf[66];

    r.x0 = x;
    r.y0 = y;
    r.x1 = x + w;
    r.y1 = y + h;
    draw_rect_4color(&r, z, 0x90404040, 0x90404040, 0x90404040, 0x90404040);
    draw_window_frame_inset(&r, 1, z + 1, -1);
    memset(buf, 0, 64);
    strcpy(buf, s);
    cx = text_center_x(buf, 0, w, 24);
    print_text(s, x + cx, y + 4, 1);
    return x + cx;
}
s16 battle_03b7f8(s16 x, s16 y, s16 w, s16 h, s16 z, char *s, char *prefix)
{
    Rect r;
    char buf[64];
    s16 cx;

    r.x0 = x;
    r.y0 = y;
    r.x1 = x + w;
    r.y1 = y + h;
    draw_rect_4color(&r, z, 0x90404040, 0x90404040, 0x90404040, 0x90404040);
    draw_window_frame_inset(&r, 1, z + 1, -1);
    memset(buf, 0, 64);
    strcpy(buf, prefix);
    strcat(buf, s);
    cx = text_center_x(buf, 0, w, 24);
    print_text_c(prefix, x + cx, y + 4, 1, D_8C08AC38[0]);
    print_text(s, x + cx + 24, y + 4, 1);
    return x + cx;
}
/* NEAR 15: print_text_c x argument -- ROM evaluates (x + cx) before n * 24, ours n * 24 first; tried 24 * n, casts, parens */
s16 battle_03b93c(s16 x, s16 y, s16 w, s16 h, s16 z, char *s, char *suffix)
{
    Rect r;
    char buf[64];
    s16 cx;
    s32 n;

    r.x0 = x;
    r.y0 = y;
    r.x1 = x + w;
    r.y1 = y + h;
    draw_rect_4color(&r, z, 0x90404040, 0x90404040, 0x90404040, 0x90404040);
    draw_window_frame_inset(&r, 1, z + 1, -1);
    memset(buf, 0, 64);
    strcpy(buf, s);
    strcat(buf, suffix);
    cx = text_center_x(buf, 0, w, 24);
    n = battle_032700(s, 2);
    print_text(s, x + cx, y + 4, 1);
    print_text_c(suffix, x + cx + n * 24, y + 4, 1, D_8C08AC38[1]);
    return x + cx;
}
u32 battle_03baa0(s16 id)
{
    u32 col;
    s16 cat;

    cat = g_abidata[id].category;
    col = D_8C08AC40[cat].r << 16 | D_8C08AC40[cat].g << 8 | D_8C08AC40[cat].b | 0xFF000000;
    return col;
}
void battle_03bb14(s16 x, s16 y, s16 who)
{
    char name[10];
    char lv[8];

    if (g_battle_units[0].f_11E) {
        memset(name, 0, 10);
        memset(lv, 0, 6);
        strcpy(name, D_8C078FA4);
        battle_03bf78(name, x, y, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0);
        battle_037742(g_battle_units[who].element, lv);
        print_text(lv, x + 48, y, 1);
    }
}
void battle_03bbd0(BattleUnit *t, int category, int kind)
{
    if (t->f_162) {
        switch (category) {
        case 0:
            t->hit_damage /= 10;
            if (t->hit_damage < 1) {
                t->hit_damage = 1;
            }
            break;
        case 1:
            if (kind == 10) {
                t->heal_amount /= 10;
                if (t->heal_amount < 1) {
                    t->heal_amount = 1;
                }
            } else if (kind == 12) {
                t->heal_amount = 0;
            } else if (kind == 15) {
                t->heal_amount = 0;
            }
            break;
        case 2:
            if (kind == 13) {
                t->heal_amount = 0;
            } else if (kind == 35) {
                if (t->delta_atk != 0) {
                    t->delta_atk /= 10;
                    t->delta_def /= 10;
                    t->delta_spd /= 10;
                }
            } else if (kind == 30) {
                if (t->delta_atk != 0) {
                    t->delta_atk /= 10;
                }
            } else if (kind == 31) {
                if (t->delta_def != 0) {
                    t->delta_def /= 10;
                }
            } else if (kind == 32) {
                if (t->delta_spd != 0) {
                    t->delta_spd /= 10;
                }
            } else if (kind == 33) {
                if (t->delta_052 != 0) {
                    t->delta_052 /= 10;
                }
            } else if (kind == 34) {
                if (t->delta_054 != 0) {
                    t->delta_054 /= 10;
                }
            } else if (kind == 45) {
                if (t->delta_atk != 0) {
                    t->delta_atk /= 10;
                    t->delta_def /= 10;
                    t->delta_spd /= 10;
                }
            } else if (kind == 40) {
                if (t->delta_atk != 0) {
                    t->delta_atk /= 10;
                }
            } else if (kind == 41) {
                if (t->delta_def != 0) {
                    t->delta_def /= 10;
                }
            } else if (kind == 42) {
                if (t->delta_spd != 0) {
                    t->delta_spd /= 10;
                }
            } else if (kind == 43) {
                if (t->delta_052 != 0) {
                    t->delta_052 /= 10;
                }
            } else if (kind == 44) {
                if (t->delta_054 != 0) {
                    t->delta_054 /= 10;
                }
            } else if (kind == 24) {
                t->pending_hit = -1;
                t->hit_damage = -1;
            }
            break;
        }
    }
}
s16 battle_03bed8(s16 id)
{
    return battle_b_8C6F488C[id].f_12;
}
s16 battle_03bf00(s16 id)
{
    return battle_b_8C6F488C[id].f_14;
}
s16 battle_03bf24(s16 id)
{
    return battle_b_8C6F488C[id].f_16;
}
s16 battle_03bf4e(s16 id)
{
    return battle_b_8C6F488C[id].delay;
}
void battle_03bf78(char *s, f32 x, f32 y, f32 sc, f32 r, f32 g, f32 b, f32 a, s16 shadow)
{
    if (shadow) {
        draw_color_quad_f(s, x + 2.0f, y + 2.0f, sc, 0.0f, 0.0f, 0.0f, a);
    }
    draw_color_quad_f(s, x, y, sc, r, g, b, a);
}
s16 battle_03c00c(BattleUnit *u, s16 which)
{
    f32 mul;
    s16 v;

    v = 0;
    if (which == 0) {
        switch (u->element) {
        case 12:
            mul = 0.25f;
            break;
        case 13:
            mul = 0.25f;
            break;
        case 14:
            mul = 0.25f;
            break;
        case 15:
            mul = 0.25f;
            break;
        }
        v = u->hp_max * mul;
    } else {
        switch (u->element) {
        case 12:
            mul = 0.25f;
            break;
        case 13:
            mul = 0.25f;
            break;
        case 14:
            mul = 0.25f;
            break;
        case 15:
            mul = 0.25f;
            break;
        }
        v = u->mp_max * mul;
    }
    return v;
}
u8 battle_03c0fe(s16 who, s16 id)
{
    u8 grp;

    grp = 0;
    if (who == 0) {
        grp = battle_b_8C6F4888[id].grp;
    } else {
        grp = g_abidata[id].grp;
    }
    return grp;
}
s16 battle_03c15a(s16 a, s16 b)
{
    return D_8C08AC4A[a][b];
}
s32 battle_rand_percent(s32 lo, s32 hi)
{
    return rand() % (hi - lo) + lo;
}
s16 battle_03c1bc(void)
{
    BattleUnit *p;
    s32 i;
    s32 k;
    s16 list[8];
    s16 n;
    s16 r;

    n = 0;
    memset(list, -1, 14);
    for (i = 0; i < 6; i++) {
        p = &g_battle_units[i];
        if (!(p->status & 1) && p->f_0BA == 1) {
            list[n++] = p->index;
        }
    }
    k = battle_rand_percent(0, n);
    r = list[k];
    if (r < 0 || r >= 6) {
        k = battle_rand_percent(0, 2);
        if (k) {
            r = 0;
        } else {
            r = 3;
        }
    }
    return r;
}
void battle_03c292(int cls, BattleUnit *u)
{
    u->tint[0] = D_8C08AC7C[cls].x;
    u->tint[1] = D_8C08AC7C[cls].y;
    u->tint[2] = D_8C08AC7C[cls].z;
}
void battle_03c2ec(int cls, BattleUnit *u)
{
    u->tint_class = cls;
}
void battle_03c302(int cls, BattleUnit *u)
{
    u->tint[0] = D_8C08ACDC[cls].x;
    u->tint[1] = D_8C08ACDC[cls].y;
    u->tint[2] = D_8C08ACDC[cls].z;
}
void battle_03c35c(int cls, BattleUnit *u)
{
    u->tint_class = cls;
}
int battle_03c370(int elem)
{
    int cls;

    if (elem >= 12 && elem <= 15) {
        cls = elem - 12;
    } else {
        cls = 4;
    }
    return cls;
}
int battle_03c3a2(void)
{
    if (B_8C2EC7F2) {
        return 1;
    }
    if (B_8C2EC7F4) {
        return 1;
    }
    if (B_8C2EC7F6) {
        return 1;
    }
    if (B_8C2EC7F8) {
        return 1;
    }
    return 0;
}
void battle_03c3f4(int k)
{
    switch (k) {
    case 0:
        B_8C2EC7F2 = 1;
        break;
    case 1:
        B_8C2EC7F4 = 1;
        break;
    case 2:
        B_8C2EC7F6 = 1;
        break;
    case 3:
        B_8C2EC7F8 = 1;
        break;
    default:
        break;
    }
}
void battle_03c452(void)
{
    B_8C2EC7F2 = 0;
    B_8C2EC7F4 = 0;
    B_8C2EC7F6 = 0;
    B_8C2EC7F8 = 0;
}
