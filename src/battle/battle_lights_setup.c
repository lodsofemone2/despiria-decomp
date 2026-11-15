/* battle_lights_setup.c -- translation unit battle_lights_setup (battle), 0x8C019210-0x8C02C1D4, 60 functions.
 * The battle scene file: lights and battle variables (moved here from the sprite module, map pass 4),
 * the Mind / Alua / enemy unit tasks, effects, damage popups, HUD icons and status panels, the
 * action executor and the unit helpers. Map pass 4: battle_mind_create matches only after the
 * lights code (it is not a file head); battle_alua_update and battle_enemy_update are single
 * functions with their far-goto tails (battle_alua_draw_status, nop_21f78, battle_021f82 dropped).
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s.
 * Linked through battle_enemy_create: the next function, battle_enemy_model_update, is the first
 * genuine NEAR (104, one literal-pool dump position; see the note above it). Everything after it
 * MATCHes in TU context and links once it does. */
/* link: battle_enemy_create */

#include "types.h"
#include <ninja.h>
#include "task.h"
#include "pad.h"
#include "slots.h"

/* BattleUnit (include/battle.h) with the fields this file reads as named members */
typedef struct BtlUnit {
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
    /* 0x04A */ s16 stat_delta, stat_delta1, stat_delta2; /* (a) named fields: mov #74,r0 form */
    /* 0x050 */ s16 crit_rate;                   /* (a) no asm access seen */
    /* 0x052 */ s16 f_052;                       /* stat/morale delta (execute_action case 8) */
    /* 0x054 */ s16 f_054;                       /* resist delta (execute_action case 9) */
    /* 0x056 */ s16 action_id;                   /* (a) asm 2 */
    /* 0x058 */ f32 hit_timer;                   /* (a) asm 4 */
    /* 0x05C */ f32 hit_step;                    /* (a) asm 4 */
    /* 0x060 */ f32 action_timer;                /* (a) asm 4 */
    /* 0x064 */ f32 action_step;                 /* (a) asm 4 */
    /* 0x068 */ s16 f_068;                       /* (b) ld 16, st 2 */
    /* 0x06A */ u8 unk_06A[2];                   /* (-) */
    /* 0x06C */ s32 f_06C;                       /* (b) ld 3, st 4 */
    /* 0x070 */ s32 f_070;                       /* (b) ld 4, st 5 */
    /* 0x074 */ char name[17];                   /* name (strcpy source) */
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
    /* 0x0A0 */ s16 f_0A0[2];
    /* 0x0A4 */ s16 f_0A4[6];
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
    /* 0x0CE */ s16 action_param0, action_param1, action_param2, action_param3; /* named: &u->action_param2 is one constant */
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
    /* 0x134 */ f32 icon_a[9];                   /* status icon alphas */
    /* 0x158 */ char icon_on[9];                 /* status icons shown (-1 = off) */
    /* 0x161 */ u8 unk_161[1];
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
    /* 0x190 */ Task *ai_task;                   /* enemy AI task (battle_ai_create) */
} BtlUnit;

/* ability / effect record (g_abidata, 0x58 bytes) */
typedef struct BtlAbi {
    s16   f00;
    char  name[20];              /* 0x02 */
    s16   f16;
    char  desc[34];              /* 0x18 */
    s16   f3a;
    s16   effect;                /* 0x3C */
    s16   f3e, f40, f42;
    u8    unk_44[0x12];
    s8    f56;                   /* 0x56 */
    s8    f57;
} BtlAbi;

/* 44-byte skill record (battle_b_8C6F4888) */
typedef struct BtlSkill {
    char  name[0x28];
    s16   effect;                /* 0x28 */
    s8    f2a;                   /* 0x2A */
    s8    f2b;
} BtlSkill;

/* item definition record (80 bytes), g_itemdata[] */
typedef struct BtlItem {
    s16   f00;
    char  name[18];              /* 0x02 */
    s16   f14;                   /* 0x14 */
    u8    unk_16[0x2A];
    s16   abi;                   /* 0x40: ability (g_abidata) index */
    u8    unk_42[0xE];
} BtlItem;

/* Alua's battle state (B_8C2EBA64) */
typedef struct BtlAluaState {
    s16   f0;
    s16   f2;                    /* 0x02 */
    s8    f4;                    /* 0x04 */
    s8    f5;                    /* 0x05: gauge_step direction flag (was padding) */
} BtlAluaState;

/* effect slots (battle_b_8C2EBA5C): three "playing" flags and a cursor */
typedef struct BtlSlots {
    char  on[3];
    char  cur;
} BtlSlots;

/* damage popup task work (task->work, 44 bytes) */
typedef struct BtlPopup {
    Vec3f pos;                   /* 0x00 */
    f32   t;                     /* 0x0C */
    f32   speed;                 /* 0x10 */
    s32   value;                 /* 0x14 */
    u8    r, g, b;               /* 0x18 */
    u8    a;                     /* 0x1B */
    s32   blink;                 /* 0x1C: 0/1 toggle, colour on odd frames */
    s16   f20, f22, f24;         /* 0x20 */
    s16   slot;                  /* 0x26 */
    s16   f28;                   /* 0x28 */
    s16   idx;                   /* 0x2A */
} BtlPopup;

/* model object (task->obj) */
typedef struct BtlModel {
    u8    unk_00[0x40];
    Vec3f scale;                 /* 0x40 */
    f32   alpha;                 /* 0x4C */
    u8    unk_50[4];
    s32   motion;                /* 0x54: texture/motion slot */
    u8    unk_58[4];
    s32   visible;               /* 0x5C */
    s32   f_60;                  /* 0x60: flags */
    u8    unk_64[4];
    f32   speed;                 /* 0x68: motion speed */
    u8    unk_6c[0xC];
    s32   hp_pct;                /* 0x78 */
    u8    unk_7c[8];
    f32   frame;                 /* 0x84 */
    s32   anim;                  /* 0x88 */
} BtlModel;

/* per-slot HUD icon positions (12 bytes), battle_d_8C08A5AC[] */
typedef struct BtlIconPos {
    s16   x, y;
    s16   f4, f6;
    s16   z;
    s16   fa;
} BtlIconPos;

/* message slots (8C2EB9B0): in-use flags and the next slot */
typedef struct BtlMsgSlots {
    s16   used[5];
    u16   cur;                   /* 0x0A */
} BtlMsgSlots;

/* effect texture cache (8C2EBA88): slots, the effect each holds, round-robin cursor, count */
typedef struct BtlTexCache {
    s16   slot[8];
    s16   effect[8];             /* 0x10 */
    s16   cur;                   /* 0x20 */
    s16   n;                     /* 0x22 */
} BtlTexCache;

/* the battle lights, field_d_8C08A3CC[7] (entry 0 unused) */
typedef struct LightDef {
    int type;                /* 0x00: 0 off, 2 directional, 3 point */
    float r, g, b;           /* 0x04 */
    float x, y, z;           /* 0x10: direction or position */
    float near, far;         /* 0x1C: point light range */
} LightDef;

extern Uint32 menu_b_8C555CE8;
extern LightDef field_d_8C08A3CC[];
extern Int D_8C08A4C8[];

void battle_lights_setup(Vec3f *amb)
{
    int ang;
    LightDef *l;
    int i;
    int k;
    Int n;

    n = 0;
    l = field_d_8C08A3CC;
    for (i = 1; i < 7; i++) {
        if (field_d_8C08A3CC[i].type != 0) {
            n++;
        }
    }
    njCnkSetEasyMultiLight(n);
    njCnkSetEasyMultiAmbient(amb->x, amb->y, amb->z);
    ang = NJM_DEG_ANG(menu_b_8C555CE8);
    k = 0;
    for (i = 1; i < 7; i++) {
        l++;
        switch (l->type) {
        case 2:
            n = D_8C08A4C8[k++];
            njCnkSetEasyMultiLightVectorEx(n, l->x, l->y, l->z);
            njCnkSetEasyMultiLightColor(n, l->r, l->g, l->b);
            break;
        case 3:
            n = D_8C08A4C8[k++];
            njCnkSetEasyMultiLightPoint(n, l->x, l->y, l->z);
            njCnkSetEasyMultiLightRange(n, l->near, l->far);
            njCnkSetEasyMultiLightColor(n, l->r, l->g, l->b);
            break;
        }
    }
    njCnkSetEasyMultiLightMatrices();
}

/* Alua's battle state, effect slots, message slots, effect texture cache, enemy speech window */
typedef struct BtlMsgTask {
    Task *task;
} BtlMsgTask;

extern s16 battle_b_8C2EBC44;
extern s16 battle_b_8C2EBA62;
extern s16 battle_b_8C2EBA60;
extern s16 battle_b_8C2EBAAC;
extern s16 battle_b_8C2EBA50;
extern s16 B_8C2EBCB4;
extern s16 battle_b_8C2EB9BE;
extern s16 battle_b_8C2EB9BC;
extern s16 battle_b_8C2EB9C0;
extern f32 B_8C2EBA58;
extern BtlMsgTask battle_b_8C2EBA54;     /* enemy speech window; a struct member (reloaded per access) */
extern BtlAluaState B_8C2EBA64[];
extern BtlAluaState B_8C2EBA6A;
extern BtlSlots battle_b_8C2EBA5C[];
extern BtlMsgSlots battle_b_8C2EB9B0;
extern BtlTexCache battle_b_8C2EBA88;

void *memset(void *, int, unsigned long);
void battle_slots_reset(BtlSlots *slots);

void battle_vars_reset(void)
{
    battle_b_8C2EBC44 = 0;
    battle_b_8C2EBA60 = battle_b_8C2EBA62 = -1;
    battle_b_8C2EBAAC = 0;
    battle_b_8C2EBA50 = 0;
    B_8C2EBCB4 = 0;
    battle_b_8C2EB9BE = 0;
    battle_b_8C2EB9BC = 0;
    battle_b_8C2EB9C0 = 0;
    B_8C2EBA58 = 1.0f;
    battle_b_8C2EBA54.task = 0;
    memset(B_8C2EBA64, 0, 6);
    memset(&B_8C2EBA6A, 0, 6);
    battle_slots_reset(battle_b_8C2EBA5C);
    memset(&battle_b_8C2EB9B0, 0, 12);
    memset(&battle_b_8C2EBA88, -1, 36);
    battle_b_8C2EBA88.slot[0] = 39;
    battle_b_8C2EBA88.slot[1] = 40;
    battle_b_8C2EBA88.slot[2] = 41;
    battle_b_8C2EBA88.slot[3] = 42;
    battle_b_8C2EBA88.slot[4] = 43;
    battle_b_8C2EBA88.slot[5] = 44;
    battle_b_8C2EBA88.slot[6] = 45;
    battle_b_8C2EBA88.slot[7] = 46;
    battle_b_8C2EBA88.cur = 0;
    battle_b_8C2EBA88.n = 8;
}


extern BtlIconPos battle_d_8C08A5AC[];

Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);
void battle_mind_update(Task *task);
void battle_icons_setup(BtlUnit *u);
void battle_icons_hide(BtlUnit *u);
s32 battle_03c370(s32 element);
void battle_03c2ec(s32 m, BtlUnit *u);
void battle_03c292(s32 m, BtlUnit *u);
void model_set_transform(BtlModel *obj, Vec3f a, Vec3f b, Vec3f c);

/* MATCH after battle_vars_reset (NEAR 8 as a file head: entry register choice only), the
 * evidence that the file starts at battle_lights_setup (map pass 4). */
Task *battle_mind_create(BtlUnit *u, s32 layer, s32 hidden, Vec3f pos)
{
    Task *t;
    BtlModel *obj;
    s32 unused;
    s32 m;

    t = task_create(4, 0, battle_mind_update, 0, 3, layer, 3, 0);
    if (t == 0) {
        return 0;
    }
    obj = t->obj;
    ((BtlModel *)t->obj)->visible = 1;
    t->pos.x = pos.x;
    t->pos.y = pos.y;
    t->pos.z = pos.z;
    t->user_ptr = u;
    ((BtlModel *)t->obj)->alpha = 0.0f;
    u->state = 5;
    u->anim_speed = 1.0f;
    u->hud_alpha = 0;
    u->hud_t = 0.0f;
    battle_icons_setup(u);
    battle_icons_hide(u);
    u->icon_x = battle_d_8C08A5AC[u->index].x;
    u->icon_y = battle_d_8C08A5AC[u->index].y;
    u->f_118 = battle_d_8C08A5AC[u->index].z;
    ((BtlModel *)t->obj)->scale.x = 1.0f;
    ((BtlModel *)t->obj)->scale.y = 1.0f;
    ((BtlModel *)t->obj)->scale.z = 1.0f;
    t->rot.x = 0.0f;
    t->rot.y = 180.0f;
    t->rot.z = 0.0f;
    if (hidden == 0) {
        t->scale.x = 1.0f;
        t->scale.y = 1.0f;
        t->scale.z = 1.0f;
    } else {
        t->scale.x = 0.0f;
        t->scale.y = 0.0f;
        t->scale.z = 0.0f;
    }
    m = battle_03c370(u->element);
    battle_03c2ec(m, u);
    battle_03c292(m, u);
    u->f_18E = 0;
    model_set_transform(t->obj, t->scale, t->rot, t->pos);
    return t;
}
/* battle HUD work (battle_b_8C2EBCE4->work) */
typedef struct BtlHud {
    u8    unk_00[4];
    s16   hp_a, mp_a;            /* 0x04 */
    s16   hp_b, mp_b;            /* 0x08 */
    Task *t3;                    /* 0x0C: unit slot 3 */
    Task *etasks[2];             /* 0x10: unit slots 4, 5 */
    u8    unk_18[4];
    Task *t0;                    /* 0x1C: unit slot 0 */
    Task *tasks[2];              /* 0x20: unit slots 1, 2 */
} BtlHud;

extern Task *battle_b_8C2EBCE4;
extern char battle_b_8C2EBC8C[];         /* 40-byte message line */
extern s16 battle_b_8C2EBA50;
extern char D_8C08A578[];
extern char D_8C08A589[];
extern char D_8C08A59A[];

void *memset(void *, int, unsigned long);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
s16 text_center_x(char *s, s32 x, s32 w, s32 size);
void print_text_ex(char *s, s32 x, s32 y, s32 z, s32 a, s32 col);
void battle_status_tick_a(BtlUnit *u);
void battle_status_tick_b(BtlUnit *u);
void model_set_motion(BtlModel *obj, s32 motion);
void battle_execute_action(BtlUnit *u, s16 kind);
s32 battle_msg_slot_any(void);
void battle_status_panel_update(Task *t);
void battle_draw_icon_row(BtlUnit *u, s32 tex, s32 i, s16 x, s16 y, s16 z);
s16 battle_msg_slot_alloc(void);
void battle_damage_popup_update(Task *t);
s16 battle_effect_tex_cache(s16 effect);
int tex_slot_ready(int slot);
u8 battle_03c0fe(s32 a, s16 b);
s16 battle_03c15a(s16 a, s16 b);
s32 nop_24fde(void);
s16 battle_slot_next(BtlSlots *slots);
s32 battle_effect_load(char *name, s8 a, s32 slot);
void battle_024b6c(Task *t);
s32 battle_slot_is_set(BtlSlots *slots, char i);
void battle_slot_clear(BtlSlots *slots, char i);
int tex_slot_load_afs(int a, int b, int c);
void sprite_anim_bind(void *a, void *b, int c);
void util_07354e(char *a, char *b);
extern char D_8C078AB4[];
extern char D_8C078AB8[];
extern char D_8C078ABC[];
void battle_unit_fx_init(Task *t, BtlUnit *u);
void battle_unit_fx_update(Task *t, BtlUnit *u);
void print_text(char *s, s32 x, s32 y, s32 a);
extern char *battle_d_8C08AFAC[];
extern s16 battle_b_8C2EB9BE;
extern s16 B_8C2EB9D4;
Task *battle_enemy_model_create(BtlUnit *u, s32 layer, s32 hidden, Vec3f pos);
Task *battle_ai_create(s32 a, s32 b);
extern BtlUnit g_battle_reserve_enemy[6];
extern s16 battle_b_8C2EBCD8;
extern s16 B_8C2EBCDA;
extern Vec3f B_8C2EBCCC;
short util_074708(int a, int b);
extern s16 battle_b_8C2EDB4E;
s16 battle_032944(BtlUnit *u);
void battle_ai_06d18c(Task *ai);
Task *battle_02d8d2(s32 a);
void battle_03c452(void);
s32 msgwin_is_done(Task *w);
void battle_033d36(BtlUnit *u, s32 a);
void battle_033dd4(s16 *p, s16 v);
void battle_03a39c(BtlUnit *u, s16 skill);
void battle_03a6e4(BtlUnit *u, BtlSkill *sk);
extern s32 battle_b_8C2EB9D8;
/* enemy AI message id: read as a struct member (the ROM reloads its address per access) */
typedef struct BtlAiMsg {
    s32   id;
} BtlAiMsg;
extern BtlAiMsg B_8C2EB9DC;
extern BtlMsgTask battle_b_8C2EBA54;     /* enemy speech window; a struct member (reloaded per access) */
extern f32 B_8C2EBA58;
extern s32 B_8C2EB9C4;
extern s32 B_8C2EB9CC;
extern s32 battle_b_8C2EB9D0;
void battle_043e40(s32 a);
void battle_03c302(s32 m, BtlUnit *u);
void battle_03c35c(s32 m, BtlUnit *u);
void battle_spawn_hit_fx(s16 index);
void sound_06ef5c(short h, int a, int b);
void battle_model_follow_unit(Task *t, BtlUnit *u);
void battle_sprite_anim_step(Task *t, BtlUnit *u);
void battle_sprite_set_anim(Task *t, s32 anim, BtlUnit *u);
extern BtlAluaState B_8C2EBA6A;
extern s16 battle_b_8C2EBAAC;
extern s32 battle_b_8C2EDB50;
extern s32 B_8C2EDB54;
extern s32 D_8C08A61C[];
extern s32 D_8C08A620[];
void battle_gauge_step(BtlUnit *u, BtlAluaState *st);
extern char D_8C078AAC[];
s16 battle_unit_targets_mask(BtlUnit *u, s16 a, s16 b);
s16 battle_get_unit_pos(s16 slot, Vec3f *pos, s16 a);
void model_slot_free(s32 slot);
s32 model_slot_load0(s32 id, s32 slot);
int file_load_done(int h);
s16 battle_0325b2(s16 slot);
s16 battle_03264a(s16 slot);
s32 battle_03f848(void);
extern s8 battle_d_8C08A5F4;
extern s16 battle_b_8C2EBCC8;
extern s16 battle_b_8C2EBCCA;
extern s32 battle_b_8C2EBCB8;
extern Vec3f B_8C2EBCBC;
extern BtlUnit B_8C2EBAB0;
extern char D_8C078A98[];
int se_play(short se);
void battle_0389a4(BtlUnit *a, BtlUnit *b);
void battle_0398c0(BtlUnit *a, BtlUnit *b);
extern char D_8C078A90[];
void battle_034a40(BtlUnit *units, s32 a, s16 item);
void gamedata_04cc84(int item);
void battle_034fd8(BtlUnit *u, s16 a, s16 item);
extern BtlItem *g_itemdata;
s32 battle_039ce6(s32 a);
BtlUnit *battle_unit_index(s32 slot);
s32 battle_033e00(s16 a, s16 b);
s16 battle_0340e0(BtlUnit *a, BtlUnit *b);
s32 battle_build_target_list(BtlUnit *u, s16 a, s16 b);
extern BtlSkill *battle_b_8C6F4888;
extern char D_8C078A88[];
void battle_status_update(BtlUnit *u, s16 phase);
void battle_pick_targets(void);
extern s16 battle_b_8C2EBA60;
extern s16 battle_b_8C2EBA62;
s32 battle_draw_status_icons(BtlUnit *u, u32 status, s16 x, s16 y, s16 z);
void battle_033cca(s16 v, s16 max, s16 n, s16 *r, s16 *g, s16 *b);
void battle_model_set_pos(BtlModel *obj, BtlUnit *u);
void model_task_update(Task *t);
void battle_draw_bar(s16 x, s16 y, s16 w, s16 h, s32 z, u32 c0, u32 c1, u32 c2, u32 c3);
void battle_03bf78(char *s, f32 x, f32 y, f32 z, f32 r, f32 g, f32 b, f32 a, s32 flag);
int sprintf(char *, const char *, ...);
void battle_03af3c(s16 index);
extern char D_8C078A7C[];
extern char D_8C078A84[];
extern char battle_d_8C078A80[];
s32 battle_03c3a2(void);
s32 battle_rand_percent(s32 lo, s32 hi);
void battle_03c3f4(s32 a);
extern char battle_b_8C2EBC46[];
void *memcpy(void *, const void *, unsigned long);
void battle_02fff6(s16 *a, s16 *b);
void task_kill(Task *t);
extern BtlUnit g_battle_reserve_party[6];
extern char D_8C078A74[];
void battle_icons_show(BtlUnit *u);
s32 battle_check_morale(BtlUnit *u);
s32 battle_status_message(BtlUnit *u);
void battle_033604(char *s);
void battle_035990(BtlUnit *u, s16 action, s32 a);
void battle_slots_reset(BtlSlots *slots);
void battle_slot_set(BtlSlots *slots, char i);
s16 battle_party_slot_unit(s16 slot);
s32 battle_03bed8(s16 effect);
s32 battle_03bf00(s16 effect);
s16 battle_03bf24(s16 effect);
s16 battle_03bf4e(s16 effect);
void battle_036058(BtlUnit *u, BtlAbi *abi);
Task *battle_effect_spawn(s16 target, s32 effect, char kind, s16 se0, Vec3f pos, s16 se1, s32 wait0, s32 wait1, s16 mode, s16 x);
extern BtlAbi *g_abidata;
extern s16 g_battle_targets[];
extern BtlSlots battle_b_8C2EBA5C[];
extern s16 battle_b_8C2EBC44;
extern char D_8C078A6C[];
void battle_unit_set_dead(BtlUnit *u);
void se_play_on(short se, int ch);
void battle_icons_fade_in(BtlUnit *u);
void battle_icons_fade_out(BtlUnit *u);
extern BtlUnit g_battle_units[6];
s16 battle_039a78(BtlUnit *u, s32 a);
extern s16 battle_b_8C2EC7AE;
int sound_06ed00(short se, short vol);
s16 battle_0325fe(s16 slot);
s32 battle_gauge_anim(void *gauge, s16 delta, s16 max, s16 a, s16 b);
Task *battle_damage_popup(s32 value, u8 r, u8 g, u8 b, f32 scale, Vec3f pos, u8 a, s16 c, s16 d, s16 e, s16 f, s16 idx);
Task *battle_status_panel_create(s16 kind, BtlUnit *u, s16 a, s16 b, Vec3f pos, s16 c, s16 d, s16 e, s16 f, s16 g, s16 h);

extern s16 battle_d_8C08A5F6[];
extern char D_8C08A548[];
extern Vec3f g_battle_pos_rows[];
extern Vec3f battle_b_8C2EC6FC[];

/* Byte-identical once the in-file callees (battle_icons_*, status_tick_*, ...) sit at their
 * real distance (jsr); while they are stubs they are within bsr range. */
