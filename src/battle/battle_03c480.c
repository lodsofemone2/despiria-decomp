/* battle_03c480.c -- translation unit battle_03c480 (battle), 0x8C03C480-0x8C045F20, 57 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */
/* link: battle_03f790 */

#include "types.h"
#include "task.h"
#include "pad.h"
#include "gamedata.h"

/* BattleUnit (0x194), include/battle.h with the Mind roster at 0xA4 as an array (proposal) */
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
    /* 0x04A */ s16 stat_delta[3];               /* (a) asm 2 */
    /* 0x050 */ s16 crit_rate;                   /* (a) no asm access seen */
    /* 0x052 */ u8 unk_052[4];                   /* (-) */
    /* 0x056 */ s16 action_id;                   /* (a) asm 2 */
    /* 0x058 */ f32 hit_timer;                   /* (a) asm 4 */
    /* 0x05C */ f32 hit_step;                    /* (a) asm 4 */
    /* 0x060 */ f32 action_timer;                /* (a) asm 4 */
    /* 0x064 */ f32 action_step;                 /* (a) asm 4 */
    /* 0x068 */ s16 f_068;                       /* (b) ld 16, st 2 */
    /* 0x06A */ u8 unk_06A[2];                   /* (-) */
    /* 0x06C */ s32 f_06C;                       /* (b) ld 3, st 4 */
    /* 0x070 */ s32 f_070;                       /* (b) ld 4, st 5 */
    /* 0x074 */ u8 unk_074[17];                  /* (-) */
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
    /* 0x0A0 */ s16 active[2];                   /* party unit: the two Minds in the field */
    /* 0x0A4 */ s16 roster[6];                   /* party unit: Mind roster (array member: no exts.w) */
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
    /* 0x0CE */ s16 action_param[4];             /* (a) asm 2 */
    /* 0x0D6 */ u8 unk_0D6[2];                   /* (-) */
    /* 0x0D8 */ s32 exp;                         /* (a) asm 4 */
    /* 0x0DC */ s32 money;                       /* (a) asm 4 */
    /* 0x0E0 */ s32 f_0E0;                       /* (b) ld 3, st 4 */
    /* 0x0E4 */ u8 unk_0E4[2];                   /* (-) */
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

/* 8C2EDFB0: the player status block (as include/gvars.h on main) */
typedef struct BtlPlayerData {
    s32 flags;
    s16 lv;
    s16 hp;
    s16 f_08, f_0A, f_0C;
    s16 exp;
    s32 f_10, f_14;
    s32 money;
    s16 equip[4];
    u8  discovered[9];
    u8  unk_02D[1];
    u16 mem_size;
    s16 roster[6];               /* 0x30 g_memory_roster */
    s16 field_minds[2];          /* 0x3C */
    u8  unk_040[0x96];
    MindRecord minds[66];        /* 0xD6 g_minds */
} BtlPlayerData;
extern BtlPlayerData menu_b_8C2EDFB0;

/* HUD panel (12 bytes): position, size, depth; the tables at 8C08AD64.. and 8C08ADDC */
typedef struct BtlPanel {
    s16 x, y, w, h;
    s16 z;
    s16 pad;
} BtlPanel;

/* Mind definition record (80 bytes), *util_b_8C6F4884 */
typedef struct BtlMindDef {
    s16 id;
    u16 name[17];                /* 0x02 */
    s16 abilities[5];            /* 0x24 */
    u8  unk_2e[0x1A];
    s16 kind;                    /* 0x48 */
    u8  unk_4a[6];
} BtlMindDef;

/* ability record (88 bytes), *g_abidata */
typedef struct BtlAbiData {
    s16 id;
    u8  unk_02[0x12];
    s16 f_14;                    /* 0x14 */
    s16 f_16;                    /* 0x16 */
    unsigned short desc[0x11];   /* 0x18: description text */
    s16 f_3A;                    /* 0x3A */
    u8  unk_3C[2];
    s16 f_3E;                    /* 0x3E: MP cost */
    u8  unk_40[0x14];
    s16 f_54;                    /* 0x54: kind */
    u8  unk_56[2];
} BtlAbiData;

/* item record (80 bytes), *g_itemdata */
typedef struct BtlItemData {
    s16 id;
    unsigned short name[0x1F];   /* 0x02 */
    s16 ability;                 /* 0x40: ability used by the item */
    u8  unk_42[0x0E];
} BtlItemData;


extern BattleUnit g_battle_units[6];
extern BattleUnit g_battle_reserve_party[6];
extern BattleUnit B_8C2EC1A8[];
extern BattleUnit g_battle_reserve_enemy[6];

/* effect object hung on Task.obj (alpha at 0x4C) */
typedef struct BtlFx {
    u8  unk_00[0x4C];
    f32 alpha;                   /* 0x4C */
    u8  unk_50[0x0C];
    s32 visible;                 /* 0x5C */
    u8  unk_60[0x24];
    f32 frame;                   /* 0x84 */
} BtlFx;

/* key-frame sprite task (battle_045d78) */
typedef struct BtlKey {
    s32 time;                    /* 0x00 */
    f32 alpha;                   /* 0x04 */
    s16 x, y;                    /* 0x08 */
    f32 sx, sy;                  /* 0x0C */
    s32 rot;                     /* 0x14 */
} BtlKey;
typedef struct BtlKeyWork {
    s32 idx;                     /* 0x00 */
    s16 tick;                    /* 0x04 */
    u8  unk_06[2];
    BtlKey keys[4];              /* 0x08 */
} BtlKeyWork;
typedef struct BtlKeyObj {
    u8  unk_00[0x70];
    f32 alpha2;                  /* 0x70 */
    u8  unk_74[0x0C];
    s16 delay;                   /* 0x80 */
} BtlKeyObj;

/* battle HUD task work (escape/victory teardown) */
typedef struct BtlEscWork {
    u8    unk_00[0x0C];
    Task *panel;                 /* 0x0C */
    Task *gauge[2];              /* 0x10 */
    u8    unk_18[4];
    Task *f_1C;                  /* 0x1C */
    Task *f_20[2];               /* 0x20 */
} BtlEscWork;          /* g_battle_units[3]: first enemy */
extern BtlMindDef *util_b_8C6F4884;
extern BtlAbiData *g_abidata;
extern BtlItemData *g_itemdata;

extern BtlPanel battle_d_8C08AD64[];     /* target cursor box */
extern BtlPanel battle_d_8C08AD70[];     /* Mind list */
extern BtlPanel battle_d_8C08AD7C[];     /* Mind info */
extern BtlPanel D_8C08ADDC[];            /* party slot positions */
extern BtlPanel battle_d_8C08AD88[];     /* Mind list (select) */
extern BtlPanel battle_d_8C08ADC4[];     /* ability description */
extern BtlPanel battle_d_8C08ADA0[];     /* item list */
extern BtlPanel battle_d_8C08ADAC[];     /* item description */
extern BtlPanel D_8C08AE98[];            /* scroll arrow up */
extern BtlPanel D_8C08AEA4[];            /* scroll arrow down */
extern BtlPanel D_8C08AEB0[];            /* category arrow left */
extern BtlPanel D_8C08AEBC[];            /* category arrow right */
extern BtlPanel D_8C08AE3C[];
extern BtlPanel D_8C08AE00[];            /* ability colour bars, 5 rows */
extern BtlPanel battle_d_8C08ADD0[];     /* ability cursor */

/* cursor bar colours: 16 separate u8 globals (a, r, g, b per corner); each byte has its own pool
 * word and the ROM's register order needs scalars here, not a u8[16] table (NEAR 529 -> 66) */
extern u8 battle_d_8C08AD3C, battle_d_8C08AD3D, battle_d_8C08AD3E, battle_d_8C08AD3F;
extern u8 battle_d_8C08AD40, battle_d_8C08AD41, battle_d_8C08AD42, battle_d_8C08AD43;
extern u8 battle_d_8C08AD44, battle_d_8C08AD45, battle_d_8C08AD46, battle_d_8C08AD47;
extern u8 battle_d_8C08AD48, battle_d_8C08AD49, battle_d_8C08AD4A, battle_d_8C08AD4B;
#define ARGB(n) ARGB_##n
#define ARGB_0 (battle_d_8C08AD3C << 24 | battle_d_8C08AD3D << 16 | battle_d_8C08AD3E << 8 | battle_d_8C08AD3F)
#define ARGB_1 (battle_d_8C08AD40 << 24 | battle_d_8C08AD41 << 16 | battle_d_8C08AD42 << 8 | battle_d_8C08AD43)
#define ARGB_2 (battle_d_8C08AD44 << 24 | battle_d_8C08AD45 << 16 | battle_d_8C08AD46 << 8 | battle_d_8C08AD47)
#define ARGB_3 (battle_d_8C08AD48 << 24 | battle_d_8C08AD49 << 16 | battle_d_8C08AD4A << 8 | battle_d_8C08AD4B)
extern u32 D_8C08AE78[];                 /* colour per element */
extern u32 D_8C08AE88[];
extern char *D_8C08AFD0[];
extern char *D_8C08AFD4;
extern char *D_8C08AFD8;
extern char D_8C07913C[];                /* SJIS "-EMPTY-" */
extern char D_8C07914C[];                /* "%s" */
extern char D_8C079150[];                /* "%3d/%3d" */
extern char D_8C079158[];                /* "%s--" (SJIS) */
extern char D_8C08AEC8[];                /* SJIS "Choose a Mind or Space" */
extern char D_8C08AF21[];
extern char D_8C08AF5A[];

extern s16 battle_b_8C2EC7AE;
extern s16 B_8C2EC7AC;
extern s16 battle_b_8C2EB9B0[];
extern s16 battle_b_8C2EB9C0;
extern s16 battle_b_8C2EB9BC;
/* 8C2EB9E0: battle id, a battle-globals member (address re-fetched at each access) */
typedef struct BtlGlobB9E0 {
    s32 id;
} BtlGlobB9E0;
extern BtlGlobB9E0 battle_b_8C2EB9E0;
extern s16 battle_b_8C2EDB4E;            /* enemy party id */
extern s32 B_8C2EDB54;                   /* money reward */
extern f32 B_8C2EDB74;                   /* victory fade */
extern s16 battle_b_8C2EDDD6;            /* dropped item */
extern char battle_b_8C2EDDDE[20];       /* dropped item name */
extern s16 B_8C2EDDD8[3];                /* reward Minds */
extern char battle_b_8C2EDDF3[64];
extern char battle_b_8C2EDE33[64];
extern char battle_b_8C2EDE73[64];
extern s8 B_8C2EDEBF[3];
extern s8 battle_b_8C2EDDF2;
extern s16 battle_b_8C2EDDDA;
extern s16 battle_b_8C2EDDDC;
extern s16 battle_b_8C2EDEC2;
extern s16 B_8C2EDEC4;
extern s16 battle_b_8C2EDEC6;
extern s16 B_8C2EDEC8;
extern s16 battle_b_8C2EDECA;
extern s16 B_8C2EDECC;
extern f32 battle_b_8C2EDED0;
extern s16 battle_b_8C2EDED4;
extern s16 B_8C2EDED6;
extern s16 battle_b_8C2EDED8;
extern s16 B_8C2EDEDA;
extern s16 battle_b_8C2EDEDC;
extern s16 B_8C2EDEDE;
extern f32 battle_b_8C2EDEE0;
extern char B_8C2EDEB3[4];
extern char B_8C2EDEB7[8];
extern s32 battle_b_8C2EDB50;            /* exp reward */
extern s32 B_8C2EDB80;                   /* level-up done flag */

/* game-over screen state (8C2EDEE4..) */
typedef struct BtlRect {
    s32 x0, y0, x1, y1;
} BtlRect;
extern s32 B_8C2EDEE4;
extern s16 battle_b_8C2EDEE8;
extern s16 B_8C2EDEEA;
extern char B_8C2EDEEC[30];
extern char B_8C2EDF0A[30];
extern BtlRect B_8C2EDF28;
extern u32 B_8C2EDF38;                   /* fade colour */
extern f32 battle_b_8C2EDF3C;
extern s32 battle_b_8C2EDF40;            /* bgm volume */
extern s32 B_8C2EC730;
extern s32 B_8C2EC734;
extern char D_8C08AFB0[];                /* SJIS "GAME OVER" */
extern s16 B_8C2EDB64;
extern s16 B_8C2EDB66;

/* "GAME OVER" letter task work (44 bytes) */
typedef struct BtlLetter {
    s16 *state;                  /* 0x00: &B_8C2EDB64 */
    s32  spr;                    /* 0x04 */
    s32  delay;                  /* 0x08 */
    s32  delay0;                 /* 0x0C */
    f32  x, y;                   /* 0x10 */
    u8   unk_18[8];
    f32  alpha;                  /* 0x20 */
    f32  sx, sy;                 /* 0x24 */
} BtlLetter;
extern s32 g_soft_reset;
extern s32 B_8C2EDB60;
extern s8 B_8C2EDB9E;
extern s8 B_8C2EDB9F;
extern s16 g_battle_targets[];             /* target list, -1 terminated */
extern s16 B_8C2EC84C;
extern char D_8C0791A8[];
extern char D_8C0791B8[];
extern s8 B_8C2EDF44;
extern s8 B_8C2EDF45;
extern s8 B_8C2EDF46[3];
extern char B_8C2EDF49[12];
extern s8 D_8C08B03C[][12];               /* reward slot tables */
extern char *battle_d_8C08AFFC[];          /* command names */

/* fade work of the battle task */
typedef struct BtlFade {
    f32   level;                 /* 0x00 */
    f32   step;                  /* 0x04 */
    Task *task;                  /* 0x08 */
} BtlFade;
extern char *D_8C08AFF0[];

/* enemy party record (92 bytes), *battle_b_8C6F4880 */
typedef struct BtlParty {
    u8  unk_00[0x4A];
    s16 drops[3];                /* 0x4A */
    u8  unk_50[6];
    s8  f_56;                    /* 0x56 */
    s8  f_57;                    /* 0x57: reward kind (7 = none) */
    u8  unk_58[4];
} BtlParty;
extern BtlParty *battle_b_8C6F4880;
/* 8C2EBA54: a battle-globals member (the ROM re-fetches its address at every access) */
typedef struct BtlGlobA54 {
    Task *fx;                    /* 8C2EBA54 */
} BtlGlobA54;
extern BtlGlobA54 battle_b_8C2EBA54;
extern s8 B_8C2EBA5C;
extern s16 battle_b_8C2EBA50;
extern s8 battle_b_8C2EBA5C[];
extern s16 battle_b_8C2EC664;
/* item category tabs (10 bytes): SJIS name, label colour */
typedef struct BtlItemTab {
    char name[6];
    u8 r, g, b;
    u8 pad;
} BtlItemTab;
extern BtlItemTab D_8C08AFDC[];
extern s16 D_8C08B036[];                 /* item kind per tab */
extern char D_8C08B024[];                /* SJIS "NO ITEM" */

/* 8C555CE8: frame counter, flash colour and alpha (members) */
typedef struct BtlFrame {
    u32 count;
    u32 flash_color;
    f32 flash_alpha;
} BtlFrame;
extern BtlFrame menu_b_8C555CE8;

/* g_battle_work: sort list of (id, key) pairs */
typedef struct BtlEntry {
    s32 id;
    f32 key;
} BtlEntry;
extern BtlEntry *g_battle_work;
extern s8 B_8C2EDB5A;
extern s8 B_8C2EDD55;
extern s8 B_8C2EDD57;
extern s8 B_8C2EDD63;
extern s16 battle_b_8C2EDB68[];             /* ability usable flags */
extern s8 battle_b_8C2EDD70;
extern s8 B_8C2EDD71;
extern s8 B_8C2EDD72;
extern s8 battle_b_8C2EDD88;
extern s8 battle_b_8C2EDD89;
extern s8 B_8C2EDD8A;
extern s8 battle_b_8C2EDD8B;
extern char B_8C2EDD8C[64];              /* target prompt text */
extern s16 battle_b_8C2EDDCC;
extern s16 B_8C2EDDCE;
extern s16 battle_b_8C2EDDD0;
extern s16 B_8C2EDDD2;
extern s16 B_8C2EDDD4;
extern char D_8C08AF30[];
extern char D_8C079164[];
extern char D_8C079178[];                /* SJIS target scope names */
extern char D_8C079184[];
extern char D_8C079190[];
extern char D_8C07919C[];
extern s8 battle_b_8C2EDB5B;
extern char D_8C08AF04[];
extern char D_8C079160[];
extern char *D_8C08B014[];               /* "Run" / "Back" / help texts */
extern s16 B_8C2EDD74;
extern s16 B_8C2EDD76;
extern f32 B_8C2EDD80;
extern f32 B_8C2EDD84;
extern s32 battle_b_8C2EDD64;            /* escape chance */
extern s8 B_8C2EDD68;                    /* escape roll */
extern s8 battle_b_8C2EDD69;
extern s32 battle_b_8C2EDD6C;
extern s32 B_8C2EBA30;
extern s8 D_8C08A85B[];
extern char *D_8C08AF9C[];               /* escape messages */
extern s8 battle_b_8C2EDD60;             /* Mind cursor */
extern s8 battle_b_8C2EDD61;
extern s8 battle_b_8C2EDD62;
extern s8 B_8C2EDB78;
extern char D_8C08AF6F[];
extern char D_8C08AF85[];
extern s32 battle_b_8C2EDD58;
extern s32 B_8C2EDD5C;
extern char D_8C08AEED[];                /* SJIS "Choose a Mind" */
extern s8 battle_b_8C2EDD56;
extern s16 battle_b_8C2EDB58;
extern Task *battle_b_8C2EBCE4;
extern s32 B_8C2EDBB4;
extern s32 battle_b_8C2EDBB8;
extern s32 battle_b_8C2EDD50;
extern s8 battle_b_8C2EDD54;
extern s16 battle_b_8C2EDB86;
extern s8 battle_b_8C2EDB88;
extern s8 battle_b_8C2EDB89;
extern s8 battle_b_8C2EDB8A;
extern s16 battle_b_8C2EBA60;
extern s16 battle_b_8C2EBA62;
extern Vec3f g_battle_pos_rows[];            /* party Mind count */
extern s16 battle_b_8C2EDB72;
extern s16 battle_b_8C2EDB84;
extern s8 battle_b_8C2EDB8B;
extern s8 battle_b_8C2EDB9C;
extern s8 battle_b_8C2EDB9D;
extern s8 battle_b_8C2EDBA0;
extern s8 B_8C2EDBA1;
extern s8 B_8C2EDBA2;
extern s32 battle_b_8C2EDBA4;
extern s32 B_8C2EDBA8;
extern s8 battle_b_8C2EDBAC;             /* cursor */
extern s8 battle_b_8C2EDBAD;
extern s8 battle_b_8C2EDBAE;
extern s8 battle_b_8C2EDBAF;
extern s8 battle_b_8C2EDBB0;
extern s8 battle_b_8C2EDBB1;
extern s8 battle_b_8C2EDBB2;

