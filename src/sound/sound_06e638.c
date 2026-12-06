/* sound_06e638.c -- translation unit sound_06e638 (sound), 0x8C06E638-0x8C06E960, 15 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */
/* link: all */

#include "types.h"
#include "globals.h"

#include "battle.h"

BattleUnit *battle_unit_by_ai_id(int id);
int battle_can_use_ability(int slot, int id);

/* One sound-effect port (8 at sound_b_8C452A40), 0x44 bytes. */
typedef struct SePort {
    void *handle;       /* 0x00 sdShot port */
    int state;          /* 0x04: 0 free, 1 start, 2 playing */
    short bank;         /* 0x08 */
    short no;           /* 0x0A */
    int vol[2];         /* 0x0C */
    int pan[2];         /* 0x14 */
    int pitch[2];       /* 0x1C */
    int repeat;         /* 0x24 */
    int interval;       /* 0x28 */
    int timer;          /* 0x2C */
    int pad30[2];
    int dirty;          /* 0x38: 1 vol, 2 pan, 4 pitch, 8 random pan, 16 random pitch */
    short pan_min;      /* 0x3C */
    short pan_max;      /* 0x3E */
    short pitch_min;    /* 0x40 */
    short pitch_max;    /* 0x42 */
} SePort;

typedef struct ShotStat {
    int w[6];
    int flags;          /* 0x18: bit 0 = stopped */
} ShotStat;

extern SePort sound_b_8C452A40[8];
extern s32 battle_b_8C2EB9D8;
extern s32 B_8C2EB9C4;
extern s32 B_8C2EB9CC;
extern s32 battle_b_8C2EB9D0;
extern s32 B_8C2EB9D4;

short ability_get_mp_cost(int ability);
void sdShotResetAllPrm(void);
void *memset(void *p, int c, unsigned int n);
int sdShotOpenPort(SePort *port);
int sdMidiSetVol(void *h, int a, int b);
int sdMidiSetPan(void *h, int a, int b);
int sdMidiSetPitch(void *h, int a, int b);
int sdShotPlay(void *h, int no, int bank, int c);
int sdShotGetStat(void *h, ShotStat *stat);
int rand(void);

int sdShotClosePort(void *h);
int sdShotStopAll(void);
int sdShotStop(void *h);
int se_play(short no);
void se_play_on(short no, int port);
void se_set_repeat(short port, int repeat, int interval);

/* BGM channel (3 at sound_b_8C452C60), 0x60 bytes. */
typedef struct BgmChan {
    int state;          /* 0x00: 0 idle, 1 loading, 2 playing */
    void *adxt;         /* 0x04 ADXT handle */
    int vol;            /* 0x08 */
    int f0C;            /* 0x0C */
    int f10;            /* 0x10 */
    int f14;            /* 0x14 */
    int f18;            /* 0x18 */
    int f1C;            /* 0x1C */
    int rate;           /* 0x20: 44100 */
    int f24;            /* 0x24 */
    int f28;            /* 0x28: 0x800 */
    int f2C;            /* 0x2C */
    int f30;            /* 0x30 */
    int f34;            /* 0x34 */
    int f38;            /* 0x38 */
    int no;             /* 0x3C: loaded track, -1 none */
    int req;            /* 0x40: file request */
    int f44;            /* 0x44 */
    int fade_from;      /* 0x48 */
    int fade_len;       /* 0x4C */
    int fade_to;        /* 0x50 */
    int fade_cnt;       /* 0x54 */
    void *buf[1];       /* 0x58: track data buffer */
    int f5C;            /* 0x5C */
} BgmChan;

extern BgmChan sound_b_8C452C60[3];
extern char B_8C52ED80[3][0x4060];  /* ADXT work */