void battle_mind_update(Task *t)
{
    BtlHud *hud;
    BtlModel *obj;
    BtlUnit *u;
    s32 l92;
    BtlUnit *l88;
    s32 l84;
    s32 l80;
    s32 l76;
    char buf[32];
    char c43;
    s16 s40;
    s16 s38;
    s16 s36;
    s16 s34;
    s16 s32_;
    s16 s30;
    s16 s28;
    s16 s26;
    s16 x;
    s16 s22, s20, s18;
    s16 s16_, s14, s12;
    s32 l8;
    s32 l4;
    s32 l0;

    hud = battle_b_8C2EBCE4->work;
    obj = t->obj;
    u = t->user_ptr;
    s22 = 0;
    s20 = 0;
    s18 = 0;
    s16_ = 0;
    s14 = 0;
    s12 = 0;
    if (u->f_0C0 == 0 && !(u->status & 1) && u->f_0CA != 0) {
        if (u->phase == 1) {
            battle_status_tick_a(u);
            battle_status_tick_b(u);
            if (u->guarding != 0) {
                model_set_motion(obj, 2);
                u->guarding = 0;
            }
        }
        u->f_0C0 = 1;
        if (u->state != 27 || u->phase != 3) {
            u->f_0C8 = 0;
        }
    }
    if (u->f_16E != 0) {
        memset(battle_b_8C2EBC8C, 0, 40);
        strcpy(battle_b_8C2EBC8C, u->name);
        strcat(battle_b_8C2EBC8C, D_8C08A578);
        x = text_center_x(battle_b_8C2EBC8C, 0, 640, 24);
        print_text_ex(battle_b_8C2EBC8C, x, 312, -2, 1, -1);
        if (g_pad_work.cur->pressed & PAD_A) {
            u->f_16E = 0;
        } else {
            goto end;
        }
    }
    if (u->f_170) {
        memset(battle_b_8C2EBC8C, 0, 40);
        strcpy(battle_b_8C2EBC8C, u->name);
        strcat(battle_b_8C2EBC8C, D_8C08A589);
        x = text_center_x(battle_b_8C2EBC8C, 0, 640, 24);
        print_text_ex(battle_b_8C2EBC8C, x, 312, -2, 1, -1);
        if (g_pad_work.cur->pressed & PAD_A) {
            u->f_170 = 0;
        } else {
            goto end;
        }
    }
    if (u->f_172) {
        memset(battle_b_8C2EBC8C, 0, 40);
        strcpy(battle_b_8C2EBC8C, u->name);
        strcat(battle_b_8C2EBC8C, D_8C08A59A);
        x = text_center_x(battle_b_8C2EBC8C, 0, 640, 24);
        print_text_ex(battle_b_8C2EBC8C, x, 312, -2, 1, -1);
        if (g_pad_work.cur->pressed & PAD_A) {
            u->f_172 = 0;
        } else {
            goto end;
        }
    }
    if (u->power_down >= 20000) {
        if (u->power_down == 20000) {
            u->power_down = 30000;
            u->pending_kind = 4;
            u->stat_delta = -25;
            u->pending_hit = 0;
            u->hit_timer = 0.0f;
            u->hit_step = 0.0f;
            u->redirect = 0;
        }
    }
    if (u->rage >= 10000) {
        if (u->rage == 10000) {
            u->rage = 20000;
            u->pending_kind = 4;
            u->stat_delta = 25;
            u->pending_hit = 0;
            u->hit_timer = 0.0f;
            u->hit_step = 0.0f;
            u->redirect = 0;
        }
    }
    if (u->pending_kind != 0) {
        if (u->power_down == 30000) {
            battle_execute_action(u, 2);
            u->power_down = 0;
            battle_b_8C2EBA50 = 1;
        } else if (u->rage == 20000) {
            model_set_motion(obj, 4);
            battle_execute_action(u, 1);
            u->rage = 25000;
        } else {
            battle_execute_action(u, 0);
        }
        goto end;
    }
    if (u->rage == 25000) {
        if (battle_msg_slot_any() == 0) {
            u->rage = 0;
            battle_b_8C2EBA50 = 1;
        }
        goto end;
    }
    if (u->status & 1) {
    } else {
        if (u->redirect && u->cheer) {
            memset(buf, 0, 32);
            strcpy(buf, D_8C08A548);
            x = text_center_x(buf, 0, 640, 24);
            print_text_ex(buf, x, 312, -2, 1, -1);
            t->pos.x = 0.0f;
            t->pos.y = -8.0f;
            t->pos.z = -5.0f;
            u->cheer = 0;
        }
        if (u->hit_delay > 0) {
            u->hit_delay--;
        }
        if (!(u->status & 1)) {
            if (u->pending_hit != 0) {
                if (u->hit_delay <= 0) {
                    if (u->pending_hit < 0) {
                        u->hit_timer = 0.0f;
                        u->hit_step = 0.03f;
                        u->pending_hit *= -1;
                        if (u->hit_damage > 0) {
                            s32_ = u->hp_max * 20 / 100;
                            if (u->redirect == 0) {
                                if (u->hp - u->hit_damage <= 0) {
                                    model_set_motion(obj, 6);
                                } else if (u->guarding && !u->f_18C) {
                                    t->pos.z += 2.0f;
                                } else if (u->hit_damage > s32_) {
                                    model_set_motion(obj, 6);
                                } else {
                                    t->rot.x -= 30.0f;
                                }
                                sound_06ed00(u->hit_se, battle_d_8C08A5F6[u->index]);
                            } else {
                                model_set_motion(obj, 6);
                                sound_06ed00(u->hit_se, battle_d_8C08A5F6[0]);
                            }
                            battle_03c292(u->tint_class, u);
                        }
                    }
                    if (u->hit_timer == 0.0f) {
                        battle_b_8C2EBA50 = 0;
                        if (u->f_09C != 0) {
                            u->status = u->f_09C;
                        }
                        if (u->hit_damage > 0) {
                            if (u->guarding && !u->f_18C) {
                                u->hit_damage /= 2;
                                if (u->hit_damage <= 0) {
                                    u->hit_damage = 1;
                                }
                            }
                            u->hp -= u->hit_damage;
                            battle_gauge_anim(&u->f_0F8, u->hit_damage, u->hp_max, 0, 88);
                            u->f_0E0 += u->hit_damage;
                            if (u->f_0E0 > u->hp_max) {
                                u->f_0E0 = u->hp_max;
                            }
                        }
                        battle_damage_popup(u->hit_damage, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 1, 0, 0, u->index);
                        if (u->hit_damage > 0) {
                            battle_status_panel_create(1, u, s22, s20, *(Vec3f *)&u->f_0EC, s18, u->hud_alpha, s16_, s14, s12, u->hud_alpha);
                        }
                    } else if (u->hit_timer >= 1.0f) {
                        l76 = battle_03c370(u->element);
                        battle_03c2ec(l76, u);
                        battle_03c292(l76, u);
                        if (u->f_18C) {
                            u->f_18C = 0;
                        }
                        if (u->redirect) {
                            if (u->hp > 0) {
                                t->pos.x = battle_b_8C2EC6FC[battle_0325fe(u->pos_slot)].x;
                                t->pos.y = battle_b_8C2EC6FC[battle_0325fe(u->pos_slot)].y;
                                t->pos.z = battle_b_8C2EC6FC[battle_0325fe(u->pos_slot)].z;
                            }
                            u->redirect = 0;
                            u->cheer = 0;
                        }
                        if (u->status & 8) {
                            u->anim_speed = 0.0f;
                        }
                        if (battle_039a78(u, 0)) {
                            if (g_pad_work.cur->pressed & PAD_A) {
                                if (u->power_down == 10000) {
                                    u->power_down = 20000;
                                } else {
                                    battle_b_8C2EC7AE = 0;
                                    u->f_09C = 0;
                                    u->pending_hit = 0;
                                    u->hit_damage = 0;
                                    u->hit_timer = 0.0f;
                                    u->hit_step = 0.0f;
                                    battle_b_8C2EBA50 = 1;
                                    if (u->hp <= 0) {
                                        goto dead;
                                    }
                                }
                            }
                        } else {
                            if (u->power_down == 10000) {
                                u->power_down = 20000;
                            } else {
                                u->pending_hit = 0;
                                u->hit_damage = 0;
                                u->hit_timer = 0.0f;
                                u->hit_step = 0.0f;
                                u->redirect = 0;
                                battle_b_8C2EBA50 = 1;
                                if (u->hp <= 0) {
                                    goto dead;
                                }
                            }
                        }
                    }
                    u->hit_timer += u->hit_step;
                    goto end;
                }
            }
        }
        if (u->state != 14) {
            if (t->pos.z > 0.0f) {
                t->pos.z -= 0.1f;
                if (t->pos.z <= 0.0f) {
                    t->pos.z = 0.0f;
                }
            }
            if (t->rot.x < 0.0f) {
                t->rot.x += 3.0f;
                if (t->rot.x >= 0.0f) {
                    t->rot.x = 0.0f;
                }
            }
        }
dead:
        if (u->hp <= 0 && !(u->status & 1)) {
            battle_unit_set_dead(u);
            se_play_on(53, 7);
        }
    }
    switch (u->state) {
    case 14:
        if (u->guarding) {
            model_set_motion(obj, 2);
            u->guarding = 0;
        }
        u->f_174 = 16;
        if (u->index == 1) {
            if (t->rot.y <= 0.0f) {
                t->rot.y = 0.0f;
                t->pos.z += 1.0f;
            } else {
                t->rot.y -= 10.0f;
            }
            if (t->pos.z >= 25.0f) {
                u->state = 0;
                u->f_174 = 0;
            }
        } else if (u->index == 2) {
            if (t->rot.y >= 360.0f) {
                t->rot.y = 360.0f;
                t->pos.z += 1.0f;
            } else {
                t->rot.y += 10.0f;
            }
            if (t->pos.z >= 25.0f) {
                u->state = 0;
                u->f_174 = 0;
            }
        }
        break;
    case 20:
        ((BtlModel *)t->obj)->alpha -= 0.08f;
        u->hud_alpha -= 24;
        u->hud_t -= 0.08f;
        battle_icons_fade_out(u);
        if (((BtlModel *)t->obj)->alpha < 0.0f) {
            ((BtlModel *)t->obj)->alpha = 0.0f;
        }
        if (u->hud_alpha < 0) {
            u->hud_alpha = 0;
        }
        if (u->hud_t < 0.0f) {
            u->hud_t = 0.0f;
        }
        break;
    case 5:
        if (u->hud_t <= 0.0f) {
            if (g_battle_units[0].state == 11) {
                sound_06ed00(0x87, battle_d_8C08A5F6[u->index]);
            } else {
                sound_06ed00(0x86, battle_d_8C08A5F6[u->index]);
            }
        }
        if (u->status & 1) {
            u->hud_alpha += 6;
            u->hud_t += 0.02f;
            battle_icons_fade_in(u);
            if (u->hud_alpha > 255) {
                u->hud_alpha = 255;
            }
            if (u->hud_t > 1.0f) {
                u->hud_t = 1.0f;
            }
            if (u->hud_alpha >= 255 && u->hud_t >= 1.0f) {
                if (g_battle_units[0].state == 11) {
                    g_battle_units[0].state = 12;
                    g_battle_units[0].action_timer = 0.0f;
                    g_battle_units[0].action_step = 0.0f;
                }
                u->phase = 3;
                u->state = 22;
            }
        } else {
            ((BtlModel *)t->obj)->alpha += 0.02f;
            u->hud_alpha += 6;
            u->hud_t += 0.02f;
            battle_icons_fade_in(u);
            if (((BtlModel *)t->obj)->alpha > 1.0f) {
                ((BtlModel *)t->obj)->alpha = 1.0f;
            }
            if (u->hud_alpha > 255) {
                u->hud_alpha = 255;
            }
            if (u->hud_t > 1.0f) {
                u->hud_t = 1.0f;
            }
            if (g_battle_units[0].state == 11) {
                t->rot.y += 45.0f;
                if (t->rot.y >= 360.0f) {
                    t->rot.y = 0.0f;
                }
                t->scale.x += 0.02f;
                t->scale.y += 0.02f;
                t->scale.z += 0.02f;
                if (t->scale.x >= 1.0f) {
                    t->scale.x = 1.0f;
                }
                if (t->scale.y >= 1.0f) {
                    t->scale.y = 1.0f;
                }
                if (t->scale.z >= 1.0f) {
                    t->scale.z = 1.0f;
                }
            }
            if (((BtlModel *)t->obj)->alpha >= 1.0f) {
                if (t->rot.y == 180.0f) {
                    if (g_battle_units[0].state == 11) {
                        g_battle_units[0].state = 12;
                        g_battle_units[0].action_timer = 0.0f;
                        g_battle_units[0].action_step = 0.0f;
                        u->state = 27;
                        u->phase = 3;
                    } else {
                        u->state = 0;
                        u->phase = 0;
                    }
                }
            }
        }
        break;
    case 21:
        battle_icons_show(u);
        ((BtlModel *)t->obj)->visible = 1;
        t->scale.x = 1.0f;
        t->scale.y = 1.0f;
        t->scale.z = 1.0f;
        ((BtlModel *)t->obj)->alpha += 0.02f;
        if (((BtlModel *)t->obj)->alpha >= 1.0f) {
            ((BtlModel *)t->obj)->alpha = 1.0f;
            u->phase = 3;
            u->state = 27;
        }
        break;
    case 13:
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        battle_033604(D_8C078A6C);
        if (u->action_timer == 0.0f) {
            model_set_motion(obj, 1);
            u->action_step = 0.03f;
            u->guarding = 1;
            u->phase = 2;
            s30 = u->mp_max / 8;
            if (u->mp < u->mp_max) {
                battle_damage_popup(s30, 0, 0, 255, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 2, 0, 0, u->index);
            }
            u->mp += s30;
            if (u->mp > u->mp_max) {
                u->mp = u->mp_max;
            }
            battle_gauge_anim(&u->f_0FC, s30, u->mp_max, 1, 88);
        }
        if (u->action_timer >= 1.0f) {
            u->action_timer = 0.0f;
            u->action_step = 0.0f;
            u->state = 27;
            u->phase = 3;
        }
        u->action_timer += u->action_step;
        break;
    case 1:
        if (u->phase != 1 && u->phase != 2) {
            break;
        }
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        if (u->action_timer == 0.0f) {
            u->phase = 2;
            u->action_step = 0.03f;
            battle_033604(g_abidata[u->action_id].name);
            battle_b_8C2EBC44 = 0;
            model_set_motion(obj, 4);
            u->lunge = 0.0f;
            s34 = 0;
            battle_035990(u, u->action_id, 0);
            battle_slots_reset(battle_b_8C2EBA5C);
            if (g_battle_units[g_battle_targets[s34]].redirect) {
                for (; g_battle_targets[s34] != -1; s34++) {
                    battle_effect_spawn(3, g_abidata[u->action_id].effect, g_abidata[u->action_id].f56,
                        battle_03bed8(g_abidata[u->action_id].effect),
                        g_battle_pos_rows[battle_party_slot_unit(3)],
                        battle_03bf00(g_abidata[u->action_id].effect),
                        battle_03bf24(g_abidata[u->action_id].effect),
                        battle_03bf4e(g_abidata[u->action_id].effect), u->index, u->action_id);
                }
            } else {
                for (; g_battle_targets[s34] != -1; s34++) {
                    battle_effect_spawn(g_battle_targets[s34], g_abidata[u->action_id].effect, g_abidata[u->action_id].f56,
                        battle_03bed8(g_abidata[u->action_id].effect),
                        g_battle_pos_rows[battle_party_slot_unit(g_battle_targets[s34])],
                        battle_03bf00(g_abidata[u->action_id].effect),
                        battle_03bf24(g_abidata[u->action_id].effect),
                        battle_03bf4e(g_abidata[u->action_id].effect), u->index, u->action_id);
                }
            }
        } else if (u->action_timer < 1.0f) {
            u->lunge++;
            t->pos.z -= 0.2f;
        } else if (u->action_timer >= 1.5f && battle_b_8C2EBC44 == 0) {
            battle_b_8C2EBC44 = 1;
        }
        switch (battle_b_8C2EBC44) {
        case 1:
            for (s34 = 0; g_battle_targets[s34] != -1; s34++) {
                battle_slot_set(battle_b_8C2EBA5C, s34);
            }
            battle_b_8C2EBC44++;
            break;
        case 2:
            if (g_battle_units[g_battle_targets[0]].redirect && g_battle_targets[0] >= 0 && g_battle_targets[0] <= 5) {
                g_battle_units[g_battle_targets[0]].cheer = 1;
            }
            if (u->action_timer > 2.0f) {
                battle_036058(u, &g_abidata[u->action_id]);
                battle_b_8C2EBC44++;
            }
            break;
        case 3:
            if (u->lunge <= 0.0f) {
                u->state = 27;
                u->phase = 3;
                u->action_timer = 0.0f;
                u->action_step = 0.0f;
                u->morale_mark = 0;
            } else {
                u->lunge--;
                t->pos.z += 0.2f;
            }
            break;
        default:
            break;
        }
        u->action_timer += u->action_step;
        break;
    case 19:
        if (u->hud_t >= 1.0f) {
            sound_06ed00(0x88, battle_d_8C08A5F6[u->index]);
        }
        if (u->status & 1) {
            u->hud_alpha -= 6;
            u->hud_t -= 0.02f;
            battle_icons_fade_out(u);
            if (u->hud_alpha < 0) {
                u->hud_alpha = 0;
            }
            if (u->hud_t < 0.0f) {
                u->hud_t = 0.0f;
            }
            if (u->hud_t <= 0.0f) {
                u->state = 0;
                u->phase = 0;
            }
        } else {
            ((BtlModel *)t->obj)->alpha -= 0.02f;
            u->hud_alpha -= 6;
            u->hud_t -= 0.02f;
            battle_icons_fade_out(u);
            t->rot.y += 45.0f;
            if (t->rot.y >= 360.0f) {
                t->rot.y = 0.0f;
            }
            t->scale.x -= 0.02f;
            t->scale.y -= 0.02f;
            t->scale.z -= 0.02f;
            if (t->scale.x <= 0.0f) {
                t->scale.x = 0.0f;
            }
            if (t->scale.y <= 0.0f) {
                t->scale.y = 0.0f;
            }
            if (t->scale.z <= 0.0f) {
                t->scale.z = 0.0f;
            }
            if (((BtlModel *)t->obj)->alpha <= 0.0f) {
                ((BtlModel *)t->obj)->alpha = 0.0f;
            }
            if (u->hud_alpha < 0) {
                u->hud_alpha = 0;
            }
            if (u->hud_t < 0.0f) {
                u->hud_t = 0.0f;
            }
            if (((BtlModel *)t->obj)->alpha <= 0.0f) {
                u->state = 0;
                u->phase = 0;
            }
        }
        break;
    case 11:
        if (u->hud_t >= 1.0f) {
            sound_06ed00(0x88, battle_d_8C08A5F6[u->index]);
        }
        if (u->status & 1) {
            u->hud_alpha -= 6;
            u->hud_t -= 0.02f;
            battle_icons_fade_out(u);
            if (u->hud_alpha < 0) {
                u->hud_alpha = 0;
            }
            if (u->hud_t < 0.0f) {
                u->hud_t = 0.0f;
            }
            if (u->hud_t <= 0.0f) {
                u->state = 0;
                u->phase = 0;
            }
        } else {
            ((BtlModel *)t->obj)->alpha -= 0.02f;
            u->hud_alpha -= 6;
            u->hud_t -= 0.02f;
            battle_icons_fade_out(u);
            t->rot.y += 45.0f;
            if (t->rot.y >= 360.0f) {
                t->rot.y = 0.0f;
            }
            t->scale.x -= 0.02f;
            t->scale.y -= 0.02f;
            t->scale.z -= 0.02f;
            if (t->scale.x <= 0.0f) {
                t->scale.x = 0.0f;
            }
            if (t->scale.y <= 0.0f) {
                t->scale.y = 0.0f;
            }
            if (t->scale.z <= 0.0f) {
                t->scale.z = 0.0f;
            }
            if (((BtlModel *)t->obj)->alpha <= 0.0f) {
                ((BtlModel *)t->obj)->alpha = 0.0f;
            }
            if (u->hud_alpha < 0) {
                u->hud_alpha = 0;
            }
            if (u->hud_t < 0.0f) {
                u->hud_t = 0.0f;
            }
            if (((BtlModel *)t->obj)->alpha <= 0.0f) {
                u->state = 0;
                u->phase = 0;
            }
        }
        break;
    case 23:
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        battle_033604(D_8C078A74);
        if (u->action_timer == 0.0f) {
            sound_06ed00(24, battle_d_8C08A5F6[u->index]);
            u->phase = 2;
            u->action_step = 0.03f;
            u->action_step = 1.1f;
        }
        if (u->action_timer > 1.0f) {
            ((BtlModel *)t->obj)->alpha -= 0.1f;
            u->hud_alpha -= 30;
            u->hud_t -= 0.1f;
            t->scale.y += 10.0f;
            battle_icons_fade_out(u);
            t->pos.y += 0.5f;
            if (((BtlModel *)t->obj)->alpha <= 0.0f) {
                ((BtlModel *)t->obj)->alpha = 0.0f;
            }
            if (u->hud_alpha < 0) {
                u->hud_alpha = 0;
            }
            if (u->hud_t < 0.0f) {
                u->hud_t = 0.0f;
            }
            if (u->action_timer > 30.0f) {
                memcpy(&g_battle_reserve_party[u->action_param1], &g_battle_units[u->action_param0], 400);
                g_battle_units[u->action_param0].f_0BA = 0;
                battle_02fff6(&g_battle_units[0].f_0A0[u->f_094], &g_battle_units[0].f_0A4[u->action_param1]);
                g_battle_units[u->action_param0].status = 0;
                g_battle_units[u->action_param0].state = 27;
                g_battle_units[u->action_param0].phase = 3;
                g_battle_reserve_party[u->action_param1].index = -1;
                g_battle_reserve_party[u->action_param1].pos_slot = -1;
                g_battle_reserve_party[u->action_param1].f_0BA = 0;
                if (!(g_battle_reserve_party[u->action_param1].status & 1)) {
                    g_battle_reserve_party[u->action_param1].status = 0;
                    g_battle_reserve_party[u->action_param1].f_09C = 0;
                }
                g_battle_units[u->action_param0].hp = 0;
                g_battle_units[u->action_param0].f_0E8 = 0;
                g_battle_reserve_party[u->action_param1].f_0E8 = 1;
                u->action_timer = 0.0f;
                u->action_step = 0.0f;
                task_kill(hud->tasks[u->f_094]);
                hud->tasks[u->f_094] = 0;
                return;
            }
        }
        u->action_timer += u->action_step;
        break;
    case 24:
        if (u->action_timer == 0.0f) {
            sound_06ed00(0x88, battle_d_8C08A5F6[u->index]);
            u->phase = 2;
            u->action_step = 0.03f;
        }
        if (u->action_timer > 1.0f) {
            ((BtlModel *)t->obj)->alpha -= 0.02f;
            u->hud_alpha -= 6;
            u->hud_t -= 0.02f;
            battle_icons_fade_out(u);
            if (((BtlModel *)t->obj)->alpha <= 0.0f) {
                ((BtlModel *)t->obj)->alpha = 0.0f;
            }
            if (u->hud_alpha < 0) {
                u->hud_alpha = 0;
            }
            if (u->hud_t < 0.0f) {
                u->hud_t = 0.0f;
            }
            if (((BtlModel *)t->obj)->alpha <= 0.0f) {
                g_battle_units[u->action_param0].f_0BA = 0;
                g_battle_units[u->action_param0].state = 27;
                g_battle_units[u->action_param0].phase = 3;
                g_battle_units[u->action_param0].f_0E8 = 0;
                u->action_timer = 0.0f;
                u->action_step = 0.0f;
                task_kill(hud->tasks[u->f_094]);
                hud->tasks[u->f_094] = 0;
                return;
            }
        }
        u->action_timer += u->action_step;
        break;
    case 4:
        if (((BtlModel *)t->obj)->alpha > 0.0f) {
            ((BtlModel *)t->obj)->alpha -= 0.02f;
            t->scale.x -= 0.02f;
            t->scale.y += 0.02f;
            t->scale.z -= 0.02f;
            if (t->scale.x < 0.0f) {
                t->scale.x = 0.0f;
            }
            if (t->scale.y > 1.0f) {
                t->scale.y = 1.0f;
            }
            if (t->scale.z < 0.0f) {
                t->scale.z = 0.0f;
            }
            battle_icons_fade_out(u);
        } else {
            c43 = 0;
            if (battle_03c3a2()) {
                c43 = 1;
            }
            l88 = &g_battle_units[1];
            if (l88->f_0BA == 1 && !(l88->status & 1)) {
                if (l88->power_down > 0) {
                    c43 = 1;
                }
            }
            l88 = &g_battle_units[2];
            if (l88->f_0BA == 1 && !(l88->status & 1)) {
                if (l88->power_down > 0) {
                    c43 = 1;
                }
            }
            l88 = &g_battle_units[4];
            if (l88->f_0BA == 1 && !(l88->status & 1)) {
                if (l88->power_down > 0) {
                    c43 = 1;
                }
            }
            l88 = &g_battle_units[5];
            if (l88->f_0BA == 1 && !(l88->status & 1)) {
                if (l88->power_down > 0) {
                    c43 = 1;
                }
            }
            if (!c43) {
                if (u->index == 1) {
                    l88 = &g_battle_units[2];
                } else {
                    l88 = &g_battle_units[1];
                }
                memset(battle_b_8C2EBC46, 0, 20);
                strcpy(battle_b_8C2EBC46, u->name);
                if (l88->element == 12) {
                    if (l88->atk < 255) {
                        l84 = l88->rank * 100 / 16;
                        l80 = battle_rand_percent(0, 100);
                        if (l80 < l84) {
                            if (l88->f_0BA == 1 && !(l88->status & 1) && !(l88->status & 8)) {
                                l88->rage = 10000;
                                battle_03c3f4(0);
                            }
                        }
                    }
                }
            }
            ((BtlModel *)t->obj)->alpha = 0.0f;
            ((BtlModel *)t->obj)->visible = 0;
            battle_icons_hide(u);
            u->state = 22;
            u->status &= 1;
            t->pos.x = battle_b_8C2EC6FC[battle_0325fe(u->pos_slot)].x;
            t->pos.y = battle_b_8C2EC6FC[battle_0325fe(u->pos_slot)].y;
            t->pos.z = battle_b_8C2EC6FC[battle_0325fe(u->pos_slot)].z;
        }
        break;
    case 22:
        break;
    case 26:
        battle_033604(D_8C078A74);
        if (u->action_timer == 0.0f) {
            sound_06ed00(24, battle_d_8C08A5F6[u->index]);
            u->phase = 2;
            u->action_step = 0.03f;
            u->action_step = 1.1f;
        }
        if (u->action_timer > 1.0f) {
            ((BtlModel *)t->obj)->alpha -= 0.04f;
            u->hud_alpha -= 6;
            u->hud_t -= 0.04f;
            battle_icons_fade_out(u);
            t->rot.y += 45.0f;
            if (t->rot.y >= 360.0f) {
                t->rot.y = 0.0f;
            }
            t->scale.x -= 0.02f;
            t->scale.y -= 0.02f;
            t->scale.z -= 0.02f;
            if (t->scale.x <= 0.0f) {
                t->scale.x = 0.0f;
            }
            if (t->scale.y <= 0.0f) {
                t->scale.y = 0.0f;
            }
            if (t->scale.z <= 0.0f) {
                t->scale.z = 0.0f;
            }
            if (((BtlModel *)t->obj)->alpha <= 0.0f) {
                ((BtlModel *)t->obj)->alpha = 0.0f;
            }
            if (u->hud_alpha < 0) {
                u->hud_alpha = 0;
            }
            if (u->hud_t < 0.0f) {
                u->hud_t = 0.0f;
            }
            if (u->action_timer > 30.0f) {
                memcpy(&g_battle_reserve_party[u->action_param1], &g_battle_units[u->action_param0], 400);
                g_battle_units[u->action_param0].f_0BA = 0;
                battle_02fff6(&g_battle_units[0].f_0A0[u->f_094], &g_battle_units[0].f_0A4[u->action_param1]);
                g_battle_units[u->action_param0].status = 0;
                g_battle_units[u->action_param0].state = 27;
                g_battle_units[u->action_param0].phase = 3;
                g_battle_reserve_party[u->action_param1].index = -1;
                g_battle_reserve_party[u->action_param1].pos_slot = -1;
                g_battle_reserve_party[u->action_param1].f_0BA = 0;
                if (!(g_battle_reserve_party[u->action_param1].status & 1)) {
                    g_battle_reserve_party[u->action_param1].status = 0;
                    g_battle_reserve_party[u->action_param1].f_09C = 0;
                }
                g_battle_units[u->action_param0].hp = 0;
                g_battle_units[u->action_param0].f_0E8 = 0;
                g_battle_reserve_party[u->action_param1].f_0E8 = 1;
                u->action_timer = 0.0f;
                u->action_step = 0.0f;
                task_kill(hud->tasks[u->f_094]);
                hud->tasks[u->f_094] = 0;
                return;
            }
        }
        u->action_timer += u->action_step;
        break;
    case 25:
        u->mp_drain -= u->mp_drain_step;
        u->mp = u->mp_drain;
        if (u->mp <= 0) {
            u->mp = 0;
            u->f_0FC = 0.0f;
            u->f_174 = 0;
            u->state = u->f_070;
            u->phase = u->f_06C;
        }
        break;
    default:
        break;
    }
    if (u->status & 16) {
        if (!u->f_0C8 && g_battle_units[3].hp > 0) {
            if (!battle_msg_slot_any() && u->state == 27 && u->phase == 3) {
                if (u->hit_damage <= 0 && !(g_battle_units[3].status & 1)) {
                    u->hp -= u->poison_dose;
                    battle_gauge_anim(&u->f_0F8, u->poison_dose, u->hp_max, 0, 88);
                    battle_damage_popup(u->poison_dose, 255, 0, 255, 1.0f / 15.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 1, 0, 0, u->index);
                    if (u->hp <= 0) {
                        model_set_motion(obj, 6);
                    }
                }
                u->f_0C8 = 1;
            }
        }
    }
end:
    battle_033cca(u->hp, u->hp_max, 30, &s22, &s20, &s18);
    battle_033cca(u->mp, u->mp_max, 30, &s16_, &s14, &s12);
    if (u->hp <= 0) {
        s22 = 1;
        s20 = 0;
        s18 = 0;
    }
    if (u->mp <= 0) {
        s16_ = 1;
        s14 = 0;
        s12 = 0;
    }
    if (u->hp <= 0) {
        u->hp = 0;
    }
    if (u->mp <= 0) {
        u->mp = 0;
    }
    battle_model_set_pos(obj, u);
    if (!(u->status & 8)) {
        if (u->anim_speed == 0.0f) {
            u->anim_speed = 1.0f;
        }
    }
    if (u->f_174 > 0) {
        obj->speed = u->anim_speed * u->f_174;
    } else {
        obj->speed = u->anim_speed;
    }
    obj->hp_pct = u->hp * 100 / u->hp_max;
    if (!(u->status & 8)) {
        model_task_update(t);
    }
    battle_draw_status_icons(u, u->status, u->icon_x, u->icon_y, u->f_118);
    if (u->f_000) {
        battle_draw_bar(u->f_0EC, u->f_0F0, 88, 16, -3, ((u->hud_alpha / 2) << 24) | 0xC8C800, ((u->hud_alpha / 24) << 24) | 0x404000,
            ((u->hud_alpha / 2) << 24) | 0xC8C800, ((u->hud_alpha / 24) << 24) | 0x404000);
        print_text_ex(u->name, u->f_0EC, u->f_0F0, -2, 3, (u->hud_alpha << 24) | 0xFFFFFF);
    } else {
        battle_draw_bar(u->f_0EC, u->f_0F0, 88, 16, -3, ((u->hud_alpha / 2) << 24) | 0xC8C8C8, ((u->hud_alpha / 24) << 24) | 0x404040,
            ((u->hud_alpha / 2) << 24) | 0xC8C8C8, ((u->hud_alpha / 24) << 24) | 0x404040);
        print_text_ex(u->name, u->f_0EC, u->f_0F0, -2, 3, (u->hud_alpha << 24) | 0xFFFF00);
    }
    battle_draw_bar(u->f_0EC, u->f_0F0 + 20.0f, 88, 16, -5, ((u->hud_alpha / 2) << 24) | 0xC8C8C8, ((u->hud_alpha / 24) << 24) | 0x404040,
            ((u->hud_alpha / 2) << 24) | 0xC8C8C8, ((u->hud_alpha / 24) << 24) | 0x404040);
    battle_draw_bar(u->f_0EC + 34.0f, u->f_0F0 + 28.0f, 88, 4, -4, ((u->hud_alpha / 4) << 24) | 0xFF0000, ((u->hud_alpha / 4) << 24) | 0xFF0000,
        ((u->hud_alpha / 4) << 24) | 0xFF0000, ((u->hud_alpha / 4) << 24) | 0xFF0000);
    battle_draw_bar(u->f_0EC + 34.0f, u->f_0F0 + 28.0f, u->f_0F8, 4, -3, (u->hud_alpha << 24) | 0x6400, (u->hud_alpha << 24) | 0x6400,
        (u->hud_alpha << 24) | 0x6400, (u->hud_alpha << 24) | 0x6400);
    battle_03bf78(D_8C078A7C, u->f_0EC, u->f_0F0 + 16.0f, -2.0f, s22, s20, s18, u->hud_t, 1);
    sprintf(buf, battle_d_8C078A80, u->hp);
    battle_03bf78(buf, u->f_0EC + 48.0f, u->f_0F0 + 16.0f, -2.0f, s22, s20, s18, u->hud_t, 1);
    battle_draw_bar(u->f_0EC, u->f_0F0 + 40.0f, 88, 16, -5, ((u->hud_alpha / 2) << 24) | 0xC8C8C8, ((u->hud_alpha / 24) << 24) | 0x404040,
            ((u->hud_alpha / 2) << 24) | 0xC8C8C8, ((u->hud_alpha / 24) << 24) | 0x404040);
    battle_draw_bar(u->f_0EC + 34.0f, u->f_0F0 + 48.0f, 88, 4, -4, ((u->hud_alpha / 4) << 24) | 0xFF0000, ((u->hud_alpha / 4) << 24) | 0xFF0000,
        ((u->hud_alpha / 4) << 24) | 0xFF0000, ((u->hud_alpha / 4) << 24) | 0xFF0000);
    battle_draw_bar(u->f_0EC + 34.0f, u->f_0F0 + 48.0f, u->f_0FC, 4, -3, (u->hud_alpha << 24) | 0x7F7F, (u->hud_alpha << 24) | 0x7F7F,
        (u->hud_alpha << 24) | 0x7F7F, (u->hud_alpha << 24) | 0x7F7F);
    battle_03bf78(D_8C078A84, u->f_0EC, u->f_0F0 + 36.0f, -2.0f, s16_, s14, s12, u->hud_t, 1);
    sprintf(buf, battle_d_8C078A80, u->mp);
    battle_03bf78(buf, u->f_0EC + 48.0f, u->f_0F0 + 36.0f, -2.0f, s16_, s14, s12, u->hud_t, 1);
    if (u->hud_alpha > 0) {
        battle_03af3c(u->index);
    }
}
extern BtlAluaState B_8C2EBA64[];

void battle_alua_update(Task *t);

