/* battle_03c480.c -- translation unit battle_03c480 (battle), 0x8C03C480-0x8C045F20, 57 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

#include "types.h"
#include "globals.h"
#include "pad.h"

/* battle position table (12-byte rows), D_8C08ADDC */
typedef struct BtlPos {
    s16 x, y;
    s16 f_04, f_06;
    s16 z;
    s16 f_0A;
} BtlPos;

extern BtlPos D_8C08ADDC[];
extern BattleUnit B_8C2EC1A8[];          /* g_battle_units[3]: first enemy */

extern s16 battle_b_8C2EC7AE;
extern s16 B_8C2EC7AC;
extern s16 battle_b_8C2EB9B0[];
extern s16 battle_b_8C2EBA50;
extern s8 battle_b_8C2EBA5C[];
extern s16 battle_b_8C2EC664;
extern s16 battle_b_8C2EDB72;
extern s16 battle_b_8C2EDB84;
extern s8 battle_b_8C2EDB8B;

void battle_status_tick_c(BattleUnit *u);
void battle_status_update(BattleUnit *u, s32 mode);
void battle_033630(void);
void battle_03c452(void);
s32 anim_frame_count(s32 anim, s32 n);
s32 sprite_create_scaled(s32 id, s32 frame, f32 x, f32 y, f32 z, f32 sx, f32 sy);

extern s8 battle_b_8C2EDB9C;
extern s8 battle_b_8C2EDB9D;
extern s8 battle_b_8C2EDBA0;

/* 8-byte box: x, y, w, h */
typedef struct BtlBox {
    s16 x, y, w, h;
} BtlBox;
extern BtlBox battle_d_8C08AD64[];

int se_play(int id);
void print_text(char *text, int x, int y, int flags);
s32 battle_02e41c(s32 a, s32 b);
s32 battle_menu_mind_or_space(void);
extern s8 B_8C2EDBA1;
extern s8 B_8C2EDBA2;
extern s32 battle_b_8C2EDBA4;
extern s32 B_8C2EDBA8;
extern char D_8C08AEC8[];      /* SJIS "Choose a Mind or Space" */
s32 battle_03ce58(void);
s32 battle_menu_prompt_mind_space(void);
s32 battle_menu_prompt_mind(void);
s32 battle_03e066(void);
s32 battle_045b1e(void);
s32 battle_045bd6(void);
s32 battle_044058(BattleUnit *units, s32 slot);
void battle_044614(s32 x, s32 y, s32 w, s32 h, s32 sel);

s32 battle_03ca76(void);
void battle_043e40(s32 n);
s32 battle_faint_check(BattleUnit *u);
void battle_045928(BattleUnit *u);
void battle_0453d8(BattleUnit *u);

