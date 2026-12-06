/* battle_work_alloc.c -- translation unit battle_work_alloc (battle), 0x8C02C1D4-0x8C02DBD0, 18 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */
/* link: all */

#include "types.h"
#include "task.h"
#include "pad.h"
#include "gamedata.h"

#include "battle.h"


/* from src/battle/battle_unit_model_slot.c */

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

/* stat block (gene_calc_stat_bonuses / stat7_clamp) */
typedef struct GdStats {
    s16   atk, def, spd, hp, mp, f0a, f0c;
} GdStats;

void *memcpy(void *, const void *, unsigned int);
void *memset(void *, int, unsigned int);
int rand(void);

void battle_st_init(Task *task);
void battle_destroy(Task *task);
void movie_set_loop(int a, int b);
void tex_slot_free(int slot);
void gfx_frame_setup(void);
void tex_slot_upload(int slot, int w, int h);
void sprite_anim_bind(void *a, void *b, int slot);
void battle_reactions_reset(void);
void battle_menu_vars_init(void);
void battle_target_cursor_reset(void);
void battle_vars_reset(void);
void battle_units_reset(void);
void battle_st_setup(Task *task);
void overlay_show(int n);
void bgm_stop(int a);
void task_kill(Task *task);
void model_slots_free_all(void);
void tex_slots_free_dynamic(void);
int movie_is_active(int a);
void movie_set_video_sw(int a, int b);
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
void battle_load_mirror_enemies(BattleUnit *src);
unsigned int strlen(const char *);
int battle_int_to_ascii(int n, char *buf);
s16 battle_ascii_to_sjis_digit(char c);
int sprintf(char *, const char *, ...);
char *strcat(char *, const char *);
void srand(unsigned int seed);
int timer_count(void);
int battle_ai_id_to_index(short kind);
int battle_calc_leader_guard(s16 who, s16 side, s16 v);
float battle_roll_crit_mult(s16 pct);
s16 battle_fuzz_amount(s16 v);
s16 battle_elem_dmg_mult(s16 a, s16 b);
extern s8 D_8C08A88C[4][4];                    /* element multiplier x10 */
extern s8 D_8C08A89C[4][4];                    /* element hit rate % */
s16 battle_rand_alive_unit(void);
void battle_build_item_targets(s16 kind, s16 target);
void battle_build_abil_targets(s16 kind, s16 side, s16 abil);
extern s16 B_8C2EC83E;
extern s16 battle_d_8C08AC08[][3];             /* target rows */
u8 battle_action_target_grp(s16 who, s16 id);
int battle_try_mind_cover(int side);
extern BattleUnit *battle_b_8C2EC790[];      /* target units, 0-ended */
void battle_seal_random_ability(BattleUnit *u);
s16 battle_effect_hit_delay(s16 id);
s16 battle_calc_item_heal(s16 v);
s16 battle_calc_item_dmg(BattleUnit *t, s16 v, s16 item);
/* ability definition record (g_abidata, 88 bytes) */
typedef struct AbilDef {
    u8    unk_00[20];
    s16   category;              /* 0x14: 0 damage, 1 heal, 2 status */
    s16   kind;                  /* 0x16: effect */
    u8    unk_18[34];
    s16   f_3A;                  /* 0x3A: action kind for battle_build_item_targets/035a28 */
    s16   f_3C;                  /* 0x3C: hit delay class / se (battle_effect_hit_delay) */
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
int battle_elem_to_tint_cls(int elem);
void battle_mind_set_tint_cls(int cls, BattleUnit *u);
void battle_enemy_set_tint_cls(int cls, BattleUnit *u);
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
    s16   ailment;               /* 0x16: status code (battle_ailment_to_status) */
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
Task *battle_swirl_create(f32 *blend);
int enemy_get_bgm_track(int a);
void bgm_play_reload(int a, int b);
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
void battle_draw_menu_rules(s16 a, s16 b);
void battle_print_centered(char *s, s16 x, s16 y, s16 w, s16 h);
void battle_status_effects_update(BattleUnit *u);
int battle_turn_alua(void);
int battle_turn_mind(int who);
void battle_turn_enemy(int who);
void battle_confused_msg(char *name);
void text_measure(char *s, int *len, int *width);
int msgwin_create(MsgWinDef *def);
int menu_cursor_move(int *p, int a, int b, int c);
void njPrint(unsigned int loc, const char *fmt, ...);
void battle_set_anim_speed(int a, int b);
u32 battle_status_kind_bit(int kind);
float crt_075164(float a);
void battle_swirl_update(Task *task);
void battle_swirl_intro(Task *task);
void battle_swirl_outro(Task *task);
s16 battle_cursor_step_alive(s8 dir, s16 cur, s16 side, s16 mode);
s16 battle_cursor_step_present(s8 dir, s16 cur, s16 side, s16 mode);
BattleUnit *battle_slot_unit_ptr(int cur);
s16 battle_cursor_step_dead(s8 dir, s16 cur, s16 side, s16 mode);
int mind_get_rank(int id);
void gene_calc_stat_bonuses(GdStats *b, s16 *eq);
void stat7_clamp(GdStats *b);
float battle_calc_gauge_px(s16 a, s16 b, s16 c);
s16 battle_cursor_slot_unit(s16 cur);
s16 text_center_x(char *s, s16 x, s16 w, s16 h);
void print_text(char *s, int x, int y, int a);
void battle_draw_target_elem(s16 x, s16 y, s16 who);
void battle_draw_sprite_imm(int anim, int frame, float x, float y, float z, float sx, float sy, float rot, float a);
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
typedef struct BattleReq {
    s32 id;
} BattleReq;
extern BattleReq battle_b_8C2EB9E0;               /* battle id (struct member: see battle_02e3b4.c) */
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
    movie_set_loop(0, 1);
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
    battle_reactions_reset();
    battle_menu_vars_init();
    battle_target_cursor_reset();
    battle_vars_reset();
    battle_units_reset();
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
    if (movie_is_active(0) == 1) {
        movie_set_loop(0, 0);
        movie_set_video_sw(0, 1);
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
    w->task_08 = battle_swirl_create(&w->fade);
    bgm_stop(0);
    bgm_stop(1);
    bgm_play_reload(enemy_get_bgm_track(battle_b_8C2EB9E0.id), 2);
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
        B_8C2EC730 = tex_slot_load_afs(3, battle_b_8C2EB9E0.id, 36);
        if (battle_b_8C2EB9E0.id == 42) {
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
    if (battle_b_8C2EC74C[battle_b_8C2EC664].who != 6) {
        if (battle_b_8C2EC664 >= 0 && battle_b_8C2EC664 < 6) {
            battle_b_8C2EC748 = &g_battle_units[battle_b_8C2EC74C[battle_b_8C2EC664].who];
            if (battle_b_8C2EC748->phase == 2 && battle_b_8C2EC748->state != 19) {
                if (battle_b_8C2EC748->state != 14) {
                    battle_swap_failed_msg(battle_b_8C2EC748);
                }
                battle_draw_bar(battle_d_8C08AD4C[0].x, battle_d_8C08AD4C[0].y, battle_d_8C08AD4C[0].w, battle_d_8C08AD4C[0].h,
                                battle_d_8C08AD4C[0].e, 0x80000000, 0x80000000, 0x08000000, 0x08000000);
                battle_draw_menu_rules(4, 0);
                battle_print_centered(battle_b_8C2EC748->name, battle_d_8C08AD4C[0].x, battle_d_8C08AD4C[0].y + 12,
                              battle_d_8C08AD4C[0].w, 24);
                battle_print_centered(B_8C2EC7B2, battle_d_8C08AD4C[0].x, battle_d_8C08AD4C[0].y + 36, battle_d_8C08AD4C[0].w, 24);
            } else {
                battle_b_8C2EC76C = 0.0f;
                if (!battle_b_8C2EDB5B && !B_8C2EDB5A && !battle_b_8C2EC7B0) {
                    battle_status_effects_update(battle_b_8C2EC748);
                }
            }
        }
    }
    if (battle_b_8C2EC664 >= 0 && battle_b_8C2EC664 < 7) {
        switch (battle_b_8C2EC74C[battle_b_8C2EC664].who) {
        case 0:
            if (battle_turn_alua() == 1) {
                battle_b_8C2EC748->f_000 = 0;
            }
            if (battle_b_8C2EC748->phase == 0) {
                battle_b_8C2EC748->f_000 = 1;
                battle_b_8C2EC748->phase = 1;
            }
            break;
        case 1:
            if (battle_turn_mind(1) == 1) {
                battle_b_8C2EC748->f_000 = 0;
            }
            if (battle_b_8C2EC748->phase == 0) {
                battle_b_8C2EC748->f_000 = 1;
                battle_b_8C2EC748->phase = 1;
            }
            break;
        case 2:
            if (battle_turn_mind(2) == 1) {
                battle_b_8C2EC748->f_000 = 0;
            }
            if (battle_b_8C2EC748->phase == 0) {
                battle_b_8C2EC748->f_000 = 1;
                battle_b_8C2EC748->phase = 1;
            }
            break;
        case 3:
            battle_turn_enemy(3);
            break;
        case 4:
            battle_turn_enemy(4);
            break;
        case 5:
            battle_turn_enemy(5);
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
void battle_units_reset(void)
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
    if (!u->f_085[1]) {
        battle_b_8C2EC76C += 0.02f;
    } else {
        battle_b_8C2EC76C += 0.005f;
    }
    if (u->status & 2) {
        if (!u->f_085[1]) {
            battle_confused_msg(u->name);
        } else if (u->state == 11) {
            battle_print_centered(D_8C078E08, 0, 312, 640, 24);
        } else {
            battle_confused_msg(u->name);
        }
    }
}
void battle_msgwin_create(char *text)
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
u32 battle_status_kind_bit(int kind)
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
void battle_debug_status_menu(void)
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
        menu_cursor_move(&D_8C08A814, 3, 0, n - 1);
        item = &D_8C08A7B0[D_8C08A814];
        menu_cursor_move(&item->value, 4, item->min, item->max);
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
                g_battle_units[0].status = battle_status_kind_bit(item->value);
                break;
            case 1:
                g_battle_units[1].status = battle_status_kind_bit(item->value);
                break;
            case 2:
                g_battle_units[2].status = battle_status_kind_bit(item->value);
                break;
            case 3:
                g_battle_units[3].status = battle_status_kind_bit(item->value);
                break;
            case 4:
                g_battle_units[4].status = battle_status_kind_bit(item->value);
                break;
            case 5:
                g_battle_units[5].status = battle_status_kind_bit(item->value);
                break;
            }
        }
    }
}