Task *battle_alua_create(BtlUnit *u, Vec3f pos)
{
    Task *t;
    BtlAluaState *st;
    s32 unused;

    st = &B_8C2EBA64[0];
    if ((t = task_create(5, 0, battle_alua_update, 0, 7, 2, 3, 0)) == 0) {
        return 0;
    }
    t->user_ptr = u;
    t->pos.x = pos.x;
    t->pos.y = pos.y;
    t->pos.z = pos.z;
    u->hud_alpha = 0;
    u->hud_t = 0.0f;
    battle_icons_setup(u);
    battle_icons_hide(u);
    u->state = 5;
    u->icon_x = battle_d_8C08A5AC[u->index].x;
    u->icon_y = battle_d_8C08A5AC[u->index].y;
    u->f_118 = battle_d_8C08A5AC[u->index].z;
    t->pos.z = -2.0f;
    st->f4 = 4;
    st->f2 = 70;
    return t;
}
void battle_alua_update(Task *t)
{
    BtlHud *hud;
    BtlUnit *u;
    BtlUnit *l56;
    BtlAluaState *st;
    char buf[32];
    s32 l16;
    s16 s14;
    s16 s12;
    s16 s10, s8, s6;
    s16 x;
    s32 l0;

    hud = battle_b_8C2EBCE4->work;
    u = g_battle_units;
    st = &B_8C2EBA64[0];
    s10 = 0;
    s8 = 0;
    s6 = 0;
    if (!u->f_0C0 && u->f_0CA) {
        battle_status_update(u, 0);
        battle_status_tick_a(u);
        u->f_0C0 = 1;
        u->guarding = 0;
    }
    if (u->f_16E) {
        memset(battle_b_8C2EBC8C, 0, 40);
        strcpy(battle_b_8C2EBC8C, u->name);
        strcat(battle_b_8C2EBC8C, D_8C08A578);
        x = text_center_x(battle_b_8C2EBC8C, 0, 640, 24);
        print_text_ex(battle_b_8C2EBC8C, x, 312, -2, 1, -1);
        if (g_pad_work.cur->pressed & PAD_A) {
            u->f_16E = 0;
        } else {
            goto end;
        }
    }
    if (u->power_down >= 20000) {
        if (u->power_down == 20000) {
            u->power_down = 30000;
            u->pending_kind = 4;
            u->stat_delta = -25;
            u->pending_hit = 0;
            u->hit_timer = 0.0f;
            u->hit_step = 0.0f;
            u->redirect = 0;
        }
    }
    if (u->pending_kind != 0) {
        if (u->power_down == 30000) {
            battle_execute_action(u, 2);
            u->power_down = 0;
            battle_b_8C2EBA50 = 1;
        } else {
            battle_execute_action(u, 0);
        }
        goto end;
    }
    if (u->hit_delay > 0) {
        u->hit_delay--;
    }
    if (u->pending_hit && u->hit_delay <= 0) {
        if (u->pending_hit < 0) {
            u->hit_timer = 0.0f;
            u->hit_step = 0.03f;
            u->pending_hit *= -1;
        }
        if (u->hit_timer == 0.0f) {
            battle_b_8C2EBA50 = 0;
            if (u->f_09C) {
                u->status |= u->f_09C;
                if (u->status & 0x40000) {
                } else if (u->status & 0x20000) {
                } else if (u->status & 0x8000) {
                    battle_pick_targets();
                }
            }
            if (u->hit_damage > 0) {
                if (u->guarding) {
                    u->hit_damage = u->hit_damage * 70 / 100;
                    if (u->hit_damage < 1) {
                        u->hit_damage = 1;
                    }
                }
                u->hp -= u->hit_damage;
                battle_gauge_anim(&u->f_0F8, u->hit_damage, u->hp_max, 0, 88);
                u->f_0E0 += u->hit_damage;
                if (u->f_0E0 > u->hp_max) {
                    u->f_0E0 = u->hp_max;
                }
                sound_06ed00(u->hit_se, battle_d_8C08A5F6[u->index]);
            }
            battle_damage_popup(u->hit_damage, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 1, 0, 0, u->index);
            if (u->hit_damage > 0) {
                battle_status_panel_create(0, u, s10, s8, t->pos, s6, u->hud_alpha, 0, 0, 0, 0);
            }
        } else if (u->hit_timer >= 1.0f) {
            if (u->hp > 0) {
                s12 = 0;
                if (battle_b_8C2EBA60 != -1) {
                    s12 = 1;
                }
                if (battle_b_8C2EBA62 != -1) {
                    s12 = 1;
                }
                if (battle_039a78(u, s12)) {
                    if (g_pad_work.cur->pressed & PAD_A) {
                        battle_b_8C2EC7AE = 0;
                        u->f_09C = 0;
                        u->pending_hit = 0;
                        u->hit_damage = 0;
                        u->hit_timer = 0.0f;
                        u->hit_step = 0.0f;
                        battle_b_8C2EBA50 = 1;
                        if (u->hp <= 0) {
                            goto dead;
                        }
                    }
                } else if (u->power_down == 10000) {
                    u->power_down = 20000;
                } else {
                    u->f_09C = 0;
                    u->pending_hit = 0;
                    u->hit_damage = 0;
                    u->hit_timer = 0.0f;
                    u->hit_step = 0.0f;
                    battle_b_8C2EBA50 = 1;
                    if (u->hp <= 0) {
                        goto dead;
                    }
                }
            } else {
                u->f_09C = 0;
                u->pending_hit = 0;
                u->hit_damage = 0;
                u->hit_timer = 0.0f;
                u->hit_step = 0.0f;
                battle_b_8C2EBA50 = 1;
                if (u->hp <= 0) {
                    goto dead;
                }
            }
        }
        u->hit_timer += u->hit_step;
        goto end;
    }
dead:
    if (u->hp <= 0 && !(u->status & 1)) {
        battle_unit_set_dead(u);
        s10 = 1;
        s8 = 0;
        s6 = 0;
    }
    switch (u->state) {
    case 13:
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        battle_033604(D_8C078A6C);
        if (u->action_timer == 0.0f) {
            u->action_step = 0.03f;
            u->guarding = 1;
            u->phase = 2;
        }
        if (u->action_timer >= 1.0f) {
            u->action_timer = 0.0f;
            u->action_step = 0.0f;
            u->state = 27;
            u->phase = 3;
        }
        u->action_timer += u->action_step;
        break;
    case 20:
        u->hud_alpha -= 24;
        u->hud_t -= 0.08f;
        battle_icons_fade_out(u);
        if (u->hud_alpha < 0) {
            u->hud_alpha = 0;
        }
        if (u->hud_t < 0.0f) {
            u->hud_t = 0.0f;
        }
        break;
    case 5:
        u->hud_alpha += 6;
        u->hud_t += 0.02f;
        battle_icons_fade_in(u);
        if (u->hud_alpha > 255) {
            u->hud_alpha = 255;
        }
        if (u->hud_t > 1.0f) {
            u->hud_t = 1.0f;
        }
        if (u->hud_t >= 1.0f) {
            u->state = 0;
            u->phase = 0;
        }
        break;
    case 10:
        if (u->phase != 1 && u->phase != 2) {
            break;
        }
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        if (u->action_timer == 0.0f) {
            u->phase = 2;
            u->action_step = 0.08f;
            battle_b_8C2EBC44 = 0;
            battle_033604(D_8C078A88);
            if (u->status & 2) {
                battle_build_target_list(u, 10, 0);
                u->f_046 = battle_party_slot_unit(g_battle_targets[0]);
            }
            battle_slots_reset(battle_b_8C2EBA5C);
            for (s14 = 0; g_battle_targets[s14] != -1; s14++) {
                    battle_effect_spawn(g_battle_targets[s14], battle_b_8C6F4888[u->action_id].effect, battle_b_8C6F4888[u->action_id].f2a,
                        battle_03bed8(battle_b_8C6F4888[u->action_id].effect),
                        g_battle_pos_rows[battle_party_slot_unit(g_battle_targets[s14])],
                        battle_03bf00(battle_b_8C6F4888[u->action_id].effect),
                        battle_03bf24(battle_b_8C6F4888[u->action_id].effect),
                        battle_03bf4e(battle_b_8C6F4888[u->action_id].effect), u->index, u->action_id);
            }
        } else if (u->action_timer >= 1.5f) {
            if (battle_b_8C2EBC44 == 0) {
                battle_b_8C2EBC44 = 1;
            }
            for (s14 = 0; g_battle_targets[s14] != -1; s14++) {
                g_battle_units[g_battle_targets[s14]].hit_delay = battle_03bf4e(battle_b_8C6F4888[u->action_id].effect);
            }
        }
        switch (battle_b_8C2EBC44) {
        case 1:
            for (s14 = 0; g_battle_targets[s14] != -1; s14++) {
                battle_slot_set(battle_b_8C2EBA5C, s14);
            }
            battle_b_8C2EBC44++;
            break;
        case 2:
            if (battle_039ce6(0) == 1) {
                u->f_046 = battle_party_slot_unit(g_battle_targets[0]);
                l56 = battle_unit_index(u->f_046);
                l56->cheer = 1;
            }
            battle_b_8C2EBC44++;
            break;
        case 3:
            if (u->action_timer > 2.0f) {
                l56 = battle_unit_index(u->f_046);
                l56->pending_hit = -1;
                l56->f_046 = u->f_046;
                if (battle_033e00(u->spd, l56->spd)) {
                    l56->hit_damage = battle_0340e0(u, l56);
                } else {
                    l56->hit_damage = -1;
                }
                battle_b_8C2EBC44++;
            }
            break;
        case 4:
            u->state = 27;
            u->phase = 3;
            u->action_timer = 0.0f;
            u->action_step = 0.0f;
            u->morale_mark = 0;
            break;
        default:
            break;
        }
        u->action_timer += u->action_step;
        break;
    case 3:
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        if (u->action_timer == 0.0f) {
            if (u->status & 2) {
                battle_build_target_list(u, 3, 0);
            }
            u->phase = 2;
            u->action_step = 0.03f;
            battle_b_8C2EBC44 = 0;
            battle_034a40(g_battle_units, 0, u->f_068);
            l56 = battle_unit_index(u->f_046);
            l56->f_046 = u->f_046;
            gamedata_04cc84(u->f_068);
            battle_slots_reset(battle_b_8C2EBA5C);
            for (s14 = 0; g_battle_targets[s14] != -1; s14++) {
                battle_effect_spawn(g_battle_targets[s14], g_abidata[g_itemdata[u->f_068].abi].effect, g_abidata[g_itemdata[u->f_068].abi].f56,
                    battle_03bed8(g_abidata[g_itemdata[u->f_068].abi].effect),
                    g_battle_pos_rows[battle_party_slot_unit(g_battle_targets[s14])],
                    battle_03bf00(g_abidata[g_itemdata[u->f_068].abi].effect),
                    battle_03bf24(g_abidata[g_itemdata[u->f_068].abi].effect),
                    battle_03bf4e(g_abidata[g_itemdata[u->f_068].abi].effect), u->index, g_itemdata[u->f_068].abi);
            }
        } else if (u->action_timer >= 1.5f && battle_b_8C2EBC44 == 0) {
            battle_b_8C2EBC44 = 1;
        }
        battle_033604(g_itemdata[u->f_068].name);
        switch (battle_b_8C2EBC44) {
        case 1:
            for (s14 = 0; g_battle_targets[s14] != -1; s14++) {
                battle_slot_set(battle_b_8C2EBA5C, s14);
            }
            battle_b_8C2EBC44++;
            break;
        case 2:
            if (u->action_timer > 2.0f) {
                battle_034fd8(u, g_itemdata[u->f_068].f14, u->f_068);
                battle_b_8C2EBC44++;
            }
            break;
        case 3:
            u->state = 27;
            u->phase = 3;
            u->action_timer = 0.0f;
            u->action_step = 0.0f;
            break;
        default:
            break;
        }
        u->action_timer += u->action_step;
        break;
    case 8:
        if (u->phase != 1 && u->phase != 2) {
            break;
        }
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        if (u->action_timer == 0.0f) {
            se_play(0x89);
            u->phase = 2;
            u->action_step = 0.03f;
            battle_b_8C2EBC44 = 0;
            battle_033604(D_8C078A90);
            if (u->status & 2) {
                battle_build_target_list(u, 8, 0);
            }
            battle_slots_reset(battle_b_8C2EBA5C);
            for (s14 = 0; g_battle_targets[s14] != -1; s14++) {
                battle_effect_spawn(g_battle_targets[s14], g_abidata[g_battle_reserve_party[u->action_param0].f_10A].effect, g_abidata[g_battle_reserve_party[u->action_param0].f_10A].f56,
                    battle_03bed8(g_abidata[g_battle_reserve_party[u->action_param0].f_10A].effect),
                    g_battle_pos_rows[battle_party_slot_unit(g_battle_targets[s14])],
                    battle_03bf00(g_abidata[g_battle_reserve_party[u->action_param0].f_10A].effect),
                    battle_03bf24(g_abidata[g_battle_reserve_party[u->action_param0].f_10A].effect),
                    battle_03bf4e(g_abidata[g_battle_reserve_party[u->action_param0].f_10A].effect), u->index, g_battle_reserve_party[u->action_param0].f_10A);
            }
            g_battle_reserve_party[u->action_param0].status = 1;
            g_battle_reserve_party[u->action_param0].hp = 0;
            g_battle_reserve_party[u->action_param0].f_0F8 = 0.0f;
        } else if (u->action_timer >= 1.5f && battle_b_8C2EBC44 == 0) {
            battle_b_8C2EBC44 = 1;
        }
        switch (battle_b_8C2EBC44) {
        case 1:
            for (s14 = 0; g_battle_targets[s14] != -1; s14++) {
                battle_slot_set(battle_b_8C2EBA5C, s14);
            }
            battle_b_8C2EBC44++;
            break;
        case 2:
            if (u->action_timer > 2.25f) {
                battle_0389a4(&g_battle_reserve_party[u->action_param0], u);
                battle_b_8C2EBC44++;
            }
            break;
        case 3:
            if (u->action_timer > 3.75f) {
                battle_0398c0(&g_battle_reserve_party[u->action_param0], u);
                battle_b_8C2EBC44++;
            }
            break;
        case 4:
            if (g_battle_reserve_party[u->action_param0].f_10A == 83) {
                u->state = 27;
                u->phase = 3;
                u->action_timer = 0.0f;
                u->action_step = 0.0f;
            } else if (u->action_timer > 4.5f) {
                u->state = 27;
                u->phase = 3;
                u->action_timer = 0.0f;
                u->action_step = 0.0f;
            }
            break;
        default:
            break;
        }
        u->action_timer += u->action_step;
        break;
    case 11:
        u->phase = 2;
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        battle_033604(D_8C078A98);
        if (u->action_timer == 0.0f) {
            u->action_step = 0.03f;
            battle_d_8C08A5F4 = 0;
            if ((battle_b_8C2EBCC8 = battle_unit_targets_mask(u, u->action_param0 - 1, u->action_param1)) == -1) {
                u->f_085 = 1;
                u->f_086 = 1;
            }
        }
        if (u->action_timer >= 1.0f) {
            switch (battle_d_8C08A5F4) {
            case 0:
                u->phase = 2;
                g_battle_units[u->action_param0].state = 11;
                if (battle_b_8C2EBCC8 != -1) {
                    u->f_094 = battle_0325b2(u->action_param0);
                    if (battle_b_8C2EBCC8 != 2) {
                        battle_d_8C08A5F4++;
                    } else {
                        battle_d_8C08A5F4 = 2;
                    }
                } else {
                    battle_d_8C08A5F4 = 6;
                }
                break;
            case 1:
                if (battle_b_8C2EBCC8 != 2 && g_battle_units[u->action_param0].state == 0) {
                    battle_b_8C2EBCCA = battle_get_unit_pos(u->action_param0, &B_8C2EBCBC, 0);
                    model_slot_free(battle_b_8C2EBCCA);
                    task_kill(hud->tasks[u->f_094]);
                    hud->tasks[u->f_094] = 0;
                    battle_d_8C08A5F4++;
                }
                break;
            case 2:
                if (battle_b_8C2EBCC8 != 1) {
                    battle_b_8C2EBCCA = battle_get_unit_pos(u->action_param0, &B_8C2EBCBC, 0);
                    model_slot_free(battle_b_8C2EBCCA);
                    battle_b_8C2EBCB8 = model_slot_load0(g_battle_units[0].f_0A4[u->action_param1], battle_b_8C2EBCCA);
                }
                battle_d_8C08A5F4++;
                break;
            case 3:
                if (battle_b_8C2EBCC8 == 0) {
                    if (file_load_done(battle_b_8C2EBCB8) == 1) {
                        memcpy(&B_8C2EBAB0, &g_battle_units[u->action_param0], 400);
                        memcpy(&g_battle_units[u->action_param0], &g_battle_reserve_party[u->action_param1], 400);
                        memcpy(&g_battle_reserve_party[u->action_param1], &B_8C2EBAB0, 400);
                        g_battle_units[u->action_param0].index = B_8C2EBAB0.index;
                        g_battle_units[u->action_param0].pos_slot = B_8C2EBAB0.pos_slot;
                        g_battle_units[u->action_param0].f_0BA = 1;
                        g_battle_units[u->action_param0].f_0C8 = 1;
                        g_battle_reserve_party[u->action_param1].index = -1;
                        g_battle_reserve_party[u->action_param1].pos_slot = -1;
                        g_battle_reserve_party[u->action_param1].f_0BA = 0;
                        if (!(g_battle_reserve_party[u->action_param1].status & 1)) {
                            g_battle_reserve_party[u->action_param1].status = 0;
                            g_battle_reserve_party[u->action_param1].f_09C = 0;
                        }
                        battle_02fff6(&g_battle_units[0].f_0A0[u->f_094], &g_battle_units[0].f_0A4[u->action_param1]);
                        hud->tasks[u->f_094] = battle_mind_create(&g_battle_units[u->action_param0], battle_b_8C2EBCCA, 1, B_8C2EBCBC);
                        g_battle_units[u->action_param0].f_0EC = g_battle_pos_rows[battle_party_slot_unit(u->action_param0)].x;
                        g_battle_units[u->action_param0].f_0F0 = g_battle_pos_rows[battle_party_slot_unit(u->action_param0)].y;
                        g_battle_units[u->action_param0].f_0F4 = g_battle_pos_rows[battle_party_slot_unit(u->action_param0)].z;
                        g_battle_units[u->action_param0].state = 5;
                        battle_d_8C08A5F4++;
                    }
                } else if (battle_b_8C2EBCC8 == 1) {
                    memcpy(&g_battle_reserve_party[u->action_param1], &g_battle_units[u->action_param0], 400);
                    g_battle_units[u->action_param0].f_0BA = 0;
                    battle_02fff6(&g_battle_units[0].f_0A0[u->f_094], &g_battle_units[0].f_0A4[u->action_param1]);
                    g_battle_units[u->action_param0].status = 0;
                    g_battle_units[u->action_param0].state = 27;
                    g_battle_units[u->action_param0].phase = 3;
                    g_battle_reserve_party[u->action_param1].index = -1;
                    g_battle_reserve_party[u->action_param1].pos_slot = -1;
                    g_battle_reserve_party[u->action_param1].f_0BA = 0;
                    if (!(g_battle_reserve_party[u->action_param1].status & 1)) {
                        g_battle_reserve_party[u->action_param1].status = 0;
                        g_battle_reserve_party[u->action_param1].f_09C = 0;
                    }
                    u->state = 12;
                    g_battle_units[u->action_param0].status = 0;
                    g_battle_units[u->action_param0].f_09C = 0;
                    g_battle_units[u->action_param0].f_0E8 = 0;
                    g_battle_reserve_party[u->action_param1].f_0E8 = 1;
                    battle_d_8C08A5F4++;
                } else if (battle_b_8C2EBCC8 == 2) {
                    if (file_load_done(battle_b_8C2EBCB8) == 1) {
                        memcpy(&g_battle_units[u->action_param0], &g_battle_reserve_party[u->action_param1], 400);
                        g_battle_units[u->action_param0].f_0EC = g_battle_pos_rows[battle_party_slot_unit(u->action_param0)].x;
                        g_battle_units[u->action_param0].f_0F0 = g_battle_pos_rows[battle_party_slot_unit(u->action_param0)].y;
                        g_battle_units[u->action_param0].f_0F4 = g_battle_pos_rows[battle_party_slot_unit(u->action_param0)].z;
                        battle_02fff6(&g_battle_units[0].f_0A0[u->f_094], &g_battle_units[0].f_0A4[u->action_param1]);
                        g_battle_units[u->action_param0].state = 5;
                        g_battle_units[u->action_param0].f_0BA = 1;
                        g_battle_units[u->action_param0].index = u->action_param0;
                        g_battle_units[u->action_param0].pos_slot = battle_party_slot_unit(u->action_param0);
                        g_battle_units[u->action_param0].f_0E8 = 1;
                        g_battle_units[u->action_param0].f_0C8 = 1;
                        g_battle_reserve_party[u->action_param1].f_0E8 = 0;
                        g_battle_reserve_party[u->action_param1].status = 0;
                        g_battle_reserve_party[u->action_param1].f_09C = 0;
                        hud->tasks[u->f_094] = battle_mind_create(&g_battle_units[u->action_param0], battle_b_8C2EBCCA, 1, B_8C2EBCBC);
                        battle_d_8C08A5F4++;
                    }
                }
                break;
            case 4:
                break;
            case 5:
                u->state = 27;
                u->phase = 3;
                battle_d_8C08A5F4 = 0;
                u->f_094 = -1;
                break;
            case 6:
                if (u->action_timer >= 2.0f) {
                    battle_d_8C08A5F4 = 5;
                }
                break;
            }
        }
        u->action_timer += u->action_step;
        break;
    case 19:
        if (u->heal_amount != 0) {
            if (u->action_timer == 0.0f) {
                u->action_step = 0.03f;
                battle_d_8C08A5F4 = 0;
            }
            if (u->action_timer >= 1.0f) {
                switch (battle_d_8C08A5F4) {
                case 0:
                    u->phase = 2;
                    g_battle_units[u->action_param2].state = 19;
                    u->action_param1 = battle_03264a(u->action_param2);
                    u->f_094 = battle_0325b2(u->action_param2);
                    battle_d_8C08A5F4++;
                    break;
                case 1:
                    if (g_battle_units[u->action_param2].state == 0) {
                        model_slot_free(u->action_param1);
                        task_kill(hud->tasks[u->f_094]);
                        hud->tasks[u->f_094] = 0;
                        battle_d_8C08A5F4++;
                    }
                    break;
                case 2:
                    memcpy(&g_battle_reserve_party[u->action_param0], &g_battle_units[u->action_param2], 400);
                    g_battle_units[u->action_param2].f_0BA = 0;
                    battle_02fff6(&g_battle_units[0].f_0A0[u->f_094], &g_battle_units[0].f_0A4[u->action_param0]);
                    g_battle_units[u->action_param2].hp = 0;
                    g_battle_units[u->action_param2].mp = 0;
                    g_battle_units[u->action_param2].state = 27;
                    g_battle_units[u->action_param2].phase = 3;
                    g_battle_reserve_party[u->action_param0].index = -1;
                    g_battle_reserve_party[u->action_param0].pos_slot = -1;
                    g_battle_reserve_party[u->action_param0].f_0BA = 0;
                    if (!(g_battle_reserve_party[u->action_param0].status & 1)) {
                        g_battle_reserve_party[u->action_param0].status = 0;
                        g_battle_reserve_party[u->action_param0].f_09C = 0;
                    }
                    g_battle_units[u->action_param2].f_0E8 = 0;
                    g_battle_reserve_party[u->action_param0].f_0E8 = 1;
                    battle_d_8C08A5F4++;
                    u->action_step = 0.0f;
                    break;
                case 3:
                    u->phase = u->f_06C;
                    u->state = u->f_070;
                    battle_d_8C08A5F4 = 0;
                    u->action_timer = 0.0f;
                    break;
                }
            }
            u->action_timer += u->action_step;
        }
        break;
    case 12:
        u->state = 27;
        u->phase = 3;
        g_battle_units[u->action_param0].state = 27;
        g_battle_units[u->action_param0].phase = 3;
        battle_d_8C08A5F4 = 0;
        u->f_094 = -1;
        break;
    case 14:
        if (u->phase != 1 && u->phase != 2) {
            break;
        }
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        battle_033604("\x93\xa6\x96S");
        u->phase = 2;
        if ((l0 = battle_03f848()) == 1) {
            u->state = 27;
            u->phase = 3;
        } else if (l0 == 2) {
            u->state = 27;
            u->phase = 3;
        }
        break;
    case 4:
        u->status &= 1;
        u->state = 22;
        break;
    case 22:
        break;
    default:
        break;
    }
end:
    battle_033cca(u->hp, u->hp_max, 30, &s10, &s8, &s6);
    if (u->hp <= 0) {
        s10 = 1;
        s8 = 0;
        s6 = 0;
        u->hp = 0;
    }
    battle_draw_status_icons(u, u->status, u->icon_x, u->icon_y, u->f_118);
    if (u->f_000) {
        battle_draw_bar(t->pos.x, t->pos.y, 88, 16, -3, ((u->hud_alpha / 2) << 24) | 0xC8C800, ((u->hud_alpha / 24) << 24) | 0x404000,
            ((u->hud_alpha / 2) << 24) | 0xC8C800, ((u->hud_alpha / 24) << 24) | 0x404000);
        print_text_ex(u->name, t->pos.x, t->pos.y, -2, 3, (u->hud_alpha << 24) | 0xFFFFFF);
    } else {
        battle_draw_bar(t->pos.x, t->pos.y, 88, 16, -3, ((u->hud_alpha / 2) << 24) | 0xC8C8C8, ((u->hud_alpha / 24) << 24) | 0x404040,
            ((u->hud_alpha / 2) << 24) | 0xC8C8C8, ((u->hud_alpha / 24) << 24) | 0x404040);
        print_text_ex(u->name, t->pos.x, t->pos.y, -2, 3, (u->hud_alpha << 24) | 0xFFFF00);
    }
    battle_draw_bar(t->pos.x, t->pos.y + 20.0f, 88, 16, -5, ((u->hud_alpha / 2) << 24) | 0xC8C8C8, ((u->hud_alpha / 24) << 24) | 0x404040,
            ((u->hud_alpha / 2) << 24) | 0xC8C8C8, ((u->hud_alpha / 24) << 24) | 0x404040);
    battle_draw_bar(t->pos.x + 34.0f, t->pos.y + 28.0f, 88, 4, -4, ((u->hud_alpha / 4) << 24) | 0xFF0000, ((u->hud_alpha / 4) << 24) | 0xFF0000,
        ((u->hud_alpha / 4) << 24) | 0xFF0000, ((u->hud_alpha / 4) << 24) | 0xFF0000);
    battle_draw_bar(t->pos.x + 34.0f, t->pos.y + 28.0f, u->f_0F8, 4, -3, (u->hud_alpha << 24) | 0x6400, (u->hud_alpha << 24) | 0x6400,
        (u->hud_alpha << 24) | 0x6400, (u->hud_alpha << 24) | 0x6400);
    battle_03bf78(D_8C078A7C, t->pos.x, t->pos.y + 16.0f, -2.0f, s10, s8, s6, u->hud_t, 1);
    sprintf(buf, battle_d_8C078A80, u->hp);
    battle_03bf78(buf, t->pos.x + 48.0f, t->pos.y + 16.0f, -2.0f, s10, s8, s6, u->hud_t, 1);
    battle_gauge_step(u, st);
    battle_draw_bar(t->pos.x, t->pos.y + 40.0f, 120, 16, -5, ((u->hud_alpha / 2) << 24) | 0xC8C8C8, ((u->hud_alpha / 24) << 24) | 0x404040,
            ((u->hud_alpha / 2) << 24) | 0xC8C8C8, ((u->hud_alpha / 24) << 24) | 0x404040);
    battle_draw_bar(t->pos.x + 2.0f, t->pos.y + 40.0f, 120, 16, -4, ((u->hud_alpha / 4) << 24) | 0xFF0000, ((u->hud_alpha / 4) << 24) | 0xFF0000,
        ((u->hud_alpha / 4) << 24) | 0xFF0000, ((u->hud_alpha / 4) << 24) | 0xFF0000);
    battle_draw_bar(t->pos.x + 2.0f, t->pos.y + 40.0f, u->f_0FC, 16, -3, ((u->hud_alpha / 2) << 24) | (st->f0 << 16) | (st->f0 << 8) | 0xFF, ((u->hud_alpha / 2) << 24) | (st->f0 << 16) | (st->f0 << 8) | 0xFF,
        ((u->hud_alpha / 2) << 24) | (st->f0 << 16) | (st->f0 << 8) | 0xFF, ((u->hud_alpha / 2) << 24) | (st->f0 << 16) | (st->f0 << 8) | 0xFF);
    battle_03bf78(D_8C078AAC, t->pos.x + 12.0f, t->pos.y + 36.0f, -2.0f, 1.0f, 1.0f, 1.0f, u->hud_t, 1);
    if (u->hud_alpha > 0) {
        battle_03af3c(u->index);
    }
}
extern f32 D_8C08A604[];
extern s32 battle_b_8C2EB9E0;
s32 anim_frame_count(s32 motion, s32 anim);

void battle_set_anim_speed(s32 anim, s32 speed)
{
    D_8C08A604[anim] = speed * (1.0f / 20.0f);
}