/* NEAR 260: register choice in the two 12-flag && chains (forms tried: scalars, struct members,
 * !x, nested ifs, || return, volatile; arrays for 8C2EB9B0/8C2EBA5C come closest) shifts the
 * rest by 4 bytes, which turns the loop's first bt into bt/bra (range). Prefix with the real
 * predecessor battle_03c452: worse (299), so the TU head stands. */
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
        if (g_battle_units[i].state == 4 || g_battle_units[i].f_0BA == 1) {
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
        if (battle_b_8C2EC7AE == 0 && battle_b_8C2EB9B0[0] == 0 && battle_b_8C2EB9B0[1] == 0
            && battle_b_8C2EB9B0[2] == 0 && battle_b_8C2EB9B0[3] == 0 && battle_b_8C2EB9B0[4] == 0
            && battle_b_8C2EBA50 != 0 && battle_b_8C2EB9B0[7] == 0 && battle_b_8C2EB9B0[8] == 0
            && battle_b_8C2EBA5C[0] == 0 && battle_b_8C2EBA5C[1] == 0 && battle_b_8C2EBA5C[2] == 0) {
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
        if (battle_b_8C2EC7AE == 0 && battle_b_8C2EB9B0[0] == 0 && battle_b_8C2EB9B0[1] == 0
            && battle_b_8C2EB9B0[2] == 0 && battle_b_8C2EB9B0[3] == 0 && battle_b_8C2EB9B0[4] == 0
            && battle_b_8C2EBA50 != 0 && battle_b_8C2EB9B0[7] == 0 && battle_b_8C2EB9B0[8] == 0
            && battle_b_8C2EBA5C[0] == 0 && battle_b_8C2EBA5C[1] == 0 && battle_b_8C2EBA5C[2] == 0) {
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
/* NEAR: r1/r2 swapped in the two `u->f_18E -= 1` and in the last call's 5th argument; the
 * rest of the count is bsr-for-jsr from the stubs between here and the callees. */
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
    if (battle_b_8C2EDB9C) {
    } else {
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
    if (battle_b_8C2EDB72 != 0) return 0;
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
s32 battle_menu_mind_or_space(void) { return 0; } /* STUB 0x8C03CFB4 3164 bytes */
void battle_03dc10(void) { } /* STUB 0x8C03DC10 1110 bytes */
s32 battle_03e066(void) { return 0; } /* STUB 0x8C03E066 362 bytes */
s32 battle_menu_recover(s32 p0) { return 0; } /* STUB 0x8C03E1D0 3044 bytes */
s32 battle_menu_prompt_mind(void) { return 0; } /* STUB 0x8C03EDB4 224 bytes */
s32 battle_menu_select_mind(void) { return 0; } /* STUB 0x8C03EE94 2300 bytes */
void battle_03f790(void) { } /* STUB 0x8C03F790 184 bytes */
void battle_03f848(void) { } /* STUB 0x8C03F848 884 bytes */
void battle_03fbbc(void) { } /* STUB 0x8C03FBBC 1818 bytes */
void battle_0402d6(void) { } /* STUB 0x8C0402D6 486 bytes */
s32 battle_menu_abilities(s32 p0, s8 p1) { return 0; } /* STUB 0x8C0404BC 4328 bytes */
s32 battle_menu_item_target(s32 p0, s8 p1, s8 p2, s8 p3) { return 0; } /* STUB 0x8C0415A4 1038 bytes */
void battle_0419b2(void) { } /* STUB 0x8C0419B2 786 bytes */
void battle_st_escape(Task * p0) { } /* STUB 0x8C041CC4 840 bytes */
void battle_st_victory(Task * p0) { } /* STUB 0x8C04200C 1364 bytes */
void battle_st_rewards(Task * p0) { } /* STUB 0x8C042560 644 bytes */
void battle_st_rewards_show(Task * p0) { } /* STUB 0x8C0427E4 1104 bytes */
void battle_st_rewards_items(Task * p0) { } /* STUB 0x8C042C34 1192 bytes */
void battle_st_exp_wait(Task * p0) { } /* STUB 0x8C0430DC 32 bytes */
void battle_st_exp(Task * p0) { } /* STUB 0x8C0430FC 64 bytes */
void battle_st_end(Task * p0) { } /* STUB 0x8C04313C 72 bytes */
void battle_st_gameover(Task * p0) { } /* STUB 0x8C043184 908 bytes */
void battle_gameover_fadeout(Task * p0) { } /* STUB 0x8C043510 140 bytes */
void battle_gameover_draw(Task * p0) { } /* STUB 0x8C04359C 332 bytes */
void battle_0436e8(void) { } /* STUB 0x8C0436E8 216 bytes */
void battle_0437c0(void) { } /* STUB 0x8C0437C0 240 bytes */
void battle_0438b0(void) { } /* STUB 0x8C0438B0 176 bytes */
void battle_043960(void) { } /* STUB 0x8C043960 1248 bytes */
void battle_043e40(s32 n) { } /* STUB 0x8C043E40 88 bytes */
void battle_043e98(void) { } /* STUB 0x8C043E98 448 bytes */
s32 battle_044058(BattleUnit *p0, s32 p1) { return 0; } /* STUB 0x8C044058 80 bytes */
void battle_0440a8(void) { } /* STUB 0x8C0440A8 144 bytes */
void battle_044138(void) { } /* STUB 0x8C044138 416 bytes */
void battle_0442d8(void) { } /* STUB 0x8C0442D8 300 bytes */
void battle_044404(void) { } /* STUB 0x8C044404 348 bytes */
void battle_044560(void) { } /* STUB 0x8C044560 180 bytes */
void battle_044614(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4) { } /* STUB 0x8C044614 1144 bytes */
void battle_044a8c(void) { } /* STUB 0x8C044A8C 640 bytes */
void battle_044d0c(void) { } /* STUB 0x8C044D0C 232 bytes */
void battle_044df4(void) { } /* STUB 0x8C044DF4 328 bytes */
int battle_target_scope_text(int p0, char * p1) { return 0; } /* STUB 0x8C044F3C 192 bytes */
s32 battle_faint_check(BattleUnit *p0) { return 0; } /* STUB 0x8C044FFC 482 bytes */
void battle_0451de(void) { } /* STUB 0x8C0451DE 254 bytes */
void battle_0452dc(void) { } /* STUB 0x8C0452DC 252 bytes */
void battle_0453d8(BattleUnit *p0) { } /* STUB 0x8C0453D8 820 bytes */
void battle_04570c(void) { } /* STUB 0x8C04570C 540 bytes */
void battle_045928(BattleUnit *p0) { } /* STUB 0x8C045928 32 bytes */
void battle_045948(void) { } /* STUB 0x8C045948 470 bytes */
s32 battle_045b1e(void) { return 0; } /* STUB 0x8C045B1E 184 bytes */
s32 battle_045bd6(void) { return 0; } /* STUB 0x8C045BD6 132 bytes */
void battle_045c5a(void) { } /* STUB 0x8C045C5A 136 bytes */
void battle_045ce2(void) { } /* STUB 0x8C045CE2 150 bytes */
void battle_045d78(void) { } /* STUB 0x8C045D78 424 bytes */
