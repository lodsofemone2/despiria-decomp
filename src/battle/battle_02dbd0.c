/* battle_02dbd0.c -- translation unit battle_02dbd0 (battle), 0x8C02DBD0-0x8C02E3B4, 5 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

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