void battle_sprite_set_anim(Task *t, s32 anim, BtlUnit *u)
{
    BtlModel *obj;
    s32 a;

    obj = t->obj;
    a = anim;
    if (battle_b_8C2EB9E0 == 42) {
        a += 3;
    }
    obj->frame = 0.0f;
    obj->anim = anim;
    u->anim_speed = D_8C08A604[a];
}

void battle_sprite_anim_step(Task *t, BtlUnit *u)
{
    BtlModel *obj;
    s32 anim;
    s32 n;

    obj = t->obj;
    anim = obj->anim;
    n = anim_frame_count(((BtlModel *)t->obj)->motion, anim) - 1;
    if (obj->frame > n) {
        switch (anim) {
        case 0:
            obj->frame -= n;
            break;
        case 1:
            battle_sprite_set_anim(t, 0, u);
            break;
        case 2:
            obj->frame = n;
            break;
        }
    }
}
void battle_enemy_update(Task *t)
{
    BtlUnit *u;
    s32 l36;
    BtlUnit *l32;
    BtlModel *obj;
    BtlHud *hud;
    BtlAluaState *gauge;
    s32 l16;
    s32 l12;
    s32 l8;
    s32 m;
    s32 l0;

    u = &g_battle_units[3];
    obj = t->obj;
    hud = battle_b_8C2EBCE4->work;
    gauge = &B_8C2EBA6A;
    l12 = 0;
    if (g_battle_units[0].status & 1) {
        goto end;
    }
    if (battle_b_8C2EBAAC == 1) {
        t->pos.z = u->f_10F;
        battle_b_8C2EBAAC = 0;
    }
    if (battle_b_8C2EBAAC == 2) {
        t->pos.z = u->f_10E;
        battle_b_8C2EBAAC = 0;
    }
    if (!u->f_0C0 && u->f_0CA) {
        battle_status_tick_a(u);
        battle_043e40(3);
        u->f_0C0 = 1;
        u->guarding = 0;
    }
    if (u->f_16E) {
        u->f_16E = 0;
    }
    if (u->power_down >= 20000) {
        if (u->power_down == 20000) {
            u->power_down = 30000;
            u->pending_kind = 4;
            u->stat_delta = -25;
            u->pending_hit = 0;
            u->hit_timer = 0.0f;
            u->hit_step = 0.0f;
            u->redirect = 0;
        }
    }
    if (u->pending_kind != 0) {
        if (u->power_down == 30000) {
            battle_execute_action(u, 2);
            u->power_down = 0;
            battle_b_8C2EBA50 = 1;
        } else {
            battle_execute_action(u, 0);
        }
        goto end;
    }
    if (u->hit_delay > 0) {
        u->hit_delay--;
    }
    if (u->pending_hit && u->hit_delay <= 0) {
        if (u->pending_hit < 0) {
            if (u->hit_damage > 0) {
                battle_sprite_set_anim(t, 1, u);
                if (u->guarding) {
                    u->hit_damage = u->hit_damage * 70 / 100;
                    if (u->hit_damage < 1) {
                        u->hit_damage = 1;
                    }
                }
                u->hp -= u->hit_damage;
                u->f_0E0 += u->hit_damage;
                if (u->f_0E0 > u->hp_max) {
                    u->f_0E0 = u->hp_max;
                }
                sound_06ed00(u->hit_se, battle_d_8C08A5F6[u->index]);
                battle_03c302(u->tint_class, u);
                battle_spawn_hit_fx(u->index);
            }
            u->hit_timer = 0.0f;
            u->hit_step = 0.03f;
            u->pending_hit *= -1;
            battle_damage_popup(u->hit_damage, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 1, 0, 0, u->index);
        }
        if (u->hit_timer == 0.0f) {
            battle_b_8C2EBA50 = 0;
            if (u->f_09C) {
                u->status |= u->f_09C;
                u->f_09C = 0;
                battle_b_8C2EC7AE = 0;
            }
        } else if (u->hit_timer >= 1.0f) {
            m = battle_03c370(u->element);
            battle_03c35c(m, u);
            battle_03c302(m, u);
            if (u->power_down == 10000) {
                u->power_down = 20000;
            } else {
                u->pending_hit = 0;
                u->hit_damage = 0;
                u->hit_timer = 0.0f;
                u->hit_step = 0.0f;
                battle_b_8C2EBA50 = 1;
                if (u->hp <= 0) {
                    goto dead;
                }
            }
        }
        u->hit_timer += u->hit_step;
        goto end;
    }
dead:
    if (u->hp <= 0 && !(u->status & 1)) {
        battle_unit_set_dead(u);
        u->f_0BA = 0;
        battle_b_8C2EDB50 += u->exp;
        B_8C2EDB54 += u->money;
        if (u->death_se[0] != -1) {
            l0 = sound_06ed00(u->death_se[0], battle_d_8C08A5F6[u->index]);
            sound_06ef5c(l0, D_8C08A61C[0], 0);
        }
        if (u->death_se[1] != -1) {
            l0 = sound_06ed00(u->death_se[1], battle_d_8C08A5F6[u->index]);
            sound_06ef5c(l0, D_8C08A620[0], 0);
        }
    }
    switch (u->state) {
    case 13:
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        battle_033604(D_8C078A6C);
        if (u->action_timer == 0.0f) {
            u->action_step = 0.03f;
            u->guarding = 1;
            u->phase = 2;
        }
        if (u->action_timer >= 1.0f) {
            u->action_timer = 0.0f;
            u->action_step = 0.0f;
            u->state = 27;
            u->phase = 3;
        }
        u->action_timer += u->action_step;
        break;
    case 9:
        battle_b_8C2EB9D8 = battle_032944(u);
        battle_ai_06d18c(u->ai_task);
        u->state = 18;
        if (B_8C2EB9DC.id) {
            battle_b_8C2EBA54.task = battle_02d8d2(B_8C2EB9DC.id);
        }
        battle_03c452();
        break;
    case 18:
        if (battle_b_8C2EBA54.task) {
            if (msgwin_is_done(battle_b_8C2EBA54.task) != 1) {
                break;
            }
            if (!(g_pad_work.cur->held & PAD_A)) {
                break;
            }
            B_8C2EBA58 = 1.0f;
            task_kill(battle_b_8C2EBA54.task);
            battle_b_8C2EBA54.task = 0;
        }
        battle_033d36(u, B_8C2EB9C4);
        battle_033dd4(&u->action_param2, B_8C2EB9CC);
        u->phase = 1;
        break;
    case 10:
        if (u->phase != 1 && u->phase != 2) {
            break;
        }
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        if (u->action_timer == 0.0f) {
            u->action_param0 = battle_b_8C2EB9D0;
            u->phase = 2;
            u->action_step = 0.03f;
            battle_033604(battle_b_8C6F4888[u->abilities[u->action_param0]].name);
            battle_b_8C2EBC44 = 0;
            g_battle_targets[0] = u->action_param2;
            g_battle_targets[1] = -1;
            battle_03a39c(u, u->abilities[u->action_param0]);
            u->action_id = u->abilities[u->action_param0];
            l16 = 0;
            battle_slots_reset(battle_b_8C2EBA5C);
            if (g_battle_units[g_battle_targets[l16]].redirect) {
                for (; g_battle_targets[l16] != -1; l16++) {
                    battle_effect_spawn(0, battle_b_8C6F4888[u->action_id].effect, battle_b_8C6F4888[u->action_id].f2a,
                        battle_03bed8(battle_b_8C6F4888[u->action_id].effect),
                        g_battle_pos_rows[battle_party_slot_unit(0)],
                        battle_03bf00(battle_b_8C6F4888[u->action_id].effect),
                        battle_03bf24(battle_b_8C6F4888[u->action_id].effect),
                        battle_03bf4e(battle_b_8C6F4888[u->action_id].effect), u->index, u->action_id);
                }
            } else {
                for (; g_battle_targets[l16] != -1; l16++) {
                    battle_effect_spawn(g_battle_targets[l16], battle_b_8C6F4888[u->action_id].effect, battle_b_8C6F4888[u->action_id].f2a,
                        battle_03bed8(battle_b_8C6F4888[u->action_id].effect),
                        g_battle_pos_rows[battle_party_slot_unit(g_battle_targets[l16])],
                        battle_03bf00(battle_b_8C6F4888[u->action_id].effect),
                        battle_03bf24(battle_b_8C6F4888[u->action_id].effect),
                        battle_03bf4e(battle_b_8C6F4888[u->action_id].effect), u->index, u->action_id);
                }
            }
        } else if (u->action_timer >= 0.8f && battle_b_8C2EBC44 == 0) {
            battle_b_8C2EBC44 = 1;
        }
        switch (battle_b_8C2EBC44) {
        case 1:
            ((BtlModel *)t->obj)->alpha -= 0.2f;
            if (((BtlModel *)t->obj)->alpha <= 0.0f) {
                ((BtlModel *)t->obj)->alpha = 0.0f;
                battle_b_8C2EBAAC = 1;
                battle_b_8C2EBC44++;
            }
            break;
        case 2:
            ((BtlModel *)t->obj)->alpha += 0.2f;
            if (((BtlModel *)t->obj)->alpha >= 1.0f) {
                ((BtlModel *)t->obj)->alpha = 1.0f;
                battle_b_8C2EBC44++;
            }
            break;
        case 3:
            battle_sprite_set_anim(t, 2, u);
            battle_b_8C2EBC44++;
            break;
        case 4:
            battle_b_8C2EBC44++;
            break;
        case 5:
            battle_b_8C2EBC44++;
            break;
        case 6:
            battle_b_8C2EBC44++;
            break;
        case 7:
            battle_03a6e4(u, &battle_b_8C6F4888[u->abilities[u->action_param0]]);
            for (l16 = 0; g_battle_targets[l16] != -1; l16++) {
                battle_slot_set(battle_b_8C2EBA5C, l16);
            }
            battle_b_8C2EBC44++;
            break;
        case 8:
            if (g_battle_units[g_battle_targets[0]].redirect && g_battle_targets[0] >= 0 && g_battle_targets[0] <= 5) {
                g_battle_units[g_battle_targets[0]].cheer = 1;
            }
            if (u->action_timer > 2.4f) {
                battle_b_8C2EBC44++;
            }
            break;
        case 9:
            ((BtlModel *)t->obj)->alpha -= 0.2f;
            if (((BtlModel *)t->obj)->alpha <= 0.0f) {
                battle_sprite_set_anim(t, 0, u);
                ((BtlModel *)t->obj)->alpha = 0.0f;
                battle_b_8C2EBAAC = 2;
                battle_b_8C2EBC44++;
            }
            break;
        case 10:
            ((BtlModel *)t->obj)->alpha += 0.2f;
            if (((BtlModel *)t->obj)->alpha >= 1.0f) {
                ((BtlModel *)t->obj)->alpha = 1.0f;
                battle_b_8C2EBC44++;
            }
            break;
        case 11:
            u->state = 27;
            u->phase = 3;
            u->action_timer = 0.0f;
            u->action_step = 0.0f;
            u->morale_mark = 0;
            break;
        default:
            break;
        }
        u->action_timer += u->action_step;
        break;
    case 3:
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        if (u->action_timer == 0.0f) {
            g_battle_targets[0] = u->action_param2;
            g_battle_targets[1] = -1;
            u->f_068 = util_074708(battle_b_8C2EDB4E, battle_b_8C2EB9D0);
            u->phase = 2;
            u->action_step = 0.03f;
            battle_b_8C2EBC44 = 0;
            battle_034a40(&g_battle_units[3], 1, u->f_068);
            battle_slots_reset(battle_b_8C2EBA5C);
            for (l16 = 0; g_battle_targets[l16] != -1; l16++) {
                battle_effect_spawn(g_battle_targets[l16], g_abidata[g_itemdata[u->f_068].abi].effect, g_abidata[g_itemdata[u->f_068].abi].f56,
                    battle_03bed8(g_abidata[g_itemdata[u->f_068].abi].effect),
                    g_battle_pos_rows[battle_party_slot_unit(g_battle_targets[l16])],
                    battle_03bf00(g_abidata[g_itemdata[u->f_068].abi].effect),
                    battle_03bf24(g_abidata[g_itemdata[u->f_068].abi].effect),
                    battle_03bf4e(g_abidata[g_itemdata[u->f_068].abi].effect), u->index, g_itemdata[u->f_068].abi);
            }
        } else if (u->action_timer >= 1.0f && battle_b_8C2EBC44 == 0) {
            battle_b_8C2EBC44 = 1;
        }
        battle_033604(g_itemdata[u->f_068].name);
        switch (battle_b_8C2EBC44) {
        case 1:
            for (l16 = 0; g_battle_targets[l16] != -1; l16++) {
                battle_slot_set(battle_b_8C2EBA5C, l16);
            }
            battle_b_8C2EBC44++;
            break;
        case 2:
            if (u->action_timer > 1.5f) {
                battle_034fd8(u, g_itemdata[u->f_068].f14, u->f_068);
                battle_b_8C2EBC44++;
            }
            break;
        case 3:
            u->state = 27;
            u->phase = 3;
            u->action_timer = 0.0f;
            u->action_step = 0.0f;
            break;
        default:
            break;
        }
        u->action_timer += u->action_step;
        break;
    case 11:
        if (u->phase != 1 && u->phase != 2) {
            break;
        }
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        battle_033604(D_8C078A98);
        if (u->action_timer == 0.0f) {
            u->action_step = 0.03f;
            if (!u->f_11E) {
                battle_033dd4(&u->action_param0, battle_b_8C2EB9D0);
            } else {
                u->f_11E = 0;
            }
            battle_d_8C08A5F4 = 0;
            if ((battle_b_8C2EBCD8 = battle_unit_targets_mask(u, u->action_param2 - 4, u->action_param0)) == -1) {
                u->f_085 = 1;
                u->f_086 = 1;
            }
        }
        if (u->action_timer >= 1.0f) {
            switch (battle_d_8C08A5F4) {
            case 0:
                u->phase = 2;
                g_battle_units[u->action_param2].state = 11;
                if (battle_b_8C2EBCD8 != -1) {
                    u->action_param1 = battle_03264a(u->action_param2);
                    u->f_094 = battle_0325b2(u->action_param2);
                    if (battle_b_8C2EBCD8 != 2) {
                        battle_d_8C08A5F4++;
                    } else {
                        battle_d_8C08A5F4 = 2;
                    }
                } else {
                    battle_d_8C08A5F4 = 5;
                }
                break;
            case 1:
                if (battle_b_8C2EBCD8 != 2 && g_battle_units[u->action_param2].state == 0) {
                    model_slot_free(u->action_param1);
                    task_kill(hud->etasks[u->f_094]);
                    hud->etasks[u->f_094] = 0;
                    task_kill(g_battle_units[u->action_param2].ai_task);
                    battle_d_8C08A5F4++;
                }
                break;
            case 2:
                if (battle_b_8C2EBCD8 != 1) {
                    B_8C2EBCDA = battle_get_unit_pos(u->action_param2, &B_8C2EBCCC, 3);
                    model_slot_free(B_8C2EBCDA);
                    battle_b_8C2EBCB8 = model_slot_load0(g_battle_units[3].f_0A4[u->action_param0], B_8C2EBCDA);
                }
                battle_d_8C08A5F4++;
                break;
            case 3:
                if (battle_b_8C2EBCD8 == 0) {
                    if (file_load_done(battle_b_8C2EBCB8) == 1) {
                        memcpy(&B_8C2EBAB0, &g_battle_units[u->action_param2], 400);
                        memcpy(&g_battle_units[u->action_param2], &g_battle_reserve_enemy[u->action_param0], 400);
                        memcpy(&g_battle_reserve_enemy[u->action_param0], &B_8C2EBAB0, 400);
                        g_battle_units[u->action_param2].index = B_8C2EBAB0.index;
                        g_battle_units[u->action_param2].pos_slot = B_8C2EBAB0.pos_slot;
                        g_battle_units[u->action_param2].f_0BA = 1;
                        g_battle_units[u->action_param2].f_0C8 = 1;
                        g_battle_reserve_enemy[u->action_param0].index = -1;
                        g_battle_reserve_enemy[u->action_param0].pos_slot = -1;
                        g_battle_reserve_enemy[u->action_param0].f_0BA = 0;
                        if (!(g_battle_reserve_enemy[u->action_param0].status & 1)) {
                            g_battle_reserve_enemy[u->action_param0].status = 0;
                            g_battle_reserve_enemy[u->action_param0].f_09C = 0;
                        }
                        battle_02fff6(&g_battle_units[3].f_0A0[u->f_094], &g_battle_units[3].f_0A4[u->action_param0]);
                        hud->etasks[u->f_094] = battle_enemy_model_create(&g_battle_units[u->action_param2], B_8C2EBCDA, 1, B_8C2EBCCC);
                        g_battle_units[u->action_param2].ai_task = battle_ai_create(1, g_battle_units[3].f_0A0[u->f_094]);
                        g_battle_units[u->action_param2].state = 5;
                        battle_d_8C08A5F4++;
                    }
                } else if (battle_b_8C2EBCD8 == 1) {
                    memcpy(&g_battle_reserve_enemy[u->action_param0], &g_battle_units[u->action_param2], 400);
                    g_battle_units[u->action_param2].f_0BA = 0;
                    battle_02fff6(&g_battle_units[3].f_0A0[u->f_094], &g_battle_units[3].f_0A4[u->action_param0]);
                    g_battle_units[u->action_param2].hp = 0;
                    g_battle_units[u->action_param2].mp = 0;
                    g_battle_units[u->action_param2].state = 27;
                    g_battle_units[u->action_param2].phase = 3;
                    g_battle_reserve_enemy[u->action_param0].index = -1;
                    g_battle_reserve_enemy[u->action_param0].pos_slot = -1;
                    g_battle_reserve_enemy[u->action_param0].f_0BA = 0;
                    if (!(g_battle_reserve_enemy[u->action_param0].status & 1)) {
                        g_battle_reserve_enemy[u->action_param0].status = 0;
                        g_battle_reserve_enemy[u->action_param0].f_09C = 0;
                    }
                    u->state = 12;
                    g_battle_units[u->action_param2].status = 0;
                    g_battle_units[u->action_param2].f_09C = 0;
                    g_battle_units[u->action_param2].f_0E8 = 0;
                    g_battle_reserve_enemy[u->action_param0].f_0E8 = 1;
                    g_battle_units[u->action_param2].ai_task = 0;
                    battle_d_8C08A5F4++;
                } else if (battle_b_8C2EBCD8 == 2) {
                    if (file_load_done(battle_b_8C2EBCB8) == 1) {
                        memcpy(&g_battle_units[u->action_param2], &g_battle_reserve_enemy[u->action_param0], 400);
                        battle_02fff6(&g_battle_units[3].f_0A0[u->f_094], &g_battle_units[3].f_0A4[u->action_param0]);
                        g_battle_units[u->action_param2].ai_task = battle_ai_create(1, g_battle_units[3].f_0A0[u->f_094]);
                        g_battle_units[u->action_param2].state = 5;
                        g_battle_units[u->action_param2].f_0BA = 1;
                        g_battle_units[u->action_param2].index = u->action_param2;
                        g_battle_units[u->action_param2].pos_slot = battle_party_slot_unit(u->action_param2);
                        g_battle_units[u->action_param2].f_0E8 = 1;
                        g_battle_units[u->action_param2].f_0C8 = 1;
                        g_battle_reserve_enemy[u->action_param0].f_0E8 = 0;
                        g_battle_reserve_enemy[u->action_param0].status = 0;
                        g_battle_reserve_enemy[u->action_param0].f_09C = 0;
                        hud->etasks[u->f_094] = battle_enemy_model_create(&g_battle_units[u->action_param2], B_8C2EBCDA, 1, B_8C2EBCCC);
                        battle_d_8C08A5F4++;
                    }
                }
                break;
            case 4:
                break;
            case 5:
                u->state = 27;
                u->phase = 3;
                battle_d_8C08A5F4 = 0;
                u->f_094 = -1;
                u->action_timer = 0.0f;
                u->action_step = 0.0f;
                break;
            }
        }
        u->action_timer += u->action_step;
        break;
    case 19:
        if (u->heal_amount != 0) {
            if (u->action_timer == 0.0f) {
                u->action_step = 0.03f;
                battle_d_8C08A5F4 = 0;
            }
            if (u->action_timer >= 1.0f) {
                switch (battle_d_8C08A5F4) {
                case 0:
                    u->phase = 2;
                    g_battle_units[u->action_param2].state = 19;
                    u->action_param1 = battle_03264a(u->action_param2);
                    u->f_094 = battle_0325b2(u->action_param2);
                    battle_d_8C08A5F4++;
                    break;
                case 1:
                    if (g_battle_units[u->action_param2].state == 0) {
                        model_slot_free(u->action_param1);
                        task_kill(hud->etasks[u->f_094]);
                        battle_d_8C08A5F4++;
                    }
                    break;
                case 2:
                    hud->etasks[u->f_094] = 0;
                    task_kill(g_battle_units[u->action_param2].ai_task);
                    memcpy(&g_battle_reserve_enemy[u->action_param0], &g_battle_units[u->action_param2], 400);
                    g_battle_units[u->action_param2].f_0BA = 0;
                    battle_02fff6(&g_battle_units[3].f_0A0[u->f_094], &g_battle_units[3].f_0A4[u->action_param0]);
                    g_battle_units[u->action_param2].hp = 0;
                    g_battle_units[u->action_param2].mp = 0;
                    g_battle_units[u->action_param2].state = 27;
                    g_battle_units[u->action_param2].phase = 3;
                    g_battle_reserve_enemy[u->action_param0].index = -1;
                    g_battle_reserve_enemy[u->action_param0].pos_slot = -1;
                    g_battle_reserve_enemy[u->action_param0].f_0BA = 0;
                    if (!(g_battle_reserve_enemy[u->action_param0].status & 1)) {
                        g_battle_reserve_enemy[u->action_param0].status = 0;
                        g_battle_reserve_enemy[u->action_param0].f_09C = 0;
                    }
                    g_battle_units[u->action_param2].f_0E8 = 0;
                    g_battle_reserve_enemy[u->action_param0].f_0E8 = 1;
                    u->action_step = 0.0f;
                    battle_d_8C08A5F4++;
                    break;
                case 3:
                    g_battle_units[u->action_param2].ai_task = 0;
                    u->phase = u->f_06C;
                    u->state = u->f_070;
                    battle_d_8C08A5F4 = 0;
                    u->action_timer = 0.0f;
                    break;
                }
            }
            u->action_timer += u->action_step;
        }
        break;
    case 12:
        u->state = 27;
        u->phase = 3;
        g_battle_units[u->action_param2].state = 27;
        g_battle_units[u->action_param2].phase = 3;
        battle_d_8C08A5F4 = 0;
        u->f_094 = -1;
        break;
    case 8:
        if (u->phase != 1 && u->phase != 2) {
            break;
        }
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        battle_033604(D_8C078A90);
        if (u->action_timer == 0.0f) {
            se_play(0x89);
            u->phase = 2;
            u->action_step = 0.03f;
            battle_b_8C2EBC44 = 0;
            u->action_param1 = B_8C2EB9D4;
            battle_033dd4(&u->action_param0, battle_b_8C2EB9D0);
            g_battle_reserve_enemy[u->action_param0].status |= 1;
            g_battle_reserve_enemy[u->action_param0].hp = 0;
            l16 = 0;
            g_battle_targets[l16++] = 0;
            l32 = &g_battle_units[1];
            if (!(l32->status & 1) && l32->f_0BA != 0) {
                g_battle_targets[l16++] = 1;
            }
            l32 = &g_battle_units[2];
            if (!(l32->status & 1) && l32->f_0BA != 0) {
                g_battle_targets[l16++] = 2;
            }
            g_battle_targets[l16] = -1;
            if (u->status & 2) {
                battle_build_target_list(u, 8, 3);
            }
            battle_slots_reset(battle_b_8C2EBA5C);
            for (l16 = 0; g_battle_targets[l16] != -1; l16++) {
                battle_effect_spawn(g_battle_targets[l16], g_abidata[g_battle_reserve_enemy[u->action_param0].f_10A].effect, g_abidata[g_battle_reserve_enemy[u->action_param0].f_10A].f56,
                    battle_03bed8(g_abidata[g_battle_reserve_enemy[u->action_param0].f_10A].effect),
                    g_battle_pos_rows[battle_party_slot_unit(g_battle_targets[l16])],
                    battle_03bf00(g_abidata[g_battle_reserve_enemy[u->action_param0].f_10A].effect),
                    battle_03bf24(g_abidata[g_battle_reserve_enemy[u->action_param0].f_10A].effect),
                    battle_03bf4e(g_abidata[g_battle_reserve_enemy[u->action_param0].f_10A].effect), u->index, g_battle_reserve_enemy[u->action_param0].f_10A);
            }
        } else if (u->action_timer >= 1.5f && battle_b_8C2EBC44 == 0) {
            battle_b_8C2EBC44 = 1;
        }
        switch (battle_b_8C2EBC44) {
        case 1:
            for (l16 = 0; g_battle_targets[l16] != -1; l16++) {
                battle_slot_set(battle_b_8C2EBA5C, l16);
            }
            battle_b_8C2EBC44++;
            break;
        case 2:
            if (u->action_timer > 2.25f) {
                battle_0389a4(&g_battle_reserve_enemy[u->action_param0], u);
                battle_b_8C2EBC44++;
            }
            break;
        case 3:
            if (u->action_timer > 3.75f) {
                battle_0398c0(&g_battle_reserve_enemy[u->action_param0], u);
                battle_b_8C2EBC44++;
            }
            break;
        case 4:
            if (u->action_timer > 4.5f) {
                g_battle_reserve_enemy[u->action_param0].status = 1;
                g_battle_reserve_enemy[u->action_param0].hp = 0;
                g_battle_reserve_enemy[u->action_param0].f_0F8 = 0.0f;
                u->state = 27;
                u->phase = 3;
                u->action_timer = 0.0f;
                u->action_step = 0.0f;
            }
            break;
        default:
            break;
        }
        u->action_timer += u->action_step;
        break;
    case 14:
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        l8 = text_center_x(battle_d_8C08AFAC[0], 0, 640, 24);
        print_text(battle_d_8C08AFAC[0], l8, 312, 1);
        l32 = &g_battle_units[4];
        if (l32->f_0BA == 1 && !(l32->status & 1)) {
            l32->state = 14;
        }
        l32 = &g_battle_units[5];
        if (l32->f_0BA == 1 && !(l32->status & 1)) {
            l32->state = 14;
        }
        u->hud_alpha -= 6;
        u->hud_t -= 0.02f;
        battle_icons_fade_out(u);
        if (u->hud_alpha <= 0) {
            u->hud_alpha = 0;
        }
        if (u->hud_t < 0.0f) {
            u->hud_t = 0.0f;
        }
        if (((BtlModel *)t->obj)->scale.x > 0.0f) {
            ((BtlModel *)t->obj)->scale.x -= 0.02f;
            ((BtlModel *)t->obj)->scale.y -= 0.02f;
            ((BtlModel *)t->obj)->scale.z -= 0.02f;
        } else {
            ((BtlModel *)t->obj)->scale.x = 0.0f;
            ((BtlModel *)t->obj)->scale.y = 0.0f;
            ((BtlModel *)t->obj)->scale.z = 0.0f;
            ((BtlModel *)t->obj)->alpha = 0.0f;
            u->hud_alpha = 0;
            u->hud_t = 0.0f;
            battle_icons_hide(u);
            u->state = 15;
        }
        break;
    case 15:
        l8 = text_center_x(battle_d_8C08AFAC[0], 0, 640, 24);
        print_text(battle_d_8C08AFAC[0], l8, 312, 1);
        break;
    case 5:
        ((BtlModel *)t->obj)->scale.x += 0.02f;
        ((BtlModel *)t->obj)->scale.y += 0.02f;
        ((BtlModel *)t->obj)->scale.z += 0.02f;
        u->hud_alpha += 6;
        u->hud_t += 0.02f;
        battle_icons_fade_in(u);
        if (u->hud_alpha > 255) {
            u->hud_alpha = 255;
        }
        if (u->hud_t > 1.0f) {
            u->hud_t = 1.0f;
        }
        if (((BtlModel *)t->obj)->scale.x >= 1.0f) {
            u->state = 0;
            u->phase = 0;
            m = battle_03c370(u->element);
            battle_03c35c(m, u);
            battle_03c302(m, u);
        }
        break;
    case 4:
        if (battle_b_8C2EB9BE) {
            break;
        }
        u->hud_alpha -= 6;
        u->hud_t -= 0.02f;
        ((BtlModel *)t->obj)->alpha -= 0.02f;
        battle_icons_fade_out(u);
        if (u->hud_alpha <= 0) {
            u->hud_alpha = 0;
        }
        if (u->hud_t < 0.0f) {
            u->hud_t = 0.0f;
        }
        if (((BtlModel *)t->obj)->alpha < 0.0f) {
            ((BtlModel *)t->obj)->alpha = 0.0f;
        }
        if (((BtlModel *)t->obj)->scale.x > 0.0f) {
            ((BtlModel *)t->obj)->scale.x -= 0.02f;
            ((BtlModel *)t->obj)->scale.y -= 0.02f;
            ((BtlModel *)t->obj)->scale.z -= 0.02f;
        } else {
            ((BtlModel *)t->obj)->scale.x = 0.0f;
            ((BtlModel *)t->obj)->scale.y = 0.0f;
            ((BtlModel *)t->obj)->scale.z = 0.0f;
            ((BtlModel *)t->obj)->alpha = 0.0f;
            u->hud_alpha = 0;
            u->hud_t = 0.0f;
            battle_icons_hide(u);
            u->state = 22;
            u->status &= 1;
        }
        break;
    case 22:
        return;
    default:
        break;
    }
end:
    if (u->hp < 0) {
        u->hp = 0;
    }
    battle_draw_status_icons(u, u->status, u->icon_x, u->icon_y, u->f_118);
    battle_gauge_step(u, gauge);
    if (u->f_122) {
        l12 = 32;
    } else {
        l12 = 64;
    }
    battle_draw_bar(260, l12, 120, 16, -5, ((u->hud_alpha / 2) << 24) | 0xC8C8C8, ((u->hud_alpha / 24) << 24) | 0x404040,
        ((u->hud_alpha / 2) << 24) | 0xC8C8C8, ((u->hud_alpha / 24) << 24) | 0x404040);
    battle_draw_bar(262, l12, 120, 16, -4, ((u->hud_alpha / 4) << 24) | 0xFF0000, ((u->hud_alpha / 4) << 24) | 0xFF0000,
        ((u->hud_alpha / 4) << 24) | 0xFF0000, ((u->hud_alpha / 4) << 24) | 0xFF0000);
    battle_draw_bar(262, l12, u->f_0FC, 16, -3, ((u->hud_alpha / 2) << 24) | (gauge->f0 << 16) | (gauge->f0 << 8) | 0xFF, ((u->hud_alpha / 2) << 24) | (gauge->f0 << 16) | (gauge->f0 << 8) | 0xFF,
        ((u->hud_alpha / 2) << 24) | (gauge->f0 << 16) | (gauge->f0 << 8) | 0xFF, ((u->hud_alpha / 2) << 24) | (gauge->f0 << 16) | (gauge->f0 << 8) | 0xFF);
    battle_03bf78(D_8C078AAC, 272.0f, l12 - 4, -2.0f, 1.0f, 1.0f, 1.0f, u->hud_t, 1);
    battle_model_follow_unit(t, u);
    obj->frame += u->anim_speed;
    if (u->hp <= 0) {
        if (obj->frame >= 3.0f) {
            obj->frame = 3.0f;
        }
    }
    battle_sprite_anim_step(t, u);
    if (u->hud_alpha > 0) {
        battle_03af3c(u->index);
    }
}
/* 12-byte HUD box (battle_b_8C2EBA70 / 8C2EBA7C, defaults D_8C08ABF0 / D_8C08ABFC) */
typedef struct BtlBox {
    s16   x, y;
    s16   w, h;
    s16   f8, fa;
} BtlBox;