void *memset(void *p, int c, unsigned long n);
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
int sprintf(char *buf, const char *fmt, ...);
int se_play(int id);
void print_text(char *text, int x, int y, int flags);
void print_text_small(unsigned short *s, int x, int y, int a, unsigned int color);
void draw_color_quad_f(char *s, float x, float y, float z, float r, float g, float b, float a);
void battle_draw_bar(s32 x, s32 y, s32 w, s32 h, s16 z, s32 c0, s32 c1, s32 c2, s32 c3);
u32 battle_03baa0(s32 ability);
void battle_037742(s32 kind, char *out);
void battle_03b29c(s32 a, s32 b);
s32 party_get_member(BtlEntry *list, s32 kind);
void util_073b74(s32 first, s32 n, BtlEntry *list);
s16 battle_044a8c(s16 item);
s32 util_0742c8(s32 ability);
s32 battle_target_scope_text(s16 scope, char *buf);
s32 print_text_small_wrapped(unsigned short *s, s32 x, s32 y, s32 a, s32 color, s32 lines);
void print_number(int code, int x, int y, int digits, int color);
float njCos(int a);
void sprite_create_c(int spr, float x, float y, float z);
int gd_item_get(int id);
void battle_0329aa(s32 n, char *out);
void battle_status_tick_c(BattleUnit *u);
void battle_status_tick_b(BattleUnit *u);
void battle_status_update(BattleUnit *u, s32 mode);
void battle_033630(void);
void battle_03c452(void);
s32 anim_frame_count(s32 anim, s32 n);
s32 sprite_create_scaled(s32 id, s32 frame, f32 x, f32 y, f32 z, f32 sx, f32 sy);
s32 battle_02e41c(s32 a, s32 b);
s32 battle_02f122(s32 a, s32 b);
s16 text_center_x(char *s, s32 a, s32 w, s32 size);
void battle_0419b2(Task *t);
void battle_st_end(Task *t);
void battle_st_rewards(Task *t);
void battle_st_rewards_show(Task *t);
void battle_st_rewards_items(Task *t);
void battle_044d0c(s16 kind);
void *memcpy(void *d, const void *s, unsigned long n);
s16 battle_03b6f4(s32 x, s32 y, s32 w, s32 h, s32 z, char *s);
void battle_03b7f8(s32 x, s32 y, s32 w, s32 h, s32 z, char *s, char *unit);
void battle_03b93c(s32 x, s32 y, s32 w, s32 h, s32 z, char *s, char *unit);
void battle_st_exp(Task *t);
void battle_st_exp_wait(Task *t);
void battle_st_fadeout(Task *t);
void battle_gameover_draw(Task *t);
void battle_gameover_fadeout(Task *t);
s32 battle_0451de(s32 spr, s32 frame, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 rot, f32 alpha);
Task *battle_0438b0(s32 x, s32 y, s32 spr, s32 delay);
void battle_0436e8(Task *t);
void battle_0437c0(Task *t);
Task *task_create(int prio, int work_size, TaskFunc update, int d, int layer, int f, int g, int h);
void bgm_volume_fade(int a, int b, int c);
void bgm_stop(int a);
void sound_06f1fc(int a, int b);
void tex_slot_free(int slot);
int tex_slot_load_afs(int a, int b, int c);
void sprite_anims_bind_b(int n);
void draw_rect_4color(BtlRect *rect, float z, u32 c0, u32 c1, u32 c2, u32 c3);
int file_load_done(int handle);
void battle_02e388(Task *t);
void gd_exp_add(int n);
Task *levelup_create(s32 *done);
int menu_0591bc(int id);
s16 battle_044df4(s16 party, s8 lv, s16 a, s8 *kind);
void gd_money_add(int n);
void gd_item_add(int id, int n);
s32 file_065d5c(void);
void task_kill(Task *t);
void gamedata_04b61a(s32 hp, u32 status, s32 exp);
void battle_044404(BattleUnit *a, BattleUnit *b, s16 slot, s16 reserve);
void gamedata_04c710(s32 id, s32 hp, s32 mp);
void gamedata_04c6ca(s32 id, u32 status);
u32 battle_044560(BattleUnit *u);
s32 battle_rand_percent(s32 lo, s32 hi);
s16 battle_party_slot_unit(s16 slot);
s32 sprite_create(s32 id, s32 frame, f32 x, f32 y, f32 z);

s32 battle_03ca76(void);
s32 battle_03ce58(void);
s32 battle_menu_prompt_mind_space(void);
s32 battle_menu_mind_or_space(void);
s32 battle_03dc10(s8 sel);
s32 battle_03e066(void);
s32 battle_menu_recover(void);
s16 battle_044138(s16 kind, s16 idx, s16 type);
s32 battle_menu_prompt_mind(void);
s32 battle_menu_select_mind(void);
s32 battle_03f790(s8 sel);
unsigned short *util_0742a2(s32 ability);
void battle_043e40(s16 side);
void battle_043e98(s16 slot, s16 side);
s16 battle_0440a8(s16 id, s16 mode);
s16 battle_03c00c(BattleUnit *u, s32 kind);
f32 battle_03a340(s16 n, s16 max, s32 width);
s32 battle_044058(BattleUnit *u, s8 sel);
void battle_044614(s16 x, s16 y, s16 w, s16 h, s16 sel);
s32 battle_faint_check(BattleUnit *u);
void battle_045928(BattleUnit *u);
void battle_0453d8(BattleUnit *u);
void battle_04570c(BattleUnit *u, s16 idx);
s16 battle_03c1bc(void);
s16 battle_0402d6(s16 idx);
s32 battle_menu_abilities(s32 idx, s8 sel);
s32 battle_045b1e(void);
s32 battle_045bd6(void);
s32 battle_045c5a(void);
s32 battle_045ce2(void);
s32 battle_menu_item_target(s32 idx, s8 cur, s8 sel, s8 confirm);
s16 battle_0325b2(s32 idx);
s16 battle_0442d8(s16 kind, s16 idx);
s32 battle_02eb2a(s32 a, s32 b);
s32 battle_02f8b0(s32 a, s32 b);
void battle_032ae0(s32 kind, char *out);
void battle_03bf78(char *s, float x, float y, float z, float c0, float c1, float c2, float c3, int flag);
unsigned short *util_07427a(s32 ability);

/* The 12-flag "battle idle" chain: which flags are array elements and which scalars, and which
 * tests are written `!x` instead of `x == 0` (the last test of chain 1; the first and the
 * B9C0 test of chain 2, and B_8C2EBA50 as a plain truth test there) decide the register
 * rotation of both chains and of the C664++ after chain 1. Prefix with the real predecessor
 * battle_03c452: worse, so the TU head stands. */
s32 battle_03c480(void)
{
    s32 i;
    s32 unused_0c;
    s32 unused_08;
    s32 found;
    BattleUnit *u;

    found = 0;
    u = g_battle_units;
    for (i = 0; i < 6; i++) {
        if (g_battle_units[i].state != 4 && g_battle_units[i].f_0BA != 1) continue;
        if (g_battle_units[i].state == 25) { found = 1; break; }
        if (g_battle_units[i].state == 4) { found = 1; break; }
        if (g_battle_units[i].state == 23) { found = 1; break; }
        if (g_battle_units[i].state == 26) { found = 1; break; }
        if (g_battle_units[i].state == 19) { found = 1; break; }
        if (g_battle_units[i].pending_hit != 0) { found = 1; break; }
        if (g_battle_units[i].rage != 0) { found = 1; break; }
        if (g_battle_units[i].power_down != 0) { found = 1; break; }
        if (g_battle_units[i].f_16E != 0) { found = 1; break; }
    }
    if (found) return 0;
    if (u->phase == 2) return 0;
    for (i = 1; i < 3; i++) {
        if (g_battle_units[i].state == 21 || g_battle_units[i].state == 19) return 0;
    }
    for (i = 4; i < 6; i++) {
        if (g_battle_units[i].state == 21 || g_battle_units[i].state == 19) return 0;
    }
    battle_status_tick_c(u);
    if (u->status & 1) {
        if (battle_b_8C2EC7AE == 0
            && battle_b_8C2EB9B0[0] == 0
            && battle_b_8C2EB9B0[1] == 0
            && battle_b_8C2EB9B0[2] == 0
            && battle_b_8C2EB9B0[3] == 0
            && battle_b_8C2EB9B0[4] == 0
            && battle_b_8C2EBA50 != 0
            && battle_b_8C2EB9B0[7] == 0
            && battle_b_8C2EB9C0 == 0
            && B_8C2EBA5C == 0
            && battle_b_8C2EBA5C[1] == 0
            && !battle_b_8C2EBA5C[2]) {
            battle_b_8C2EC664++;
            u->f_0CA = 0;
            battle_b_8C2EDB8B = 0;
            battle_033630();
            u->f_030 = 0;
            return 1;
        }
        return 0;
    }
    for (i = 4; i < 6; i++) {
        if (g_battle_units[i].state == 4) return 0;
    }
    if (u->phase == 3 || u->state == 27) {
        u->f_000 = 0;
        if (!battle_b_8C2EC7AE
            && battle_b_8C2EB9B0[0] == 0
            && battle_b_8C2EB9B0[1] == 0
            && battle_b_8C2EB9B0[2] == 0
            && battle_b_8C2EB9B0[3] == 0
            && battle_b_8C2EB9B0[4] == 0
            && battle_b_8C2EBA50
            && battle_b_8C2EB9B0[7] == 0
            && !battle_b_8C2EB9C0
            && B_8C2EBA5C == 0
            && battle_b_8C2EBA5C[1] == 0
            && battle_b_8C2EBA5C[2] == 0) {
            if (!(B_8C2EC1A8[0].status & 1)) battle_status_update(u, 1);
            u->f_0CA = 0;
            battle_b_8C2EDB8B = 0;
            battle_033630();
            battle_b_8C2EC664++;
            u->f_030 = 0;
            return 1;
        }
        return 0;
    }
    switch (battle_b_8C2EDB8B) {
    case 0:
        battle_03c452();
        battle_043e40(0);
        B_8C2EC7AC = 0;
        battle_b_8C2EDB8B++;
        battle_b_8C2EDB84 = 0;
        break;
    case 1:
        battle_b_8C2EDB72 = 0;
        u->f_0CA = 1;
        if (u->f_034 > 0) {
            u->f_034--;
            return 0;
        }
        if (battle_faint_check(u) == 0) return 0;
        if (u->f_16E == 0 && battle_03ca76() == 1) {
            battle_045928(u);
            if ((u->status & 2) && u->state == 13) battle_0453d8(u);
            battle_b_8C2EDB8B++;
        }
        if (++battle_b_8C2EDB84 > anim_frame_count(20, 0) - 1) battle_b_8C2EDB84 = 0;
        sprite_create_scaled(20, battle_b_8C2EDB84,
                             D_8C08ADDC[u->index].x, D_8C08ADDC[u->index].y, D_8C08ADDC[0].z,
                             1.5f, 1.0f);
        break;
    case 2:
        u->f_0CA = 0;
        battle_b_8C2EDB8B = 0;
        return 1;
    }
    return 0;
}
s32 battle_03ca76(void)
{
    s32 unused_0c;
    s32 r;
    BattleUnit *u;
    s16 analog;
    s16 played;

    u = g_battle_units;
    analog = 0;
    played = 0;
    if (g_pad_work.cur->held & 0x10000) analog = 1;
    if (battle_b_8C2EDB9C) goto sel;
    {
        if (analog) {
            if (g_pad_work.cur->held & 0x10) {
                u->f_18E -= 1;
                if (!played) {
                    se_play(0x80);
                    played = 1;
                }
            } else if (g_pad_work.cur->held & 0x20) {
                u->f_18E++;
                if (!played) {
                    se_play(0x80);
                    played = 1;
                }
            }
        } else {
            if (g_pad_work.cur->repeat & 0x10) {
                u->f_18E -= 1;
                if (!played) {
                    se_play(0x80);
                    played = 1;
                }
            } else if (g_pad_work.cur->repeat & 0x20) {
                u->f_18E++;
                if (!played) {
                    se_play(0x80);
                    played = 1;
                }
            }
        }
        if (u->f_18E >= 6) u->f_18E = 0;
        if (u->f_18E < 0) u->f_18E = 5;
        if (g_pad_work.cur->pressed & 4) {
            if (battle_044058(g_battle_units, u->f_18E) == 0) {
                battle_b_8C2EDB9C = 1;
                battle_b_8C2EDB9D = u->f_18E;
                se_play(0x81);
                battle_b_8C2EDBA0 = 1;
            } else {
                se_play(0x83);
            }
        }
    }
sel:
    switch (battle_b_8C2EDB9D) {
    case 0:
        r = battle_03ce58();
        if (r == 1) {
            battle_b_8C2EDB9D = -1;
            battle_b_8C2EDB9C = 0;
            battle_b_8C2EDBA0 = 0;
            return 1;
        } else if (r == 2) {
            battle_b_8C2EDB9D = -1;
            battle_b_8C2EDB9C = 0;
            battle_b_8C2EDBA0 = 0;
        }
        break;
    case 1:
        r = battle_menu_prompt_mind_space();
        if (r == 1) {
            battle_b_8C2EDB9D = -1;
            battle_b_8C2EDB9C = 0;
            battle_b_8C2EDBA0 = 0;
            return 1;
        } else if (r == 2) {
            battle_b_8C2EDB9D = -1;
            battle_b_8C2EDB9C = 0;
            battle_b_8C2EDBA0 = 0;
        }
        break;
    case 2:
        r = battle_menu_prompt_mind();
        if (r == 1) {
            battle_b_8C2EDB9D = -1;
            battle_b_8C2EDB9C = 0;
            battle_b_8C2EDBA0 = 0;
            return 1;
        } else if (r == 2) {
            battle_b_8C2EDB9D = -1;
            battle_b_8C2EDB9C = 0;
            battle_b_8C2EDBA0 = 0;
        }
        break;
    case 3:
        r = battle_03e066();
        if (r == 1) {
            battle_b_8C2EDB9D = -1;
            battle_b_8C2EDB9C = 0;
            battle_b_8C2EDBA0 = 0;
            return 1;
        } else if (r == 2) {
            battle_b_8C2EDB9D = -1;
            battle_b_8C2EDB9C = 0;
            battle_b_8C2EDBA0 = 0;
        }
        break;
    case 4:
        r = battle_045b1e();
        if (r == 1) {
            g_battle_units[0].state = 13;
            battle_b_8C2EDB9D = -1;
            battle_b_8C2EDB9C = 0;
            battle_b_8C2EDBA0 = 0;
            return 1;
        } else if (r == 2) {
            battle_b_8C2EDB9D = -1;
            battle_b_8C2EDB9C = 0;
            battle_b_8C2EDBA0 = 0;
        }
        break;
    case 5:
        r = battle_045bd6();
        if (r == 1) {
            g_battle_units[0].state = 14;
            battle_b_8C2EDB9D = -1;
            battle_b_8C2EDB9C = 0;
            battle_b_8C2EDBA0 = 0;
            return 1;
        } else if (r == 2) {
            battle_b_8C2EDB9D = -1;
            battle_b_8C2EDB9C = 0;
            battle_b_8C2EDBA0 = 0;
        }
        break;
    default:
        break;
    }
    if (battle_b_8C2EDB72) return 0;
    battle_044614(battle_d_8C08AD64[0].x, battle_d_8C08AD64[0].y,
                  battle_d_8C08AD64[0].w, battle_d_8C08AD64[0].h, u->f_18E);
    return 0;
}
s32 battle_03ce58(void)
{
    s32 r;

    switch (B_8C2EDBA1) {
    case 0:
        B_8C2EDBA1++;
        break;
    case 1:
        r = battle_02e41c(2, 0);
        battle_b_8C2EDB72 = 1;
        if (r == 1) {
            B_8C2EDBA1 = 0;
            return 1;
        } else if (r == 2) {
            battle_b_8C2EDB72 = 0;
            B_8C2EDBA1 = 0;
            return 2;
        }
        break;
    }
    return 0;
}
s32 battle_menu_prompt_mind_space(void)
{
    s32 r;

    switch (B_8C2EDBA2) {
    case 0:
        B_8C2EDBA2++;
        battle_b_8C2EDBA4 = 640;
        B_8C2EDBA8 = 53;
        break;
    case 1:
        if (battle_b_8C2EDBA4 > 106) {
            battle_b_8C2EDBA4 -= B_8C2EDBA8;
        } else {
            B_8C2EDBA2++;
        }
        if (battle_b_8C2EDBA4 < 106) battle_b_8C2EDBA4 = 106;
        print_text(D_8C08AEC8, battle_b_8C2EDBA4, 312, 1);
        break;
    case 2:
        r = battle_menu_mind_or_space();
        if (r == 1) {
            B_8C2EDBA2 = 0;
            return 1;
        } else if (r == 2) {
            B_8C2EDBA2 = 0;
            return 2;
        }
        break;
    case 3:
        B_8C2EDBA2 = 0;
        break;
    }
    return 0;
}
/* `!battle_b_8C2EDBAD` (not `== 0`) in the pad tests and the "HP"/"MP"/kind labels and the four
 * list colours as tables (D_8C08AFD0[k], D_8C08AE88[k]: one pool word per constant index) decide
 * the register rotation. */