void *ADXT_Create(int maxch, void *work, int worksize);
void bgm_chan_init(int ch);
int bgm_vol_to_db(int v);
void bgm_set_out_vol(void *adxt, int vol);
void bgm_load(int no, int ch);
void ADXT_Stop(void *adxt);
void ADXT_StartMem(void *adxt, void *buf);
void ADXT_Pause(void *adxt, int sw);
void ADXT_Destroy(void *adxt);
void ADXT_Init(void);
void lib_8c0c55ee(void *adxt, int vol);
int file_load_afs(int dir, int no, void *buf, int a, int b);
int file_load_done(int req);
int file_load_get_size(int req);
int file_open(int dir, char *name, int a, int b, int c);
void *file_load_get_ptr(int fh);
void *file_read_alloc(char *name, int *size);
void sys_free(void *p);
void lib_8c0ce316(void);
void sb_init_heap(void);
int sdLibInit(void *a, int b, int c);
int sdMemBlkCreate(void **mb);
int sdMemBlkSetPrm(void *mb, void *p, int size, int a, int b);
int sdMemBlkDestroy(void *mb);
int sdMemBlkSetTransferMode(int mode);
int sdDrvInit(void *mb);
int lib_8c0ca51c(void *mb);
int sdBankDownload(void *mb, int a, int b);
int sdSysSetSlotMax(int a, int b, int c);
void sound_load_banks(void);
void bgm_set_volume(int ch, int vol);

typedef struct BankFile {
    char *name;
    int a;
    int b;
} BankFile;
extern BankFile D_8C08C268[];
extern char D_8C07AA7C[];
extern char D_8C07AA88[];
int se_clamp_s8(int v);

int battle_ai_unit_status(int id)
{
    return battle_unit_by_ai_id(id)->status;
}
int battle_ai_own_leader(int x)
{
    if (x >= 13) {
        return 13;
    }
    return 0;
}
int battle_ai_opp_leader(int x)
{
    if (x >= 13) {
        return 0;
    }
    return 13;
}
int battle_ai_unit_hp_pct(int id)
{
    BattleUnit *u;

    u = battle_unit_by_ai_id(id);
    return u->hp * 100 / u->hp_max;
}
int battle_ai_unit_mp_pct(int id)
{
    BattleUnit *u;

    u = battle_unit_by_ai_id(id);
    return u->mp * 100 / u->mp_max;
}
int battle_ai_unit_damage_taken(int id)
{
    BattleUnit *u;

    u = battle_unit_by_ai_id(id);
    return u->f_0E0;
}
int battle_ai_unit_mp(int id)
{
    BattleUnit *u;

    u = battle_unit_by_ai_id(id);
    return u->mp;
}
int battle_ai_usable_ability(int id, int slot)
{
    BattleUnit *u;

    u = battle_unit_by_ai_id(id);
    if (battle_can_use_ability(slot, id) == 1) {
        return u->abilities[slot];
    }
    return -1;
}
int battle_ai_unit_is_alive(int id)
{
    u32 st;
    BattleUnit *u;

    u = battle_unit_by_ai_id(id);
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
int battle_ai_unit_is_dead(int id)
{
    u32 st;
    BattleUnit *u;

    u = battle_unit_by_ai_id(id);
    if (u == 0) {
        return 0;
    }
    if (u->f_0E8 == 0) {
        return 0;
    }
    if (u->status & 1) {
        return 1;
    }
    return 0;
}
/* 0x8C06E892, 112 bytes: hidden function */
int battle_ai_has_usable_ability(int id)
{
    BattleUnit *u;
    int i;
    int unused;
    int ab;
    int mp;

    u = battle_unit_by_ai_id(id);
    mp = u->mp;
    i = 0;
    while (1) {
        ab = u->abilities[i++];
        if (ab < 0) {
            break;
        }
        if (ability_get_mp_cost(ab) <= mp) {
            return 1;
        }
    }
    return 0;
}
int battle_ai_get_actor(void)
{
    return battle_b_8C2EB9D8;
}
void battle_ai_set_action_kind(s32 x)
{
    B_8C2EB9C4 = x;
}
void battle_ai_set_action_target(s32 x)
{
    B_8C2EB9CC = x;
}
void battle_ai_set_action_args(s32 a, s32 b)
{
    battle_b_8C2EB9D0 = a;
    B_8C2EB9D4 = b;
}
