/* sound_06e638.c -- translation unit sound_06e638 (sound), 0x8C06E638-0x8C06F8E8, 50 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

#include "types.h"
#include "globals.h"

#include "battle.h"

BattleUnit *battle_0327ce(int id);
int battle_0399c8(int slot, int id);

int sound_06e638(int id)
{
    return battle_0327ce(id)->status;
}
int sound_06e65a(int x)
{
    if (x >= 13) {
        return 13;
    }
    return 0;
}
int sound_06e682(int x)
{
    if (x >= 13) {
        return 0;
    }
    return 13;
}
int sound_06e6a4(int id)
{
    BattleUnit *u;

    u = battle_0327ce(id);
    return u->hp * 100 / u->hp_max;
}
int sound_06e6e0(int id)
{
    BattleUnit *u;

    u = battle_0327ce(id);
    return u->mp * 100 / u->mp_max;
}
int sound_06e71c(int id)
{
    BattleUnit *u;

    u = battle_0327ce(id);
    return u->f_0E0;
}
int sound_06e740(int id)
{
    BattleUnit *u;

    u = battle_0327ce(id);
    return u->mp;
}
int sound_06e768(int id, int slot)
{
    BattleUnit *u;

    u = battle_0327ce(id);
    if (battle_0399c8(slot, id) == 1) {
        return u->abilities[slot];
    }
    return -1;
}
int sound_06e7bc(int id)
{
    u32 st;
    BattleUnit *u;

    u = battle_0327ce(id);
    if (u == 0) {
        return 0;
    }
    if (u->f_0E8 == 0) {
        return 0;
    }
    st = u->status;
    if (st & 1) {
        return 0;
    }
    if (st & 32) {
        return 0;
    }
    return 1;
}
void sound_06e832(void) { } /* STUB 0x8C06E832 208 bytes */
void sound_06e902(void) { } /* STUB 0x8C06E902 22 bytes */
void sound_06e918(void) { } /* STUB 0x8C06E918 20 bytes */
void sound_06e92c(void) { } /* STUB 0x8C06E92C 20 bytes */
void sound_06e940(void) { } /* STUB 0x8C06E940 32 bytes */
void sound_06e960(void) { } /* STUB 0x8C06E960 96 bytes */
void sound_06e9c0(void) { } /* STUB 0x8C06E9C0 72 bytes */
void sound_06ea08(void) { } /* STUB 0x8C06EA08 100 bytes */
void sound_06ea6c(void) { } /* STUB 0x8C06EA6C 540 bytes */
void sound_06ec88(void) { } /* STUB 0x8C06EC88 66 bytes */
s32 se_play(s16 p0) { return 0; } /* STUB 0x8C06ECCA 54 bytes */
void sound_06ed00(void) { } /* STUB 0x8C06ED00 68 bytes */
void se_play_on(s16 p0, s32 p1) { } /* STUB 0x8C06ED44 88 bytes */
void se_stop_all(void) { } /* STUB 0x8C06ED9C 68 bytes */
void se_stop(s16 p0) { } /* STUB 0x8C06EDE0 60 bytes */
void sound_06ee1c(void) { } /* STUB 0x8C06EE1C 56 bytes */
void sound_06ee54(void) { } /* STUB 0x8C06EE54 68 bytes */
void sound_06ee98(void) { } /* STUB 0x8C06EE98 68 bytes */
void sound_06eedc(void) { } /* STUB 0x8C06EEDC 42 bytes */
void sound_06ef06(void) { } /* STUB 0x8C06EF06 86 bytes */
void sound_06ef5c(void) { } /* STUB 0x8C06EF5C 84 bytes */
void sound_06efb0(void) { } /* STUB 0x8C06EFB0 68 bytes */
void sound_06eff4(void) { } /* STUB 0x8C06EFF4 100 bytes */
void sound_06f058(void) { } /* STUB 0x8C06F058 52 bytes */
void sound_06f08c(void) { } /* STUB 0x8C06F08C 160 bytes */
void bgm_play(s32 p0, s32 p1) { } /* STUB 0x8C06F12C 208 bytes */
void sound_06f1fc(void) { } /* STUB 0x8C06F1FC 48 bytes */
void sound_06f22c(void) { } /* STUB 0x8C06F22C 76 bytes */
void sound_06f278(void) { } /* STUB 0x8C06F278 76 bytes */
void bgm_stop(s32 p0) { } /* STUB 0x8C06F2C4 126 bytes */
void sound_06f342(void) { } /* STUB 0x8C06F342 38 bytes */
void func_8c06f368(void) { } /* STUB 0x8C06F368 78 bytes */
void bgm_load(s32 p0, s32 p1) { } /* STUB 0x8C06F3B6 142 bytes */
void sound_06f444(void) { } /* STUB 0x8C06F444 276 bytes */
void sound_06f558(void) { } /* STUB 0x8C06F558 52 bytes */
void bgm_volume_fade(s32 p0, s32 p1, s32 p2) { } /* STUB 0x8C06F58C 128 bytes */
void bgm_set_volume(s32 p0, s32 p1) { } /* STUB 0x8C06F60C 64 bytes */
void sound_06f64c(void) { } /* STUB 0x8C06F64C 72 bytes */
void sound_06f694(void) { } /* STUB 0x8C06F694 48 bytes */
void sound_init(void) { } /* STUB 0x8C06F6C4 364 bytes */
void sound_load_banks(void) { } /* STUB 0x8C06F830 184 bytes */
