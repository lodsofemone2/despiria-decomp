/* battle_mind_create.c -- translation unit battle_mind_create (battle), 0x8C0194DC-0x8C02C1D4, 61 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

#include "types.h"
#include "globals.h"

/* model object (task->obj) */
typedef struct BtlModel {
    u8    unk_00[0x40];
    Vec3f scale;                 /* 0x40 */
    f32   alpha;                 /* 0x4C */
    u8    unk_50[0xC];
    s32   visible;               /* 0x5C */
} BtlModel;

/* per-slot HUD icon positions (12 bytes), battle_d_8C08A5AC[] */
typedef struct BtlIconPos {
    s16   x, y;
    s16   f4, f6;
    s16   z;
    s16   fa;
} BtlIconPos;

extern BtlIconPos battle_d_8C08A5AC[];

Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);
void battle_mind_update(Task *task);
void battle_icons_setup(BattleUnit *u);
void battle_icons_hide(BattleUnit *u);
s32 battle_03c370(s32 element);
void battle_03c2ec(s32 m, BattleUnit *u);
void battle_03c292(s32 m, BattleUnit *u);
void model_set_transform(BtlModel *obj, Vec3f a, Vec3f b, Vec3f c);

/* NEAR (as file head): entry register choice only; matches after any predecessor
 * in the same file (proposals: the file starts at battle_lights_setup/battle_vars_reset). */