extern BtlBox battle_b_8C2EBA70[];
extern BtlBox battle_b_8C2EBA7C[];
extern BtlBox D_8C08ABF0;
extern BtlBox D_8C08ABFC;
extern s8 D_8C08A624[];

Task *battle_enemy_create(BtlUnit *u)
{
    Task *t;
    BtlAluaState *gauge;

    gauge = &B_8C2EBA6A;
    if ((t = task_create(5, 0, battle_enemy_update, 0, 1, 36, 3, 0)) == 0) {
        return 0;
    }
    t->user_ptr = u;
    u->state = 5;
    u->anim_speed = 0.15f;
    ((BtlModel *)t->obj)->visible = 1;
    t->pos.x = 320.0f;
    t->pos.y = 480.0f;
    t->pos.z = -100.0f;
    u->f_0EC = 320.0f;
    u->f_0F0 = 240.0f;
    u->f_0F4 = 0.0f;
    if (battle_b_8C2EB9E0 == 42) {
        t->scale.x = 1.8f;
        t->scale.y = 1.8f;
        t->scale.z = 1.0f;
    } else {
        t->scale.x = 1.8f;
        t->scale.y = 1.8f;
        t->scale.z = 1.0f;
    }
    ((BtlModel *)t->obj)->scale.x = ((BtlModel *)t->obj)->scale.y = ((BtlModel *)t->obj)->scale.z = 0.0f;
    ((BtlModel *)t->obj)->alpha = 1.0f;
    u->f_10E = t->pos.z;
    u->f_10F = -40;
    if (!u->f_122) {
        u->icon_x = battle_d_8C08A5AC[u->index].x;
        u->icon_y = battle_d_8C08A5AC[u->index].y;
        u->f_118 = battle_d_8C08A5AC[u->index].z;
        memcpy(battle_b_8C2EBA70, &D_8C08ABF0, 12);
        memcpy(battle_b_8C2EBA7C, &D_8C08ABFC, 12);
        battle_b_8C2EBA70[0].y += 32;
        battle_b_8C2EBA7C[0].y += 32;
    } else {
        u->icon_x = battle_d_8C08A5AC[u->index].f4;
        u->icon_y = battle_d_8C08A5AC[u->index].f6;
        u->f_118 = battle_d_8C08A5AC[u->index].z;
        memcpy(battle_b_8C2EBA70, &D_8C08ABF0, 12);
        memcpy(battle_b_8C2EBA7C, &D_8C08ABFC, 12);
    }
    battle_icons_hide(u);
    gauge->f4 = 4;
    gauge->f2 = 70;
    t->pos.x += D_8C08A624[battle_b_8C2EB9E0];
    return t;
}
/* NEAR 104 (the link stops before it, map pass 4): with the callees at their real distance only one
 * literal-pool dump differs: in the case-1 skill block the original dumps at the inner `for` entry, ours after the loop (and the
 * pool offsets after it shift). The poison block's nesting is what the pool placement asked for. */
void battle_enemy_model_update(Task *t)
{
    BtlHud *hud;
    BtlModel *obj;
    BtlUnit *u;
    BtlUnit *l44;
    s32 l40;
    s32 l36;
    s32 l32;
    s32 l28;
    s32 l24;
    s32 m;
    s32 l16;
    s32 l12;
    s32 l8;
    s16 lim;
    s16 l4;
    char c3;

    hud = battle_b_8C2EBCE4->work;
    obj = t->obj;
    u = t->user_ptr;
    if (g_battle_units[0].status & 1) {
        goto end;
    }
    if (!u->f_0C0 && u->f_0CA) {
        battle_status_tick_a(u);
        if (u->guarding) {
            model_set_motion(obj, 2);
            u->guarding = 0;
        }
        u->f_0C0 = 1;
        if (u->state != 27 || u->phase != 3) {
            u->f_0C8 = 0;
        }
    }
    if (u->f_16E) {
        u->f_16E = 0;
    }
    if (u->power_down >= 20000) {
        if (u->power_down == 20000) {
            u->power_down = 30000;
            u->pending_kind = 4;
            u->stat_delta = -25;
            u->pending_hit = 0;
            u->hit_timer = 0.0f;
            u->hit_step = 0.0f;
            u->redirect = 0;
        }
    }
    if (u->rage >= 10000) {
        if (u->rage == 10000) {
            u->rage = 20000;
            u->pending_kind = 4;
            u->stat_delta = 25;
            u->pending_hit = 0;
            u->hit_timer = 0.0f;
            u->hit_step = 0.0f;
            u->redirect = 0;
        }
    }
    if (u->pending_kind != 0) {
        if (u->power_down == 30000) {
            battle_execute_action(u, 2);
            u->power_down = 0;
            battle_b_8C2EBA50 = 1;
        } else if (u->rage == 20000) {
            model_set_motion(obj, 4);
            battle_execute_action(u, 1);
            u->rage = 25000;
        } else {
            battle_execute_action(u, 0);
        }
        goto end;
    }
    if (u->rage == 25000) {
        if (battle_msg_slot_any() == 0) {
            u->rage = 0;
            battle_b_8C2EBA50 = 1;
        }
        goto end;
    }
    if (u->redirect && u->cheer) {
        t->pos.x = 0.0f;
        t->pos.y = 1.0f;
        t->pos.z = -20.0f;
        u->cheer = 0;
    }
    if (u->hit_delay > 0) {
        u->hit_delay--;
    }
    if (u->pending_hit && u->hit_delay <= 0) {
        if (u->pending_hit < 0) {
            u->hit_timer = 0.0f;
            u->hit_step = 0.03f;
            u->pending_hit *= -1;
            if (u->hit_damage > 0 && u->guarding && !u->f_18C) {
                u->hit_damage /= 2;
                if (u->hit_damage <= 0) {
                    u->hit_damage = 1;
                }
            }
            if (u->redirect) {
                battle_damage_popup(u->hit_damage, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[battle_party_slot_unit(3)], 255, 0, 1, 0, 0, u->index);
            } else {
                battle_damage_popup(u->hit_damage, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 1, 0, 0, u->index);
            }
            if (u->hit_damage > 0) {
                lim = u->hp_max * 20 / 100;
                if (u->redirect == 0) {
                    if (u->hp - u->hit_damage <= 0) {
                        model_set_motion(obj, 6);
                    } else if (u->guarding && !u->f_18C) {
                        t->pos.z -= 2.0f;
                    } else if (u->hit_damage > lim) {
                        model_set_motion(obj, 6);
                    } else {
                        t->pos.z -= 2.0f;
                        t->rot.x -= 30.0f;
                    }
                    sound_06ed00(u->hit_se, battle_d_8C08A5F6[u->index]);
                } else {
                    model_set_motion(obj, 6);
                    sound_06ed00(u->hit_se, battle_d_8C08A5F6[3]);
                }
                battle_03c292(u->tint_class, u);
                battle_spawn_hit_fx(u->index);
            }
        }
        if (u->hit_timer == 0.0f) {
            battle_b_8C2EBA50 = 0;
            if (u->f_09C) {
                u->status = u->f_09C;
                u->f_09C = 0;
                battle_b_8C2EC7AE = 0;
            }
            if (u->hit_damage > 0) {
                u->hp -= u->hit_damage;
            }
        } else if (u->hit_timer >= 1.0f) {
            m = battle_03c370(u->element);
            battle_03c2ec(m, u);
            battle_03c292(m, u);
            ((BtlModel *)t->obj)->alpha = 1.0f;
            if (u->f_18C) {
                u->f_18C = 0;
            }
            if (u->redirect) {
                if (u->hp > 0) {
                    t->pos.x = battle_b_8C2EC6FC[battle_0325fe(u->pos_slot)].x;
                    t->pos.y = battle_b_8C2EC6FC[battle_0325fe(u->pos_slot)].y;
                    t->pos.z = battle_b_8C2EC6FC[battle_0325fe(u->pos_slot)].z;
                }
                u->redirect = 0;
                u->cheer = 0;
            }
            if (u->power_down == 10000) {
                u->power_down = 20000;
            } else {
                u->pending_hit = 0;
                u->hit_damage = 0;
                u->hit_timer = 0.0f;
                u->hit_step = 0.0f;
                battle_b_8C2EBA50 = 1;
                if (u->hp <= 0) {
                    goto dead;
                }
            }
            if (u->status & 8) {
                u->anim_speed = 0.0f;
            }
        }
        u->hit_timer += u->hit_step;
        goto end;
    }
    if (t->pos.z < -20.0f) {
        t->pos.z += 0.4f;
        if (t->pos.z >= -20.0f) {
            t->pos.z = -20.0f;
        }
    }
    if (t->rot.x < 0.0f) {
        t->rot.x += 3.0f;
        if (t->rot.x >= 0.0f) {
            t->rot.x = 0.0f;
        }
    }
dead:
    if (u->hp <= 0 && !(u->status & 1)) {
        battle_unit_set_dead(u);
        if (!(g_battle_units[3].status & 1)) {
            se_play_on(53, 7);
        }
        u->f_0BA = 0;
        battle_b_8C2EDB50 += u->exp;
        B_8C2EDB54 += u->money;
    }
    switch (u->state) {
    case 9:
        battle_b_8C2EB9D8 = battle_032944(u);
        battle_ai_06d18c(u->ai_task);
        u->state = 18;
        battle_03c452();
        break;
    case 18:
        battle_033d36(u, B_8C2EB9C4);
        battle_033dd4(&u->action_param2, B_8C2EB9CC);
        u->phase = 1;
        break;
    case 14:
        u->hud_t -= 0.02f;
        battle_icons_fade_out(u);
        if (u->hud_t < 0.0f) {
            u->hud_t = 0.0f;
        }
        if (((BtlModel *)t->obj)->alpha > 0.0f) {
            ((BtlModel *)t->obj)->alpha -= 0.02f;
        } else {
            ((BtlModel *)t->obj)->alpha = 0.0f;
            ((BtlModel *)t->obj)->visible = 0;
            u->state = 15;
        }
        break;
    case 15:
        break;
    case 1:
        if (u->phase != 1 && u->phase != 2) {
            break;
        }
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        if (u->action_timer == 0.0f) {
            u->action_param0 = battle_b_8C2EB9D0;
            u->action_id = u->action_param0;
            battle_b_8C2EBC44 = 0;
            model_set_motion(obj, 4);
            u->phase = 2;
            u->action_step = 0.03f;
            battle_033604(g_abidata[u->action_id].name);
            u->lunge = 0.0f;
            g_battle_targets[0] = u->action_param2;
            g_battle_targets[1] = -1;
            l40 = 0;
            battle_035990(u, g_abidata[u->action_id].f00, 1);
            battle_slots_reset(battle_b_8C2EBA5C);
            if (g_battle_units[g_battle_targets[l40]].redirect) {
                for (; g_battle_targets[l40] != -1; l40++) {
                    if (g_battle_targets[l40] >= 0 && g_battle_targets[l40] <= 5) {
                        battle_effect_spawn(0, g_abidata[u->action_id].effect, g_abidata[u->action_id].f56,
                            battle_03bed8(g_abidata[u->action_id].effect),
                            g_battle_pos_rows[battle_party_slot_unit(0)],
                            battle_03bf00(g_abidata[u->action_id].effect),
                            battle_03bf24(g_abidata[u->action_id].effect),
                            battle_03bf4e(g_abidata[u->action_id].effect), u->index, u->action_id);
                        g_battle_units[g_battle_targets[l40]].cheer = 1;
                    }
                }
            } else {
                for (; g_battle_targets[l40] != -1; l40++) {
                    if (g_battle_targets[l40] >= 0 && g_battle_targets[l40] <= 5) {
                        battle_effect_spawn(g_battle_targets[l40], g_abidata[u->action_id].effect, g_abidata[u->action_id].f56,
                            battle_03bed8(g_abidata[u->action_id].effect),
                            g_battle_pos_rows[battle_party_slot_unit(g_battle_targets[l40])],
                            battle_03bf00(g_abidata[u->action_id].effect),
                            battle_03bf24(g_abidata[u->action_id].effect),
                            battle_03bf4e(g_abidata[u->action_id].effect), u->index, u->action_id);
                    }
                }
            }
        } else if (u->action_timer < 1.0f) {
            u->lunge++;
            t->pos.z += 0.2f;
        } else if (u->action_timer >= 1.5f && battle_b_8C2EBC44 == 0) {
            battle_b_8C2EBC44 = 1;
        }
        switch (battle_b_8C2EBC44) {
        case 1:
            for (l40 = 0; g_battle_targets[l40] != -1; l40++) {
                battle_slot_set(battle_b_8C2EBA5C, l40);
            }
            battle_b_8C2EBC44++;
            break;
        case 2:
            if (g_battle_units[g_battle_targets[0]].redirect && g_battle_targets[0] >= 0 && g_battle_targets[0] <= 5) {
                g_battle_units[g_battle_targets[0]].cheer = 1;
            }
            if (u->action_timer > 2.0f) {
                battle_036058(u, &g_abidata[u->action_id]);
                battle_b_8C2EBC44++;
            }
            break;
        case 3:
            if (u->lunge <= 0.0f) {
                u->state = 27;
                u->phase = 3;
                u->action_timer = 0.0f;
                u->action_step = 0.0f;
                u->morale_mark = 0;
            } else {
                u->lunge--;
                t->pos.z -= 0.2f;
            }
            break;
        default:
            break;
        }
        u->action_timer += u->action_step;
        break;
    case 4:
        u->hud_t -= 0.02f;
        battle_icons_fade_out(u);
        if (u->hud_t < 0.0f) {
            u->hud_t = 0.0f;
        }
        if (((BtlModel *)t->obj)->alpha > 0.0f) {
            ((BtlModel *)t->obj)->alpha -= 0.02f;
            if (g_battle_units[0].f_070 != 14) {
                t->scale.x -= 0.02f;
                t->scale.y += 0.02f;
                t->scale.z -= 0.02f;
                if (t->scale.x < 0.0f) {
                    t->scale.x = 0.0f;
                }
                if (t->scale.y > 1.0f) {
                    t->scale.y = 1.0f;
                }
                if (t->scale.z < 0.0f) {
                    t->scale.z = 0.0f;
                }
            }
        } else {
            c3 = 0;
            if (battle_03c3a2()) {
                c3 = 1;
            }
            l44 = &g_battle_units[1];
            if (l44->f_0BA == 1 && !(l44->status & 1)) {
                if (l44->power_down > 0) {
                    c3 = 1;
                }
            }
            l44 = &g_battle_units[2];
            if (l44->f_0BA == 1 && !(l44->status & 1)) {
                if (l44->power_down > 0) {
                    c3 = 1;
                }
            }
            l44 = &g_battle_units[4];
            if (l44->f_0BA == 1 && !(l44->status & 1)) {
                if (l44->power_down > 0) {
                    c3 = 1;
                }
            }
            l44 = &g_battle_units[5];
            if (l44->f_0BA == 1 && !(l44->status & 1)) {
                if (l44->power_down > 0) {
                    c3 = 1;
                }
            }
            if (!c3) {
                if (u->index == 4) {
                    l44 = &g_battle_units[5];
                } else {
                    l44 = &g_battle_units[4];
                }
                memset(battle_b_8C2EBC46, 0, 20);
                strcpy(battle_b_8C2EBC46, u->name);
                if (l44->element == 12) {
                    if (l44->atk < 255) {
                        l28 = l44->rank * 100 / 16;
                        l24 = battle_rand_percent(0, 100);
                        if (l24 < l28) {
                            if (l44->f_0BA == 1 && !(l44->status & 1) && !(l44->status & 8)) {
                                l44->rage = 10000;
                                battle_03c3f4(0);
                            }
                        }
                    }
                }
            }
            ((BtlModel *)t->obj)->alpha = 0.0f;
            ((BtlModel *)t->obj)->visible = 0;
            u->state = 22;
            u->status &= 1;
            t->pos.x = battle_b_8C2EC6FC[battle_0325fe(u->pos_slot)].x;
            t->pos.y = battle_b_8C2EC6FC[battle_0325fe(u->pos_slot)].y;
            t->pos.z = battle_b_8C2EC6FC[battle_0325fe(u->pos_slot)].z;
        }
        break;
    case 22:
        u->hud_t = 0.0f;
        battle_icons_hide(u);
        return;
    case 5:
        if (g_battle_units[3].state != 11) {
            battle_unit_fx_update(t, u);
        }
        u->hud_t += 0.02f;
        battle_icons_fade_in(u);
        if (u->hud_t > 1.0f) {
            u->hud_t = 1.0f;
        }
        if (((BtlModel *)t->obj)->alpha <= 0.0f) {
            if (g_battle_units[3].state == 11) {
                sound_06ed00(0x87, battle_d_8C08A5F6[u->index]);
            } else {
                sound_06ed00(0x86, battle_d_8C08A5F6[u->index]);
            }
        }
        if (u->status & 1) {
            if (g_battle_units[3].state == 11) {
                g_battle_units[3].state = 12;
                g_battle_units[3].action_timer = 0.0f;
                g_battle_units[3].action_step = 0.0f;
            }
            u->phase = 3;
            u->state = 27;
        } else {
            ((BtlModel *)t->obj)->alpha += 0.02f;
            if (g_battle_units[3].state == 11) {
                t->rot.y += 45.0f;
                if (t->rot.y >= 360.0f) {
                    t->rot.y = 0.0f;
                }
                t->scale.x += 0.02f;
                t->scale.y += 0.02f;
                t->scale.z += 0.02f;
                if (t->scale.x >= 1.0f) {
                    t->scale.x = 1.0f;
                }
                if (t->scale.y >= 1.0f) {
                    t->scale.y = 1.0f;
                }
                if (t->scale.z >= 1.0f) {
                    t->scale.z = 1.0f;
                }
            }
            if (((BtlModel *)t->obj)->alpha >= 1.0f) {
                ((BtlModel *)t->obj)->alpha = 1.0f;
                if (t->rot.y == 0.0f) {
                    if (g_battle_units[3].state == 11) {
                        g_battle_units[3].state = 12;
                        g_battle_units[3].action_timer = 0.0f;
                        g_battle_units[3].action_step = 0.0f;
                        u->state = 27;
                        u->phase = 3;
                        break;
                    }
                    u->state = 0;
                    u->phase = 0;
                }
            }
        }
        break;
    case 19:
        u->hud_t -= 0.02f;
        battle_icons_fade_out(u);
        if (u->hud_t < 0.0f) {
            u->hud_t = 0.0f;
        }
        if (u->status & 1) {
            u->state = 0;
            u->phase = 0;
        } else {
            if (((BtlModel *)t->obj)->alpha >= 1.0f) {
                sound_06ed00(0x88, battle_d_8C08A5F6[u->index]);
            }
            ((BtlModel *)t->obj)->alpha -= 0.02f;
            t->rot.y += 45.0f;
            if (t->rot.y >= 360.0f) {
                t->rot.y = 0.0f;
            }
            t->scale.x -= 0.02f;
            t->scale.y -= 0.02f;
            t->scale.z -= 0.02f;
            if (t->scale.x <= 0.0f) {
                t->scale.x = 0.0f;
            }
            if (t->scale.y <= 0.0f) {
                t->scale.y = 0.0f;
            }
            if (t->scale.z <= 0.0f) {
                t->scale.z = 0.0f;
            }
            if (((BtlModel *)t->obj)->alpha <= 0.0f) {
                ((BtlModel *)t->obj)->alpha = 0.0f;
                u->state = 0;
                u->phase = 0;
            }
        }
        break;
    case 11:
        u->hud_t -= 0.02f;
        battle_icons_fade_out(u);
        if (u->hud_t < 0.0f) {
            u->hud_t = 0.0f;
        }
        if (u->status & 1) {
            u->state = 0;
            u->phase = 0;
        } else {
            if (((BtlModel *)t->obj)->alpha >= 1.0f) {
                sound_06ed00(0x88, battle_d_8C08A5F6[u->index]);
            }
            ((BtlModel *)t->obj)->alpha -= 0.02f;
            t->rot.y += 45.0f;
            if (t->rot.y >= 360.0f) {
                t->rot.y = 0.0f;
            }
            t->scale.x -= 0.02f;
            t->scale.y -= 0.02f;
            t->scale.z -= 0.02f;
            if (t->scale.x <= 0.0f) {
                t->scale.x = 0.0f;
            }
            if (t->scale.y <= 0.0f) {
                t->scale.y = 0.0f;
            }
            if (t->scale.z <= 0.0f) {
                t->scale.z = 0.0f;
            }
            if (((BtlModel *)t->obj)->alpha <= 0.0f) {
                ((BtlModel *)t->obj)->alpha = 0.0f;
                u->state = 0;
                u->phase = 0;
            }
        }
        break;
    case 13:
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        battle_033604(D_8C078A6C);
        if (u->action_timer == 0.0f) {
            u->action_step = 0.03f;
            u->guarding = 1;
            u->phase = 2;
            l4 = u->mp_max / 8;
            u->mp += l4;
            if (u->mp > u->mp_max) {
                u->mp = u->mp_max;
            }
        }
        if (u->action_timer >= 1.0f) {
            model_set_motion(obj, 1);
            u->action_timer = 0.0f;
            u->action_step = 0.0f;
            u->state = 27;
            u->phase = 3;
        }
        u->action_timer += u->action_step;
        break;
    case 21:
        battle_icons_show(u);
        ((BtlModel *)t->obj)->visible = 1;
        t->scale.x = 1.0f;
        t->scale.y = 1.0f;
        t->scale.z = 1.0f;
        ((BtlModel *)t->obj)->alpha += 0.02f;
        if (((BtlModel *)t->obj)->alpha >= 1.0f) {
            ((BtlModel *)t->obj)->alpha = 1.0f;
            u->phase = 3;
            u->state = 27;
        }
        break;
    case 23:
        battle_check_morale(u);
        if (battle_status_message(u) == 1) {
            break;
        }
        battle_033604(D_8C078A74);
        if (u->action_timer == 0.0f) {
            sound_06ed00(24, battle_d_8C08A5F6[u->index]);
            u->phase = 2;
            u->action_step = 0.03f;
            u->action_step = 1.1f;
            u->f_094 = battle_0325b2(u->action_param2);
            battle_033dd4(&u->action_param0, battle_b_8C2EB9D0);
        }
        if (u->action_timer > 1.0f) {
            ((BtlModel *)t->obj)->alpha -= 0.1f;
            u->hud_alpha -= 30;
            u->hud_t -= 0.1f;
            t->scale.y += 10.0f;
            battle_icons_fade_out(u);
            t->pos.y += 0.5f;
            if (((BtlModel *)t->obj)->alpha <= 0.0f) {
                ((BtlModel *)t->obj)->alpha = 0.0f;
            }
            if (u->hud_alpha < 0) {
                u->hud_alpha = 0;
            }
            if (u->hud_t < 0.0f) {
                u->hud_t = 0.0f;
            }
            if (u->action_timer > 30.0f) {
                memcpy(&g_battle_reserve_enemy[u->action_param0], &g_battle_units[u->action_param2], 400);
                g_battle_units[u->action_param2].f_0BA = 0;
                battle_02fff6(&g_battle_units[3].f_0A0[u->f_094], &g_battle_units[3].f_0A4[u->action_param0]);
                g_battle_units[u->action_param2].status = 0;
                g_battle_units[u->action_param2].state = 27;
                g_battle_units[u->action_param2].phase = 3;
                g_battle_reserve_enemy[u->action_param0].index = -1;
                g_battle_reserve_enemy[u->action_param0].pos_slot = -1;
                g_battle_reserve_enemy[u->action_param0].f_0BA = 0;
                if (!(g_battle_reserve_enemy[u->action_param0].status & 1)) {
                    g_battle_reserve_enemy[u->action_param0].status = 0;
                    g_battle_reserve_enemy[u->action_param0].f_09C = 0;
                }
                g_battle_units[u->action_param2].f_0E8 = 0;
                g_battle_reserve_enemy[u->action_param0].f_0E8 = 1;
                u->action_timer = 0.0f;
                u->action_step = 0.0f;
                task_kill(hud->etasks[u->f_094]);
                hud->etasks[u->f_094] = 0;
                return;
            }
        }
        u->action_timer += u->action_step;
        break;
    case 26:
        battle_033604(D_8C078A74);
        if (u->action_timer == 0.0f) {
            sound_06ed00(24, battle_d_8C08A5F6[u->index]);
            u->phase = 2;
            u->action_step = 0.03f;
            u->action_step = 1.1f;
            u->f_094 = battle_0325b2(u->action_param2);
        }
        if (u->action_timer > 1.0f) {
            ((BtlModel *)t->obj)->alpha -= 0.04f;
            u->hud_alpha -= 6;
            u->hud_t -= 0.04f;
            battle_icons_fade_out(u);
            t->rot.y += 45.0f;
            if (t->rot.y >= 360.0f) {
                t->rot.y = 0.0f;
            }
            t->scale.x -= 0.02f;
            t->scale.y -= 0.02f;
            t->scale.z -= 0.02f;
            if (t->scale.x <= 0.0f) {
                t->scale.x = 0.0f;
            }
            if (t->scale.y <= 0.0f) {
                t->scale.y = 0.0f;
            }
            if (t->scale.z <= 0.0f) {
                t->scale.z = 0.0f;
            }
            if (((BtlModel *)t->obj)->alpha <= 0.0f) {
                ((BtlModel *)t->obj)->alpha = 0.0f;
            }
            if (u->hud_alpha < 0) {
                u->hud_alpha = 0;
            }
            if (u->hud_t < 0.0f) {
                u->hud_t = 0.0f;
            }
            if (u->action_timer > 30.0f) {
                memcpy(&g_battle_reserve_enemy[u->action_param0], &g_battle_units[u->action_param2], 400);
                g_battle_units[u->action_param2].f_0BA = 0;
                battle_02fff6(&g_battle_units[3].f_0A0[u->f_094], &g_battle_units[3].f_0A4[u->action_param0]);
                g_battle_units[u->action_param2].status = 0;
                g_battle_units[u->action_param2].state = 27;
                g_battle_units[u->action_param2].phase = 3;
                g_battle_reserve_enemy[u->action_param0].index = -1;
                g_battle_reserve_enemy[u->action_param0].pos_slot = -1;
                g_battle_reserve_enemy[u->action_param0].f_0BA = 0;
                if (!(g_battle_reserve_enemy[u->action_param0].status & 1)) {
                    g_battle_reserve_enemy[u->action_param0].status = 0;
                    g_battle_reserve_enemy[u->action_param0].f_09C = 0;
                }
                g_battle_units[u->action_param2].f_0E8 = 0;
                g_battle_reserve_enemy[u->action_param0].f_0E8 = 1;
                u->action_timer = 0.0f;
                u->action_step = 0.0f;
                task_kill(hud->etasks[u->f_094]);
                hud->etasks[u->f_094] = 0;
                return;
            }
        }
        u->action_timer += u->action_step;
        break;
    case 25:
        u->mp_drain -= u->mp_drain_step;
        u->mp = u->mp_drain;
        if (u->mp <= 0) {
            u->mp = 0;
            u->f_0FC = 0.0f;
            u->f_174 = 0;
            u->state = u->f_070;
            u->phase = u->f_06C;
        }
        break;
    default:
        break;
    }
    if (u->status & 16) {
        if (!u->f_0C8) {
            if (g_battle_units[0].hp > 0) {
                if (!battle_msg_slot_any() && u->state == 27 && u->phase == 3) {
                    if (u->hit_damage <= 0) {
                        if (!(g_battle_units[3].status & 1)) {
                            u->hp -= u->poison_dose;
                            battle_damage_popup(u->poison_dose, 255, 0, 255, 1.0f / 15.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 1, 0, 0, u->index);
                            if (u->hp <= 0) {
                                model_set_motion(obj, 6);
                            }
                        }
                    }
                    u->f_0C8 = 1;
                }
            }
        }
    }
end:
    if (u->hp <= 0) {
        u->hp = 0;
    }
    if (u->mp <= 0) {
        u->mp = 0;
    }
    battle_draw_status_icons(u, u->status, u->icon_x, u->icon_y, u->f_118);
    battle_model_set_pos(obj, u);
    if (!(u->status & 8)) {
        if (u->anim_speed == 0.0f) {
            u->anim_speed = 1.0f;
        }
    }
    if (u->f_174 > 0) {
        obj->speed = u->anim_speed * u->f_174;
    } else {
        obj->speed = u->anim_speed;
    }
    obj->hp_pct = u->hp * 100 / u->hp_max;
    model_task_update(t);
}
Task *battle_enemy_model_create(BtlUnit *u, s32 layer, s32 hidden, Vec3f pos)
{
    BtlModel *obj;
    Task *t;
    s32 m;

    t = task_create(4, 0, battle_enemy_model_update, 0, 3, layer, 3, 0);
    if (t == 0) {
        return 0;
    }
    obj = t->obj;
    ((BtlModel *)t->obj)->visible = 1;
    t->pos.x = pos.x;
    t->pos.y = pos.y;
    t->pos.z = pos.z;
    u->f_0EC = 320.0f;
    u->f_0F0 = 240.0f;
    u->f_0F4 = 0.0f;
    t->user_ptr = u;
    u->state = 5;
    u->anim_speed = 1.0f;
    u->icon_x = battle_d_8C08A5AC[u->index].x;
    u->icon_y = battle_d_8C08A5AC[u->index].y;
    u->f_118 = battle_d_8C08A5AC[u->index].z;
    ((BtlModel *)t->obj)->alpha = 0.0f;
    t->rot.x = 0.0f;
    t->rot.y = 0.0f;
    t->rot.z = 0.0f;
    if (hidden == 0) {
        battle_unit_fx_init(t, u);
    } else {
        t->scale.x = 0.0f;
        t->scale.y = 0.0f;
        t->scale.z = 0.0f;
    }
    battle_icons_hide(u);
    m = battle_03c370(u->element);
    battle_03c2ec(m, u);
    battle_03c292(m, u);
    model_set_transform(t->obj, t->scale, t->rot, t->pos);
    return t;
}
/* battle effect task work (task->work) */
typedef struct BtlFx {
    s16   se[2];                 /* 0x00: sound ids, < 0 = none */
    s32   se_wait0;              /* 0x04 */
    s32   se_wait1;              /* 0x08 */
    s16   delay;                 /* 0x0C */
    s16   f0e;
    s16   played0;               /* 0x10 */
    s16   played1;               /* 0x12 */
    u8    unk_14[0xA];
    s16   slot;                  /* 0x1E */
    u8    unk_20[4];
    s16   vol;                   /* 0x24 */
} BtlFx;