s32 battle_menu_mind_or_space(void)
{
    BattleUnit *u;
    s32 i;
    s32 r;
    s32 unused_30;
    char buf[32];
    char kind[4];
    s16 unused_0a;
    s16 elem;
    s16 analog;
    s16 played;
    u32 col;

    u = g_battle_units;
    analog = 0;
    played = 0;
    if (g_pad_work.cur->held & 0x10000) analog = 1;
    if (battle_b_8C2EDBB0 > 0) {
        battle_b_8C2EDBB0--;
        if (battle_b_8C2EDBB0 < 0) battle_b_8C2EDBB0 = 0;
        goto draw;
    }
    {
        battle_b_8C2EDBAF = 0;
        if (battle_b_8C2EDBB2 > 0) {
            battle_b_8C2EDBB2--;
            if (battle_b_8C2EDBB2 < 0) battle_b_8C2EDBB2 = 0;
            goto draw;
        }
        {
            battle_b_8C2EDBB1 = 0;
            if (battle_b_8C2EDBAD == 1) goto step;
            {
                if (g_pad_work.cur->pressed & 4) {
                    if (!(g_battle_reserve_party[battle_b_8C2EDBAC].status & 0x20)
                        && g_battle_reserve_party[battle_b_8C2EDBAC].state != 17) {
                        battle_b_8C2EDBAD = 1;
                        battle_b_8C2EDBAE = 0;
                        se_play(0x81);
                    } else {
                        battle_b_8C2EDBAF = 1;
                        battle_b_8C2EDBB0 = 16;
                        se_play(0x83);
                    }
                }
                if ((g_pad_work.cur->pressed & 2) && !battle_b_8C2EDBAD) {
                    battle_b_8C2EDBAC = 0;
                    battle_b_8C2EDBAF = 0;
                    battle_b_8C2EDBB0 = 0;
                    battle_b_8C2EDBB1 = 0;
                    battle_b_8C2EDBB2 = 0;
                    se_play(0x82);
                    return 2;
                }
                if (analog) {
                    if ((g_pad_work.cur->held & 0x10) && !battle_b_8C2EDBAD) {
                        battle_b_8C2EDBAC--;
                        battle_b_8C2EDBAF = 0;
                        battle_b_8C2EDBB0 = 0;
                        battle_b_8C2EDBB1 = 0;
                        battle_b_8C2EDBB2 = 0;
                        if (!played) {
                            se_play(0x80);
                            played = 1;
                        }
                    } else if ((g_pad_work.cur->held & 0x20) && !battle_b_8C2EDBAD) {
                        battle_b_8C2EDBAC++;
                        battle_b_8C2EDBAF = 0;
                        battle_b_8C2EDBB0 = 0;
                        battle_b_8C2EDBB1 = 0;
                        battle_b_8C2EDBB2 = 0;
                        if (!played) {
                            se_play(0x80);
                            played = 1;
                        }
                    }
                } else {
                    if ((g_pad_work.cur->repeat & 0x10) && !battle_b_8C2EDBAD) {
                        battle_b_8C2EDBAC--;
                        battle_b_8C2EDBAF = 0;
                        battle_b_8C2EDBB0 = 0;
                        battle_b_8C2EDBB1 = 0;
                        battle_b_8C2EDBB2 = 0;
                        if (!played) {
                            se_play(0x80);
                            played = 1;
                        }
                    } else if ((g_pad_work.cur->repeat & 0x20) && !battle_b_8C2EDBAD) {
                        battle_b_8C2EDBAC++;
                        battle_b_8C2EDBAF = 0;
                        battle_b_8C2EDBB0 = 0;
                        battle_b_8C2EDBB1 = 0;
                        battle_b_8C2EDBB2 = 0;
                        if (!played) {
                            se_play(0x80);
                            played = 1;
                        }
                    }
                }
                if (battle_b_8C2EDBAC >= battle_b_8C2EDB58) battle_b_8C2EDBAC = 0;
                if (battle_b_8C2EDBAC < 0) battle_b_8C2EDBAC = battle_b_8C2EDB58 - 1;
            }
        step:
            switch (battle_b_8C2EDBAE) {
            case 0:
                battle_b_8C2EDBAE++;
                break;
            case 1:
                r = battle_03dc10(battle_b_8C2EDBAC);
                if (r == 1) {
                    battle_b_8C2EDBAE = -1;
                    battle_b_8C2EDBAD = 0;
                    battle_b_8C2EDBAC = 0;
                    battle_b_8C2EDBB1 = 0;
                    battle_b_8C2EDBB2 = 0;
                    return 1;
                } else if (r == 2) {
                    battle_b_8C2EDBAE = -1;
                    battle_b_8C2EDBAD = 0;
                    battle_b_8C2EDBB1 = 0;
                    battle_b_8C2EDBB2 = 0;
                }
                battle_b_8C2EDBAF = 0;
                battle_b_8C2EDBB0 = 0;
                break;
            default:
                battle_b_8C2EDBAE = -1;
                break;
            }
        }
    }
draw:
    if (!battle_b_8C2EDBAF) {
        if (battle_b_8C2EDBB1 == 0) {
            print_text(D_8C08AEC8, 106, 312, 1);
        } else {
            print_text(D_8C08AF21, 236, 312, 1);
        }
    } else {
        print_text(D_8C08AF5A, 200, 312, 1);
    }
    battle_draw_bar(battle_d_8C08AD70[0].x, battle_d_8C08AD70[0].y, battle_d_8C08AD70[0].w,
                    battle_d_8C08AD70[0].h, battle_d_8C08AD70[0].z,
                    0x80000000, 0x80000000, 0x08000000, 0x08000000);
    for (i = 0; i < battle_b_8C2EDB58; i++) {
        if (battle_b_8C2EDBAC == i) {
            if (g_battle_units->roster[i] == -1) {
                print_text_small((unsigned short *)D_8C07913C, battle_d_8C08AD70[0].x + 12,
                                 battle_d_8C08AD70[0].y + i * 24 + 12, 1, D_8C08AE88[2]);
            } else if (!(g_battle_reserve_party[i].status & 1)
                       && !(g_battle_reserve_party[i].status & 0x20)
                       && g_battle_reserve_party[i].state != 17) {
                elem = g_battle_reserve_party[i].element - 12;
                print_text_small(util_b_8C6F4884[u->roster[i]].name, battle_d_8C08AD70[0].x + 12,
                                 battle_d_8C08AD70[0].y + i * 24 + 12, 1, D_8C08AE88[2]);
            } else {
                print_text_small(util_b_8C6F4884[u->roster[i]].name, battle_d_8C08AD70[0].x + 12,
                                 battle_d_8C08AD70[0].y + i * 24 + 12, 1, D_8C08AE88[1]);
            }
        } else {
            if (g_battle_units->roster[i] == -1) {
                print_text_small((unsigned short *)D_8C07913C, battle_d_8C08AD70[0].x + 12,
                                 battle_d_8C08AD70[0].y + i * 24 + 12, 1, D_8C08AE88[0]);
            } else if (!(g_battle_reserve_party[i].status & 1)
                       && !(g_battle_reserve_party[i].status & 0x20)
                       && g_battle_reserve_party[i].state != 17) {
                elem = g_battle_reserve_party[i].element - 12;
                print_text_small(util_b_8C6F4884[u->roster[i]].name, battle_d_8C08AD70[0].x + 12,
                                 battle_d_8C08AD70[0].y + i * 24 + 12, 1, D_8C08AE78[elem]);
            } else {
                print_text_small(util_b_8C6F4884[u->roster[i]].name, battle_d_8C08AD70[0].x + 12,
                                 battle_d_8C08AD70[0].y + i * 24 + 12, 1, D_8C08AE88[3]);
            }
        }
    }
    battle_draw_bar(battle_d_8C08AD7C[0].x, battle_d_8C08AD7C[0].y, battle_d_8C08AD7C[0].w,
                    battle_d_8C08AD7C[0].h, battle_d_8C08AD7C[0].z,
                    0x80000000, 0x80000000, 0x08000000, 0x08000000);
    if (g_battle_units->roster[battle_b_8C2EDBAC] != -1) {
        memset(buf, 0, 32);
        sprintf(buf, D_8C07914C, D_8C08AFD0[0]);
        print_text(buf, battle_d_8C08AD7C[0].x - 12, battle_d_8C08AD7C[0].y + 132, 1);
        memset(buf, 0, 32);
        sprintf(buf, D_8C079150, g_battle_reserve_party[battle_b_8C2EDBAC].hp,
                g_battle_reserve_party[battle_b_8C2EDBAC].hp_max);
        draw_color_quad_f(buf, battle_d_8C08AD7C[0].x + 40, battle_d_8C08AD7C[0].y + 132,
                          0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        memset(buf, 0, 32);
        sprintf(buf, D_8C07914C, D_8C08AFD0[1]);
        print_text(buf, battle_d_8C08AD7C[0].x - 12, battle_d_8C08AD7C[0].y + 156, 1);
        memset(buf, 0, 32);
        sprintf(buf, D_8C079150, g_battle_reserve_party[battle_b_8C2EDBAC].mp,
                g_battle_reserve_party[battle_b_8C2EDBAC].mp_max);
        draw_color_quad_f(buf, battle_d_8C08AD7C[0].x + 40, battle_d_8C08AD7C[0].y + 156,
                          0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        memset(buf, 0, 32);
        sprintf(buf, D_8C07914C, D_8C08AFD0[2]);
        print_text(buf, battle_d_8C08AD7C[0].x - 12, battle_d_8C08AD7C[0].y + 180, 1);
        memset(buf, 0, 32);
        memset(kind, 0, 4);
        battle_037742(util_b_8C6F4884[u->roster[battle_b_8C2EDBAC]].kind, kind);
        sprintf(buf, D_8C07914C, kind);
        print_text(buf, battle_d_8C08AD7C[0].x + 56, battle_d_8C08AD7C[0].y + 180, 1);
        for (i = 0; i < 5; i++) {
            if (g_battle_reserve_party[battle_b_8C2EDBAC].abilities[i] == -1) continue;
            col = battle_03baa0(g_abidata[g_battle_reserve_party[battle_b_8C2EDBAC].abilities[i]].id);
            battle_draw_bar(D_8C08AE3C[i].x, D_8C08AE3C[i].y, D_8C08AE3C[i].w, D_8C08AE3C[i].h,
                            D_8C08AE3C[i].z, col, col, col, col);
            print_text_small((unsigned short *)util_07427a(g_battle_reserve_party[battle_b_8C2EDBAC].abilities[i]),
                             battle_d_8C08AD7C[0].x + 12, battle_d_8C08AD7C[0].y + i * 24 + 12,
                             1, 0xFFD0D0D0);
        }
    } else {
        memset(buf, 0, 32);
        sprintf(buf, D_8C079158, D_8C08AFD0[0]);
        print_text(buf, battle_d_8C08AD7C[0].x - 12, battle_d_8C08AD7C[0].y + 132, 1);
        memset(buf, 0, 32);
        sprintf(buf, D_8C079158, D_8C08AFD0[1]);
        print_text(buf, battle_d_8C08AD7C[0].x - 12, battle_d_8C08AD7C[0].y + 156, 1);
        memset(buf, 0, 32);
        sprintf(buf, D_8C079158, D_8C08AFD0[2]);
        print_text(buf, battle_d_8C08AD7C[0].x - 12, battle_d_8C08AD7C[0].y + 180, 1);
    }
    battle_03b29c(1, 0);
    return 0;
}
s32 battle_03dc10(s8 sel)
{
    void *work;
    s32 unused_1c;
    s32 unused_18;
    s32 unused_14;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s16 analog;
    s16 played;

    work = battle_b_8C2EBCE4->work;
    analog = 0;
    played = 0;
    if (g_pad_work.cur->held & 0x10000) analog = 1;
    if (++B_8C2EDBB4 > anim_frame_count(18, 0) - 1) B_8C2EDBB4 = 0;
    sprite_create(18, B_8C2EDBB4, g_battle_pos_rows[battle_b_8C2EDBB8].x + 48.0f,
                  g_battle_pos_rows[battle_b_8C2EDBB8].y, -1.0f);
    if (analog) {
        if (g_pad_work.cur->held & 0x80) {
            if (!played) {
                se_play(0x80);
                played = 1;
            }
            battle_b_8C2EDBB8++;
            if (battle_b_8C2EDBB8 == 4) battle_b_8C2EDBB8++;
        } else if (g_pad_work.cur->held & 0x40) {
            if (!played) {
                se_play(0x80);
                played = 1;
            }
            battle_b_8C2EDBB8--;
            if (battle_b_8C2EDBB8 == 4) battle_b_8C2EDBB8--;
        }
    } else {
        if (g_pad_work.cur->pressed & 0x80) {
            if (!played) {
                se_play(0x80);
                played = 1;
            }
            battle_b_8C2EDBB8++;
            if (battle_b_8C2EDBB8 == 4) battle_b_8C2EDBB8++;
        } else if (g_pad_work.cur->pressed & 0x40) {
            if (!played) {
                se_play(0x80);
                played = 1;
            }
            battle_b_8C2EDBB8--;
            if (battle_b_8C2EDBB8 == 4) battle_b_8C2EDBB8--;
        }
    }
    if (battle_b_8C2EDBB8 < 3) battle_b_8C2EDBB8 = 5;
    if (battle_b_8C2EDBB8 >= 6) battle_b_8C2EDBB8 = 3;
    if (g_pad_work.cur->pressed & 4) {
        switch (battle_b_8C2EDBB8) {
        case 3:
            battle_b_8C2EDD50 = 1;
            break;
        case 5:
            battle_b_8C2EDD50 = 2;
            break;
        }
        if (g_battle_units[battle_b_8C2EDD50].status & 8) {
            if (!battle_b_8C2EDBB1) se_play(0x83);
            battle_b_8C2EDBB1 = 1;
            battle_b_8C2EDBB2 = 16;
            return 0;
        }
        if (g_battle_units[0].active[battle_b_8C2EDD50 - 1] == -1 && g_battle_units[0].roster[sel] == -1) {
            se_play(0x83);
            return 0;
        }
        if (g_battle_units[0].status & 2) {
            g_battle_units[0].f_085 = 0;
            g_battle_units[0].f_086 = 0;
            a = battle_rand_percent(0, 2);
            b = battle_rand_percent(0, battle_b_8C2EDB58);
            c = g_battle_units[0].active[a];
            d = g_battle_units[0].roster[b];
            if (g_battle_units[a].status & 8) {
                g_battle_units[0].state = 11;
                g_battle_units[0].action_step = 0.03f;
                g_battle_units[0].f_085 = 1;
                return 1;
            } else if (c == -1 && d == -1) {
                g_battle_units[0].state = 11;
                g_battle_units[0].action_step = 0.03f;
                g_battle_units[0].f_085 = 1;
                g_battle_units[0].action_param[0] = -1;
                g_battle_units[0].action_param[1] = -1;
                return 1;
            } else if (battle_b_8C2EBA60 == b || battle_b_8C2EBA62 == b) {
                g_battle_units[0].state = 11;
                g_battle_units[0].action_step = 0.03f;
                g_battle_units[0].f_085 = 1;
                g_battle_units[0].action_param[0] = -1;
                g_battle_units[0].action_param[1] = -1;
                return 1;
            } else {
                battle_b_8C2EDD50 = a + 1;
                sel = b;
            }
        }
        if (g_battle_units[battle_b_8C2EDD50].status & 8) goto cancel;
        {
            g_battle_units[0].state = 11;
            g_battle_units[0].action_param[0] = battle_b_8C2EDD50;
            g_battle_units[0].action_param[1] = sel;
            se_play(0x81);
            return 1;
        }
    }
cancel:
    if (g_pad_work.cur->pressed & 2) {
        se_play(0x82);
        return 2;
    }
    return 0;
}
/* NEAR: pool placement only (the previous function's pool and this one's are dumped one branch
 * earlier); battle_044138 is a bsr while stubs sit between, which drops its pool word. */
s32 battle_03e066(void)
{
    s32 r;

    switch (battle_b_8C2EDD54) {
    case 0:
        battle_b_8C2EDD54++;
        break;
    case 1:
        r = battle_menu_recover();
        if (r == 1) {
            battle_b_8C2EDD54++;
        } else if (r == 2) {
            battle_b_8C2EDD54 = 0;
            return 2;
        }
        break;
    case 2:
        r = battle_044138(g_abidata[g_itemdata[g_battle_units[0].f_068].ability].f_3A, 0,
                          g_abidata[g_itemdata[g_battle_units[0].f_068].ability].f_16);
        if (r == 1) {
            g_battle_units[0].state = 3;
            battle_b_8C2EDD54 = 0;
            battle_b_8C2EDB86 = 0;
            battle_b_8C2EDB88 = 0;
            battle_b_8C2EDB89 = 0;
            battle_b_8C2EDB8A = 3;
            return 1;
        }
        if (r == 2) {
            battle_b_8C2EDD54 = 0;
            battle_b_8C2EDB72 = 0;
            return 3;
        }
        break;
    case 3:
        battle_b_8C2EDD54 = 0;
        break;
    }
    return 0;
}
s32 battle_menu_recover(void)
{
    BattleUnit *u;
    s32 j;
    s32 i;
    s32 unused_30;
    s32 count;
    u8 r;
    u8 g;
    u8 b;
    char num[9];
    char scope[12];
    s16 qty;
    s16 n;
    s16 played;
    s16 analog;
    s32 col;
    s32 wob2;
    s32 wob1;

    u = g_battle_units;
    played = 0;
    analog = 0;
    if (g_pad_work.cur->held & 0x10000) analog = 1;
    count = party_get_member(g_battle_work, D_8C08B036[battle_b_8C2EDB89]);
    util_073b74(0, count, g_battle_work);
    if (B_8C2EDD55 == 1) goto step;
    {
        if (g_pad_work.cur->pressed & 0x200) {
            B_8C2EDB5A ^= 1;
            se_play(0x83);
        }
        if (g_pad_work.cur->pressed & 4) {
            n = battle_044a8c(g_itemdata[g_battle_work[battle_b_8C2EDB88 + battle_b_8C2EDB86].id].id);
            if (n > 0) {
                if (g_battle_work[battle_b_8C2EDB88 + battle_b_8C2EDB86].id != -1) {
                    u->f_068 = g_battle_work[battle_b_8C2EDB88 + battle_b_8C2EDB86].id;
                    B_8C2EDD55 = 1;
                    battle_b_8C2EDD56 = 0;
                    se_play(0x81);
                    return 1;
                } else {
                    se_play(0x83);
                }
            } else {
                se_play(0x83);
            }
        }
        if (g_pad_work.cur->pressed & 2) {
            battle_b_8C2EDB86 = 0;
            battle_b_8C2EDB88 = 0;
            battle_b_8C2EDB89 = 0;
            battle_b_8C2EDB8A = 3;
            se_play(0x82);
            return 2;
        }
        if (analog) {
            if (g_pad_work.cur->held & 0x40) {
                battle_b_8C2EDB86 = 0;
                battle_b_8C2EDB88 = 0;
                battle_b_8C2EDB8A = 3;
                battle_b_8C2EDB89--;
                if (!played) {
                    se_play(0x80);
                    played = 1;
                }
            } else if (g_pad_work.cur->held & 0x80) {
                battle_b_8C2EDB86 = 0;
                battle_b_8C2EDB88 = 0;
                battle_b_8C2EDB8A = 3;
                battle_b_8C2EDB89++;
                if (!played) {
                    se_play(0x80);
                    played = 1;
                }
            }
            if (g_pad_work.cur->held & 0x10) {
                if (battle_b_8C2EDB86 + battle_b_8C2EDB88 > 0) {
                    if (!played) {
                        se_play(0x80);
                        played = 1;
                    }
                }
                if (battle_b_8C2EDB88 <= 0) { if (battle_b_8C2EDB86 > 0) battle_b_8C2EDB86--; }
                battle_b_8C2EDB88--;
            } else if (g_pad_work.cur->held & 0x20) {
                if (battle_b_8C2EDB86 + battle_b_8C2EDB88 < count - 1 && !played) {
                    se_play(0x80);
                    played = 1;
                }
                if (battle_b_8C2EDB88 >= 4) { if (battle_b_8C2EDB86 < count - 5) battle_b_8C2EDB86++; }
                battle_b_8C2EDB88++;
            }
        } else {
            if (g_pad_work.cur->repeat & 0x40) {
                battle_b_8C2EDB86 = 0;
                battle_b_8C2EDB88 = 0;
                battle_b_8C2EDB8A = 3;
                battle_b_8C2EDB89--;
                if (!played) {
                    se_play(0x80);
                    played = 1;
                }
            } else if (g_pad_work.cur->repeat & 0x80) {
                battle_b_8C2EDB86 = 0;
                battle_b_8C2EDB88 = 0;
                battle_b_8C2EDB8A = 3;
                battle_b_8C2EDB89++;
                if (!played) {
                    se_play(0x80);
                    played = 1;
                }
            }
            if (g_pad_work.cur->repeat & 0x10) {
                if (battle_b_8C2EDB86 + battle_b_8C2EDB88 > 0) {
                    if (!played) {
                        se_play(0x80);
                        played = 1;
                    }
                }
                if (battle_b_8C2EDB88 <= 0) { if (battle_b_8C2EDB86 > 0) battle_b_8C2EDB86--; }
                battle_b_8C2EDB88--;
            } else if (g_pad_work.cur->repeat & 0x20) {
                if (battle_b_8C2EDB86 + battle_b_8C2EDB88 < count - 1 && !played) {
                    se_play(0x80);
                    played = 1;
                }
                if (battle_b_8C2EDB88 >= 4) { if (battle_b_8C2EDB86 < count - 5) battle_b_8C2EDB86++; }
                battle_b_8C2EDB88++;
            }
        }
        if (battle_b_8C2EDB89 >= 2) battle_b_8C2EDB89 = 0;
        if (battle_b_8C2EDB89 < 0) battle_b_8C2EDB89 = 1;
        count = party_get_member(g_battle_work, D_8C08B036[battle_b_8C2EDB89]);
        util_073b74(0, count, g_battle_work);
        if (count > 5) {
            if (battle_b_8C2EDB86 < 1) {
                battle_b_8C2EDB8A = 2;
            } else if (battle_b_8C2EDB86 >= count - 5) {
                battle_b_8C2EDB8A = 0;
            } else {
                battle_b_8C2EDB8A = 1;
            }
        }
        if (count <= 0) {
            battle_b_8C2EDB88 = 0;
        } else if (count < 5) {
            if (battle_b_8C2EDB88 >= count) battle_b_8C2EDB88 = count - 1;
        } else {
            if (battle_b_8C2EDB88 >= 5) battle_b_8C2EDB88 = 4;
        }
        if (battle_b_8C2EDB88 < 0) battle_b_8C2EDB88 = 0;
    }
step:
    switch (battle_b_8C2EDD56) {
    case 0:
        battle_b_8C2EDD56++;
        break;
    case 1:
        battle_b_8C2EDD56 = -1;
        B_8C2EDD55 = 0;
        break;
    default:
        battle_b_8C2EDD56 = -1;
        break;
    }
    if (B_8C2EDB5A) {
        if (g_battle_work[battle_b_8C2EDB88 + battle_b_8C2EDB86].id != -1) {
            battle_draw_bar(battle_d_8C08ADAC[0].x, battle_d_8C08ADAC[0].y, battle_d_8C08ADAC[0].w,
                            battle_d_8C08ADAC[0].h, battle_d_8C08ADAC[0].z,
                            0x80000000, 0x80000000, 0x08000000, 0x08000000);
            print_text_small_wrapped(g_abidata[g_itemdata[g_battle_work[battle_b_8C2EDB88 + battle_b_8C2EDB86].id].ability].desc,
                                     battle_d_8C08ADAC[0].x + 12, battle_d_8C08ADAC[0].y + 12, 1, -1, 8);
            memset(scope, 0, 10);
            col = battle_target_scope_text(util_0742c8(g_itemdata[g_battle_work[battle_b_8C2EDB88 + battle_b_8C2EDB86].id].ability), scope);
            print_text_small((unsigned short *)scope, battle_d_8C08ADAC[0].x + 108, battle_d_8C08ADAC[0].y + 60, 1, col);
            battle_03b29c(4, 0);
        }
    }
    wob1 = njCos((float)(menu_b_8C555CE8.count * 12) * 65536.0f / 360.0f) * 3.0f;
    wob2 = njCos((float)(menu_b_8C555CE8.count * 12) * 65536.0f / 360.0f) * 3.0f;
    switch (battle_b_8C2EDB8A) {
    case 2:
        print_number(0x9581, D_8C08AEA4[0].x, D_8C08AEA4[0].y - wob2, 3, -1);
        break;
    case 1:
        print_number(0x9481, D_8C08AE98[0].x, D_8C08AE98[0].y + wob2, 3, -1);
        print_number(0x9581, D_8C08AEA4[0].x, D_8C08AEA4[0].y - wob2, 3, -1);
        break;
    case 0:
        print_number(0x9481, D_8C08AE98[0].x, D_8C08AE98[0].y + wob2, 3, -1);
        break;
    default:
        break;
    }
    battle_draw_bar(battle_d_8C08ADA0[0].x, battle_d_8C08ADA0[0].y, battle_d_8C08ADA0[0].w,
                    battle_d_8C08ADA0[0].h, battle_d_8C08ADA0[0].z,
                    0x80000000, 0x80000000, 0x08000000, 0x08000000);
    print_text_small((unsigned short *)D_8C08AFDC[battle_b_8C2EDB89].name, D_8C08AEB0[0].x + 36, D_8C08AEB0[0].y, 1,
                     D_8C08AFDC[battle_b_8C2EDB89].r << 16 | D_8C08AFDC[battle_b_8C2EDB89].g << 8
                     | D_8C08AFDC[battle_b_8C2EDB89].b | 0xFF000000);
    sprite_create_c(6, D_8C08AEB0[0].x + wob1, D_8C08AEB0[0].y, D_8C08AEB0[0].z);
    sprite_create_c(7, D_8C08AEBC[0].x - wob1, D_8C08AEBC[0].y, D_8C08AEBC[0].z);
    if (g_battle_work[0].id == -1) {
        print_text_small((unsigned short *)D_8C08B024, battle_d_8C08ADA0[0].x + 60, battle_d_8C08ADA0[0].y + 48, 1, 0xFFF0F0F0);
    } else {
        for (j = 0, i = battle_b_8C2EDB86; j < 5; j++, i++) {
            if (g_battle_work[i].id == -1) break;
            memset(num, 0, 6);
            qty = gd_item_get(g_battle_work[i].id);
            battle_0329aa(qty, num);
            n = battle_044a8c(g_itemdata[g_battle_work[i].id].id);
            if (battle_b_8C2EDB88 == j) {
                if (n > 0) {
                    r = 0xF0;
                    g = 0xF0;
                    b = 0xF0;
                } else {
                    r = 0x80;
                    g = 0x80;
                    b = 0x80;
                }
            } else {
                if (n > 0) {
                    r = 0xFF;
                    g = 100;
                    b = 100;
                } else {
                    r = 64;
                    g = 64;
                    b = 64;
                }
            }
            print_text_small(g_itemdata[g_battle_work[i].id].name, battle_d_8C08ADA0[0].x + 12,
                             battle_d_8C08ADA0[0].y + j * 24 + 24, 1, r << 16 | g << 8 | b | 0xFF000000);
            if (qty > 9) {
                print_text_small((unsigned short *)num, battle_d_8C08ADA0[0].x + 216,
                                 battle_d_8C08ADA0[0].y + j * 24 + 24, 1, r << 16 | g << 8 | b | 0xFF000000);
            } else {
                print_text_small((unsigned short *)num, battle_d_8C08ADA0[0].x + 240,
                                 battle_d_8C08ADA0[0].y + j * 24 + 24, 1, r << 16 | g << 8 | b | 0xFF000000);
            }
        }
    }
    battle_03b29c(3, 0);
    return 0;
}
s32 battle_menu_prompt_mind(void)
{
    s32 r;

    switch (B_8C2EDD57) {
    case 0:
        B_8C2EDD57++;
        battle_b_8C2EDD58 = 640;
        B_8C2EDD5C = 44;
        break;
    case 1:
        if (battle_b_8C2EDD58 > 200) {
            battle_b_8C2EDD58 -= B_8C2EDD5C;
        } else {
            B_8C2EDD57++;
        }
        if (battle_b_8C2EDD58 < 200) battle_b_8C2EDD58 = 200;
        print_text(D_8C08AEED, battle_b_8C2EDD58, 312, 1);
        break;
    case 2:
        r = battle_menu_select_mind();
        if (r == 1) {
            B_8C2EDD57 = 0;
            return 1;
        } else if (r == 2) {
            B_8C2EDD57 = 0;
            return 2;
        }
        break;
    case 3:
        B_8C2EDD57 = 0;
        break;
    }
    return 0;
}
s32 battle_menu_select_mind(void)
{
    BattleUnit *u;
    s32 i;
    s32 unused_84;
    s32 r;
    char unused_1c[100];
    s16 elem;
    s16 analog;
    s16 played;
    char kind[6];
    char buf[12];
    BtlAbiData *abi;

    u = g_battle_units;
    analog = 0;
    played = 0;
    if (g_pad_work.cur->held & 0x10000) analog = 1;
    if (battle_b_8C2EDBB0 > 0) {
        battle_b_8C2EDBB0--;
        if (battle_b_8C2EDBB0 < 0) battle_b_8C2EDBB0 = 0;
        goto draw;
    }
    {
        battle_b_8C2EDBAF = 0;
        if (battle_b_8C2EDD61 == 1) goto step;
        {
            if (g_pad_work.cur->pressed & 4) {
                if (!(g_battle_reserve_party[battle_b_8C2EDD60].status & 1)
                    && !(g_battle_reserve_party[battle_b_8C2EDD60].status & 0x20)
                    && g_battle_reserve_party[battle_b_8C2EDD60].state != 17
                    && g_battle_units->roster[battle_b_8C2EDD60] != -1) {
                    u->f_094 = battle_b_8C2EDD60;
                    battle_b_8C2EDD61 = 1;
                    battle_b_8C2EDD62 = 0;
                    battle_b_8C2EDBAF = 0;
                    se_play(0x81);
                } else {
                    if (g_battle_units->roster[battle_b_8C2EDD60] != -1) {
                        battle_b_8C2EDBAF = 1;
                        battle_b_8C2EDBB0 = 16;
                    }
                    se_play(0x83);
                }
            }
            if ((g_pad_work.cur->pressed & 2) && !battle_b_8C2EDD61) {
                battle_b_8C2EDD60 = 0;
                battle_b_8C2EDBAF = 0;
                battle_b_8C2EDBB0 = 0;
                se_play(0x82);
                return 2;
            }
            if ((g_pad_work.cur->pressed & 0x200) && !battle_b_8C2EDD61) {
                B_8C2EDB78 ^= 1;
                se_play(0x83);
            }
            if (analog) {
                if ((g_pad_work.cur->held & 0x10) && !battle_b_8C2EDD61) {
                    battle_b_8C2EDD60--;
                    battle_b_8C2EDBAF = 0;
                    battle_b_8C2EDBB0 = 0;
                    if (!played) {
                        se_play(0x80);
                        played = 1;
                    }
                } else if ((g_pad_work.cur->held & 0x20) && !battle_b_8C2EDD61) {
                    battle_b_8C2EDD60++;
                    battle_b_8C2EDBAF = 0;
                    battle_b_8C2EDBB0 = 0;
                    if (!played) {
                        se_play(0x80);
                        played = 1;
                    }
                }
            } else {
                if ((g_pad_work.cur->repeat & 0x10) && !battle_b_8C2EDD61) {
                    battle_b_8C2EDD60--;
                    battle_b_8C2EDBAF = 0;
                    battle_b_8C2EDBB0 = 0;
                    if (!played) {
                        se_play(0x80);
                        played = 1;
                    }
                } else if ((g_pad_work.cur->repeat & 0x20) && !battle_b_8C2EDD61) {
                    battle_b_8C2EDD60++;
                    battle_b_8C2EDBAF = 0;
                    battle_b_8C2EDBB0 = 0;
                    if (!played) {
                        se_play(0x80);
                        played = 1;
                    }
                }
            }
            if (battle_b_8C2EDD60 >= battle_b_8C2EDB58) battle_b_8C2EDD60 = 0;
            if (battle_b_8C2EDD60 < 0) battle_b_8C2EDD60 = battle_b_8C2EDB58 - 1;
        }
    step:
        switch (battle_b_8C2EDD62) {
        case 0:
            battle_b_8C2EDD62++;
            break;
        case 1:
            r = battle_03f790(battle_b_8C2EDD60);
            if (r == 0) {
                return r;
            } else if (r == 1) {
                u->action_param[0] = battle_b_8C2EDD60;
                u->state = 8;
                battle_b_8C2EDD62 = -1;
                battle_b_8C2EDD61 = 0;
                battle_b_8C2EDD60 = 0;
                return 1;
            } else if (r == 2) {
                battle_b_8C2EDD62 = -1;
                battle_b_8C2EDD61 = 0;
            }
            break;
        default:
            battle_b_8C2EDD62 = -1;
            break;
        }
    }
draw:
    if (battle_b_8C2EDBAF == 0) {
        print_text(D_8C08AEED, 200, 312, 1);
    } else if (!(g_battle_reserve_party[battle_b_8C2EDD60].status & 1)) {
        print_text(D_8C08AF6F, 200, 312, 1);
    } else {
        print_text(D_8C08AF85, 200, 312, 1);
    }
    battle_draw_bar(battle_d_8C08AD88[0].x, battle_d_8C08AD88[0].y, battle_d_8C08AD88[0].w,
                    battle_d_8C08AD88[0].h, battle_d_8C08AD88[0].z,
                    0x80000000, 0x80000000, 0x08000000, 0x08000000);
    for (i = 0; i < battle_b_8C2EDB58; i++) {
        if (battle_b_8C2EDD60 == i) {
            if (g_battle_units->roster[i] == -1) {
                print_text_small((unsigned short *)D_8C07913C, battle_d_8C08AD88[0].x + 12,
                                 battle_d_8C08AD88[0].y + i * 24 + 12, 1, D_8C08AE88[2]);
            } else if (!(g_battle_reserve_party[i].status & 1)
                       && !(g_battle_reserve_party[i].status & 0x20)
                       && g_battle_reserve_party[i].state != 17) {
                elem = g_battle_reserve_party[i].element - 12;
                print_text_small(util_b_8C6F4884[u->roster[i]].name, battle_d_8C08AD88[0].x + 12,
                                 battle_d_8C08AD88[0].y + i * 24 + 12, 1, D_8C08AE88[2]);
            } else {
                print_text_small(util_b_8C6F4884[u->roster[i]].name, battle_d_8C08AD88[0].x + 12,
                                 battle_d_8C08AD88[0].y + i * 24 + 12, 1, D_8C08AE88[1]);
            }
        } else {
            if (g_battle_units->roster[i] == -1) {
                print_text_small((unsigned short *)D_8C07913C, battle_d_8C08AD88[0].x + 12,
                                 battle_d_8C08AD88[0].y + i * 24 + 12, 1, D_8C08AE88[0]);
            } else if (!(g_battle_reserve_party[i].status & 1)
                       && !(g_battle_reserve_party[i].status & 0x20)
                       && g_battle_reserve_party[i].state != 17) {
                elem = g_battle_reserve_party[i].element - 12;
                print_text_small(util_b_8C6F4884[u->roster[i]].name, battle_d_8C08AD88[0].x + 12,
                                 battle_d_8C08AD88[0].y + i * 24 + 12, 1, D_8C08AE78[elem]);
            } else {
                print_text_small(util_b_8C6F4884[u->roster[i]].name, battle_d_8C08AD88[0].x + 12,
                                 battle_d_8C08AD88[0].y + i * 24 + 12, 1, D_8C08AE88[3]);
            }
        }
    }
    if (B_8C2EDB78) {
        if (g_battle_units->roster[battle_b_8C2EDD60] != -1) {
            abi = &g_abidata[g_battle_reserve_party[battle_b_8C2EDD60].f_10A];
            print_text_small_wrapped(util_0742a2(g_battle_reserve_party[battle_b_8C2EDD60].f_10A),
                                     battle_d_8C08ADC4[0].x + 12, battle_d_8C08ADC4[0].y + 12, 1, -1, 8);
            memset(kind, 0, 4);
            memset(buf, 0, 10);
            battle_037742(g_abidata[g_battle_reserve_party[battle_b_8C2EDD60].f_10A].f_54, kind);
            battle_draw_bar(battle_d_8C08ADC4[0].x, battle_d_8C08ADC4[0].y, battle_d_8C08ADC4[0].w,
                            battle_d_8C08ADC4[0].h, battle_d_8C08ADC4[0].z,
                            0x80000000, 0x80000000, 0x08000000, 0x08000000);
            battle_03b29c(4, 0);
        }
    }
    battle_03b29c(2, 0);
    return 0;
}
s32 battle_03f790(s8 sel)
{
    s32 r;
    BattleUnit *u;
    BtlAbiData *abi;

    u = g_battle_units;
    abi = &g_abidata[g_battle_reserve_party[u->f_094].f_10A];
    switch (B_8C2EDD63) {
    case 0:
        B_8C2EDD63++;
        break;
    case 1:
        r = battle_02f122(2, 0);
        battle_b_8C2EDB72 = 1;
        if (r == 1) {
            B_8C2EDD63 = 0;
            return 1;
        } else if (r == 2) {
            B_8C2EDD63 = 0;
            battle_b_8C2EDB72 = 0;
            return 2;
        }
        break;
    }
    return 0;
}
/* NEAR 3: `B_8C2EBA30 = 0;` in case 1 takes r2/r3 where the ROM has r0/r2. Fixed so far:
 * D_8C08A85B is a signed char read as an array element (no extu.b: that had moved the pool
 * dump; the array form loads straight into r0), case 0 braced, `else` around the counter after
 * the returning then-blocks of case 1. Tried for the last 3: BA30 as array/struct member, its
 * type, comma/order of the two stores, `!= 0` tests, braces on case 1, dead breaks.
 * fix2/battle: the store pair's registers follow the state SHC carries into case 1 (value reg
 * below the address reg: ours r2/r3 = nothing live; case 0 unbraced = r1/r2, r3 live; the ROM's
 * r0/r2 needs r3 AND r1 live, r2 free). Tried: case 0 unbraced (+ case 1 braced), `if (1) break;`
 * / `goto` / `break` at case 0's ends, `s32 *work`, `(x & 32) != 0`: none gives r1 live. */
s32 battle_03f848(void)
{
    void *work;
    BattleUnit *e;
    s16 x;
    s32 unused_00;

    work = battle_b_8C2EBCE4->work;
    switch (battle_b_8C2EDD69) {
    case 0: {
        if (battle_b_8C2EDD6C > 60) {
            battle_b_8C2EDD69++;
            battle_b_8C2EDD6C = 0;
            battle_b_8C2EDD64 = g_battle_units[0].f_01C - B_8C2EC1A8[0].f_01C + 50;
            B_8C2EDD68 = battle_rand_percent(0, 100);
            if (g_battle_units[0].status & 2) battle_b_8C2EDD64 -= 30;
            if (battle_b_8C2EDD64 < 0) battle_b_8C2EDD64 = 0;
            if (battle_b_8C2EDD64 > 100) battle_b_8C2EDD64 = 100;
            if (g_battle_units[0].f_11C) battle_b_8C2EDD64 = 100;
        } else {
            x = text_center_x(D_8C08AF9C[0], 0, 640, 24);
            print_text(D_8C08AF9C[0], x, 312, 1);
            if (battle_b_8C2EDD6C > 19) print_text(D_8C08AF9C[1], 448, 312, 1);
            if (battle_b_8C2EDD6C > 38) {
                x = text_center_x(D_8C08AF9C[1], 15, 640, 24);
                print_text(D_8C08AF9C[1], 472, 312, 1);
            }
            if (battle_b_8C2EDD6C > 57) {
                x = text_center_x(D_8C08AF9C[1], 16, 640, 24);
                print_text(D_8C08AF9C[1], 496, 312, 1);
            }
            battle_b_8C2EDD6C++;
        }
        break;
    }
    case 1:
        if (D_8C08A85B[0] & 32) {
            B_8C2EBA30 = 0;
            battle_b_8C2EDD64 = 100;
        }
        if (B_8C2EBA30 & 1) {
            x = text_center_x(D_8C08AF9C[3], 0, 640, 24);
            print_text(D_8C08AF9C[3], x, 312, 1);
            if (battle_b_8C2EDD6C > 60) {
                battle_b_8C2EDD69 = 0;
                battle_b_8C2EDD6C = 0;
                return 2;
            } else {
                battle_b_8C2EDD6C++;
            }
        } else if (B_8C2EDD68 < battle_b_8C2EDD64) {
            x = text_center_x(D_8C08AF9C[2], 0, 640, 24);
            print_text(D_8C08AF9C[2], x, 312, 1);
            if (battle_b_8C2EDD6C <= 0) {
                e = &g_battle_units[1];
                if (!(e->status & 9) && e->f_0BA == 1) e->state = 14;
                e = &g_battle_units[2];
                if (!(e->status & 9) && e->f_0BA == 1) e->state = 14;
            }
            battle_b_8C2EDD6C++;
            if (battle_b_8C2EDD6C > 60) battle_b_8C2EDD69++;
        } else {
            x = text_center_x(D_8C08AF9C[3], 0, 640, 24);
            print_text(D_8C08AF9C[3], x, 312, 1);
            if (battle_b_8C2EDD6C > 60) {
                battle_b_8C2EDD69 = 0;
                battle_b_8C2EDD6C = 0;
                return 2;
            } else {
                battle_b_8C2EDD6C++;
            }
        }
        break;
    case 2:
        battle_b_8C2EDD6C = 0;
        battle_b_8C2EDD69 = 0;
        battle_b_8C2EBCE4->update = battle_0419b2;
        e = g_battle_units;
        e->f_070 = e->state;
        return 1;
    }
    return 0;
}
s32 battle_03fbbc(s32 idx)
{
    s32 i;
    s32 found;
    BattleUnit *u;

    found = 0;
    u = &g_battle_units[idx];
    for (i = 0; i < 6; i++) {
        if (g_battle_units[i].state != 4 && g_battle_units[i].f_0BA != 1) continue;
        if (g_battle_units[i].state == 25) { found = 1; break; }
        if (g_battle_units[i].state == 4) { found = 1; break; }
        if (g_battle_units[i].state == 23) { found = 1; break; }
        if (g_battle_units[i].state == 26) { found = 1; break; }
        if (g_battle_units[i].state == 19) { found = 1; break; }
        if (g_battle_units[i].pending_hit != 0) { found = 1; break; }
        if (g_battle_units[i].rage != 0) { found = 1; break; }
        if (g_battle_units[i].power_down != 0) { found = 1; break; }
        if (g_battle_units[i].f_16E != 0) { found = 1; break; }
    }
    if (found) return 0;
    if (u->phase == 2) return 0;
    for (i = 1; i < 3; i++) {
        if (g_battle_units[i].state == 21 || g_battle_units[i].state == 19) return 0;
    }
    for (i = 4; i < 6; i++) {
        if (g_battle_units[i].state == 21 || g_battle_units[i].state == 19) return 0;
    }
    if (u->status & 1) {
        if (battle_b_8C2EC7AE == 0
            && battle_b_8C2EB9B0[0] == 0
            && battle_b_8C2EB9B0[1] == 0
            && battle_b_8C2EB9B0[2] == 0
            && battle_b_8C2EB9B0[3] == 0
            && battle_b_8C2EB9B0[4] == 0
            && battle_b_8C2EBA50 != 0
            && battle_b_8C2EB9B0[7] == 0
            && battle_b_8C2EB9C0 == 0
            && B_8C2EBA5C == 0
            && battle_b_8C2EBA5C[1] == 0
            && !battle_b_8C2EBA5C[2]) {
            battle_b_8C2EC664++;
            u->f_0CA = 1;
            battle_b_8C2EDD70 = 0;
            battle_033630();
            g_battle_units[0].f_030 = 0;
            return 1;
        }
        return 0;
    }
    for (i = 4; i < 6; i++) {
        if (g_battle_units[i].state == 4) return 0;
    }
    battle_status_tick_b(u);
    if (u->status & 8) {
        if (battle_b_8C2EC7AE == 0
            && battle_b_8C2EB9B0[0] == 0
            && battle_b_8C2EB9B0[1] == 0
            && battle_b_8C2EB9B0[2] == 0
            && battle_b_8C2EB9B0[3] == 0
            && battle_b_8C2EB9B0[4] == 0
            && battle_b_8C2EBA50 != 0
            && battle_b_8C2EB9B0[7] == 0
            && battle_b_8C2EB9C0 == 0
            && B_8C2EBA5C == 0
            && battle_b_8C2EBA5C[1] == 0
            && !battle_b_8C2EBA5C[2]) {
            battle_b_8C2EC664++;
            battle_b_8C2EDD70 = 0;
            battle_033630();
            g_battle_units[0].f_030 = 0;
            return 1;
        }
        return 0;
    }
    if (u->f_170) return 0;
    if (u->f_172) return 0;
    if (u->phase == 3 || u->state == 27 || u->state == 17) {
        u->f_000 = 0;
        if (!battle_b_8C2EC7AE
            && battle_b_8C2EB9B0[0] == 0
            && battle_b_8C2EB9B0[1] == 0
            && battle_b_8C2EB9B0[2] == 0
            && battle_b_8C2EB9B0[3] == 0
            && battle_b_8C2EB9B0[4] == 0
            && battle_b_8C2EBA50
            && battle_b_8C2EB9B0[7] == 0
            && !battle_b_8C2EB9C0
            && B_8C2EBA5C == 0
            && battle_b_8C2EBA5C[1] == 0
            && !battle_b_8C2EBA5C[2]) {
            battle_b_8C2EC664++;
            u->f_0CA = 1;
            battle_b_8C2EDD70 = 0;
            battle_033630();
            g_battle_units[0].f_030 = 0;
            return 1;
        }
        return 0;
    }
    switch (battle_b_8C2EDD70) {
    case 0:
        if ((B_8C2EDD71 = battle_0402d6(idx)) == -1) return 0;
        battle_03c452();
        battle_b_8C2EDD70++;
        battle_b_8C2EDB84 = 0;
        B_8C2EDD72 = 10;
        break;
    case 1:
        u->f_0CA = 1;
        if (u->f_034 > 0) {
            u->f_034--;
            return 0;
        }
        if (!u->f_16E) {
            B_8C2EDD80 = B_8C2EDD84 = 0.0f;
            battle_b_8C2EDB72 = 0;
            battle_0402d6(idx);
            if (battle_menu_abilities(idx, B_8C2EDD71) == 1) {
                battle_045928(u);
                if (u->status & 2) battle_04570c(u, idx);
                battle_b_8C2EDD70++;
            }
        }
        if (++battle_b_8C2EDB84 > anim_frame_count(20, 0) - 1) battle_b_8C2EDB84 = 0;
        sprite_create_scaled(20, battle_b_8C2EDB84,
                             D_8C08ADDC[u->index].x, D_8C08ADDC[u->index].y, D_8C08ADDC[0].z,
                             1.5f, 1.0f);
        break;
    case 2:
        u->f_0CA = 0;
        B_8C2EDD74 = B_8C2EDD76 = 0;
        battle_b_8C2EDD70 = 0;
        return 1;
    }
    return 0;
}
/* NEAR 24: register rotation in the three `status & 0x11E` tests of case 12 (ROM: address r1,
 * mask r3, value r2; ours r3/r2/r1) and the store after each. fix2/battle, no effect: `a && (b &&
 * c)`, `if (a) { if (b && c) }`, `if (a && b) { if (c) }`, `f_0BA != 0`, `(s & 0x11E) != 0`,
 * `0x11E & s`, `0x11EU`, `(s & 1) == 0`, case 14 braced / double break. */
s16 battle_0402d6(s16 idx)
{
    s16 i;
    BattleUnit *u;

    i = 0;
    u = &g_battle_units[idx];
    for (; i < 5; i++) {
        if (u->abilities[i] == -1) break;
        battle_b_8C2EDB68[i] = 0;
        switch (g_abidata[u->abilities[i]].f_16) {
        case 14:
            if ((g_battle_units[1].status & 1) && g_battle_units[1].f_0BA) battle_b_8C2EDB68[i] = 1;
            if ((g_battle_units[2].status & 1) && g_battle_units[2].f_0BA) battle_b_8C2EDB68[i] = 1;
            break;
        case 12:
            if (!(g_battle_units[0].status & 1) && g_battle_units[0].f_0BA
                && (g_battle_units[0].status & 0x11E)) battle_b_8C2EDB68[i] = 1;
            if (!(g_battle_units[1].status & 1) && g_battle_units[1].f_0BA
                && (g_battle_units[1].status & 0x11E)) battle_b_8C2EDB68[i] = 1;
            if (!(g_battle_units[2].status & 1) && g_battle_units[2].f_0BA
                && (g_battle_units[2].status & 0x11E)) battle_b_8C2EDB68[i] = 1;
            break;
        default:
            battle_b_8C2EDB68[i] = 1;
            break;
        }
    }
    if (u->sealed_ability != -1 && u->sealed_ability >= 0 && u->sealed_ability < 5)
        battle_b_8C2EDB68[u->sealed_ability] = 0;
    if (i >= 5) i = 5;
    return i;
}
/* NEAR 66: the colour pushes match with scalar colour globals (fix2/battle); left: in the five
 * battle_draw_bar calls the ROM copies the cursor rect's y to a register (`mov r0,r2; add r2,r5`)
 * where ours adds r0 directly. Tried: `y + i * 24`, `(s32)` cast, `->y`, plain struct global,
 * s16 parameters, `unsigned int`/`int i`. */
s32 battle_menu_abilities(s32 idx, s8 sel)
{
    char desc[40];
    char text[32];
    s32 unused_20;
    s32 unused_1c;
    s32 i;
    s32 r;
    s32 r2;
    s16 tmp;
    s16 analog;
    s16 played;
    s16 unused_08;
    BattleUnit *u;
    s32 col;

    analog = 0;
    played = 0;
    u = &g_battle_units[idx];
    if (B_8C2EDD72 > 0) {
        B_8C2EDD72--;
        print_text(D_8C08AF04, 160, 312, 1);
        goto draw;
    }
    if (g_pad_work.cur->held & 0x10000) analog = 1;
    if (battle_b_8C2EDD88) goto target;
    if (g_pad_work.cur->pressed & 4) {
        if (u->f_18E == sel) {
            battle_b_8C2EDD88 = 1;
            se_play(0x81);
            battle_b_8C2EDD89 = 1;
        } else if (u->f_18E == sel + 1) {
            battle_b_8C2EDD88 = 1;
            se_play(0x81);
            battle_b_8C2EDD89 = 1;
        } else if (u->mp >= g_abidata[u->abilities[u->f_18E]].f_3E) {
            if (battle_b_8C2EDB68[u->f_18E] != 0) {
                battle_b_8C2EDD88 = 1;
                se_play(0x81);
                battle_b_8C2EDD89 = 1;
            } else {
                se_play(0x83);
            }
        } else {
            se_play(0x83);
        }
    }
    if ((g_pad_work.cur->pressed & 0x200) && battle_b_8C2EDD88 == 0) {
        battle_b_8C2EDB5B ^= 1;
        se_play(0x83);
    }
    if (analog) {
        if ((g_pad_work.cur->held & 0x10) && battle_b_8C2EDD88 == 0) {
            u->f_18E--;
            if (!played) {
                se_play(0x80);
                played = 1;
            }
        } else if ((g_pad_work.cur->held & 0x20) && battle_b_8C2EDD88 == 0) {
            u->f_18E++;
            if (!played) {
                se_play(0x80);
                played = 1;
            }
        }
    } else {
        if ((g_pad_work.cur->repeat & 0x10) && battle_b_8C2EDD88 == 0) {
            u->f_18E--;
            if (!played) {
                se_play(0x80);
                played = 1;
            }
        } else if ((g_pad_work.cur->repeat & 0x20) && battle_b_8C2EDD88 == 0) {
            u->f_18E++;
            if (!played) {
                se_play(0x80);
                played = 1;
            }
        }
    }
    if (u->f_18E > sel + 1) u->f_18E = 0;
    if (u->f_18E < 0) u->f_18E = sel + 1;
    print_text(D_8C08AF04, 160, 312, 1);
target:
    r = battle_menu_item_target(idx, u->f_18E, sel, battle_b_8C2EDD88);
    if (r == 1) {
        u->state = 1;
        battle_b_8C2EDD88 = 0;
        battle_b_8C2EDB5B = 1;
        battle_b_8C2EDD89 = 0;
        return 1;
    } else if (r == 2) {
        battle_b_8C2EDD88 = 0;
        battle_b_8C2EDD89 = 0;
    } else if (r == 3) {
        r2 = battle_045c5a();
        if (r2 == 1) {
            u->state = 13;
            battle_b_8C2EDD88 = 0;
            battle_b_8C2EDB5B = 1;
            battle_b_8C2EDD89 = 0;
            return 1;
        } else if (r2 == 2) {
            battle_b_8C2EDD89 = 0;
            battle_b_8C2EDD88 = 0;
        }
    } else if (r == 4) {
        r2 = battle_045ce2();
        if (r2 == 1) {
            u->state = 23;
            battle_b_8C2EDD88 = 0;
            battle_b_8C2EDB5B = 1;
            battle_b_8C2EDD89 = 0;
            return 1;
        } else if (r2 == 2) {
            battle_b_8C2EDD89 = 0;
            battle_b_8C2EDD88 = 0;
        }
    }
draw:
    if (battle_b_8C2EDB5B) {
        if (u->f_18E < sel) {
            print_text_small_wrapped(util_0742a2(u->abilities[u->f_18E]),
                                     battle_d_8C08ADC4[0].x + 12, battle_d_8C08ADC4[0].y + 12, 1, -1, 8);
            memset(desc, 0, 40);
            memset(text, 0, 30);
            battle_032ae0(g_abidata[u->abilities[u->f_18E]].f_3E, desc);
            sprintf(text, D_8C079160);
            strcat(text, desc);
            battle_03bf78(text, battle_d_8C08ADC4[0].x + 132, battle_d_8C08ADC4[0].y + 36, -1.0f,
                          1.0f, 1.0f, 1.0f, 1.0f, 1);
            memset(text, 0, 30);
            if ((col = battle_target_scope_text(util_0742c8(u->abilities[u->f_18E]), text)) != 0) {
                print_text_small((unsigned short *)text, battle_d_8C08ADC4[0].x + 108,
                                 battle_d_8C08ADC4[0].y + 60, 1, col);
            }
        } else {
            memset(desc, 0, 40);
            if (u->f_18E == sel) {
                strcpy(desc, D_8C08B014[3]);
            } else {
                strcpy(desc, D_8C08B014[2]);
            }
            print_text_small_wrapped((unsigned short *)desc, battle_d_8C08ADC4[0].x + 12,
                                     battle_d_8C08ADC4[0].y + 12, 1, -1, 8);
        }
        battle_draw_bar(battle_d_8C08ADC4[0].x, battle_d_8C08ADC4[0].y, battle_d_8C08ADC4[0].w,
                        battle_d_8C08ADC4[0].h, battle_d_8C08ADC4[0].z,
                        0x80000000, 0x80000000, 0x08000000, 0x08000000);
        battle_03b29c(4, 0);
    }
    if (battle_b_8C2EDB72) return 0;
    for (i = 0; i < sel; i++) {
        tmp = g_abidata[u->abilities[i]].f_14;
        if (u->f_18E == i) {
            if (battle_b_8C2EDB68[i] != 0) {
                if (u->mp >= g_abidata[u->abilities[i]].f_3E) {
                    col = battle_03baa0(g_abidata[u->abilities[i]].id);
                    battle_draw_bar(D_8C08AE00[i].x, D_8C08AE00[i].y, D_8C08AE00[i].w,
                                    D_8C08AE00[i].h, D_8C08AE00[i].z, col, col, col, col);
                    print_text_small(util_07427a(u->abilities[i]), 44, i * 24 + 48, 1, 0xFFD0D0D0);
                } else {
                    print_text_small(util_07427a(u->abilities[i]), 44, i * 24 + 48, 1, 0xFF323232);
                }
            } else {
                print_text_small(util_07427a(u->abilities[i]), 44, i * 24 + 48, 1, 0xFF323232);
            }
            battle_draw_bar(battle_d_8C08ADD0[0].x, i * 24 + battle_d_8C08ADD0[0].y,
                            battle_d_8C08ADD0[0].w, battle_d_8C08ADD0[0].h, battle_d_8C08ADD0[0].z,
                            ARGB(0), ARGB(1),
                            ARGB(2), ARGB(3));
        } else {
            if (battle_b_8C2EDB68[i] != 0) {
                if (u->mp >= g_abidata[u->abilities[i]].f_3E) {
                    col = battle_03baa0(g_abidata[u->abilities[i]].id);
                    battle_draw_bar(D_8C08AE00[i].x, D_8C08AE00[i].y, D_8C08AE00[i].w,
                                    D_8C08AE00[i].h, D_8C08AE00[i].z, col, col, col, col);
                    print_text_small(util_07427a(u->abilities[i]), 44, i * 24 + 48, 1, 0xFFD0D0D0);
                } else {
                    print_text_small(util_07427a(u->abilities[i]), 44, i * 24 + 48, 1, 0xFF323232);
                }
            } else {
                print_text_small(util_07427a(u->abilities[i]), 44, i * 24 + 48, 1, 0xFF323232);
            }
        }
    }
    if (u->f_18E == sel) {
        print_text_small((unsigned short *)D_8C08B014[1], 44, i * 24 + 48, 1, 0xFFD0D0D0);
        if (battle_b_8C2EDD89) {
            B_8C2EDD8A = 1;
            if (B_8C2EDD8A) {
                battle_draw_bar(battle_d_8C08ADD0[0].x, i * 24 + battle_d_8C08ADD0[0].y,
                                battle_d_8C08ADD0[0].w, battle_d_8C08ADD0[0].h, battle_d_8C08ADD0[0].z,
                                ARGB(0), ARGB(1),
                                ARGB(2), ARGB(3));
            }
        } else {
            battle_draw_bar(battle_d_8C08ADD0[0].x, i * 24 + battle_d_8C08ADD0[0].y,
                            battle_d_8C08ADD0[0].w, battle_d_8C08ADD0[0].h, battle_d_8C08ADD0[0].z,
                            ARGB(0), ARGB(1),
                            ARGB(2), ARGB(3));
        }
    } else {
        print_text_small((unsigned short *)D_8C08B014[1], 44, i * 24 + 48, 1, 0xFFD0D0D0);
    }
    if (u->f_18E == sel + 1) {
        print_text_small((unsigned short *)D_8C08B014[0], 44, (i + 1) * 24 + 48, 1, 0xFFD0D0D0);
        if (battle_b_8C2EDD89) {
            if (B_8C2EDD8A ^= 1) {
                battle_draw_bar(battle_d_8C08ADD0[0].x, (i + 1) * 24 + battle_d_8C08ADD0[0].y,
                                battle_d_8C08ADD0[0].w, battle_d_8C08ADD0[0].h, battle_d_8C08ADD0[0].z,
                                ARGB(0), ARGB(1),
                                ARGB(2), ARGB(3));
            }
        } else {
            battle_draw_bar(battle_d_8C08ADD0[0].x, (i + 1) * 24 + battle_d_8C08ADD0[0].y,
                            battle_d_8C08ADD0[0].w, battle_d_8C08ADD0[0].h, battle_d_8C08ADD0[0].z,
                            ARGB(0), ARGB(1),
                            ARGB(2), ARGB(3));
        }
    } else {
        print_text_small((unsigned short *)D_8C08B014[0], 44, (i + 1) * 24 + 48, 1, 0xFFD0D0D0);
    }
    battle_03b29c(6, sel + 1);
    return 0;
}
/* NEAR: instructions match; battle_0442d8 is a bsr while stubs sit between (pool shift). */
s32 battle_menu_item_target(s32 idx, s8 cur, s8 sel, s8 confirm)
{
    s32 r;
    s32 j;
    BattleUnit *u;

    u = &g_battle_units[idx];
    if (confirm != 1) return 0;
    if (cur == sel) return 3;
    if (cur == sel + 1) {
        for (j = 0; j < battle_b_8C2EDB58; j++) {
            if (g_battle_units->roster[j] == -1) break;
        }
        u->action_param[0] = idx;
        u->action_param[1] = j;
        u->f_094 = battle_0325b2(idx);
        return 4;
    }
    switch (battle_b_8C2EDD8B) {
    case 0:
        battle_b_8C2EDDCC = text_center_x((char *)util_07427a(u->abilities[cur]), 11, 640, 24);
        memset(B_8C2EDD8C, 0, 64);
        sprintf(B_8C2EDD8C, D_8C079164, util_07427a(u->abilities[cur]), D_8C08AF30);
        B_8C2EDDCE = battle_b_8C2EDB5B;
        battle_b_8C2EDDD0 = 640;
        B_8C2EDDD2 = (battle_b_8C2EDDD0 - battle_b_8C2EDDCC) / 10;
        battle_b_8C2EDD8B++;
        break;
    case 1:
        battle_b_8C2EDB72 = 1;
        if (battle_b_8C2EDDD0 > battle_b_8C2EDDCC) {
            battle_b_8C2EDDD0 -= B_8C2EDDD2;
        } else {
            battle_b_8C2EDD8B++;
        }
        if (battle_b_8C2EDDD0 < battle_b_8C2EDDCC) battle_b_8C2EDDD0 = battle_b_8C2EDDCC;
        print_text(B_8C2EDD8C, battle_b_8C2EDDD0, 312, 1);
        break;
    case 2:
        battle_b_8C2EDB5B = 0;
        r = battle_0442d8(g_abidata[u->abilities[cur]].f_3A, idx);
        if (r == 1) {
            B_8C2EDDD4 = battle_b_8C2EDDCC * 2 - battle_b_8C2EDDCC - 640;
            battle_b_8C2EDDD0 = battle_b_8C2EDDCC;
            B_8C2EDDD2 = -(B_8C2EDDD4 / 10);
            battle_b_8C2EDD8B++;
            return 0;
        } else if (r == 2) {
            battle_b_8C2EDB72 = 0;
            battle_b_8C2EDD8B = 0;
            battle_b_8C2EDB5B = B_8C2EDDCE;
            return 2;
        }
        print_text(B_8C2EDD8C, battle_b_8C2EDDCC, 312, 1);
        break;
    case 3:
        battle_b_8C2EDB72 = 1;
        if (B_8C2EDDD4 < battle_b_8C2EDDD0) {
            battle_b_8C2EDDD0 -= B_8C2EDDD2;
            print_text(B_8C2EDD8C, battle_b_8C2EDDD0, 312, 1);
        } else {
            battle_b_8C2EDD8B++;
        }
        break;
    case 4:
        battle_b_8C2EDB72 = 1;
        if (u->status & 2) {
            j = u->abilities[battle_rand_percent(0, sel)];
            if (u->mp >= g_abidata[j].f_3E) {
                u->action_id = j;
            } else {
                return 3;
            }
        } else {
            u->action_id = u->abilities[cur];
        }
        battle_b_8C2EDD8B = 0;
        return 1;
    }
    return 0;
}
void battle_0419b2(Task *t)
{
    BtlEscWork *work;
    BattleUnit *u;
    s32 i;
    s32 unused_04;
    s32 unused_00;

    work = t->work;
    battle_b_8C2EB9BC = 0;
    u = &g_battle_units[1];
    if (u->state == 14) return;
    u = &g_battle_units[2];
    if (u->state == 14) return;
    if (file_065d5c() == 0) return;
    for (i = 0; i < 3; i++) g_battle_units[i].state = 20;
    for (i = 3; i < 6; i++) {
        g_battle_units[i].state = 4;
        g_battle_units[i].status = 1;
    }
    if (((BtlFx *)work->panel->obj)->alpha > 0.0f) return;
    for (i = 0; i < 2; i++) {
        if (g_battle_units[3].active[i] == -1) continue;
        if (work->gauge[i] && ((BtlFx *)work->gauge[i]->obj)->alpha > 0.0f) return;
    }
    for (i = 3; i < 6; i++) task_kill((Task *)g_battle_units[i].f_190);
    for (i = 0; i < 6; i++) task_kill((Task *)g_battle_reserve_enemy[i].f_190);
    task_kill(work->panel);
    for (i = 0; i < 2; i++) task_kill(work->gauge[i]);
    task_kill(work->f_1C);
    for (i = 0; i < 2; i++) task_kill(work->f_20[i]);
    if (battle_b_8C2EBA54.fx) task_kill(battle_b_8C2EBA54.fx);
    battle_044404(g_battle_units, &g_battle_units[1], 0, 0);
    battle_044404(g_battle_units, &g_battle_units[2], 1, 0);
    battle_044404(g_battle_units, &g_battle_reserve_party[0], 0, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[1], 1, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[2], 2, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[3], 3, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[4], 4, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[5], 5, 1);
    g_battle_units[0].status = battle_044560(&g_battle_units[0]);
    gamedata_04b61a(g_battle_units[0].hp, g_battle_units[0].status, g_battle_units[0].exp);
    t->update = battle_st_end;
}
void battle_st_escape(Task *t)
{
    BtlEscWork *work;
    BattleUnit *u;
    s32 i;
    s32 unused_08;
    s32 unused_04;
    s32 x;

    work = t->work;
    x = text_center_x(D_8C08AF9C[4], 0, 640, 24);
    print_text(D_8C08AF9C[4], x, 312, 1);
    battle_b_8C2EB9BC = 0;
    u = &g_battle_units[4];
    if (u->state == 14) return;
    u = &g_battle_units[5];
    if (u->state == 14) return;
    if (file_065d5c() == 0) return;
    for (i = 0; i < 3; i++) g_battle_units[i].state = 20;
    for (i = 3; i < 6; i++) {
        g_battle_units[i].state = 4;
        g_battle_units[i].status = 1;
    }
    if (((BtlFx *)work->panel->obj)->alpha > 0.0f) return;
    for (i = 0; i < 2; i++) {
        if (g_battle_units[3].active[i] == -1) continue;
        if (work->gauge[i] && ((BtlFx *)work->gauge[i]->obj)->alpha > 0.0f) return;
    }
    for (i = 3; i < 6; i++) task_kill((Task *)g_battle_units[i].f_190);
    for (i = 0; i < 6; i++) task_kill((Task *)g_battle_reserve_enemy[i].f_190);
    task_kill(work->panel);
    for (i = 0; i < 2; i++) task_kill(work->gauge[i]);
    task_kill(work->f_1C);
    for (i = 0; i < 2; i++) task_kill(work->f_20[i]);
    if (battle_b_8C2EBA54.fx) task_kill(battle_b_8C2EBA54.fx);
    battle_044404(g_battle_units, &g_battle_units[1], 0, 0);
    battle_044404(g_battle_units, &g_battle_units[2], 1, 0);
    battle_044404(g_battle_units, &g_battle_reserve_party[0], 0, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[1], 1, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[2], 2, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[3], 3, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[4], 4, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[5], 5, 1);
    g_battle_units[0].status = battle_044560(&g_battle_units[0]);
    gamedata_04b61a(g_battle_units[0].hp, g_battle_units[0].status, g_battle_units[0].exp);
    t->update = battle_st_end;
}
void battle_st_victory(Task *t)
{
    BtlEscWork *work;
    s32 i;
    s32 unused_04;
    s32 r;

    work = t->work;
    battle_b_8C2EB9BC = 0;
    if (file_065d5c() == 0) return;
    for (i = 4; i < 6; i++) {
        if (!(g_battle_units[i].status & 1)) {
            g_battle_units[i].state = 4;
            g_battle_units[i].status = 1;
        }
    }
    if (((BtlFx *)work->panel->obj)->alpha > 0.0f) return;
    for (i = 0; i < 2; i++) {
        if (g_battle_units[3].active[i] == -1) continue;
        if (work->gauge[i] && work->gauge[i]->kill != 1
            && ((BtlFx *)work->gauge[i]->obj)->alpha > 0.0f) return;
    }
    if (B_8C2EDB74 >= 1.0f) {
        for (i = 3; i < 6; i++) task_kill((Task *)g_battle_units[i].f_190);
    }
    if ((B_8C2EDB74 -= 0.04f) > 0.0f) return;
    task_kill(work->panel);
    for (i = 0; i < 2; i++) task_kill(work->gauge[i]);
    if (battle_b_8C2EBA54.fx) task_kill(battle_b_8C2EBA54.fx);
    battle_044404(g_battle_units, &g_battle_units[1], 0, 0);
    battle_044404(g_battle_units, &g_battle_units[2], 1, 0);
    battle_044404(g_battle_units, &g_battle_reserve_party[0], 0, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[1], 1, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[2], 2, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[3], 3, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[4], 4, 1);
    battle_044404(g_battle_units, &g_battle_reserve_party[5], 5, 1);
    if (battle_b_8C2EB9E0.id != 34 && battle_b_8C2EB9E0.id != 42 && battle_b_8C2EB9E0.id != 110) {
        gd_money_add(B_8C2EDB54);
        t->update = battle_st_rewards;
        battle_b_8C2EDDD6 = -1;
        memset(battle_b_8C2EDDDE, 0, 20);
        switch (g_battle_units[0].mood) {
        case 1:
            break;
        case 2:
            r = battle_rand_percent(0, 100);
            if (r < 5) {
                r = battle_rand_percent(0, 3);
                battle_b_8C2EDDD6 = battle_b_8C6F4880[battle_b_8C2EDB4E].drops[r];
                gd_item_add(battle_b_8C2EDDD6, 1);
                strcpy(battle_b_8C2EDDDE, (char *)g_itemdata[battle_b_8C2EDDD6].name);
            }
            break;
        case 3:
            r = battle_rand_percent(0, 100);
            if (r < 10) {
                r = battle_rand_percent(0, 3);
                battle_b_8C2EDDD6 = battle_b_8C6F4880[battle_b_8C2EDB4E].drops[r];
                gd_item_add(battle_b_8C2EDDD6, 1);
                strcpy(battle_b_8C2EDDDE, (char *)g_itemdata[battle_b_8C2EDDD6].name);
            }
            break;
        case 4:
            r = battle_rand_percent(0, 100);
            if (r < 50) {
                r = battle_rand_percent(0, 3);
                battle_b_8C2EDDD6 = battle_b_8C6F4880[battle_b_8C2EDB4E].drops[r];
                gd_item_add(battle_b_8C2EDDD6, 1);
                strcpy(battle_b_8C2EDDDE, (char *)g_itemdata[battle_b_8C2EDDD6].name);
            }
            break;
        case 5:
            r = battle_rand_percent(0, 3);
            battle_b_8C2EDDD6 = battle_b_8C6F4880[battle_b_8C2EDB4E].drops[r];
            gd_item_add(battle_b_8C2EDDD6, 1);
            strcpy(battle_b_8C2EDDDE, (char *)g_itemdata[battle_b_8C2EDDD6].name);
            break;
        }
        g_battle_units[0].status = battle_044560(&g_battle_units[0]);
        gamedata_04b61a(g_battle_units[0].hp, g_battle_units[0].status, g_battle_units[0].exp);
    } else {
        g_battle_units[0].status = battle_044560(&g_battle_units[0]);
        gamedata_04b61a(g_battle_units[0].hp, g_battle_units[0].status, g_battle_units[0].exp);
        t->update = battle_st_end;
    }
}
/* NEAR: instructions match; battle_044d0c/battle_044df4 are bsr while stubs sit between. */
void battle_st_rewards(Task *t)
{
    char num[8];
    s8 a;
    s8 b;

    a = battle_b_8C6F4880[battle_b_8C2EDB4E].f_56;
    b = battle_b_8C6F4880[battle_b_8C2EDB4E].f_57;
    memset(B_8C2EDDD8, -1, 6);
    if (b != 7) {
        memset(battle_b_8C2EDDF3, 0, 64);
        memset(battle_b_8C2EDE33, 0, 64);
        memset(battle_b_8C2EDE73, 0, 64);
        battle_044d0c(b);
        memset(B_8C2EDEBF, -1, 3);
        B_8C2EDDD8[0] = battle_044df4(battle_b_8C2EDB4E, g_battle_units[0].f_122, a, &B_8C2EDEBF[0]);
        battle_037742(B_8C2EDEBF[0], battle_b_8C2EDDF3);
        memset(num, 0, 8);
        battle_0329aa(B_8C2EDDD8[0], num);
        strcat(battle_b_8C2EDDF3, D_8C08AFF0[0]);
        strcat(battle_b_8C2EDDF3, num);
        gd_item_add(B_8C2EDEBF[0] + 111, B_8C2EDDD8[0]);
        B_8C2EDDD8[1] = battle_044df4(battle_b_8C2EDB4E, g_battle_units[0].f_122, a, &B_8C2EDEBF[1]);
        if (B_8C2EDDD8[1] != -1) {
            battle_037742(B_8C2EDEBF[1], battle_b_8C2EDE33);
            memset(num, 0, 8);
            battle_0329aa(B_8C2EDDD8[1], num);
            strcat(battle_b_8C2EDE33, D_8C08AFF0[0]);
            strcat(battle_b_8C2EDE33, num);
            gd_item_add(B_8C2EDEBF[1] + 111, B_8C2EDDD8[1]);
            B_8C2EDDD8[2] = battle_044df4(battle_b_8C2EDB4E, g_battle_units[0].f_122, a, &B_8C2EDEBF[2]);
            if (B_8C2EDDD8[2] != -1) {
                battle_037742(B_8C2EDEBF[2], battle_b_8C2EDE73);
                memset(num, 0, 8);
                battle_0329aa(B_8C2EDDD8[2], num);
                strcat(battle_b_8C2EDE73, D_8C08AFF0[0]);
                strcat(battle_b_8C2EDE73, num);
                gd_item_add(B_8C2EDEBF[2] + 111, B_8C2EDDD8[2]);
            }
        }
        t->update = battle_st_rewards_show;
    } else {
        t->update = battle_st_rewards_items;
    }
}
void battle_st_rewards_show(Task *t)
{
    s16 x;
    s16 unused_00;

    switch (battle_b_8C2EDDF2) {
    case 0:
        if (B_8C2EDDD8[1] == -1) {
            battle_b_8C2EDEC2 = 640;
            B_8C2EDEC4 = 184;
        } else if (B_8C2EDDD8[2] == -1) {
            battle_b_8C2EDEC2 = 640;
            B_8C2EDEC4 = 184;
            battle_b_8C2EDEC6 = 640;
            B_8C2EDEC8 = 232;
        } else {
            battle_b_8C2EDEC2 = 640;
            B_8C2EDEC4 = 184;
            battle_b_8C2EDEC6 = 640;
            B_8C2EDEC8 = 232;
            battle_b_8C2EDECA = 640;
            B_8C2EDECC = 280;
        }
        battle_b_8C2EDED0 = 0.0f;
        battle_b_8C2EDDF2++;
        break;
    case 1:
        if (battle_b_8C2EDED0 >= 0.0f) battle_b_8C2EDEC2 -= 32;
        if (battle_b_8C2EDED0 >= 0.5f) battle_b_8C2EDEC6 -= 32;
        if (battle_b_8C2EDED0 >= 1.0f) battle_b_8C2EDECA -= 32;
        battle_b_8C2EDED0 += 0.5f;
        if (battle_b_8C2EDED0 >= 1.0f) battle_b_8C2EDED0 = 1.0f;
        if (battle_b_8C2EDEC2 <= 144) {
            battle_b_8C2EDEC2 = 144;
            if (B_8C2EDDD8[1] == -1 && B_8C2EDDD8[2] == -1) battle_b_8C2EDDF2++;
        }
        if (battle_b_8C2EDEC6 <= 144) {
            battle_b_8C2EDEC6 = 144;
            if (B_8C2EDDD8[1] != -1 && B_8C2EDDD8[2] == -1) battle_b_8C2EDDF2++;
        }
        if (battle_b_8C2EDECA <= 144) {
            battle_b_8C2EDECA = 144;
            if (B_8C2EDDD8[2] != -1) battle_b_8C2EDDF2++;
        }
        break;
    case 2:
        if (g_pad_work.cur->pressed & 4) {
            battle_b_8C2EDED0 = 0.0f;
            battle_b_8C2EDDF2++;
            se_play(0x81);
        }
        break;
    case 3:
        if (battle_b_8C2EDED0 >= 0.0f) battle_b_8C2EDEC2 += 96;
        if (battle_b_8C2EDED0 >= 0.5f) battle_b_8C2EDEC6 += 96;
        if (battle_b_8C2EDED0 >= 1.0f) battle_b_8C2EDECA += 96;
        battle_b_8C2EDED0 += 0.5f;
        if (battle_b_8C2EDED0 >= 1.0f) battle_b_8C2EDED0 = 1.0f;
        if (battle_b_8C2EDEC2 >= 640) {
            battle_b_8C2EDEC2 = 660;
            if (B_8C2EDDD8[1] == -1 && B_8C2EDDD8[2] == -1) battle_b_8C2EDDF2++;
        }
        if (battle_b_8C2EDEC6 >= 640) {
            battle_b_8C2EDEC6 = 660;
            if (B_8C2EDDD8[1] != -1 && B_8C2EDDD8[2] == -1) battle_b_8C2EDDF2++;
        }
        if (battle_b_8C2EDECA >= 640) {
            battle_b_8C2EDECA = 660;
            if (B_8C2EDDD8[2] != -1) battle_b_8C2EDDF2++;
        }
        break;
    case 4:
        t->update = battle_st_rewards_items;
        battle_b_8C2EDDF2 = 0;
        break;
    }
    x = battle_03b6f4(battle_b_8C2EDEC2, B_8C2EDEC4, 352, 34, -4, battle_b_8C2EDDF3);
    sprite_create_c(menu_0591bc(B_8C2EDEBF[0] + 111), x - 28, B_8C2EDEC4 + 4, -2.0f);
    if (B_8C2EDDD8[1] != -1) {
        x = battle_03b6f4(battle_b_8C2EDEC6, B_8C2EDEC8, 352, 34, -4, battle_b_8C2EDE33);
        sprite_create_c(menu_0591bc(B_8C2EDEBF[1] + 111), x - 28, B_8C2EDEC8 + 4, -2.0f);
    }
    if (B_8C2EDDD8[2] != -1) {
        x = battle_03b6f4(battle_b_8C2EDECA, B_8C2EDECC, 352, 34, -4, battle_b_8C2EDE73);
        sprite_create_c(menu_0591bc(B_8C2EDEBF[2] + 111), x - 28, B_8C2EDECC + 4, -2.0f);
    }
}
void battle_st_rewards_items(Task *t)
{
    BtlEscWork *work;
    s32 i;
    s32 x;

    work = t->work;
    switch (battle_b_8C2EDDF2) {
    case 0:
        battle_b_8C2EDEE0 = 0.0f;
        battle_b_8C2EDED4 = 640;
        B_8C2EDED6 = 184;
        if (battle_b_8C2EDDD6 != -1) {
            battle_b_8C2EDED8 = 640;
            B_8C2EDEDA = 232;
            battle_b_8C2EDEDC = 640;
            B_8C2EDEDE = 280;
        } else {
            battle_b_8C2EDEDC = 640;
            B_8C2EDEDE = 232;
        }
        memset(battle_b_8C2EDDF3, 0, 64);
        memset(battle_b_8C2EDE73, 0, 64);
        battle_0329aa(B_8C2EDB54, battle_b_8C2EDE73);
        strcpy(B_8C2EDEB3, D_8C08AFF0[1]);
        strcpy(battle_b_8C2EDDF3, battle_b_8C2EDE73);
        if (battle_b_8C2EDDD6 != -1) {
            memset(battle_b_8C2EDE33, 0, 64);
            strcpy(battle_b_8C2EDE33, battle_b_8C2EDDDE);
        }
        memset(battle_b_8C2EDE73, 0, 64);
        battle_0329aa(battle_b_8C2EDB50, battle_b_8C2EDE73);
        strcpy(B_8C2EDEB7, D_8C08AFF0[2]);
        g_battle_units[0].exp += battle_b_8C2EDB50;
        battle_b_8C2EDDF2++;
        break;
    case 1:
        if (battle_b_8C2EDEE0 >= 0.0f) {
            battle_b_8C2EDED4 -= 32;
            if (battle_b_8C2EDED4 <= 144) battle_b_8C2EDED4 = 144;
        }
        if (battle_b_8C2EDEE0 >= 0.5f) {
            battle_b_8C2EDED8 -= 32;
            if (battle_b_8C2EDED8 <= 144) battle_b_8C2EDED8 = 144;
        }
        if (battle_b_8C2EDEE0 >= 1.0f) {
            battle_b_8C2EDEDC -= 32;
            if (battle_b_8C2EDEDC <= 144) {
                battle_b_8C2EDEDC = 144;
                battle_b_8C2EDDF2++;
            }
        }
        battle_b_8C2EDEE0 += 0.5f;
        if (battle_b_8C2EDEE0 >= 1.0f) battle_b_8C2EDEE0 = 1.0f;
        break;
    case 2:
        if (g_pad_work.cur->pressed & 4) {
            battle_b_8C2EDED4 = 144;
            battle_b_8C2EDED8 = 144;
            battle_b_8C2EDEDC = 144;
            battle_b_8C2EDDF2++;
            battle_b_8C2EDEE0 = 0.0f;
            se_play(0x81);
        }
        break;
    case 3:
        if (battle_b_8C2EDEE0 >= 0.0f) {
            battle_b_8C2EDED4 += 96;
            if (battle_b_8C2EDED4 >= 640) battle_b_8C2EDED4 = 660;
        }
        if (battle_b_8C2EDEE0 >= 0.5f) {
            battle_b_8C2EDED8 += 96;
            if (battle_b_8C2EDED8 >= 640) battle_b_8C2EDED8 = 660;
        }
        if (battle_b_8C2EDEE0 >= 1.0f) {
            battle_b_8C2EDEDC += 96;
            if (battle_b_8C2EDEDC >= 640) {
                battle_b_8C2EDEDC = 660;
                for (i = 0; i < 3; i++) g_battle_units[i].state = 20;
                battle_b_8C2EDDF2++;
            }
        }
        battle_b_8C2EDEE0 += 0.5f;
        if (battle_b_8C2EDEE0 >= 1.0f) battle_b_8C2EDEE0 = 1.0f;
        break;
    case 4:
        battle_b_8C2EDEE0 -= 0.08f;
        if (battle_b_8C2EDEE0 <= 0.0f) {
            battle_b_8C2EDEE0 = 0.0f;
            task_kill(work->f_1C);
            for (i = 0; i < 2; i++) task_kill(work->f_20[i]);
            battle_b_8C2EDDF2++;
        }
        break;
    case 5:
        t->update = battle_st_exp;
        battle_b_8C2EDDF2 = 0;
        break;
    }
    battle_03b7f8(battle_b_8C2EDED4, B_8C2EDED6, 352, 34, -4, battle_b_8C2EDDF3, B_8C2EDEB3);
    if (battle_b_8C2EDDD6 != -1) {
        x = battle_03b6f4(battle_b_8C2EDED8, B_8C2EDEDA, 352, 34, -4, battle_b_8C2EDE33);
        sprite_create_c(menu_0591bc(battle_b_8C2EDDD6), x - 28, B_8C2EDEDA + 4, -2.0f);
    }
    battle_03b93c(battle_b_8C2EDEDC, B_8C2EDEDE, 352, 34, -4, battle_b_8C2EDE73, B_8C2EDEB7);
}
/* NEAR 5 (and battle_st_exp NEAR 6): r1/r2 swapped from the first instruction -- the register
 * state SHC carries in from the previous function. EQUIV after a stand-in predecessor
 * `extern char g1; void f(void) { g1++; }`; not reproduced by battle_st_rewards_items (MATCH). */
void battle_st_exp_wait(Task *t)
{
    if (B_8C2EDB80) t->update = battle_st_end;
}
void battle_st_exp(Task *t)
{
    B_8C2EDB80 = 0;
    gd_exp_add(battle_b_8C2EDB50);
    levelup_create(&B_8C2EDB80);
    t->update = battle_st_exp_wait;
}
void battle_st_end(Task *t)
{
    BtlFade *work;

    work = t->work;
    battle_b_8C2EB9BC = 0;
    t->update = battle_st_fadeout;
    work->level = 0.0f;
    work->step = 0.016666668f;
    work->task->update = battle_02e388;
}
void battle_st_gameover(Task *t)
{
    BtlEscWork *work;
    s32 i;

    work = t->work;
    battle_b_8C2EDF40 -= 4;
    if (battle_b_8C2EDF40 < 0) battle_b_8C2EDF40 = 0;
    bgm_volume_fade(2, battle_b_8C2EDF40, 0);
    if (file_065d5c() == 0) return;
    if (B_8C2EDB74 >= 1.0f) {
        for (i = 3; i < 6; i++) task_kill((Task *)g_battle_units[i].f_190);
        for (i = 0; i < 6; i++) task_kill((Task *)g_battle_reserve_enemy[i].f_190);
        tex_slot_free(32);
        B_8C2EC730 = tex_slot_load_afs(8, 14, 32);
        B_8C2EC734 = tex_slot_load_afs(8, 15, 47);
        sprite_anims_bind_b(47);
        g_battle_units[0].state = 20;
        g_battle_units[1].state = 20;
        g_battle_units[2].state = 20;
    }
    B_8C2EDF28.x0 = 0, B_8C2EDF28.y0 = 0, B_8C2EDF28.x1 = 640, B_8C2EDF28.y1 = 480;
    if (B_8C2EDF38 < 0xFF000000) B_8C2EDF38 += 0x08000000;
    draw_rect_4color(&B_8C2EDF28, 0.0f, B_8C2EDF38, B_8C2EDF38, B_8C2EDF38, B_8C2EDF38);
    if ((B_8C2EDB74 -= 0.02f) > 0.0f) return;
    if (file_load_done(B_8C2EC730) == 0) return;
    if (file_load_done(B_8C2EC734) == 0) return;
    task_kill(work->panel);
    for (i = 0; i < 2; i++) task_kill(work->gauge[i]);
    task_kill(work->f_1C);
    for (i = 0; i < 2; i++) task_kill(work->f_20[i]);
    if (battle_b_8C2EBA54.fx) task_kill(battle_b_8C2EBA54.fx);
    strcpy(B_8C2EDEEC, D_8C08AFB0);
    battle_b_8C2EDEE8 = text_center_x(B_8C2EDEEC, 0, 640, 48);
    B_8C2EDEEA = 0;
    B_8C2EDEE4 = 0;
    battle_b_8C2EDF3C = 0.0f;
    memset(B_8C2EDF0A, 0, 30);
    t->update = battle_gameover_draw;
    battle_b_8C2EDEE8 = 180;
    battle_b_8C2EDEE8 += 8;
    battle_0438b0(battle_b_8C2EDEE8, 204, 48, 20);
    battle_0438b0(battle_b_8C2EDEE8 + 40, 204, 49, 30);
    battle_0438b0(battle_b_8C2EDEE8 + 80, 204, 50, 40);
    battle_0438b0(battle_b_8C2EDEE8 + 160, 204, 51, 50);
    battle_0438b0(battle_b_8C2EDEE8 + 200, 204, 52, 60);
    battle_0438b0(battle_b_8C2EDEE8 + 240, 204, 53, 70);
    bgm_stop(2);
    battle_b_8C2EDF40 = 0;
    sound_06f1fc(11, 2);
    bgm_volume_fade(2, battle_b_8C2EDF40, 0);
}
void battle_gameover_fadeout(Task *t)
{
    battle_b_8C2EDF40 -= 20;
    if (battle_b_8C2EDF40 < 0) battle_b_8C2EDF40 = 0;
    bgm_volume_fade(2, battle_b_8C2EDF40, 0);
    draw_rect_4color(&B_8C2EDF28, -3.0f, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
    if (--t->user_int > 0) return;
    bgm_stop(2);
    g_soft_reset = 1;
}
/* NEAR: instructions match; battle_0451de is a bsr while stubs sit between. */
void battle_gameover_draw(Task *t)
{
    void *work;

    work = t->work;
    battle_b_8C2EDF40 += 10;
    if (battle_b_8C2EDF40 > 255) battle_b_8C2EDF40 = 255;
    bgm_volume_fade(2, battle_b_8C2EDF40, 0);
    draw_rect_4color(&B_8C2EDF28, -3.0f, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
    battle_0451de(32, 0, 0.0f, 0.0f, -2.0f, 2.5f, 2.5f, 0.0f, battle_b_8C2EDF3C);
    if (B_8C2EDEE4 >= 300) {
        battle_b_8C2EDF3C -= 0.1f;
        if (battle_b_8C2EDF3C < 0.0f) {
            battle_b_8C2EDF3C = 0.0f;
            B_8C2EDEE4 = 0;
            B_8C2EDB64 = 2;
            t->update = battle_gameover_fadeout;
            t->user_int = 10;
        }
    } else if (B_8C2EDB64 != 2) {
        battle_b_8C2EDF3C += 1.0f / 10.0f;
        if (battle_b_8C2EDF3C > 0.5f) battle_b_8C2EDF3C = 0.5f;
        B_8C2EDEE4++;
        if (++B_8C2EDB66 > 180) B_8C2EDB64 = 1;
    }
}
/* NEAR (and battle_0437c0): instructions match; battle_0451de is a bsr while stubs sit between. */
void battle_0436e8(Task *t)
{
    BtlLetter *w;
    f32 x;
    f32 y;
    f32 sx;
    f32 sy;
    f32 a;
    s32 unused_00[4];

    w = t->work;
    if (*w->state == 2) task_kill(t);
    x = w->x;
    y = w->y;
    sx = w->sx;
    sy = w->sy;
    a = w->alpha;
    if (w->delay > 0) {
        w->delay--;
    } else {
        w->alpha -= 1.0f / 20.0f;
    }
    if (w->alpha < 0.0f) w->alpha = 0.0f;
    if (w->alpha > 1.0f) w->alpha = 1.0f;
    battle_0451de(w->spr, 0, x, y, 0.0f, 1.25f, 1.25f, 0.0f, a);
}
void battle_0437c0(Task *t)
{
    BtlLetter *w;
    f32 x;
    f32 y;
    f32 sx;
    f32 sy;
    f32 a;
    s32 unused_00[4];

    w = t->work;
    if (w->delay > 0) {
        w->delay--;
        return;
    }
    if (*w->state == 1) {
        w->delay = w->delay0 - 10;
        if (w->delay < 0) w->delay = 0;
        t->update = battle_0436e8;
    }
    x = w->x;
    y = w->y;
    sx = w->sx;
    sy = w->sy;
    a = w->alpha;
    w->alpha += 1.0f / 50.0f;
    if (w->alpha < 0.0f) w->alpha = 0.0f;
    if (w->alpha > 1.0f) w->alpha = 1.0f;
    battle_0451de(w->spr, 0, x, y, 0.0f, 1.25f, 1.25f, 0.0f, a);
}
Task *battle_0438b0(s32 x, s32 y, s32 spr, s32 delay)
{
    Task *t;
    BtlLetter *w;

    t = task_create(4, 44, battle_0437c0, 0, 9, 0, 3, 0);
    if (t == 0) return 0;
    w = t->work;
    w->state = &B_8C2EDB64;
    w->spr = spr;
    w->x = x;
    w->y = y;
    w->alpha = 0.0f;
    w->sx = 1.0f;
    w->sy = 1.0f;
    w->delay = delay;
    w->delay0 = delay;
    return t;
}
s32 battle_043960(s32 idx)
{
    BattleUnit *u;
    s32 i;
    s32 found;

    u = &g_battle_units[idx];
    found = 0;
    for (i = 0; i < 6; i++) {
        if (g_battle_units[i].state != 4 && g_battle_units[i].f_0BA != 1) continue;
        if (g_battle_units[i].state == 25) { found = 1; break; }
        if (g_battle_units[i].state == 4) { found = 1; break; }
        if (g_battle_units[i].state == 23) { found = 1; break; }
        if (g_battle_units[i].state == 26) { found = 1; break; }
        if (g_battle_units[i].state == 19) { found = 1; break; }
        if (g_battle_units[i].pending_hit != 0) { found = 1; break; }
        if (g_battle_units[i].rage != 0) { found = 1; break; }
        if (g_battle_units[i].power_down != 0) { found = 1; break; }
    }
    if (found) return 0;
    for (i = 1; i < 3; i++) {
        if (g_battle_units[i].state == 21 || g_battle_units[i].state == 19) return 0;
    }
    for (i = 4; i < 6; i++) {
        if (g_battle_units[i].state == 21 || g_battle_units[i].state == 19) return 0;
    }
    battle_status_tick_b(u);
    battle_status_tick_c(u);
    if (u->status & 1) {
        if (battle_b_8C2EC7AE == 0 && battle_b_8C2EB9B0[0] == 0 && battle_b_8C2EB9B0[1] == 0
            && battle_b_8C2EB9B0[2] == 0 && battle_b_8C2EB9B0[3] == 0 && battle_b_8C2EB9B0[4] == 0
            && battle_b_8C2EBA50 != 0 && battle_b_8C2EB9B0[7] == 0 && battle_b_8C2EB9C0 == 0
            && B_8C2EBA5C == 0 && battle_b_8C2EBA5C[1] == 0 && !battle_b_8C2EBA5C[2]) {
            battle_b_8C2EC664++;
            battle_033630();
            u->f_0C0 = 0;
            u->f_0CA = 0;
            u->f_030 = 0;
            g_battle_units[0].f_030 = 0;
            return 1;
        }
    } else if (u->status & 8) {
        if (battle_b_8C2EC7AE == 0 && battle_b_8C2EB9B0[0] == 0 && battle_b_8C2EB9B0[1] == 0
            && battle_b_8C2EB9B0[2] == 0 && battle_b_8C2EB9B0[3] == 0 && battle_b_8C2EB9B0[4] == 0
            && battle_b_8C2EBA50 != 0 && battle_b_8C2EB9B0[7] == 0 && battle_b_8C2EB9C0 == 0
            && B_8C2EBA5C == 0 && battle_b_8C2EBA5C[1] == 0 && !battle_b_8C2EBA5C[2]) {
            battle_b_8C2EC664++;
            battle_033630();
            u->f_0C0 = 0;
            u->f_0CA = 0;
            u->f_030 = 0;
            g_battle_units[0].f_030 = 0;
            return 1;
        }
    }
    if (u->state == 9 || u->state == 18) return 0;
    if (u->phase == 0) {
        u->state = 9;
        u->f_0CA = 1;
    } else if (u->phase == 3 || u->state == 27) {
        u->f_000 = 0;
        if (!battle_b_8C2EC7AE && battle_b_8C2EB9B0[0] == 0 && battle_b_8C2EB9B0[1] == 0
            && battle_b_8C2EB9B0[2] == 0 && battle_b_8C2EB9B0[3] == 0 && battle_b_8C2EB9B0[4] == 0
            && battle_b_8C2EBA50 && battle_b_8C2EB9B0[7] == 0 && !battle_b_8C2EB9C0
            && B_8C2EBA5C == 0 && battle_b_8C2EBA5C[1] == 0 && !battle_b_8C2EBA5C[2]) {
            battle_b_8C2EC664++;
            battle_033630();
            u->f_0C0 = 0;
            u->f_0CA = 0;
            u->f_030 = 0;
            return 1;
        }
    }
    return 0;
}
void battle_043e40(s16 side)
{
    s32 i;

    for (i = 0; i < battle_b_8C2EDB58; i++) {
        if (g_battle_units[side].roster[i] != -1) battle_043e98(i, side);
    }
}
void battle_043e98(s16 slot, s16 side)
{
    BattleUnit *u;
    s16 n;

    if (side == 0) {
        u = &g_battle_reserve_party[slot];
    } else {
        u = &g_battle_reserve_enemy[slot];
    }
    u->guarding = 0;
    if (!(u->status & 1) && !(u->status & 0x20)) {
        u->status = 0;
        u->poison_dose = 0;
        u->f_0C8 = 0;
        u->sealed_ability = -1;
        n = battle_03c00c(u, 0);
        u->hp += n;
        u->f_0F8 += battle_03a340(n, u->hp_max, 88);
        if (u->f_0F8 > 88.0f) u->f_0F8 = 88.0f;
        if (u->hp > u->hp_max) u->hp = u->hp_max;
        n = battle_03c00c(u, 1);
        u->mp += n;
        u->f_0FC += battle_03a340(n, u->mp_max, 88);
        if (u->f_0FC > 88.0f) u->f_0FC = 88.0f;
        if (u->mp > u->mp_max) u->mp = u->mp_max;
        u->atk = u->f_012;
        u->def = u->f_014;
        u->spd = u->f_016;
        u->f_104 = u->f_100;
        u->stat_resist = u->f_102;
    }
}
s32 battle_044058(BattleUnit *u, s8 sel)
{
    if ((u->status & 0x100) && sel == 1) return 1;
    if ((u->status & 0x100) && sel == 2) return 1;
    return 0;
}
s16 battle_0440a8(s16 id, s16 mode)
{
    s16 i;

    if (mode == 0) {
        for (i = 0; i < 6; i++) {
            if (menu_b_8C2EDFB0.minds[menu_b_8C2EDFB0.roster[i]].id == id) break;
        }
    } else {
        for (i = 0; i < 66; i++) {
            if (menu_b_8C2EDFB0.minds[i].id == id) break;
        }
    }
    return i;
}
s16 battle_044138(s16 kind, s16 idx, s16 type)
{
    s16 r;

    switch (kind) {
    case 10:
        r = battle_02e41c(6, idx);
        battle_b_8C2EDB72 = 1;
        break;
    case 11:
        r = battle_02e41c(7, idx);
        battle_b_8C2EDB72 = 1;
        break;
    case 14:
        r = battle_02e41c(2, idx);
        battle_b_8C2EDB72 = 1;
        break;
    case 12:
        r = battle_02f122(8, idx);
        battle_b_8C2EDB72 = 1;
        break;
    case 13:
        r = battle_02f122(2, idx);
        battle_b_8C2EDB72 = 1;
        break;
    case 0:
        r = battle_02eb2a(3, idx);
        break;
    case 1:
        if (type != 14) {
            r = battle_02e41c(4, idx);
        } else {
            r = battle_02f8b0(4, idx);
        }
        break;
    case 4:
        if (type != 14) {
            r = battle_02e41c(1, idx);
        } else {
            r = battle_02f8b0(1, idx);
        }
        break;
    case 2:
        r = battle_02f122(5, idx);
        break;
    case 3:
        r = battle_02f122(1, idx);
        break;
    default:
        r = battle_02eb2a(1, idx);
        break;
    }
    return r;
}
s16 battle_0442d8(s16 kind, s16 idx)
{
    s16 r;

    switch (kind) {
    case 10:
        r = battle_02e41c(6, idx);
        break;
    case 11:
        r = battle_02e41c(7, idx);
        break;
    case 14:
        r = battle_02e41c(2, idx);
        break;
    case 12:
        r = battle_02f122(8, idx);
        break;
    case 13:
        r = battle_02f122(2, idx);
        break;
    case 0:
        r = battle_02eb2a(1, idx);
        break;
    case 1:
        r = battle_02eb2a(1, idx);
        break;
    case 4:
        r = battle_02eb2a(1, idx);
        break;
    case 2:
        r = battle_02f122(5, idx);
        break;
    case 3:
        r = battle_02f122(1, idx);
        break;
    case 21:
    default:
        r = 2;
        break;
    }
    battle_b_8C2EDB72 = 1;
    return r;
}
void battle_044404(BattleUnit *a, BattleUnit *b, s16 slot, s16 reserve)
{
    s16 idx;

    if (reserve == 0) {
        if (a->active[slot] != -1) {
            b->status = battle_044560(b);
            idx = battle_0440a8(a->active[slot], 0);
            gamedata_04c710(menu_b_8C2EDFB0.roster[idx], b->hp, b->mp);
            gamedata_04c6ca(menu_b_8C2EDFB0.roster[idx], b->status);
            idx = battle_0440a8(a->active[slot], 1);
            menu_b_8C2EDFB0.field_minds[slot] = idx;
        } else {
            menu_b_8C2EDFB0.field_minds[slot] = -1;
        }
    } else {
        if (a->roster[slot] != -1) {
            b->status = battle_044560(b);
            idx = battle_0440a8(a->roster[slot], 0);
            gamedata_04c710(menu_b_8C2EDFB0.roster[idx], b->hp, b->mp);
            gamedata_04c6ca(menu_b_8C2EDFB0.roster[idx], b->status);
        }
    }
}
u32 battle_044560(BattleUnit *u)
{
    u32 r;

    r = 0;
    if (u->status & 0x200) {
        r = 0x200;
    } else if (u->status & 0x400) {
        r = 0x400;
    } else if (u->status & 0x800) {
        r = 0x200;
    } else if (u->status & 0x1000) {
        r = 0x400;
    } else if (u->status & 0x2000) {
        r = 0x200;
    } else if (u->status & 0x4000) {
        r = 0x400;
    } else if (u->status & 1) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
void battle_044614(s16 x, s16 y, s16 w, s16 h, s16 sel)
{
    s32 i;
    BtlRect r;

    for (i = 0; i < 6; i++) {
        if (i == sel) {
            if (i == 1) {
                if (g_battle_units[0].status & 0x100) {
                    print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFF808080);
                } else if (battle_b_8C2EDBA0) {
                    B_8C2EDF44 = 0;
                    if (B_8C2EDF44) {
                        print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFF800000);
                    } else {
                        print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFFF0F0F0);
                    }
                } else {
                    print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFFF0F0F0);
                }
            } else if (i == 2) {
                if (g_battle_units[0].status & 0x100) {
                    print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFF808080);
                } else if (battle_b_8C2EDBA0) {
                    B_8C2EDF44 = 0;
                    if (B_8C2EDF44) {
                        print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFF800000);
                    } else {
                        print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFFF0F0F0);
                    }
                } else {
                    print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFFF0F0F0);
                }
            } else {
                if (battle_b_8C2EDBA0) {
                    B_8C2EDF44 = 0;
                    if (B_8C2EDF44) {
                        print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFF800000);
                    } else {
                        print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFFF0F0F0);
                    }
                } else {
                    print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFFF0F0F0);
                }
            }
        } else {
            if (i == 1) {
                if (g_battle_units[0].status & 0x100) {
                    print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFF800000);
                } else {
                    print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFFFF6464);
                }
            } else if (i == 2) {
                if (g_battle_units[0].status & 0x100) {
                    print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFF800000);
                } else {
                    print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFFFF6464);
                }
            } else {
                print_text_small((unsigned short *)battle_d_8C08AFFC[i], x, i * 32 + y, 1, 0xFFFF6464);
            }
        }
    }
    r.x0 = x, r.y0 = y, r.x1 = x + w, r.y1 = y + h;
    draw_rect_4color(&r, battle_d_8C08AD64[0].z, 0x80000000, 0x80000000, 0x20404040, 0x20404040);
    battle_03b29c(0, 0);
}
s16 battle_044a8c(s16 item)
{
    s16 n;
    s16 a;
    s16 kind;

    n = 0;
    a = g_abidata[g_itemdata[item].ability].f_3A;
    kind = g_abidata[g_itemdata[item].ability].f_16;
    switch (kind) {
    case 10:
        if (!(g_battle_units[0].status & 1) && g_battle_units[0].hp < g_battle_units[0].hp_max) n++;
        if (g_battle_units[1].f_0BA == 1) {
            if (!(g_battle_units[1].status & 1) && g_battle_units[1].hp < g_battle_units[1].hp_max) n++;
        }
        if (g_battle_units[2].f_0BA == 1) {
            if (!(g_battle_units[2].status & 1) && g_battle_units[2].hp < g_battle_units[2].hp_max) n++;
        }
        break;
    case 11:
        if (g_battle_units[1].f_0BA == 1) {
            if (!(g_battle_units[1].status & 1) && g_battle_units[1].mp < g_battle_units[1].mp_max) n++;
        }
        if (g_battle_units[2].f_0BA == 1) {
            if (!(g_battle_units[2].status & 1) && g_battle_units[2].mp < g_battle_units[2].mp_max) n++;
        }
        break;
    case 12:
        if (g_battle_units[0].f_0BA == 1) {
            if (!(g_battle_units[0].status & 1) && (g_battle_units[0].status & 0x11E)) n++;
        }
        if (g_battle_units[1].f_0BA == 1) {
            if (!(g_battle_units[1].status & 1) && (g_battle_units[1].status & 0x11E)) n++;
        }
        if (g_battle_units[2].f_0BA == 1) {
            if (!(g_battle_units[2].status & 1) && (g_battle_units[2].status & 0x11E)) n++;
        }
        break;
    case 13:
        n++;
        break;
    case 14:
        if (g_battle_units[1].f_0BA == 1 && (g_battle_units[1].status & 1)) n++;
        if (g_battle_units[2].f_0BA == 1 && (g_battle_units[2].status & 1)) n++;
        break;
    case 15:
        if (!(g_battle_units[0].status & 1) && (g_battle_units[0].status & 0x78600)) n++;
        break;
    default:
        n++;
        break;
    }
    return n;
}
void battle_044d0c(s16 kind)
{
    s32 i;
    char buf[12];

    memset(buf, 0, 12);
    buf[0] = D_8C08B03C[kind][0];
    for (i = 1; i < 12; i++) {
        buf[i] = D_8C08B03C[kind][i] + buf[i - 1];
        if (buf[i] == buf[i - 1]) buf[i] = 0;
    }
    for (i = 0; i < 12; i++) buf[i]--;
    memcpy(B_8C2EDF49, buf, 12);
    memset(B_8C2EDF46, -1, 3);
    B_8C2EDF45 = 0;
}
s16 battle_044df4(s16 party, s8 lv, s16 a, s8 *kind)
{
    s32 r;
    s32 i;
    s8 slot;
    s16 n = 0;
    f32 mul[3] = { 1.1f, 1.0f, 0.9f };

    slot = 0;
    i = 0;
    r = battle_rand_percent(0, 100);
    for (i = 0; i < 12; i++) {
        if (r <= B_8C2EDF49[i]) {
            slot = i;
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (slot == B_8C2EDF46[i]) break;
    }
    if (i < 3) return -1;
    if (B_8C2EDF45 > 2) B_8C2EDF45 = 0;
    B_8C2EDF46[B_8C2EDF45++] = slot;
    r = battle_rand_percent(0, 3);
    n = (lv * 2 + a / 2) * mul[r];
    if (n <= 0) n = 1;
    if (n > 99) n = 99;
    *kind = slot;
    return n;
}
s32 battle_target_scope_text(s16 scope, char *buf)
{
    s32 col;

    col = 0;
    switch (scope) {
    case 0:
    case 1:
    case 4:
        strcpy(buf, D_8C079178);
        col = 0xFF8CCEEC;
        break;
    case 3:
    case 2:
        strcpy(buf, D_8C079184);
        col = 0xFF8CCEEC;
        break;
    case 10:
    case 11:
    case 14:
        strcpy(buf, D_8C079190);
        col = 0xFFFF6464;
        break;
    case 13:
        strcpy(buf, D_8C07919C);
        col = 0xFFFF6464;
        break;
    case 12:
    default:
        break;
    }
    return col;
}
s32 battle_faint_check(BattleUnit *u)
{
    s16 x;
    char buf[32];

    if (B_8C2EC84C) {
        if (g_pad_work.cur->pressed & 4) {
            battle_b_8C2EC7AE = 0;
            battle_b_8C2EDB8B = 0;
            battle_033630();
            u->status &= ~0x10000;
            B_8C2EC84C = 0;
            battle_b_8C2EC7AE = 0;
            battle_b_8C2EDB8B = 0;
            battle_033630();
            return 0;
        } else {
            memset(buf, 0, 32);
            strcpy(buf, D_8C0791A8);
            x = text_center_x(buf, 0, 640, 24);
            print_text(buf, x, 312, 1);
            return 0;
        }
    } else if (u->status & 0x10000) {
        if (g_pad_work.cur->pressed & 4) {
            if (!(B_8C2EC1A8[0].status & 1)) battle_status_update(u, 1);
            battle_b_8C2EC7AE = 0;
            u->f_000 = 0;
            u->f_0C0 = 0;
            u->f_0CA = 0;
            battle_b_8C2EDB8B = 0;
            battle_033630();
            battle_043e40(0);
            battle_b_8C2EC664++;
            u->f_030 = 0;
            return 0;
        } else {
            memset(buf, 0, 32);
            strcpy(buf, D_8C0791B8);
            x = text_center_x(buf, 0, 640, 24);
            print_text(buf, x, 312, 1);
            u->f_030 = 0;
            return 0;
        }
    }
    return 1;
}
s32 battle_0451de(s32 spr, s32 frame, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 rot, f32 alpha)
{
    Task *t;
    BtlFx *obj;

    t = task_create(4, 0, 0, 0, 1, spr, 3, 0);
    if (t == 0) return 0;
    ((BtlFx *)t->obj)->visible = 1;
    obj = t->obj;
    obj->frame = frame;
    ((BtlFx *)t->obj)->alpha = alpha;
    t->pos.x = x;
    t->pos.y = y;
    t->pos.z = z;
    t->scale.x = sx;
    t->scale.y = sy;
    t->scale.z = 1.0f;
    t->rot.z = rot;
    task_kill(t);
    return 1;
}
s32 battle_0452dc(s32 spr, s32 frame, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 rot, f32 alpha)
{
    Task *t;
    BtlFx *obj;

    t = task_create(4, 0, 0, 0, 2, spr, 3, 0);
    if (t == 0) return 0;
    ((BtlFx *)t->obj)->visible = 1;
    obj = t->obj;
    obj->frame = frame;
    ((BtlFx *)t->obj)->alpha = alpha;
    t->pos.x = x;
    t->pos.y = y;
    t->pos.z = z;
    t->scale.x = sx;
    t->scale.y = sy;
    t->scale.z = 1.0f;
    t->rot.z = rot;
    task_kill(t);
    return 1;
}
void battle_0453d8(BattleUnit *u)
{
    s32 i;
    s32 n;
    s32 r;
    s32 act;
    s16 list[8];
    s32 unused_00;

    r = battle_rand_percent(0, 100);
    if (r >= 60) {
        act = 0;
    } else if (r >= 50) {
        act = 2;
    } else if (r >= 40) {
        act = 3;
    } else if (r >= 30) {
        act = 4;
    } else if (r >= 20) {
        act = 5;
    } else {
        act = 1;
    }
    switch (act) {
    case 0:
        u->state = 13;
        break;
    case 1:
        n = 0;
        memset(list, -1, 16);
        for (i = 3; i < 6; i++) {
            if (!(g_battle_units[i].status & 1) && (g_battle_units[i].f_0BA & 1)) {
                list[n] = i;
                n++;
            }
        }
        r = battle_rand_percent(0, n);
        g_battle_targets[0] = list[r];
        g_battle_targets[1] = -1;
        u->f_046 = battle_party_slot_unit(g_battle_targets[0]);
        u->state = 10;
        break;
    case 2:
        u->state = 14;
        break;
    case 3:
        n = 0;
        memset(list, -1, 16);
        for (i = 0; i < battle_b_8C2EDB58; i++) {
            if (!(g_battle_reserve_party[i].status & 1) && u->roster[i] != -1) {
                if (i != battle_b_8C2EBA60 && i != battle_b_8C2EBA62) {
                list[n] = i;
                n++;
            }
            }
        }
        if (list[0] != -1) {
            r = battle_rand_percent(0, n);
            u->action_param[0] = list[r];
            u->f_094 = list[r];
            n = 0;
            for (i = 3; i < 6; i++) {
                if (!(g_battle_units[i].status & 1) && (g_battle_units[i].f_0BA & 1)) {
                    g_battle_targets[n] = i;
                    n++;
                }
            }
            g_battle_targets[n] = -1;
            u->state = 8;
        } else {
            u->state = 13;
        }
        break;
    case 4:
        u->action_param[0] = battle_rand_percent(1, 3);
        u->action_param[1] = battle_rand_percent(0, battle_b_8C2EDB58);
        u->state = 11;
        break;
    case 5:
        i = party_get_member(g_battle_work, 20);
        r = battle_rand_percent(0, i);
        u->f_068 = g_battle_work[r].id;
        if (u->f_068 != -1) {
            u->state = 3;
        } else {
            u->state = 14;
        }
        break;
    }
}
void battle_04570c(BattleUnit *u, s16 idx)
{
    s32 i;
    s32 n;
    s32 r;
    s32 act;
    s32 unused_00;

    switch (u->state) {
    case 1:
        r = battle_rand_percent(0, 10);
        if (r >= 6) {
            act = 0;
        } else if (r >= 2) {
            act = 1;
        } else {
            act = 2;
        }
        break;
    case 13:
        r = battle_rand_percent(0, 10);
        if (r >= 6) {
            act = 1;
        } else if (r >= 2) {
            act = 0;
        } else {
            act = 2;
        }
        break;
    case 23:
        r = battle_rand_percent(0, 10);
        if (r >= 6) {
            act = 2;
        } else if (r >= 2) {
            act = 0;
        } else {
            act = 1;
        }
        break;
    }
    switch (act) {
    case 0:
        if (u->state != 1) {
            for (i = 0, n = 0; i < 5; i++) {
                if (u->abilities[i] != -1) n++;
            }
            r = battle_rand_percent(0, n);
            u->action_id = u->abilities[r];
            if (u->mp >= g_abidata[u->action_id].f_3E) {
                g_battle_targets[0] = battle_03c1bc();
                g_battle_targets[1] = -1;
                u->state = 1;
            } else {
                u->state = 13;
            }
        }
        break;
    case 1:
        if (u->state != 13) u->state = 13;
        break;
    case 2:
        if (u->state != 23) {
            for (i = 0; i < battle_b_8C2EDB58; i++) {
                if (g_battle_units->roster[i] == -1) break;
            }
            u->action_param[0] = idx;
            u->action_param[1] = i;
            u->f_094 = battle_0325b2(idx);
            u->state = 23;
        }
        break;
    }
}
void battle_045928(BattleUnit *u)
{
    if (B_8C2EDB60 == 0) u->f_18E = 0;
}
void battle_045948(void)
{
    battle_b_8C2EDB8B = battle_b_8C2EDB9C = 0;
    battle_b_8C2EDB9D = -1;
    B_8C2EDBA1 = 0;
    B_8C2EDBA2 = 0;
    battle_b_8C2EDBAC = 0;
    battle_b_8C2EDBAD = 0;
    battle_b_8C2EDBAE = -1;
    B_8C2EDBB4 = 0;
    battle_b_8C2EDBB8 = 3;
    battle_b_8C2EDD54 = 0;
    battle_b_8C2EDB86 = 0;
    battle_b_8C2EDB88 = 0;
    battle_b_8C2EDB89 = 0;
    B_8C2EDD55 = 0;
    battle_b_8C2EDD56 = -1;
    battle_b_8C2EDB8A = 3;
    B_8C2EDB5A = 1;
    B_8C2EDD57 = 0;
    battle_b_8C2EDD60 = 0;
    battle_b_8C2EDD61 = 0;
    B_8C2EDB78 = 1;
    battle_b_8C2EDD62 = -1;
    B_8C2EDD63 = 0;
    B_8C2EDD68 = 0;
    battle_b_8C2EDD69 = 0;
    battle_b_8C2EDD6C = 0;
    battle_b_8C2EDD70 = 0;
    B_8C2EDD71 = 0;
    battle_b_8C2EDD88 = 0;
    battle_b_8C2EDB5B = 1;
    battle_b_8C2EDD8B = 0;
    battle_b_8C2EDDCC = 0;
    battle_b_8C2EDDF2 = 0;
    battle_b_8C2EDB58 = battle_b_8C2EDB4E = battle_b_8C2EDB50 = B_8C2EDB54 = 0;
    B_8C2EDF38 = 0x0F000000;
    battle_b_8C2EDB72 = 0;
    B_8C2EC84C = 0;
    B_8C2EDB74 = 1.0f;
    battle_b_8C2EDB84 = 0;
    battle_b_8C2EDBAF = battle_b_8C2EDBB0 = 0;
    battle_b_8C2EDF3C = 0.0f;
    memset(&B_8C2EDB64, 0, 4);
    battle_b_8C2EDF40 = 255;
    B_8C2EDB9E = 0;
    B_8C2EDB9F = 0;
    battle_b_8C2EDBA0 = 0;
    battle_b_8C2EDD89 = 0;
}
/* The dead `break;` after case 0's `return 1;` decides case 1's registers (all four pad switches). */
s32 battle_045b1e(void)
{
    switch (B_8C2EDB9E) {
    case 0:
        B_8C2EDB9E++;
        return 1;
        break;
    case 1:
        if (g_pad_work.cur->pressed & 4) {
            B_8C2EDB9E = 0;
            se_play(0x81);
            return 1;
        }
        if (g_pad_work.cur->pressed & 2) {
            B_8C2EDB9E = 0;
            se_play(0x82);
            return 2;
        }
        break;
    }
    return 0;
}
s32 battle_045bd6(void)
{
    switch (B_8C2EDB9E) {
    case 0:
        B_8C2EDB9E++;
        return 1;
        break;
    case 1:
        if (g_pad_work.cur->pressed & 4) {
            B_8C2EDB9E = 0;
            se_play(0x81);
            return 1;
        }
        if (g_pad_work.cur->pressed & 2) {
            B_8C2EDB9E = 0;
            se_play(0x82);
            return 2;
        }
        break;
    }
    return 0;
}
s32 battle_045c5a(void)
{
    switch (B_8C2EDB9F) {
    case 0:
        B_8C2EDB9F++;
        return 1;
        break;
    case 1:
        if (g_pad_work.cur->pressed & 4) {
            B_8C2EDB9F = 0;
            se_play(0x81);
            return 1;
        }
        if (g_pad_work.cur->pressed & 2) {
            B_8C2EDB9F = 0;
            se_play(0x82);
            return 2;
        }
        break;
    }
    return 0;
}
s32 battle_045ce2(void)
{
    switch (B_8C2EDB9F) {
    case 0:
        B_8C2EDB9F++;
        return 1;
        break;
    case 1:
        if (g_pad_work.cur->pressed & 4) {
            B_8C2EDB9F = 0;
            se_play(0x81);
            return 1;
        }
        if (g_pad_work.cur->pressed & 2) {
            B_8C2EDB9F = 0;
            se_play(0x82);
            return 2;
        }
        break;
    }
    return 0;
}
void battle_045d78(Task *t)
{
    BtlKeyObj *obj;
    BtlKeyWork *w;
    BtlKey *k0;
    BtlKey *k1;
    s32 unused_04;
    f32 f;

    obj = t->obj;
    w = t->work;
    k0 = &w->keys[w->idx];
    k1 = k0 + 1;
    if (obj->delay == 0) {
        ((BtlFx *)t->obj)->visible = 1;
    } else {
        obj->delay--;
        return;
    }
    if (++w->tick >= k1->time) {
        if (++w->idx == 3) {
            task_kill(t);
            return;
        } else {
            w->tick = 0;
            k0 = &w->keys[w->idx];
            k1 = k0 + 1;
        }
    }
    f = (float)w->tick / (float)k1->time;
    obj->alpha2 = (k1->alpha - k0->alpha) * f + k0->alpha;
    t->pos.x = ((float)k1->x - k0->x) * f + k0->x;
    t->pos.y = ((float)k1->y - k0->y) * f + k0->y;
    t->scale.x = (k1->sx - k0->sx) * f + k0->sx;
    t->scale.y = (k1->sy - k0->sy) * f + k0->sy;
    t->rot.x = ((float)k1->rot - k0->rot) * f + k0->rot;
}