Task *battle_mind_create(BattleUnit *u, s32 layer, s32 hidden, Vec3f pos)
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
void battle_mind_update(Task *p0) { } /* STUB 0x8C019710 13672 bytes */
s32 battle_alua_create(s32 p0, s32 p1, s32 p2, s32 p3) { return 0; } /* STUB 0x8C01CC78 296 bytes */
void battle_alua_update(Task * p0) { } /* STUB 0x8C01CDA0 8408 bytes */
void battle_alua_draw_status(s32 p0, s32 p1, s32 p2, s8 p3, s16 * p4, s32 * p5, s32 p6) { } /* STUB 0x8C01EE78 2236 bytes */
void battle_set_anim_speed(s32 p0, s32 p1) { } /* STUB 0x8C01F734 44 bytes */
void battle_sprite_set_anim(s32 p0, s32 p1, s32 p2) { } /* STUB 0x8C01F760 84 bytes */
void battle_sprite_anim_step(s32 p0, s32 p1) { } /* STUB 0x8C01F7B4 148 bytes */
void battle_enemy_update(Task * p0) { } /* STUB 0x8C01F848 10032 bytes */
void nop_21f78(void) { } /* STUB 0x8C021F78 10 bytes */
void battle_021f82(void) { } /* STUB 0x8C021F82 754 bytes */
s32 battle_enemy_create(s32 p0) { return 0; } /* STUB 0x8C022274 724 bytes */
void battle_enemy_model_update(Task * p0) { } /* STUB 0x8C022548 8628 bytes */
s32 battle_enemy_model_create(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5) { return 0; } /* STUB 0x8C0246FC 516 bytes */
void battle_effect_update(Task * p0) { } /* STUB 0x8C024900 460 bytes */
s32 battle_effect_load(s32 p0, s8 p1, s32 p2) { return 0; } /* STUB 0x8C024ACC 160 bytes */
void battle_024b6c(void) { } /* STUB 0x8C024B6C 1138 bytes */
s32 nop_24fde(void) { return 0; } /* STUB 0x8C024FDE 34 bytes */
void battle_slots_reset(s32 p0) { } /* STUB 0x8C025000 60 bytes */
s32 battle_slot_next(s32 p0) { return 0; } /* STUB 0x8C02503C 74 bytes */
s32 battle_slot_is_set(s32 p0, s8 p1) { return 0; } /* STUB 0x8C025086 60 bytes */
void battle_slot_set(s32 p0, s8 p1) { } /* STUB 0x8C0250C2 40 bytes */
void battle_slot_clear(s32 p0, s8 p1) { } /* STUB 0x8C0250EA 40 bytes */
s32 battle_effect_spawn(s16 p0, s32 p1, s8 p2, s16 p3, s32 p4, s32 p5, s32 p6, s16 p7, s32 p8, s32 p9, s16 p10, s16 p11) { return 0; } /* STUB 0x8C025112 1132 bytes */
void battle_damage_popup_update(Task * p0) { } /* STUB 0x8C02557E 3946 bytes */
s32 battle_damage_popup(s32 p0, s32 p1, s8 p2, s8 p3, s8 p4, s32 p5, s32 p6, s32 p7, s8 p8, s16 p9, s16 p10, s16 p11, s16 p12, s16 p13) { return 0; } /* STUB 0x8C0264E8 318 bytes */
s32 battle_get_unit_task(s32 p0) { return 0; } /* STUB 0x8C026626 124 bytes */
s32 battle_unit_index(s32 p0) { return 0; } /* STUB 0x8C0266A2 112 bytes */
void battle_icons_fade_in(s32 p0) { } /* STUB 0x8C026712 114 bytes */
void battle_icons_fade_out(s32 p0) { } /* STUB 0x8C026784 112 bytes */
void battle_icons_hide(BattleUnit *p0) { } /* STUB 0x8C0267F4 50 bytes */
void battle_icons_show(s32 p0) { } /* STUB 0x8C026826 50 bytes */
void battle_icons_setup(BattleUnit *p0) { } /* STUB 0x8C026858 236 bytes */
void func_8c026944(void) { } /* STUB 0x8C026944 268 bytes */
void battle_draw_icon_row(s32 p0, s32 p1, s32 p2, s16 p3, s16 p4, s16 p5) { } /* STUB 0x8C026A50 364 bytes */
s32 battle_draw_status_icons(s32 p0, u32 p1, s16 p2, s16 p3, s16 p4) { return 0; } /* STUB 0x8C026BBC 464 bytes */
s32 battle_status_panel_create(s16 p0, s32 p1, s16 p2, s16 p3, s32 p4, s32 p5, s32 p6, s16 p7, s16 p8, s16 p9, s16 p10, s16 p11, s16 p12) { return 0; } /* STUB 0x8C026D8C 336 bytes */
void battle_status_panel_update(Task * p0) { } /* STUB 0x8C026EDC 3352 bytes */
void battle_status_tick_a(s32 p0) { } /* STUB 0x8C027BF4 144 bytes */
void battle_status_tick_b(s32 p0) { } /* STUB 0x8C027C84 160 bytes */
void battle_status_tick_c(s32 p0) { } /* STUB 0x8C027D24 190 bytes */
void battle_status_update(s32 p0, s32 * p1, s16 p2) { } /* STUB 0x8C027DE2 1040 bytes */
void battle_execute_action(s32 p0, s32 p1, s16 p2) { } /* STUB 0x8C0281F2 10740 bytes */
void battle_unit_set_dead(s32 p0) { } /* STUB 0x8C02ABE6 86 bytes */
void battle_pick_targets(void) { } /* STUB 0x8C02AC3C 512 bytes */
s32 battle_unit_targets_mask(s32 p0, s16 p1, s16 p2) { return 0; } /* STUB 0x8C02AE3C 160 bytes */
s32 battle_get_unit_pos(s16 p0, s32 * p1, s16 p2) { return 0; } /* STUB 0x8C02AEDC 252 bytes */
void battle_spawn_hit_fx(s16 p0) { } /* STUB 0x8C02AFD8 92 bytes */
s32 battle_build_target_list(s32 p0, s16 p1, s16 p2) { return 0; } /* STUB 0x8C02B034 988 bytes */
s32 battle_effect_tex_cache(s16 p0) { return 0; } /* STUB 0x8C02B410 192 bytes */
void battle_gauge_anim_update(Task * p0) { } /* STUB 0x8C02B4D0 216 bytes */
s32 battle_gauge_anim(s32 p0, s16 p1, s16 p2, s16 p3, s16 p4) { return 0; } /* STUB 0x8C02B5A8 184 bytes */
s32 battle_msg_slot_alloc(void) { return 0; } /* STUB 0x8C02B660 76 bytes */
s32 battle_msg_slot_any(void) { return 0; } /* STUB 0x8C02B6AC 72 bytes */
void battle_gauge_step(s32 p0, s16 * p1) { } /* STUB 0x8C02B6F4 744 bytes */
s32 battle_check_morale(s32 p0) { return 0; } /* STUB 0x8C02B9DC 498 bytes */
s32 battle_status_message(s32 p0) { return 0; } /* STUB 0x8C02BBCE 502 bytes */
void battle_model_set_pos(s32 p0, s32 p1, s32 p2) { } /* STUB 0x8C02BDC4 52 bytes */
void battle_model_follow_unit(s32 p0, s32 p1) { } /* STUB 0x8C02BDF8 82 bytes */
void battle_unit_fx_init(s32 p0, s32 p1) { } /* STUB 0x8C02BE4A 152 bytes */
void battle_unit_fx_update(s32 p0, s32 p1) { } /* STUB 0x8C02BEE2 754 bytes */