extern TexSlot g_tex_slots[];
extern f32 D_8C08A6A4;

void battle_effect_update(Task *t)
{
    s32 h;
    BtlFx *e;
    BtlModel *obj;

    e = t->work;
    obj = t->obj;
    if (!battle_slot_is_set(battle_b_8C2EBA5C, e->slot)) {
        return;
    }
    if (--e->delay > 0) {
        return;
    }
    if (t->user_int == 0 && g_tex_slots[((BtlModel *)t->obj)->motion].f_026 == 0) {
        if (e->se[0] >= 0) {
            if (!e->played0) {
                if (e->se_wait0-- <= 0) {
                    sound_06ed00(e->se[0], e->vol);
                    e->played0 = 1;
                }
            }
        }
        if (e->se[1] >= 0) {
            if (!e->played1) {
                if (e->se_wait1-- <= 0) {
                    sound_06ed00(e->se[1], e->vol);
                    e->played1 = 1;
                }
            }
        }
        obj->frame += D_8C08A6A4;
        ((BtlModel *)t->obj)->visible = 1;
        if (obj->frame >= anim_frame_count(((BtlModel *)t->obj)->motion, obj->anim) - 1) {
            ((BtlModel *)t->obj)->visible = 0;
            battle_b_8C2EB9BE = 0;
            battle_slot_clear(battle_b_8C2EBA5C, e->slot);
            task_kill(t);
        }
    } else if ((h = t->user_int) != 0 && file_load_done(h) == 1) {
        t->user_int = 0;
        ((BtlModel *)t->obj)->visible = 1;
        g_tex_slots[((BtlModel *)t->obj)->motion].f_026 = 0;
    }
}

s32 battle_effect_load(char *name, s8 a, s32 slot)
{
    s32 h;
    char path[16];

    h = 0;
    memset(path, 0, 16);
    strcpy(path, name);
    util_07354e(path, D_8C078AB4);
    h = tex_slot_load_afs(6, a, slot);
    util_07354e(path, D_8C078AB8);
    sprite_anim_bind(D_8C078ABC, path, slot);
    g_tex_slots[slot].f_026 = 1;
    return h;
}
/* movie effect task work (task->work) */
typedef struct BtlMovFx {
    s16   se[2];                 /* 0x00 */
    s32   se_wait0;              /* 0x04 */
    s32   se_wait1;              /* 0x08 */
    s16   delay;                 /* 0x0C */
    s16   timer;                 /* 0x0E */
    s16   played0;               /* 0x10 */
    s16   played1;               /* 0x12 */
    s16   x, y;                  /* 0x14 */
    s32   movie;                 /* 0x18 */
    s16   state;                 /* 0x1C */
    s16   slot;                  /* 0x1E */
    s16   file;                  /* 0x20 */
    s16   count;                 /* 0x22 */
    s16   vol;                   /* 0x24 */
} BtlMovFx;

/* 28-byte movie records behind battle_b_8C6F488C */
typedef struct BtlMovDef {
    s16   x, y;                  /* 0x00 */
    u8    z;                     /* 0x04 */
    char  name[21];              /* 0x05 */
    s8    afs;                   /* 0x1A */
    s8    type;                  /* 0x1B: 0 = sprite effect, 1 = movie */
} BtlMovDef;

extern BtlMovDef *battle_b_8C6F488C;
extern Vec3f D_8C08A6A8[];
extern Vec3f D_8C08A6F0[];
extern s16 battle_b_8C2EB9BC;
extern s16 battle_b_8C2EB9C0;

void movie_071ddc(int m, int n);
void movie_071e04(int m, int i, float *f);
int movie_play_afs(int m, int a, int b);
int movie_is_playing(int m);
void movie_07257e(int m, int a);
void movie_07271c(int m, int a);

void battle_024b6c(Task *t)
{
    BtlMovFx *w;
    float f[5];
    s32 i;
    s32 unused;

    w = t->work;
    switch (w->state) {
    case 0:
        if (!battle_slot_is_set(battle_b_8C2EBA5C, w->slot)) {
            break;
        }
        if (--w->delay > 0) {
            break;
        }
        if (battle_b_8C2EB9BE > 0) {
            movie_071ddc(w->movie, 1);
            f[0] = 0.0f;
            f[1] = 0.0f;
            f[2] = w->x;
            f[3] = w->y;
            f[4] = t->pos.z;
            movie_071e04(w->movie, 0, f);
        } else {
            movie_071ddc(w->movie, w->count);
            for (i = 0; i < w->count; i++) {
                f[0] = 0.0f;
                f[1] = 0.0f;
                f[2] = w->x;
                f[3] = w->y;
                f[4] = t->pos.z;
                if (w->x == 320 && w->y == 320) {
                if (g_battle_units[g_battle_targets[i]].redirect) {
                    if (g_battle_targets[i] >= 1 && g_battle_targets[i] <= 2) {
                        f[0] = D_8C08A6F0[0].x;
                        f[1] = D_8C08A6F0[0].y;
                    } else if (g_battle_targets[i] >= 4 && g_battle_targets[i] <= 5) {
                        f[0] = D_8C08A6F0[3].x;
                        f[1] = D_8C08A6F0[3].y;
                    }
                } else {
                    f[0] = D_8C08A6F0[g_battle_targets[i]].x;
                    f[1] = D_8C08A6F0[g_battle_targets[i]].y;
                }
                    movie_071e04(w->movie, i, f);
                } else {
                if (g_battle_units[g_battle_targets[i]].redirect) {
                    if (g_battle_targets[i] >= 1 && g_battle_targets[i] <= 2) {
                        f[0] = D_8C08A6A8[0].x;
                        f[1] = D_8C08A6A8[0].y;
                    } else if (g_battle_targets[i] >= 4 && g_battle_targets[i] <= 5) {
                        f[0] = D_8C08A6A8[3].x;
                        f[1] = D_8C08A6A8[3].y;
                    }
                } else {
                    f[0] = D_8C08A6A8[g_battle_targets[i]].x;
                    f[1] = D_8C08A6A8[g_battle_targets[i]].y;
                }
                }
                movie_071e04(w->movie, i, f);
            }
        }
        movie_play_afs(w->movie, 6, battle_b_8C6F488C[w->file].afs);
        w->state++;
        break;
    case 1:
        if (movie_is_playing(w->movie) == 2) {
            movie_07257e(w->movie, 0);
            movie_07271c(w->movie, 1);
            w->state++;
        }
        break;
    case 2:
        if (w->se[0] >= 0 && !w->played0 && w->se_wait0-- <= 0) {
            sound_06ed00(w->se[0], w->vol);
            w->played0 = 1;
        }
        if (w->se[1] >= 0 && !w->played1 && w->se_wait1-- <= 0) {
            sound_06ed00(w->se[1], w->vol);
            w->played1 = 1;
        }
        if (!movie_is_playing(w->movie)) {
            w->state++;
        }
        if (w->timer++ > 200) {
            w->state++;
        }
        break;
    case 3:
        movie_07271c(w->movie, 0);
        battle_b_8C2EB9BC = 0;
        battle_b_8C2EB9BE = 0;
        battle_b_8C2EB9C0 = 0;
        battle_slot_clear(battle_b_8C2EBA5C, 0);
        battle_slot_clear(battle_b_8C2EBA5C, 1);
        battle_slot_clear(battle_b_8C2EBA5C, 2);
        task_kill(t);
        break;
    }
}

s32 nop_24fde(void)
{
    return 1;
}
void battle_slots_reset(BtlSlots *slots)
{
    memset(slots, 0, 4);
    battle_b_8C2EB9BE = 0;
    battle_b_8C2EB9BC = 0;
    battle_b_8C2EB9C0 = 0;
}

s16 battle_slot_next(BtlSlots *slots)
{
    s16 r;

    if (slots->cur >= 0 && slots->cur < 3) {
        r = slots->cur++;
    } else {
        slots->cur = 0;
        return -1;
    }
    return r;
}

s32 battle_slot_is_set(BtlSlots *slots, char i)
{
    if (i >= 0 && i < 3) {
        if (slots->on[i] == 1) {
            return 1;
        }
    }
    return 0;
}

void battle_slot_set(BtlSlots *slots, char i)
{
    if (i >= 0 && i < 3) {
        slots->on[i] = 1;
    }
}

void battle_slot_clear(BtlSlots *slots, char i)
{
    if (i >= 0 && i < 3) {
        slots->on[i] = 0;
    }
}

Task *battle_effect_spawn(s16 target, s32 effect, char kind, s16 se0, Vec3f pos, s16 se1, s32 wait0, s32 wait1, s16 mode, s16 x)
{
    Task *t;
    s32 h;
    s16 slot;
    s16 depth;
    s32 l24;
    s32 type;
    BtlMovFx *w;
    s32 l12;
    s32 i;
    s32 n;
    BtlModel *obj;

    h = 0;
    if (battle_b_8C2EB9BE) {
        return;
    }
    if (battle_b_8C2EB9C0) {
        return;
    }
    type = battle_b_8C6F488C[effect].type;
    switch (type) {
    case 0:
        slot = battle_effect_tex_cache(effect);
        if (!tex_slot_ready(slot)) {
            h = battle_effect_load(battle_b_8C6F488C[effect].name, battle_b_8C6F488C[effect].afs, slot);
        }
        if ((t = task_create(4, 40, battle_effect_update, 0, 1, slot, 3, 0)) == 0) {
            return 0;
        }
        t->user_int = h;
        w = t->work;
        if (x != 6 && x != 8) {
            ((BtlModel *)t->obj)->f_60 |= 2;
        }
        obj = t->obj;
        obj->frame = 0.0f;
        n = 0;
        break;
    case 1:
        t = task_create(4, 40, battle_024b6c, 0, 9, effect, 3, 0);
        if (t == 0) {
            return 0;
        }
        w = t->work;
        t->user_int = 0;
        w->movie = nop_24fde();
        for (i = 0; g_battle_targets[i] != -1; i++) {
        }
        n = i;
        battle_b_8C2EB9C0 = 1;
        target = 0;
        break;
    }
    w->slot = battle_slot_next(battle_b_8C2EBA5C);
    if (w->slot == -1) {
        return;
    }
    switch (kind) {
    case 0:
        t->scale.x = 1.0f;
        t->scale.y = 1.0f;
        t->scale.z = 1.0f;
        t->pos.x = 0.0f;
        t->pos.y = 0.0f;
        battle_b_8C2EB9BE = 1;
        battle_b_8C2EB9BC = 1;
        break;
    case 1:
        if (effect != 110) {
            t->scale.x = 2.0f;
            t->scale.y = 2.0f;
            t->scale.z = 2.0f;
            t->pos.x = pos.x;
            t->pos.y = pos.y;
            t->pos.z = pos.z;
            t->pos.x += 52.0f;
        } else {
        }
        break;
    }
    switch (mode) {
    case 0:
        depth = battle_03c0fe(1, x);
        depth += 4;
        break;
    case 1:
    case 2:
        t->pos.z = battle_b_8C6F488C[effect].z;
        depth = battle_03c0fe(1, x);
        depth += 4;
        break;
    case 3:
        depth = battle_03c0fe(0, x);
        t->pos.z = battle_b_8C6F488C[effect].z;
        break;
    case 4:
    case 5:
        depth = battle_03c0fe(1, x);
        t->pos.z = battle_b_8C6F488C[effect].z;
        break;
    }
    if (t->pos.z >= 0.0f) {
        t->pos.z = -2.0f;
    }
    w->x = battle_b_8C6F488C[effect].x;
    w->y = battle_b_8C6F488C[effect].y;
    w->se[0] = se0;
    w->se[1] = se1;
    w->se_wait0 = wait0;
    w->se_wait1 = wait1;
    w->timer = 0;
    w->played0 = 0;
    w->played1 = 0;
    w->state = 0;
    w->delay = battle_03c15a(depth, w->slot);
    w->file = effect;
    w->count = n;
    w->vol = battle_d_8C08A5F6[target];
    return t;
}
extern BtlMsgSlots battle_b_8C2EB9B0;
s16 battle_032774(char *s, s16 x, s16 w, s16 size);
extern char D_8C078AC4[];                 /* "Pow" */
extern char D_8C078AC8[];                 /* "Def" */
extern char D_8C078ACC[];                 /* "Spd" */
extern char D_8C078AD0[];                 /* "LIMIT" */
extern char D_8C078AD8[];                 /* "%d" */
extern char D_8C078ADC[];                 /* "MAX" */
extern char D_8C078AE0[];                 /* "MISS" */
extern char *D_8C08A4E0[];                /* stat raised lines */
extern char *D_8C08A4EC[];                /* stat lowered lines */

/* the rising, wobbling number: text width, height clamp, cosine bounce, colour on odd frames */
#define POPUP_DRAW(str)                                                             \
    wid = battle_032774(str, 0, 120, 16);                                           \
    x = w->pos.x + wid;                                                             \
    y = w->pos.y - w->t * 40.0f - 32.0f;                                            \
    if (y < w->pos.y - 30.0f) {                                                     \
        y = w->pos.y - 30.0f;                                                       \
    }                                                                               \
    y += njCos(w->t * 144179200.0f / 360.0f) * (1.0f - w->t) * 10.0f;              \
    if (w->blink > 0) {                                                             \
        battle_03bf78(str, x, y, 0.0f, w->r, w->g, w->b, w->a, 1);                  \
    } else {                                                                        \
        battle_03bf78(str, x, y, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1);                  \
    }

void battle_damage_popup_update(Task *t)
{
    BtlPopup *w;
    char num[50];
    char stat[50];
    char line[50];
    f32 x;
    f32 y;
    s16 wid;
    s16 kind;
    s16 cx;

    w = t->work;
    if (--w->f24 > 0) {
        return;
    }
    w->t += w->speed;
    if (w->t >= 1.0f) {
        task_kill(t);
        battle_b_8C2EB9B0.used[w->slot] = 0;
        return;
    }
    memset(num, 0, 50);
    memset(stat, 0, 50);
    memset(line, 0, 50);
    if (w->value >= 0) {
        switch (w->f22) {
        case 1:
            kind = -1;
            break;
        case 2:
            kind = -1;
            break;
        case 4:
            strcpy(stat, D_8C078AC4);
            kind = 0;
            break;
        case 5:
            strcpy(stat, D_8C078AC8);
            kind = 1;
            break;
        case 6:
            strcpy(stat, D_8C078ACC);
            kind = 2;
            break;
        case -1:
            kind = -1;
            break;
        case 8:
            kind = 6;
            break;
        case 9:
            kind = 8;
            break;
        default:
            break;
        }
        if (w->f22 == 10) {
            memset(line, 0, 50);
            strcpy(line, D_8C08A4E0[13]);
            cx = text_center_x(line, 0, 640, 24);
            print_text_ex(line, cx, 312, -2, 1, -1);
        } else if (kind >= 6) {
            if (w->value <= 0) {
                strcpy(num, D_8C078AD0);
                POPUP_DRAW(num)
            } else {
                memset(line, 0, 50);
                switch (kind) {
                case 6:
                    if (!w->f20) {
                        if (g_battle_units[w->idx].f_104 >= 60) {
                            strcpy(line, D_8C08A4E0[16]);
                        } else if (g_battle_units[w->idx].f_104 >= 30) {
                            strcpy(line, D_8C08A4E0[15]);
                        } else {
                            strcpy(line, D_8C08A4E0[14]);
                        }
                    } else {
                        if (g_battle_units[w->idx].f_104 >= 60) {
                            strcpy(line, D_8C08A4E0[19]);
                        } else if (g_battle_units[w->idx].f_104 >= 30) {
                            strcpy(line, D_8C08A4E0[18]);
                        } else {
                            strcpy(line, D_8C08A4E0[17]);
                        }
                    }
                    break;
                case 8:
                    if (!w->f20) {
                        if (g_battle_units[w->idx].stat_resist >= 60) {
                            strcpy(line, D_8C08A4E0[22]);
                        } else if (g_battle_units[w->idx].stat_resist >= 30) {
                            strcpy(line, D_8C08A4E0[21]);
                        } else {
                            strcpy(line, D_8C08A4E0[20]);
                        }
                    } else {
                        if (g_battle_units[w->idx].stat_resist >= 60) {
                            strcpy(line, D_8C08A4E0[25]);
                        } else if (g_battle_units[w->idx].stat_resist >= 30) {
                            strcpy(line, D_8C08A4E0[24]);
                        } else {
                            strcpy(line, D_8C08A4E0[23]);
                        }
                    }
                    break;
                }
                cx = text_center_x(line, 0, 640, 24);
                print_text_ex(line, cx, 312, -2, 1, -1);
            }
        } else {
            sprintf(line, D_8C078AD8, w->value);
            if (w->f22 == 4 || w->f22 == 5 || w->f22 == 6) {
                if (w->value <= 0) {
                    strcpy(num, D_8C078AD0);
                    POPUP_DRAW(num)
                } else {
                    if (kind > -1) {
                        if (w->f20 == 0) {
                            num[0] = '}';
                        } else {
                            num[0] = '{';
                        }
                        strcat(num, stat);
                    }
                    strcat(num, line);
                    POPUP_DRAW(num)
                    if (kind > -1) {
                        memset(line, 0, 50);
                        if (w->f28 == 1) {
                            strcpy(line, battle_b_8C2EBC46);
                            strcat(line, D_8C08A4E0[11]);
                        } else if (w->f28 == 2) {
                            strcpy(line, D_8C08A4E0[12]);
                        } else if (w->f20 == 0) {
                            strcpy(line, D_8C08A4EC[kind]);
                        } else {
                            strcpy(line, D_8C08A4E0[kind]);
                        }
                        cx = text_center_x(line, 0, 640, 24);
                        print_text_ex(line, cx, 312, -2, 1, -1);
                    }
                }
            } else if (w->value == 999) {
                strcpy(num, D_8C078ADC);
                POPUP_DRAW(num)
            } else {
                if (kind > -1) {
                    if (!w->f20) {
                        num[0] = '}';
                    } else {
                        num[0] = '{';
                    }
                    strcat(num, stat);
                }
                strcat(num, line);
                POPUP_DRAW(num)
                if (kind > -1) {
                    memset(line, 0, 50);
                    if (w->f20 == 0) {
                        strcpy(line, D_8C08A4EC[kind]);
                    } else {
                        strcpy(line, D_8C08A4E0[kind]);
                    }
                    cx = text_center_x(line, 0, 640, 24);
                    print_text_ex(line, cx, 312, -2, 1, -1);
                }
            }
        }
    } else {
        strcpy(num, D_8C078AE0);
        POPUP_DRAW(num)
    }
    if (++w->blink > 1) {
        w->blink = 0;
    }
}
/* MATCH since battle_damage_popup_update is real C (it was NEAR 22 after that function's stub:
 * entry registers + pool alignment, proposals/tu/battle1b-batch4.md). */
Task *battle_damage_popup(s32 value, u8 r, u8 g, u8 b, f32 scale, Vec3f pos, u8 a, s16 c, s16 d, s16 e, s16 f, s16 idx)
{
    Task *t;
    BtlPopup *w;

    t = task_create(4, 44, battle_damage_popup_update, 0, 9, 0, 3, 0);
    if (t == 0) {
        return 0;
    }
    w = t->work;
    w->pos.x = pos.x;
    w->pos.y = pos.y;
    w->pos.z = pos.z;
    w->pos.z = -1.0f;
    w->t = 0.0f;
    if (f == 0) {
        w->speed = scale;
    } else {
        w->speed = 1.0f / 60.0f;
    }
    w->value = value;
    w->r = r;
    w->g = g;
    w->b = b;
    w->a = a;
    w->f20 = c;
    w->f22 = d;
    w->f24 = e;
    w->slot = battle_msg_slot_alloc();
    w->f28 = f;
    w->idx = idx;
    return t;
}

Task *battle_get_unit_task(s32 slot)
{
    BtlHud *hud;

    hud = battle_b_8C2EBCE4->work;
    switch (slot) {
    case 4:
        return hud->etasks[0];
    case 5:
        return hud->etasks[1];
    case 3:
        return hud->t3;
    case 1:
        return hud->tasks[0];
    case 2:
        return hud->tasks[1];
    case 0:
        return hud->t0;
    }
    return 0;
}

BtlUnit *battle_unit_index(s32 slot)
{
    switch (slot) {
    case 0:
        return &g_battle_units[4];
    case 2:
        return &g_battle_units[5];
    case 1:
        return &g_battle_units[3];
    case 3:
        return &g_battle_units[1];
    case 4:
        return &g_battle_units[0];
    case 5:
        return &g_battle_units[2];
    }
}
void battle_icons_fade_in(BtlUnit *u)
{
    s32 i;

    for (i = 0; i < 9; i++) {
        if (u->icon_on[i] != -1) {
            u->icon_a[i] += 0.02f;
        }
        if (u->icon_a[i] > 1.0f) {
            u->icon_a[i] = 1.0f;
        }
    }
}

void battle_icons_fade_out(BtlUnit *u)
{
    s32 i;

    for (i = 0; i < 9; i++) {
        if (u->icon_on[i] != -1) {
            u->icon_a[i] -= 0.02f;
        }
        if (u->icon_a[i] < 0.0f) {
            u->icon_a[i] = 0.0f;
        }
    }
}

void battle_icons_hide(BtlUnit *u)
{
    s32 i;

    for (i = 0; i < 9; i++) {
        u->icon_a[i] = 0.0f;
    }
}

void battle_icons_show(BtlUnit *u)
{
    s32 i;

    for (i = 0; i < 9; i++) {
        u->icon_a[i] = 1.0f;
    }
}

void battle_icons_setup(BtlUnit *u)
{
    u32 status;
    s32 i;

    status = u->status;
    memset(u->icon_on, -1, 9);
    if (status & 8) {
        u->icon_on[0] = 0;
    }
    if (status & 2) {
        u->icon_on[1] = 0;
    }
    if (status & 16) {
        u->icon_on[2] = 0;
    }
    if (status & 4) {
        u->icon_on[3] = 0;
    }
    if (status & 0x200) {
        u->icon_on[4] = 0;
    }
    if (status & 0x400) {
        u->icon_on[5] = 0;
    }
    if (status & 0x8000) {
        u->icon_on[6] = 0;
    }
    if (status & 0x10000) {
        u->icon_on[7] = 0;
    }
    for (i = 0; i < 9; i++) {
        u->icon_on[i] = 0;
    }
}
void func_8c026944(BtlUnit *u)
{
    u32 status;

    status = u->status;
    if (status & 8) {
        u->icon_on[0] = 0;
    } else {
        u->icon_on[0] = -1;
    }
    if (status & 2) {
        u->icon_on[1] = 0;
    } else {
        u->icon_on[1] = -1;
    }
    if (status & 16) {
        u->icon_on[2] = 0;
    } else {
        u->icon_on[2] = -1;
    }
    if (status & 4) {
        u->icon_on[3] = 0;
    } else {
        u->icon_on[3] = -1;
    }
    if (status & 0x200) {
        u->icon_on[4] = 0;
    } else {
        u->icon_on[4] = -1;
    }
    if (status & 0x400) {
        u->icon_on[5] = 0;
    } else {
        u->icon_on[5] = -1;
    }
    if (status & 0x8000) {
        u->icon_on[6] = 0;
    } else {
        u->icon_on[6] = -1;
    }
    if (status & 0x10000) {
        u->icon_on[7] = 0;
    } else {
        u->icon_on[7] = -1;
    }
}

/* sprite draw request (sprite_draw), 0xAC bytes */
typedef struct BtlSprite {
    f32   m[16];                 /* 0x00 */
    f32   sx, sy, sz;            /* 0x40 */
    f32   alpha;                 /* 0x4C */
    s32   f50;
    s32   slot;                  /* 0x54: texture slot */
    s32   f58, f5c;
    u8    unk_60[0x24];
    f32   frame;                 /* 0x84 */
    s32   f88, f8c;
    s32   f90, f94, f98, f9c;    /* 0x90 */
    u8    unk_a0[0xC];
} BtlSprite;

void sprite_draw(BtlSprite *sd, s32 a, Vec3f pos, Vec3f size);

void battle_draw_icon_row(BtlUnit *u, s32 tex, s32 i, s16 x, s16 y, s16 z)
{
    BtlSprite sd;
    Vec3f pos;
    Vec3f size;

    memset(&sd, 0, sizeof(sd));
    sd.f90 = sd.f98 = 0;
    sd.f94 = sd.f9c = 255;
    njUnitMatrix(sd.m);
    sd.frame = u->icon_on[i];
    pos.x = x;
    pos.y = y;
    pos.z = z;
    size.x = 1.0f;
    size.y = 1.0f;
    size.z = 1.0f;
    sd.sx = 1.0f;
    sd.sy = 1.0f;
    sd.sz = 1.0f;
    sd.slot = tex;
    sd.alpha = u->icon_a[i];
    njControl3D(0x10004);
    njTextureFilterMode(1);
    njSetConstantAttr(0, 0x18000);
    sprite_draw(&sd, 0, pos, size);
}
s32 battle_draw_status_icons(BtlUnit *u, u32 status, s16 x, s16 y, s16 z)
{
    s16 cx;
    s32 l8;
    s32 tex;
    s32 k;

    cx = x;
    tex = 0;
    k = 0;
    while (status) {
        if (status & 8) {
            status &= ~8;
            tex = 15;
            k = 0;
        } else if (status & 2) {
            status &= ~2;
            tex = 17;
            k = 1;
        } else if (status & 16) {
            status &= ~16;
            tex = 13;
            k = 2;
        } else if (status & 4) {
            status &= ~4;
            tex = 10;
            k = 3;
        } else if (status & 0x200) {
            status &= ~0x200;
            tex = 11;
            k = 4;
        } else if (status & 0x400) {
            status &= ~0x400;
            tex = 12;
            k = 5;
        } else if (status & 0x8000) {
            status &= ~0x8000;
            tex = 10;
            k = 6;
        } else if (status & 0x10000) {
            status &= ~0x10000;
            tex = 16;
            k = 7;
        } else if (status & 0x100) {
            status &= ~0x100;
            tex = 14;
            k = 8;
        } else {
            return 1;
        }
        cx += 32;
        if (k < 9) {
            u->icon_on[k]++;
            if (u->icon_on[k] > anim_frame_count(tex, 0) - 1) {
                u->icon_on[k] = 0;
            }
            battle_draw_icon_row(u, tex, k, cx, y, z);
        }
    }
    return 0;
}
/* status change panel task work (task->work, 56 bytes) */
typedef struct BtlPanel {
    BtlUnit *u;                  /* 0x00 */
    Vec3f pos;                   /* 0x04 */
    f32   t, step;               /* 0x10 */
    s16   a, b, c, d;            /* 0x18 */
    s16   e, f, g, h;            /* 0x20 */
    s16   dx, dy;                /* 0x28: shake offset */
    s16   flip;                  /* 0x2C */
    s16   kind;                  /* 0x2E */
    s16   x, y, z;               /* 0x30 */
    u8    unk_36[2];
} BtlPanel;

Task *battle_status_panel_create(s16 kind, BtlUnit *u, s16 a, s16 b, Vec3f pos, s16 c, s16 d, s16 e, s16 f, s16 g, s16 h)
{
    Task *t;
    BtlPanel *w;

    t = task_create(4, 56, battle_status_panel_update, 0, 9, 0, 3, 0);
    if (t == 0) {
        return 0;
    }
    w = t->work;
    w->pos.x = pos.x;
    w->pos.y = pos.y;
    w->pos.z = pos.z;
    w->kind = kind;
    w->u = u;
    w->t = u->hit_timer;
    w->step = u->hit_step;
    w->a = a;
    w->b = b;
    w->c = c;
    w->d = d;
    w->e = e;
    w->f = f;
    w->g = g;
    w->h = h;
    w->x = battle_d_8C08A5AC[u->index].x;
    w->y = battle_d_8C08A5AC[u->index].y;
    w->z = battle_d_8C08A5AC[u->index].z;
    return t;
}
void battle_status_panel_update(Task *t)
{
    BtlPanel *w;
    char buf[32];
    s32 l8;
    BtlUnit *u;
    BtlAluaState *g;

    w = t->work;
    u = w->u;
    w->t += w->step;
    if (w->t >= 1.0f) {
        task_kill(t);
        return;
    }
    w->flip ^= 1;
    if (w->flip) {
        w->dx = 8;
        w->dy = -4;
    } else {
        w->dx = -8;
        w->dy = 4;
    }
    battle_draw_status_icons(w->u, w->u->status, w->x + w->dx, w->y + w->dy, w->z);
    if (!w->kind) {
        g = &B_8C2EBA64[u->index];
        battle_draw_bar(w->pos.x + w->dx, w->pos.y + w->dy + 2.0f, 88, 16, -3, 0x80C8C8C8, 0x0A404040, 0x80C8C8C8, 0x0A404040);
        print_text_ex(w->u->name, w->pos.x + w->dx, w->pos.y + w->dy + 2.0f, -2, 3, (w->u->hud_alpha << 24) | 0xFFFF00);
        battle_draw_bar(w->pos.x + w->dx, w->pos.y + w->dy + 20.0f, 88, 16, -5, 0x80C8C8C8, 0x0A404040, 0x80C8C8C8, 0x0A404040);
        battle_draw_bar(w->pos.x + w->dx + 2.0f, w->pos.y + w->dy + 28.0f, 88, 4, -4, 0x40FF0000, 0x40FF0000, 0x40FF0000, 0x40FF0000);
        battle_draw_bar(w->pos.x + w->dx + 2.0f, w->pos.y + w->dy + 28.0f, (s32)w->u->f_0F8, 4, -3, 0xFF006400, 0xFF006400, 0xFF006400, 0xFF006400);
        battle_033cca(w->u->hp, w->u->hp_max, 30, &w->a, &w->b, &w->c);
        battle_03bf78(D_8C078A7C, w->pos.x + w->dx, w->pos.y + w->dy + 20.0f, -2.0f, w->a, w->b, w->c, w->d, 1);
        sprintf(buf, battle_d_8C078A80, w->u->hp);
        if (w->u->hp <= 0) {
            battle_03bf78(buf, w->pos.x + w->dx + 48.0f, w->pos.y + w->dy + 22.0f, -2.0f, 1.0f, 0.0f, 0.0f, w->d, 1);
        } else {
            battle_03bf78(buf, w->pos.x + w->dx + 48.0f, w->pos.y + w->dy + 22.0f, -2.0f, w->a, w->b, w->c, w->d, 1);
        }
        battle_draw_bar(w->pos.x + w->dx, w->pos.y + w->dy + 40.0f, 120, 16, -5, 0x80C8C8C8, 0x0A404040, 0x80C8C8C8, 0x0A404040);
        battle_draw_bar(w->pos.x + w->dx + 2.0f, w->pos.y + w->dy + 48.0f, 120, 16, -4, 0x40FF0000, 0x40FF0000, 0x40FF0000, 0x40FF0000);
        battle_draw_bar(w->pos.x + w->dx + 2.0f, w->pos.y + w->dy + 48.0f, w->u->f_0FC, 16, -3, (g->f0 << 16) | (g->f0 << 8) | 0x7F0000FF, (g->f0 << 16) | (g->f0 << 8) | 0x7F0000FF,
            (g->f0 << 16) | (g->f0 << 8) | 0x7F0000FF, (g->f0 << 16) | (g->f0 << 8) | 0x7F0000FF);
        battle_03bf78(D_8C078AAC, w->pos.x + w->dx, w->pos.y + w->dy + 40.0f, -2.0f, 1.0f, 1.0f, 1.0f, w->d, 1);
    } else {
        battle_draw_bar(w->pos.x + w->dx, w->pos.y + w->dy + 2.0f, 88, 16, -3, 0x80C8C8C8, 0x0A404040, 0x80C8C8C8, 0x0A404040);
        print_text_ex(w->u->name, w->pos.x + w->dx, w->pos.y + w->dy + 2.0f, -2, 3, (w->u->hud_alpha << 24) | 0xFFFF00);
        battle_033cca(w->u->hp, w->u->hp_max, 30, &w->a, &w->b, &w->c);
        battle_draw_bar(w->pos.x + w->dx, w->pos.y + w->dy + 20.0f, 88, 16, -5, 0x80C8C8C8, 0x0A404040, 0x80C8C8C8, 0x0A404040);
        battle_draw_bar(w->pos.x + w->dx + 2.0f, w->pos.y + w->dy + 28.0f, 88, 4, -4, 0x40FF0000, 0x40FF0000, 0x40FF0000, 0x40FF0000);
        battle_draw_bar(w->pos.x + w->dx + 2.0f, w->pos.y + w->dy + 28.0f, w->u->f_0F8, 4, -3, 0xFF006400, 0xFF006400, 0xFF006400, 0xFF006400);
        battle_03bf78(D_8C078A7C, w->pos.x + w->dx, w->pos.y + w->dy + 22.0f, -2.0f, w->a, w->b, w->c, w->d, 1);
        sprintf(buf, battle_d_8C078A80, w->u->hp);
        if (w->u->hp <= 0) {
            battle_03bf78(buf, w->pos.x + w->dx + 48.0f, w->pos.y + w->dy + 22.0f, -2.0f, 1.0f, 0.0f, 0.0f, w->d, 1);
        } else {
            battle_03bf78(buf, w->pos.x + w->dx + 48.0f, w->pos.y + w->dy + 22.0f, -2.0f, w->a, w->b, w->c, w->d, 1);
        }
        battle_033cca(w->u->mp, w->u->mp_max, 30, &w->e, &w->f, &w->g);
        battle_draw_bar(w->pos.x + w->dx, w->pos.y + w->dy + 40.0f, 88, 16, -5, 0x80C8C8C8, 0x0A404040, 0x80C8C8C8, 0x0A404040);
        battle_draw_bar(w->pos.x + w->dx + 2.0f, w->pos.y + w->dy + 48.0f, 88, 4, -4, 0x40FF0000, 0x40FF0000, 0x40FF0000, 0x40FF0000);
        battle_draw_bar(w->pos.x + w->dx + 2.0f, w->pos.y + w->dy + 48.0f, w->u->f_0FC, 4, -3, 0xFF007F7F, 0xFF007F7F, 0xFF007F7F, 0xFF007F7F);
        battle_03bf78(D_8C078A84, w->pos.x + w->dx, w->pos.y + w->dy + 42.0f, -2.0f, w->e, w->f, w->g, w->h, 1);
        sprintf(buf, battle_d_8C078A80, w->u->mp);
        if (w->u->mp <= 0) {
            battle_03bf78(buf, w->pos.x + w->dx + 48.0f, w->pos.y + w->dy + 42.0f, -2.0f, 1.0f, 0.0f, 0.0f, w->h, 1);
        } else {
            battle_03bf78(buf, w->pos.x + w->dx + 48.0f, w->pos.y + w->dy + 42.0f, -2.0f, w->e, w->f, w->g, w->h, 1);
        }
    }
}
void battle_status_tick_a(BtlUnit *u)
{
    s32 r;

    if (u->status & 2) {
        u->confuse_turns++;
        if (u->confuse_turns > 2) {
            if ((r = battle_rand_percent(0, u->confuse_turns)) > 0) {
                u->status &= ~2;
                u->confuse_turns = 0;
                u->f_16E = 1;
            }
            if (u->confuse_turns > 5) {
                u->status &= ~2;
                u->confuse_turns = 0;
                u->f_16E = 1;
            }
        }
    }
}

void battle_status_tick_b(BtlUnit *u)
{
    s32 r;

    if (u->status & 8) {
        u->stun_turns++;
        if (u->stun_turns > 2) {
            if ((r = battle_rand_percent(0, u->stun_turns)) > 0) {
                u->status &= ~8;
                u->stun_turns = 0;
                u->f_170 = 1;
                u->anim_speed = 1.0f;
            }
            if (u->stun_turns > 5) {
                u->status &= ~8;
                u->stun_turns = 0;
                u->f_170 = 1;
                u->anim_speed = 1.0f;
            }
        }
    }
}

void battle_status_tick_c(BtlUnit *u)
{
    s32 r;

    if (u->status & 0x100) {
        if (!u->f_030) {
            u->f_030 = 1;
            u->swap_seal_turns++;
            if (u->swap_seal_turns > 2) {
                if ((r = battle_rand_percent(0, u->swap_seal_turns)) > 0) {
                    u->status &= ~0x100;
                    u->swap_seal_turns = 0;
                    u->f_172 = 1;
                    u->f_030 = 0;
                }
                if (u->swap_seal_turns > 5) {
                    u->status &= ~0x100;
                    u->swap_seal_turns = 0;
                    u->f_172 = 1;
                    u->f_030 = 0;
                }
            }
        }
    }
}
/* part 2 declarations */
int abs(int);
typedef struct BtlFxSlot {       /* 0x194-byte records at B_8C2EC88C */
    s32   on;
    u8    unk_04[0x190];
} BtlFxSlot;
extern BtlFxSlot B_8C2EC88C[];
extern s16 B_8C2EC84C;

void battle_status_update(BtlUnit *u, s16 phase)
{
    s16 dmg;
    u16 r;

    if (phase) {
        if (u->status & 0x400) {
            dmg = 30;
            u->hp -= dmg;
            battle_damage_popup(dmg, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 1, 0, 0, u->index);
            battle_gauge_anim(&u->f_0F8, dmg, u->hp_max, 0, 88);
        } else if (u->status & 0x200) {
            dmg = 10;
            u->hp -= dmg;
            battle_damage_popup(dmg, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 1, 0, 0, u->index);
            battle_gauge_anim(&u->f_0F8, dmg, u->hp_max, 0, 88);
        }
    } else {
        if (u->status & 0x2000) {
            u->bleed_turns++;
            if (u->bleed_turns > 3) {
                u->status &= ~0x2000;
                u->bleed_turns = 0;
            } else if (u->bleed_turns > 1) {
                if ((r = battle_rand_percent(0, u->bleed_turns + 1)) == 0) {
                    u->status &= ~0x2000;
                    u->bleed_turns = 0;
                }
            }
        }
        if (u->status & 0x10000) {
            u->bleed_turns++;
            if (u->bleed_turns > 1) {
                r = battle_rand_percent(0, u->bleed_turns + 1);
                u->f_000 = 0;
                if (r > 0) {
                    B_8C2EC84C = 1;
                    u->bleed_turns = 0;
                    if (battle_b_8C2EBA60 != -1) {
                        B_8C2EC88C[battle_b_8C2EBA60].on = 0;
                    }
                    if (battle_b_8C2EBA62 != -1) {
                        B_8C2EC88C[battle_b_8C2EBA62].on = 0;
                    }
                    battle_b_8C2EBA60 = battle_b_8C2EBA62 = -1;
                }
            }
        } else if (u->status & 0x8000) {
            u->bleed_turns++;
            if (u->bleed_turns > 3) {
                u->status &= ~0x8000;
                u->bleed_turns = 0;
                if (battle_b_8C2EBA60 != -1) {
                    B_8C2EC88C[battle_b_8C2EBA60].on = 0;
                }
                if (battle_b_8C2EBA62 != -1) {
                    B_8C2EC88C[battle_b_8C2EBA62].on = 0;
                }
                battle_b_8C2EBA60 = battle_b_8C2EBA62 = -1;
            } else if (u->bleed_turns > 1) {
                if ((r = battle_rand_percent(0, u->bleed_turns + 1)) == 0) {
                    u->status &= ~0x8000;
                    u->bleed_turns = 0;
                    if (battle_b_8C2EBA60 != -1) {
                        B_8C2EC88C[battle_b_8C2EBA60].on = 0;
                    }
                    if (battle_b_8C2EBA62 != -1) {
                        B_8C2EC88C[battle_b_8C2EBA62].on = 0;
                    }
                    battle_b_8C2EBA60 = battle_b_8C2EBA62 = -1;
                }
            }
        }
        if (u->status & 0x40000) {
            u->status &= ~0x20000;
            u->bleed_turns = 0;
        } else if (u->status & 0x20000) {
            u->bleed_turns++;
            if (u->bleed_turns > 2) {
                u->status &= ~0x20000;
                u->bleed_turns = 0;
            }
        }
    }
}
/* Applies a unit's pending action result (u->pending_kind): heal HP/MP, cure, stat buffs and
 * debuffs (cases 4-6 and 12 scale by stat_delta minus stat_resist, clamp 10..99 per step),
 * revive, resist changes; each shows a damage popup. kind is the popup channel. */
void battle_execute_action(BtlUnit *u, s16 kind)
{
    f32 pct;
    f32 mag;
    f32 base;
    s16 val;
    s16 d_atk;
    s16 d_def;
    s16 d_spd;
    s16 bonus;

    if (u->hit_delay-- > 0) {
        return;
    }
    battle_b_8C2EBA50 = 0;
    switch (u->pending_kind) {
    case 1:
        if (u->heal_amount > 999) {
            u->heal_amount = 999;
        }
        u->hp += u->heal_amount;
        battle_gauge_anim(&u->f_0F8, u->heal_amount, u->hp_max, 1, 88);
        battle_damage_popup(u->heal_amount, 0, 255, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 1, 0, kind, u->index);
        if (u->hp > u->hp_max) {
            u->hp = u->hp_max;
        }
        u->f_0E0 -= u->heal_amount;
        if (u->f_0E0 < 0) {
            u->f_0E0 = 0;
        }
        break;
    case 2:
        if (u->index != 0 && u->index != 3) {
            if (u->heal_amount > 999) {
                u->heal_amount = 999;
            }
            u->mp += u->heal_amount;
            battle_gauge_anim(&u->f_0FC, u->heal_amount, u->mp_max, 1, 88);
            battle_damage_popup(u->heal_amount, 0, 0, 255, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 2, 0, kind, u->index);
            if (u->mp > u->mp_max) {
                u->mp = u->mp_max;
            }
        } else {
            battle_damage_popup(-1, 0, 0, 255, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 2, 0, kind, u->index);
        }
        break;
    case 3:
        if (!(u->status & 1)) {
            if (u->index != 3) {
                u->anim_speed = 1.0f;
            }
            u->status &= 0xFFFFFEC1;
            u->f_09C = 0;
            u->confuse_turns = 0;
            u->bleed_turns = 0;
            u->poison_dose = 0;
            u->sealed_ability = -1;
        }
        break;
    case 16:
        if (!(u->status & 1)) {
            u->status &= 0xFFF879FF;
            u->f_09C = 0;
            u->confuse_turns = 0;
            u->bleed_turns = 0;
            if (u->index == 0) {
                if (battle_b_8C2EBA60 != -1) {
                    B_8C2EC88C[battle_b_8C2EBA60].on = 0;
                }
                if (battle_b_8C2EBA62 != -1) {
                    B_8C2EC88C[battle_b_8C2EBA62].on = 0;
                }
                battle_b_8C2EBA60 = -1;
                battle_b_8C2EBA62 = -1;
            }
        }
        break;
    case 18:
        if (!(u->status & 1)) {
            if (u->index != 3) {
                u->anim_speed = 1.0f;
            }
            u->status = 0;
            u->f_09C = 0;
            u->confuse_turns = 0;
            u->bleed_turns = 0;
            u->poison_dose = 0;
            u->sealed_ability = -1;
            if (u->index == 0) {
                if (battle_b_8C2EBA60 != -1) {
                    B_8C2EC88C[battle_b_8C2EBA60].on = 0;
                }
                if (battle_b_8C2EBA62 != -1) {
                    B_8C2EC88C[battle_b_8C2EBA62].on = 0;
                }
            }
        }
        break;
    case 12:
        if (u->status & 1) {
            val = -1;
            battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, -1, 0, kind, u->index);
            break;
        }
        mag = abs(u->stat_delta);
        pct = mag - u->stat_resist;
        if (pct <= 0.0f) {
            pct = 10.0f;
        }
        if (u->stat_delta < 0) {
            pct *= -1.0f;
        }
        if (pct != 0.0f) {
            if (u->index == 0) {
                    bonus = u->f_018 - u->f_00C;
                    bonus = 0;
                    base = u->f_012;
                    mag = abs((s16)(pct / 100.0f * base));
                    d_atk = pct / 100.0f * base;
                    if (mag < 10.0f) {
                        if (u->stat_delta > 0) {
                            d_atk = 10;
                        } else if (u->stat_delta < 0) {
                            d_atk = -10;
                        } else {
                            d_atk = 0;
                        }
                    }
                    if (mag > 99.0f) {
                        if (u->stat_delta > 0) {
                            d_atk = 99;
                        } else if (u->stat_delta < 0) {
                            d_atk = -99;
                        } else {
                            d_atk = 0;
                        }
                    }
                    u->f_012 += d_atk;
                    if (u->f_012 > 255) {
                        u->f_012 = 255;
                    }
                    if (u->f_012 < 0) {
                        u->f_012 = 0;
                    }
                    u->atk = bonus + u->f_012;
                    if (u->atk > 255) {
                        u->atk = 255;
                    }
                    if (u->atk < 0) {
                        u->atk = 0;
                    }
                    d_atk = (f32)u->f_012 - base;
                    bonus = u->f_01A - u->f_00E;
                    base = u->f_014;
                    mag = abs((s16)(pct / 100.0f * base));
                    d_def = pct / 100.0f * base;
                    if (mag < 10.0f) {
                        if (u->stat_delta1 > 0) {
                            d_def = 10;
                        } else if (u->stat_delta1 < 0) {
                            d_def = -10;
                        } else {
                            d_def = 0;
                        }
                    }
                    if (mag > 99.0f) {
                        if (u->stat_delta1 > 0) {
                            d_def = 99;
                        } else if (u->stat_delta1 < 0) {
                            d_def = -99;
                        } else {
                            d_def = 0;
                        }
                    }
                    u->f_014 += d_def;
                    if (u->f_014 > 255) {
                        u->f_014 = 255;
                    }
                    if (u->f_014 < 0) {
                        u->f_014 = 0;
                    }
                    u->def = bonus + u->f_014;
                    if (u->def > 255) {
                        u->def = 255;
                    }
                    if (u->def < 0) {
                        u->def = 0;
                    }
                    d_def = (f32)u->f_014 - base;
                    bonus = u->f_01C - u->f_010;
                    base = u->f_016;
                    mag = abs((s16)(pct / 100.0f * base));
                    d_spd = pct / 100.0f * base;
                    if (mag < 10.0f) {
                        if (u->stat_delta2 > 0) {
                            d_spd = 10;
                        } else if (u->stat_delta2 < 0) {
                            d_spd = -10;
                        } else {
                            d_spd = 0;
                        }
                    }
                    if (mag > 99.0f) {
                        if (u->stat_delta2 > 0) {
                            d_spd = 99;
                        } else if (u->stat_delta2 < 0) {
                            d_spd = -99;
                        } else {
                            d_spd = 0;
                        }
                    }
                    u->f_016 += d_spd;
                    if (u->f_016 > 255) {
                        u->f_016 = 255;
                    }
                    if (u->f_016 < 0) {
                        u->f_016 = 0;
                    }
                    u->spd = bonus + u->f_016;
                    if (u->spd > 255) {
                        u->spd = 255;
                    }
                    if (u->spd < 0) {
                        u->spd = 0;
                    }
                    d_spd = (f32)u->f_016 - base;
            } else {
                    base = u->atk;
                    mag = abs((s16)(pct / 100.0f * base));
                    d_atk = pct / 100.0f * base;
                    if (mag < 10.0f) {
                        if (u->stat_delta > 0) {
                            d_atk = 10;
                        } else if (u->stat_delta < 0) {
                            d_atk = -10;
                        } else {
                            d_atk = 0;
                        }
                    }
                    if (mag > 99.0f) {
                        if (u->stat_delta > 0) {
                            d_atk = 99;
                        } else if (u->stat_delta < 0) {
                            d_atk = -99;
                        } else {
                            d_atk = 0;
                        }
                    }
                    u->atk += d_atk;
                    if (u->atk > 255) {
                        u->atk = 255;
                    }
                    if (u->atk < 0) {
                        u->atk = 0;
                    }
                    d_atk = (f32)u->atk - base;
                    if (u->index == 3) {
                        base = u->def;
                        mag = abs((s16)(pct / 100.0f * base));
                        d_def = pct / 100.0f * base;
                        if (mag < 10.0f) {
                            if (u->stat_delta1 > 0) {
                                d_def = 10;
                            } else if (u->stat_delta1 < 0) {
                                d_def = -10;
                            } else {
                                d_def = 0;
                            }
                        }
                        if (mag > 99.0f) {
                            if (u->stat_delta1 > 0) {
                                d_def = 99;
                            } else if (u->stat_delta1 < 0) {
                                d_def = -99;
                            } else {
                                d_def = 0;
                            }
                        }
                        u->def += d_def;
                        if (u->def > 255) {
                            u->def = 255;
                        }
                        if (u->def < 0) {
                            u->def = 0;
                        }
                        d_def = (f32)u->def - base;
                    } else {
                        base = u->def;
                        mag = abs((s16)(pct / 100.0f * base));
                        d_def = pct / 100.0f * base;
                        if (mag < 10.0f) {
                            if (u->stat_delta1 > 0) {
                                d_def = 10;
                            } else if (u->stat_delta1 < 0) {
                                d_def = -10;
                            } else {
                                d_def = 0;
                            }
                        }
                        if (mag > 99.0f) {
                            if (u->stat_delta1 > 0) {
                                d_def = 99;
                            } else if (u->stat_delta1 < 0) {
                                d_def = -99;
                            } else {
                                d_def = 0;
                            }
                        }
                        u->def += d_def;
                        if (u->def > 255) {
                            u->def = 255;
                        }
                        if (u->def < 0) {
                            u->def = 0;
                        }
                        d_def = (f32)u->def - base;
                    }
                    base = u->spd;
                    mag = abs((s16)(pct / 100.0f * base));
                    d_spd = pct / 100.0f * base;
                    if (mag < 10.0f) {
                        if (u->stat_delta2 > 0) {
                            d_spd = 10;
                        } else if (u->stat_delta2 < 0) {
                            d_spd = -10;
                        } else {
                            d_spd = 0;
                        }
                    }
                    if (mag > 99.0f) {
                        if (u->stat_delta2 > 0) {
                            d_spd = 99;
                        } else if (u->stat_delta2 < 0) {
                            d_spd = -99;
                        } else {
                            d_spd = 0;
                        }
                    }
                    u->spd += d_spd;
                    if (u->spd > 255) {
                        u->spd = 255;
                    }
                    if (u->spd < 0) {
                        u->spd = 0;
                    }
                    d_spd = (f32)u->spd - base;
            }
            d_atk = abs(d_atk);
            d_def = abs(d_def);
            d_spd = abs(d_spd);
            if (pct < 0.0f) {
                battle_damage_popup(d_atk, 255, 0, 0, 1.0f / 30.0f * 3.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 4, 0, kind, u->index);
                battle_damage_popup(d_def, 255, 0, 0, 1.0f / 30.0f * 3.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 5, 20, kind, u->index);
                battle_damage_popup(d_spd, 255, 0, 0, 1.0f / 30.0f * 3.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 6, 40, kind, u->index);
            } else {
                battle_damage_popup(d_atk, 255, 255, 0, 1.0f / 30.0f * 3.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 4, 0, kind, u->index);
                battle_damage_popup(d_def, 255, 255, 0, 1.0f / 30.0f * 3.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 5, 20, kind, u->index);
                battle_damage_popup(d_spd, 255, 255, 0, 1.0f / 30.0f * 3.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 6, 40, kind, u->index);
            }
        } else {
            val = -1;
            battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, -1, 0, kind, u->index);
        }
        break;
    case 4:
        if (g_battle_units[0].status & 1) {
            break;
        }
        if (g_battle_units[3].status & 1) {
            break;
        }
        if (u->status & 1) {
            val = -1;
            battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, -1, 0, kind, u->index);
            break;
        }
        mag = abs(u->stat_delta);
        pct = mag - u->stat_resist;
        if (u->power_down > 0) {
            if (u->power_down == 30000) {
                pct = mag;
            }
        }
        if (u->rage > 0) {
            if (u->rage == 20000) {
                pct = mag;
            }
        }
        if (pct <= 0.0f) {
            pct = 10.0f;
        }
        if (u->stat_delta < 0) {
            pct *= -1.0f;
        }
        if (pct != 0.0f) {
            if (u->index == 0) {
                base = u->f_012;
                bonus = u->f_018 - u->f_00C;
                bonus = 0;
                mag = abs((s16)(pct / 100.0f * base));
                val = pct / 100.0f * base;
                if (mag < 10.0f) {
                    if (u->stat_delta > 0) {
                        val = 10;
                    } else if (u->stat_delta < 0) {
                        val = -10;
                    } else {
                        val = 0;
                    }
                }
                if (mag > 99.0f) {
                    if (u->stat_delta > 0) {
                        val = 99;
                    } else if (u->stat_delta < 0) {
                        val = -99;
                    } else {
                        val = 0;
                    }
                }
                u->f_012 += val;
                if (u->f_012 > 255) {
                    u->f_012 = 255;
                }
                if (u->f_012 < 0) {
                    u->f_012 = 0;
                }
                u->atk = bonus + u->f_012;
                if (u->atk > 255) {
                    u->atk = 255;
                }
                if (u->atk < 0) {
                    u->atk = 0;
                }
                val = (f32)u->f_012 - base;
            } else {
                base = u->atk;
                mag = abs((s16)(pct / 100.0f * base));
                val = pct / 100.0f * base;
                if (mag < 10.0f) {
                    if (u->stat_delta > 0) {
                        val = 10;
                    } else if (u->stat_delta < 0) {
                        val = -10;
                    } else {
                        val = 0;
                    }
                }
                if (mag > 99.0f) {
                    if (u->stat_delta > 0) {
                        val = 99;
                    } else if (u->stat_delta < 0) {
                        val = -99;
                    } else {
                        val = 0;
                    }
                }
                u->atk += val;
                if (u->atk > 255) {
                    u->atk = 255;
                }
                if (u->atk < 0) {
                    u->atk = 0;
                }
                val = (f32)u->atk - base;
            }
            val = abs(val);
            if (pct < 0.0f) {
                battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 4, 0, kind, u->index);
            } else {
                battle_damage_popup(val, 255, 255, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 4, 0, kind, u->index);
            }
        } else {
            val = -1;
            battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, -1, 0, kind, u->index);
        }
        break;
    case 5:
        if (g_battle_units[0].status & 1) {
            break;
        }
        if (g_battle_units[3].status & 1) {
            break;
        }
        if (u->status & 1) {
            val = -1;
            battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, -1, 0, kind, u->index);
            break;
        }
        mag = abs(u->stat_delta1);
        pct = mag - u->stat_resist;
        if (pct <= 0.0f) {
            pct = 10.0f;
        }
        if (u->stat_delta1 < 0) {
            pct *= -1.0f;
        }
        if (pct != 0.0f) {
            if (u->index == 0) {
                base = u->f_014;
                bonus = u->f_01A - u->f_00E;
                mag = abs((s16)(pct / 100.0f * base));
                val = pct / 100.0f * base;
                if (mag < 10.0f) {
                    if (u->stat_delta1 > 0) {
                        val = 10;
                    } else if (u->stat_delta1 < 0) {
                        val = -10;
                    } else {
                        val = 0;
                    }
                }
                if (mag > 99.0f) {
                    if (u->stat_delta1 > 0) {
                        val = 99;
                    } else if (u->stat_delta1 < 0) {
                        val = -99;
                    } else {
                        val = 0;
                    }
                }
                u->f_014 += val;
                if (u->f_014 > 255) {
                    u->f_014 = 255;
                }
                if (u->f_014 < 0) {
                    u->f_014 = 0;
                }
                u->def = bonus + u->f_014;
                if (u->def > 255) {
                    u->f_01A = 255;
                }
                if (u->def < 0) {
                    u->f_01A = 0;
                }
                val = (f32)u->f_014 - base;
            } else if (u->index == 3) {
                base = u->def;
                mag = abs((s16)(pct / 100.0f * base));
                val = pct / 100.0f * base;
                if (mag < 10.0f) {
                    if (u->stat_delta1 > 0) {
                        val = 10;
                    } else if (u->stat_delta1 < 0) {
                        val = -10;
                    } else {
                        val = 0;
                    }
                }
                if (mag > 99.0f) {
                    if (u->stat_delta1 > 0) {
                        val = 99;
                    } else if (u->stat_delta1 < 0) {
                        val = -99;
                    } else {
                        val = 0;
                    }
                }
                u->def += val;
                if (u->def > 255) {
                    u->def = 255;
                }
                if (u->def < 0) {
                    u->def = 0;
                }
                val = (f32)u->def - base;
            } else {
                base = u->def;
                mag = abs((s16)(pct / 100.0f * base));
                val = pct / 100.0f * base;
                if (mag < 10.0f) {
                    if (u->stat_delta1 > 0) {
                        val = 10;
                    } else if (u->stat_delta1 < 0) {
                        val = -10;
                    } else {
                        val = 0;
                    }
                }
                if (mag > 99.0f) {
                    if (u->stat_delta1 > 0) {
                        val = 99;
                    } else if (u->stat_delta1 < 0) {
                        val = -99;
                    } else {
                        val = 0;
                    }
                }
                u->def += val;
                if (u->def > 255) {
                    u->def = 255;
                }
                if (u->def < 0) {
                    u->def = 0;
                }
                val = (f32)u->def - base;
            }
            val = abs(val);
            if (pct < 0.0f) {
                battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 5, 0, kind, u->index);
            } else {
                battle_damage_popup(val, 255, 255, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 5, 0, kind, u->index);
            }
        } else {
            val = -1;
            battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, -1, 0, kind, u->index);
        }
        break;
    case 6:
        if (g_battle_units[0].status & 1) {
            break;
        }
        if (g_battle_units[3].status & 1) {
            break;
        }
        if (u->status & 1) {
            val = -1;
            battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, -1, 0, kind, u->index);
            break;
        }
        mag = abs(u->stat_delta2);
        pct = mag - u->stat_resist;
        if (pct <= 0.0f) {
            pct = 10.0f;
        }
        if (u->stat_delta2 < 0) {
            pct *= -1.0f;
        }
        if (pct != 0.0f) {
            if (u->index == 0) {
                base = u->f_016;
                bonus = u->f_01C - u->f_010;
                mag = abs((s16)(pct / 100.0f * base));
                val = pct / 100.0f * base;
                if (mag < 10.0f) {
                    if (u->stat_delta2 > 0) {
                        val = 10;
                    } else if (u->stat_delta2 < 0) {
                        val = -10;
                    } else {
                        val = 0;
                    }
                }
                if (mag > 99.0f) {
                    if (u->stat_delta2 > 0) {
                        val = 99;
                    } else if (u->stat_delta2 < 0) {
                        val = -99;
                    } else {
                        val = 0;
                    }
                }
                u->f_016 += val;
                if (u->f_016 > 255) {
                    u->f_016 = 255;
                }
                if (u->f_016 < 0) {
                    u->f_016 = 0;
                }
                u->spd = bonus + u->f_016;
                if (u->spd > 255) {
                    u->spd = 255;
                }
                if (u->spd < 0) {
                    u->spd = 0;
                }
                val = (f32)u->f_016 - base;
            } else {
                base = u->spd;
                mag = abs((s16)(pct / 100.0f * base));
                val = pct / 100.0f * base;
                if (mag < 10.0f) {
                    if (u->stat_delta2 > 0) {
                        val = 10;
                    } else if (u->stat_delta2 < 0) {
                        val = -10;
                    } else {
                        val = 0;
                    }
                }
                if (mag > 99.0f) {
                    if (u->stat_delta2 > 0) {
                        val = 99;
                    } else if (u->stat_delta2 < 0) {
                        val = -99;
                    } else {
                        val = 0;
                    }
                }
                u->spd += val;
                if (u->spd > 255) {
                    u->spd = 255;
                }
                if (u->spd < 0) {
                    u->spd = 0;
                }
                val = (f32)u->spd - base;
            }
            val = abs(val);
            if (pct < 0.0f) {
                battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 6, 0, kind, u->index);
            } else {
                battle_damage_popup(val, 255, 255, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 6, 0, kind, u->index);
            }
        } else {
            val = -1;
            battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, -1, 0, kind, u->index);
        }
        break;
    case 7:
        if (u->heal_amount) {
            u->state = 21;
            u->hp = u->hp_max;
            u->pending_hit = 0;
            u->status = 0;
            u->f_09C = 0;
            u->f_0BA = 1;
            u->f_0C0 = 0;
            u->f_094 = 0;
            u->poison_dose = 0;
            u->anim_speed = 1.0f;
            battle_gauge_anim(&u->f_0F8, u->hp_max, u->hp_max, 1, 88);
            u->atk = u->f_00C;
            u->def = u->f_00E;
            u->spd = u->f_010;
            u->f_104 = u->f_100;
            u->stat_resist = u->f_102;
            u->f_174 = 0;
            u->guarding = 0;
        } else {
            val = -1;
            battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 1, 0, kind, u->index);
        }
        break;
    case 8:
        pct = u->f_052;
        mag = abs(u->f_052);
        if (u->f_104 >= 99 && pct > 0.0f) {
            battle_damage_popup(0, 0, 0, 255, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 8, 0, kind, u->index);
            break;
        }
        if (u->f_104 <= 0 && pct < 0.0f) {
            battle_damage_popup(0, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 8, 0, kind, u->index);
            break;
        }
        if (pct != 0.0f) {
            base = u->f_100;
            val = mag / 100.0f * base;
            if (val > 99) {
                val = 99;
            }
            if (val < 10) {
                val = 10;
            }
            if (u->f_052 >= 0) {
                u->f_104 += val;
            } else {
                u->f_104 -= val;
            }
            if (u->f_104 > 99) {
                u->f_104 = 99;
            }
            if (u->f_104 < 0) {
                u->f_104 = 0;
            }
            val = abs(u->f_104 - base);
            if (pct < 0.0f) {
                battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 8, 0, kind, u->index);
            } else {
                battle_damage_popup(val, 0, 0, 255, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 8, 0, kind, u->index);
            }
        } else {
            val = -1;
            battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, -1, 0, kind, u->index);
        }
        break;
    case 9:
        pct = u->f_054;
        mag = abs(u->f_054);
        if (u->stat_resist >= 99 && pct > 0.0f) {
            battle_damage_popup(0, 0, 0, 255, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 9, 0, kind, u->index);
            break;
        }
        if (u->stat_resist <= 0 && pct < 0.0f) {
            battle_damage_popup(0, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 9, 0, kind, u->index);
            break;
        }
        if (pct != 0.0f) {
            base = u->f_102;
            val = mag / 100.0f * base;
            if (val > 99) {
                val = 99;
            }
            if (val < 10) {
                val = 10;
            }
            if (u->f_054 >= 0) {
                u->stat_resist += val;
            } else {
                u->stat_resist -= val;
            }
            if (u->stat_resist > 99) {
                u->stat_resist = 99;
            }
            if (u->stat_resist < 0) {
                u->stat_resist = 0;
            }
            val = abs(u->stat_resist - base);
            if (pct < 0.0f) {
                battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 1, 9, 0, kind, u->index);
            } else {
                battle_damage_popup(val, 0, 0, 255, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 9, 0, kind, u->index);
            }
        } else {
            val = -1;
            battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, -1, 0, kind, u->index);
        }
        break;
    case 10:
        if (u->heal_amount) {
            if (u->index == 0) {
                u->atk = u->f_00C;
                u->def = u->f_01A;
                u->spd = u->f_01C;
            } else {
                u->atk = u->f_00C;
                u->def = u->f_00E;
                u->spd = u->f_010;
            }
            battle_damage_popup(1, 0, 0, 255, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 10, 0, kind, u->index);
        } else {
            val = -1;
            battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 1, 0, kind, u->index);
        }
        break;
    case 11:
        if (u->heal_amount) {
            u->status |= 0x100;
        } else {
            val = -1;
            battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 1, 0, kind, u->index);
        }
        break;
    case 13:
        break;
    case 14:
        u->state = 14;
        u->f_11C = 1;
        break;
    case 15:
        u->f_11E = 1;
        break;
    case 17:
        if (!u->heal_amount) {
            val = -1;
            battle_damage_popup(val, 255, 0, 0, 1.0f / 30.0f, g_battle_pos_rows[u->pos_slot], 255, 0, 1, 0, kind, u->index);
            u->phase = u->f_06C;
            u->state = u->f_070;
        }
        break;
    }
    battle_b_8C2EBA50 = 1;
    u->pending_kind = 0;
}
/* part 3 declarations */
extern s16 battle_b_8C2EBCDC;              /* morale message: centred x */
extern s16 battle_b_8C2EBCDE;              /* morale message: current x */
extern s16 B_8C2EBCE0;                     /* morale message: scroll-out x */
void battle_033630(void);
extern char battle_b_8C2EBC5A[];          /* 50-byte message line */
extern char D_8C08A55D[];
int abs(int);
void model_set_pos(BtlModel *obj, f32 x, f32 y, f32 z);
extern BtlTexCache battle_b_8C2EBA88;
void tex_slot_free(int slot);
/* gauge animation task work (12 bytes); task->user_ptr = the f32 gauge value */
typedef struct BtlGauge {
    f32   remain;
    f32   step;                  /* 0x04 */
    s16   dir;                   /* 0x08: 0 = down, else up */
    s16   max;                   /* 0x0A */
} BtlGauge;
f32 battle_03a340(s16 a, s16 b, s16 c);
typedef struct BtlEntry {
    s32   id, key;
} BtlEntry;
extern BtlEntry *g_battle_work;     /* BattleWork: starts with the 100 {id, key} entries */
s32 party_get_member(BtlEntry *w, s32 n);
Task *field_0466e8(void);   /* field file: defined void, its r0 (the task) is used here */
Task *battle_get_unit_task(s32 slot);
extern s16 battle_b_8C2EDB58;

void battle_unit_set_dead(BtlUnit *u)
{
    u->phase = 3;
    u->state = 4;
    u->hp = 0;
    u->status |= 1;
    u->anim_speed = 0.0f;
    u->sealed_ability = -1;
    u->poison_dose = 0;
    battle_b_8C2EC7AE = 0;
}

void battle_pick_targets(void)
{
    int i;
    s32 l80;
    int n;
    s32 l72;
    int r;
    int r2;
    s16 idx[8];
    s16 rest[8];
    BtlUnit *units;
    BtlUnit *list[7];

    units = g_battle_units;
    battle_b_8C2EBA60 = battle_b_8C2EBA62 = -1;
    for (i = 0, n = 0; i < battle_b_8C2EDB58; i++) {
        if (units->f_0A4[i] != -1) {
            if (!(g_battle_reserve_party[i].status & 1)) {
                list[n] = &g_battle_reserve_party[i];
                idx[n] = i;
                n++;
            }
        }
    }
    list[n] = 0;
    idx[n] = -1;
    if (list[0]) {
        if (list[1]) {
            r = battle_rand_percent(0, n);
            battle_b_8C2EBA60 = idx[r];
            for (i = n = 0; idx[i] != -1; i++) {
                if (idx[i] != battle_b_8C2EBA60) {
                    rest[n++] = idx[i];
                }
            }
            rest[n] = -1;
            r2 = battle_rand_percent(0, n);
            battle_b_8C2EBA62 = rest[r2];
            g_battle_reserve_party[battle_b_8C2EBA60].state = 17;
            g_battle_reserve_party[battle_b_8C2EBA62].state = 17;
        } else {
            battle_b_8C2EBA60 = idx[0];
            g_battle_reserve_party[battle_b_8C2EBA60].state = 17;
        }
    }
}
s16 battle_unit_targets_mask(BtlUnit *u, s16 a, s16 b)
{
    s16 mask;
    s16 res;

    mask = 0;
    res = 0;
    if (a >= 0) {
        if (u->f_0A0[a] != -1) {
            mask |= 1;
        }
    }
    if (b >= 0) {
        if (u->f_0A4[b] != -1) {
            mask |= 2;
        }
    }
    switch (mask) {
    case 0:
        res = -1;
        break;
    case 1:
        res = 1;
        break;
    case 2:
        res = 2;
        break;
    case 3:
        res = 0;
        break;
    }
    return res;
}
s16 battle_get_unit_pos(s16 slot, Vec3f *pos, s16 side)
{
    s16 res;

    if (side == 3) {
        switch (slot -= 4) {
        case 0:
            pos->x = battle_b_8C2EC6FC[0].x;
            pos->y = battle_b_8C2EC6FC[0].y;
            pos->z = battle_b_8C2EC6FC[0].z;
            res = 0;
            break;
        case 1:
            pos->x = battle_b_8C2EC6FC[1].x;
            pos->y = battle_b_8C2EC6FC[1].y;
            pos->z = battle_b_8C2EC6FC[1].z;
            res = 1;
            break;
        default:
            res = -1;
            break;
        }
    } else {
        switch (slot) {
        case 1:
            pos->x = battle_b_8C2EC6FC[2].x;
            pos->y = battle_b_8C2EC6FC[2].y;
            pos->z = battle_b_8C2EC6FC[2].z;
            res = 2;
            break;
        case 2:
            pos->x = battle_b_8C2EC6FC[3].x;
            pos->y = battle_b_8C2EC6FC[3].y;
            pos->z = battle_b_8C2EC6FC[3].z;
            res = 3;
            break;
        default:
            res = -1;
            break;
        }
    }
    return res;
}
void battle_spawn_hit_fx(s16 index)
{
    Task *fx;
    Task *t;

    fx = field_0466e8();
    t = battle_get_unit_task(index);
    fx->pos.x = t->pos.x;
    fx->pos.y = t->pos.y;
    fx->pos.z = t->pos.z + 5.0f;
}
s32 battle_build_target_list(BtlUnit *u, s16 kind, s16 side)
{
    s32 i;
    s32 n;
    s32 end;
    s32 r;
    s32 r2;
    s16 list[7];
    s16 start;
    s16 lim;

    if (side != 0 && side != 3) {
        return -1;
    }
    memset(list, -1, 14);
    switch (kind) {
    case 10:
        r = battle_rand_percent(0, 3);
        if (r > 0) {
            start = 3;
        } else {
            start = 0;
        }
        n = 0;
        for (i = start; i < start + 3; i++) {
            if (g_battle_units[i].f_0BA == 1 && !(g_battle_units[i].status & 1)) {
                list[n++] = i;
            }
        }
        if (list[1] == -1) {
            g_battle_targets[0] = list[0];
        } else {
            r = battle_rand_percent(0, n);
            g_battle_targets[0] = list[r];
        }
        g_battle_targets[1] = -1;
        break;
    case 11:
        r = battle_rand_percent(0, 6);
        r2 = battle_rand_percent(3, 5);
        u->action_param2 = r2;
        u->action_param0 = r;
        break;
    case 8:
        if (side == 0) {
            lim = battle_b_8C2EDB58;
            i = 0;
            n = 0;
            for (; i < lim; i++) {
                if (u->f_0A4[i] != -1 && !(g_battle_reserve_party[i].status & 1)) {
                    if (i != battle_b_8C2EBA60 && i != battle_b_8C2EBA62) {
                        list[n++] = i;
                    }
                }
            }
        } else if (side == 3) {
            lim = 6;
            i = 0;
            n = 0;
            for (; i < lim; i++) {
                if (u->f_0A4[i] != -1 && !(g_battle_reserve_enemy[i].status & 1)) {
                    if (i != battle_b_8C2EBA60 && i != battle_b_8C2EBA62) {
                        list[n++] = i;
                    }
                }
            }
        }
        list[n] = -1;
        if (list[0] != -1) {
            if (list[1] == -1) {
                u->action_param0 = list[0];
                u->f_094 = list[0];
            } else {
                r = battle_rand_percent(0, n);
                u->action_param0 = list[r];
                u->f_094 = list[r];
            }
        }
        break;
    case 3:
        i = party_get_member(g_battle_work, 20);
        r = battle_rand_percent(0, i);
        u->f_068 = g_battle_work[r].id;
        break;
    case 14:
        break;
    case 13:
        break;
    case 1:
        n = battle_rand_percent(0, 2);
        if (n > 0) {
            i = 3;
        } else {
            i = 0;
        }
        end = i + 3;
        n = 0;
        i = 0;
        for (; i < end; i++) {
            if (g_battle_units[i].f_0BA == 1) {
                list[n++] = i;
            }
        }
        if (list[1] == -1) {
            g_battle_targets[0] = list[0];
        } else {
            r = battle_rand_percent(0, n);
            g_battle_targets[0] = list[r];
        }
        g_battle_targets[1] = -1;
        break;
    }
    return 0;
}
s16 battle_effect_tex_cache(s16 effect)
{
    s32 i;
    s16 slot;

    for (i = 0; i < battle_b_8C2EBA88.n; i++) {
        if (effect == battle_b_8C2EBA88.effect[i]) {
            break;
        }
    }
    if (i == battle_b_8C2EBA88.n) {
        if (battle_b_8C2EBA88.cur >= battle_b_8C2EBA88.n) {
            battle_b_8C2EBA88.cur = 0;
        }
        tex_slot_free(battle_b_8C2EBA88.slot[battle_b_8C2EBA88.cur]);
        slot = battle_b_8C2EBA88.slot[battle_b_8C2EBA88.cur];
        battle_b_8C2EBA88.effect[battle_b_8C2EBA88.cur] = effect;
        battle_b_8C2EBA88.cur++;
    } else {
        slot = battle_b_8C2EBA88.slot[i];
    }
    return slot;
}
void battle_gauge_anim_update(Task *t)
{
    f32 *v;
    BtlGauge *g;
    s16 done;

    v = t->user_ptr;
    g = t->work;
    done = 0;
    if (!g->dir) {
        if (g->remain > 0.0f) {
            *v -= g->step;
        } else {
            done = 1;
        }
    } else {
        if (g->remain > 0.0f) {
            *v += g->step;
        } else {
            done = 1;
        }
    }
    g->remain -= g->step;
    if (*v < 0.0f) {
        *v = 0.0f;
    }
    if (*v < 1.0f && *v > 0.0f) {
        *v = 1.0f;
    }
    if (*v > g->max) {
        *v = g->max;
    }
    if (done) {
        task_kill(t);
    }
}
s32 battle_gauge_anim(void *gauge, s16 delta, s16 max, s16 dir, s16 width)
{
    Task *t;
    BtlGauge *g;

    t = task_create(4, 12, battle_gauge_anim_update, 0, 9, 0, 3, 0);
    if (t == 0) {
        return 0;
    }
    t->user_ptr = gauge;
    g = t->work;
    g->remain = battle_03a340(delta, max, width);
    g->step = g->remain / 30.0f;
    g->dir = dir;
    g->max = width;
    return (s32)t;
}
s16 battle_msg_slot_alloc(void)
{
    s16 slot;

    if (battle_b_8C2EB9B0.cur >= 5) {
        battle_b_8C2EB9B0.cur = 0;
    }
    if (battle_b_8C2EB9B0.cur < 0) {
        battle_b_8C2EB9B0.cur = 0;
    }
    battle_b_8C2EB9B0.used[battle_b_8C2EB9B0.cur] = 1;
    slot = battle_b_8C2EB9B0.cur;
    battle_b_8C2EB9B0.cur++;
    return slot;
}
s32 battle_msg_slot_any(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (battle_b_8C2EB9B0.used[i]) {
            return 1;
        }
    }
    return 0;
}
void battle_gauge_step(BtlUnit *u, BtlAluaState *st)
{
    s16 a;
    s16 b;
    s16 sum;

    a = 0;
    b = 0;
    sum = 0;
    if (!st->f5) {
        st->f0 += st->f4;
        if (st->f0 > st->f2) {
            st->f0 = st->f2;
            st->f5 ^= 1;
        }
    } else {
        st->f0 -= st->f4;
        if (st->f0 < 0) {
            st->f0 = 0;
            st->f5 ^= 1;
        }
    }
    if (u->status & 1) {
        return;
    }
    switch (u->index) {
    case 0:
        if (g_battle_units[1].f_0BA == 1 && !(g_battle_units[1].status & 1)) {
            a = 43;
            b = g_battle_units[1].def / 255.0f * 57.0f;
            sum += (a + b) / 2 * 120 / 100;
        }
        if (g_battle_units[2].f_0BA == 1 && !(g_battle_units[2].status & 1)) {
            a = 43;
            b = g_battle_units[2].def / 255.0f * 57.0f;
            sum += (a + b) / 2 * 120 / 100;
        }
        break;
    case 3:
        if (g_battle_units[4].f_0BA == 1 && !(g_battle_units[4].status & 1)) {
            a = 43;
            b = g_battle_units[4].def / 255.0f * 57.0f;
            sum += (a + b) / 2 * 120 / 100;
        }
        if (g_battle_units[5].f_0BA == 1 && !(g_battle_units[5].status & 1)) {
            a = 43;
            b = g_battle_units[5].def / 255.0f * 57.0f;
            sum += (a + b) / 2 * 120 / 100;
        }
        break;
    }
    if (u->no_guard) {
        sum = 0;
    }
    if (sum > 120) {
        sum = 120;
    }
    if (sum < 0) {
        sum = 0;
    }
    a = abs((s16)u->f_0FC - sum);
    b = u->f_10A;
    if (b > sum) {
        battle_gauge_anim(&u->f_0FC, a, 120, 0, 120);
    } else if (b < sum) {
        battle_gauge_anim(&u->f_0FC, a, 120, 1, 120);
    }
    u->f_10A = sum;
}
s32 battle_check_morale(BtlUnit *u)
{
    s32 i;
    s32 n;
    s32 start;
    s32 chance;
    s32 roll;
    s16 rank[4];
    s16 ids[4];

    if (!u->morale_mark && !(u->status & 2)) {
        if (u->index <= 2) {
            start = 4;
        } else {
            start = 1;
        }
        memset(rank, 0, 8);
        memset(ids, -1, 8);
        for (i = start, n = 0; i < start + 2; i++) {
            if (g_battle_units[i].element == 15 && !(g_battle_units[i].status & 1) && g_battle_units[i].f_0BA == 1) {
                ids[n] = i;
                rank[n++] = g_battle_units[i].rank;
            }
        }
        if (rank[0] == 0 && rank[1] == 0) {
            u->morale_mark = 1;
            return 0;
        }
        memset(battle_b_8C2EBC5A, 0, 50);
        if (rank[0] > rank[1]) {
            chance = rank[0] * 100 / 195;
            strcpy(battle_b_8C2EBC5A, g_battle_units[ids[0]].name);
        } else {
            chance = rank[1] * 100 / 195;
            strcpy(battle_b_8C2EBC5A, g_battle_units[ids[1]].name);
        }
        strcat(battle_b_8C2EBC5A, D_8C08A55D);
        roll = battle_rand_percent(0, 100);
        if (roll < chance) {
            u->morale_mark = 10000;
            battle_03c3f4(2);
            return 1;
        } else {
            memset(battle_b_8C2EBC5A, 0, 50);
            u->morale_mark = 1;
        }
    }
    return 0;
}
s32 battle_status_message(BtlUnit *u)
{
    s32 ret;

    ret = 0;
    switch (u->morale_mark) {
    case 10000:
        u->morale_mark = 20000;
        battle_b_8C2EBCDC = text_center_x(battle_b_8C2EBC5A, 0, 640, 24);
        battle_b_8C2EBCDE = 640;
        B_8C2EBCE0 = battle_b_8C2EBCDC * 2 - battle_b_8C2EBCDC - 640;
        ret = 1;
        break;
    case 20000:
        if (battle_b_8C2EBCDC < battle_b_8C2EBCDE) {
            battle_b_8C2EBCDE -= 48;
        }
        if (battle_b_8C2EBCDC >= battle_b_8C2EBCDE) {
            u->morale_mark = 21000;
            battle_b_8C2EBCDE = battle_b_8C2EBCDC;
        }
        print_text_ex(battle_b_8C2EBC5A, battle_b_8C2EBCDE, 312, -2, 1, -1);
        u->phase = 2;
        ret = 1;
        break;
    case 21000:
        print_text_ex(battle_b_8C2EBC5A, battle_b_8C2EBCDC, 312, -2, 1, -1);
        if (g_pad_work.cur->pressed & PAD_A) {
            u->morale_mark = 22000;
        }
        ret = 1;
        break;
    case 22000:
        if (B_8C2EBCE0 < battle_b_8C2EBCDE) {
            battle_b_8C2EBCDE -= 96;
        }
        if (B_8C2EBCE0 >= battle_b_8C2EBCDE) {
            u->morale_mark = 23000;
            battle_b_8C2EBCDE = B_8C2EBCE0;
        }
        print_text_ex(battle_b_8C2EBC5A, battle_b_8C2EBCDE, 312, -2, 1, -1);
        u->phase = 2;
        ret = 1;
        break;
    case 23000:
        u->morale_mark = 0;
        u->state = 27;
        u->phase = 3;
        u->action_timer = 0.0f;
        u->action_step = 0.0f;
        ret = 1;
        break;
    default:
        break;
    }
    if (ret == 1) {
        battle_033630();
    }
    return ret;
}
void battle_model_set_pos(BtlModel *obj, BtlUnit *u)
{
    model_set_pos(obj, u->tint[0], u->tint[1], u->tint[2]);
}
void battle_model_follow_unit(Task *t, BtlUnit *u)
{
    if (u->state != 5 && u->state != 14) {
        ((BtlModel *)t->obj)->scale.x = u->tint[0];
        ((BtlModel *)t->obj)->scale.y = u->tint[1];
        ((BtlModel *)t->obj)->scale.z = u->tint[2];
    }
}
void battle_unit_fx_init(Task *t, BtlUnit *u)
{
    switch (u->element) {
    case 12:
        t->scale.x = 1.0f;
        t->scale.y = 1.0f;
        t->scale.z = 1.0f;
        break;
    case 13:
        t->scale.x = 1.0f;
        t->scale.y = 1.0f;
        t->scale.z = 1.0f;
        break;
    case 14:
        t->scale.x = 1.0f;
        t->scale.y = 1.0f;
        t->scale.z = 1.0f;
        break;
    case 15:
        t->scale.x = 1.0f;
        t->scale.y = 1.0f;
        t->scale.z = 1.0f;
        break;
    }
}
void battle_unit_fx_update(Task *t, BtlUnit *u)
{
    switch (u->element) {
    case 12:
        if (t->scale.x < 1.0f) {
            t->scale.x += 0.04f;
        }
        if (t->scale.x > 1.0f) {
            t->scale.x -= 0.04f;
        }
        if (t->scale.y < 1.0f) {
            t->scale.y += 0.04f;
        }
        if (t->scale.y > 1.0f) {
            t->scale.y -= 0.04f;
        }
        if (t->scale.z < 1.0f) {
            t->scale.z += 0.04f;
        }
        if (t->scale.z > 1.0f) {
            t->scale.z -= 0.04f;
        }
        break;
    case 13:
        if (t->scale.x < 1.0f) {
            t->scale.x += 0.04f;
        }
        if (t->scale.x > 1.0f) {
            t->scale.x -= 0.04f;
        }
        if (t->scale.y < 1.0f) {
            t->scale.y += 0.04f;
        }
        if (t->scale.y > 1.0f) {
            t->scale.y -= 0.04f;
        }
        if (t->scale.z < 1.0f) {
            t->scale.z += 0.04f;
        }
        if (t->scale.z > 1.0f) {
            t->scale.z -= 0.04f;
        }
        break;
    case 14:
        if (t->scale.x < 1.0f) {
            t->scale.x += 0.04f;
        }
        if (t->scale.x > 1.0f) {
            t->scale.x -= 0.04f;
        }
        if (t->scale.y < 1.0f) {
            t->scale.y += 0.04f;
        }
        if (t->scale.y > 1.0f) {
            t->scale.y -= 0.04f;
        }
        if (t->scale.z < 1.0f) {
            t->scale.z += 0.04f;
        }
        if (t->scale.z > 1.0f) {
            t->scale.z -= 0.04f;
        }
        break;
    case 15:
        if (t->scale.x < 1.0f) {
            t->scale.x += 0.04f;
        }
        if (t->scale.x > 1.0f) {
            t->scale.x -= 0.04f;
        }
        if (t->scale.y < 1.0f) {
            t->scale.y += 0.04f;
        }
        if (t->scale.y > 1.0f) {
            t->scale.y -= 0.04f;
        }
        if (t->scale.z < 1.0f) {
            t->scale.z += 0.04f;
        }
        if (t->scale.z > 1.0f) {
            t->scale.z -= 0.04f;
        }
        break;
    }
}
