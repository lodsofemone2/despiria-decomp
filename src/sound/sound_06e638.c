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

short util_0742ea(int ability);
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
void sound_06ee1c(short port, int repeat, int interval);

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
void sound_06f08c(int ch);
int sound_06f558(int v);
void sound_06f694(void *adxt, int vol);
void bgm_load(int no, int ch);
void ADXT_Stop(void *adxt);
void ADXT_StartMem(void *adxt, void *buf);
void ADXT_Pause(void *adxt, int sw);
void ADXT_Destroy(void *adxt);
void ADXT_Init(void);
void lib_8c0c55ee(void *adxt, int vol);
int file_load_afs(int dir, int no, void *buf, int a, int b);
int file_load_done(int req);
int file_065c5c(int req);
int file_open(int dir, char *name, int a, int b, int c);
void *file_load_get_ptr(int fh);
void *file_065ad8(char *name, int *size);
void sys_free(void *p);
void lib_8c0ce316(void);
void sound_06fb26(void);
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
int sound_06eedc(int v);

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
/* NEAR only because sound_06e892 (below) is not in symbols.txt: its 112 bytes count to sound_06e832.
 * Blocks linking past sound_06e7bc (tools/objects.py wants exactly the listed TU functions). */
int sound_06e832(int id)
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
    if (u->status & 1) {
        return 1;
    }
    return 0;
}
/* 0x8C06E892, 112 bytes: not in symbols.txt (hidden inside sound_06e832's extent) */
int sound_06e892(int id)
{
    BattleUnit *u;
    int i;
    int unused;
    int ab;
    int mp;

    u = battle_0327ce(id);
    mp = u->mp;
    i = 0;
    while (1) {
        ab = u->abilities[i++];
        if (ab < 0) {
            break;
        }
        if (util_0742ea(ab) <= mp) {
            return 1;
        }
    }
    return 0;
}
int sound_06e902(void)
{
    return battle_b_8C2EB9D8;
}
void sound_06e918(s32 x)
{
    B_8C2EB9C4 = x;
}
void sound_06e92c(s32 x)
{
    B_8C2EB9CC = x;
}
void sound_06e940(s32 a, s32 b)
{
    battle_b_8C2EB9D0 = a;
    B_8C2EB9D4 = b;
}
/* NEAR 12 here (entry registers r2/r3 swapped); MATCH as the first function of its own file. */
void sound_06e960(int port, short bank, short no)
{
    SePort *p;

    p = &sound_b_8C452A40[port];
    p->bank = bank;
    p->no = no;
    p->state = 1;
    p->vol[0] = p->vol[1] = 0;
    p->pan[0] = p->pan[1] = 0;
    p->pitch[0] = p->pitch[1] = 0;
    p->dirty = 0;
}
int sound_06e9c0(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (sound_b_8C452A40[i].state == 0) {
            return i;
        }
    }
    return -1;
}
void sound_06ea08(void)
{
    int i;
    SePort *p;

    sdShotResetAllPrm();
    p = sound_b_8C452A40;
    for (i = 0; i < 8; i++) {
        memset(p, 0, 68);
        p->bank = 0;
        p->state = 0;
        sdShotOpenPort(p);
        p++;
    }
}
void sound_06ea6c(void)
{
    SePort *p;
    ShotStat stat;
    unsigned int i;
    int ret;

    p = sound_b_8C452A40;
    for (i = 0; i < 8; i++) {
        switch (p->state) {
        case 0:
            break;
        case 1:
            sdMidiSetVol(p->handle, p->vol[0], p->vol[1]);
            sdMidiSetPan(p->handle, 0, 0);
            sdMidiSetPan(p->handle, p->pan[0], p->pan[1]);
            sdMidiSetPitch(p->handle, p->pitch[0], p->pitch[1]);
            ret = sdShotPlay(p->handle, p->bank, p->no, 0);
            p->state = 2;
            break;
        case 2:
            ret = sdShotGetStat(p->handle, &stat);
            if (stat.flags & 1) {
                if (p->dirty & 1) {
                    sdMidiSetVol(p->handle, p->vol[0], p->vol[1]);
                }
                if (p->dirty & 2) {
                    sdMidiSetPan(p->handle, p->pan[0], p->pan[1]);
                }
                if (p->dirty & 4) {
                    sdMidiSetPitch(p->handle, p->pitch[0], p->pitch[1]);
                }
                p->dirty &= ~7;
            } else if (p->repeat != 0) {
                if (p->timer > 0) {
                    p->timer--;
                    break;
                }
                p->timer = p->interval;
                if (p->repeat > 0) {
                    p->repeat--;
                }
                if (p->dirty & 8) {
                    p->pan[0] = rand() % (p->pan_max - p->pan_min) + p->pan_min;
                }
                if (p->dirty & 16) {
                    p->pitch[0] = rand() % (p->pitch_max - p->pitch_min) + p->pitch_min;
                }
                p->state = 1;
            } else {
                p->state = 0;
            }
            break;
        }
        p++;
    }
    ret = 1;
}
void sound_06ec88(void)
{
    SePort *p;
    int i;

    p = sound_b_8C452A40;
    for (i = 0; i < 8; i++) {
        if (p->handle != 0) {
            sdShotClosePort(p->handle);
            p++;
        }
    }
}
int se_play(short no)
{
    int port;

    port = sound_06e9c0();
    if (port != -1) {
        se_play_on(no, port);
    }
    return port;
}
int sound_06ed00(short no, short pan)
{
    int port;

    port = se_play(no);
    sound_b_8C452A40[port].pan[0] = pan;
    return port;
}
void se_play_on(short no, int port)
{
    int bank;

    if (no >= 255) {
        return;
    }
    if (no >= 128) {
        no -= 128;
        bank = 1;
    } else {
        bank = 0;
    }
    sound_06e960(port, bank, no);
    sound_06ee1c(port, 1, 0);
}
void se_stop_all(void)
{
    int i;

    sdShotStopAll();
    for (i = 0; i < 8; i++) {
        sound_b_8C452A40[i].state = 0;
    }
}
void se_stop(short port)
{
    SePort *p;

    p = &sound_b_8C452A40[port];
    sdShotStop(p->handle);
    p->state = 0;
}
void sound_06ee1c(short port, int repeat, int interval)
{
    SePort *p;

    p = &sound_b_8C452A40[port];
    p->repeat = repeat - 1;
    p->interval = p->timer = interval;
}
void sound_06ee54(short port, int min, int max)
{
    SePort *p;

    p = &sound_b_8C452A40[port];
    p->pan_min = min;
    p->pan_max = max;
    p->dirty |= 8;
}
void sound_06ee98(short port, int min, int max)
{
    SePort *p;

    p = &sound_b_8C452A40[port];
    p->pitch_min = min;
    p->pitch_max = max;
    p->dirty |= 16;
}
int sound_06eedc(int v)
{
    if (v > 127) {
        v = 127;
    } else if (v < -128) {
        v = -128;
    }
    return v;
}
void sound_06ef06(short port, int pan, int b)
{
    SePort *p;

    p = &sound_b_8C452A40[port];
    if (p->pan[0] != pan) {
        p->dirty |= 2;
        p->pan[0] = sound_06eedc(pan);
        p->pan[1] = b;
    }
}
void sound_06ef5c(short port, int vol, int b)
{
    SePort *p;

    p = &sound_b_8C452A40[port];
    if (p->vol[0] != vol) {
        p->dirty |= 1;
        p->vol[0] = sound_06eedc(vol);
        p->vol[1] = b;
    }
}
void sound_06efb0(short port, int pitch, int b)
{
    SePort *p;

    p = &sound_b_8C452A40[port];
    if (p->pitch[0] != pitch) {
        p->dirty |= 4;
        p->pitch[0] = pitch;
        p->pitch[1] = b;
    }
}
void sound_06eff4(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        sound_06f08c(i);
        sound_b_8C452C60[i].adxt = ADXT_Create(1, B_8C52ED80[i], 0x4060);
    }
}
void sound_06f058(int ch)
{
    BgmChan *b;
    int unused;

    b = &sound_b_8C452C60[ch];
    b->vol = 0;
    b->f0C = 0;
    b->f10 = 0;
}
/* NEAR 2: only the pool word for the initializer data (D_8C07AA70): match.py cannot place const
 * data holding relocations, so it stays 0 in our object. The code is identical. */
void sound_06f08c(int ch)
{
    BgmChan *b;
    int unused;
    /* the three 0x3C000-byte track buffers right after sound_b_8C452C60[3] (no symbols yet) */
    void *bufs[3] = {
        (char *)sound_b_8C452C60 + 0x120,
        (char *)sound_b_8C452C60 + 0x3C120,
        (char *)sound_b_8C452C60 + 0x78120,
    };

    b = &sound_b_8C452C60[ch];
    memset(b, 0, 96);
    b->state = 0;
    b->no = -1;
    b->f14 = 0;
    b->f18 = 0;
    b->rate = 44100;
    b->f24 = 1;
    b->f28 = 0x800;
    b->f2C = 0;
    b->f38 = 1;
    b->buf[0] = bufs[ch];
    sound_06f058(ch);
}
void bgm_play(int no, int ch)
{
    int a;
    int c;
    int d;
    BgmChan *b;

    if (no >= 97) {
        return;
    }
    b = &sound_b_8C452C60[ch];
    if (b->state == 2) {
        if (b->no == no) {
            return;
        }
        ADXT_Stop(b->adxt);
    }
    b->vol = sound_06f558(255);
    b->fade_cnt = b->fade_len = 0;
    if (b->no == no) {
        ADXT_StartMem(b->adxt, b->buf[0]);
        sound_06f694(b->adxt, b->vol);
        b->state = 2;
    } else {
        bgm_load(no, ch);
        b->no = no;
        b->state = 1;
    }
}
void sound_06f1fc(int no, int ch)
{
    sound_b_8C452C60[ch].no = -1;
    bgm_play(no, ch);
}
void sound_06f22c(int ch)
{
    int a;
    int c;
    int d;
    BgmChan *b;

    b = &sound_b_8C452C60[ch];
    ADXT_StartMem(b->adxt, b->buf[0]);
    sound_06f694(b->adxt, b->vol);
    b->state = 2;
}
void sound_06f278(int ch, int sw)
{
    BgmChan *b;

    if (ch < 0 || ch > 3) {
        return;
    }
    b = &sound_b_8C452C60[ch];
    ADXT_Pause(b->adxt, sw);
}
void bgm_stop(int ch)
{
    BgmChan *b;

    if (ch < 0 || ch > 3) {
        return;
    }
    b = &sound_b_8C452C60[ch];
    if (b->state == 2) {
        ADXT_Stop(b->adxt);
        b->state = 0;
    } else if (b->state == 1) {
        sound_b_8C452C60[ch].no = -1;
        b->state = 0;
    }
}
int sound_06f342(int ch)
{
    return sound_b_8C452C60[ch].state;
}
/* NEAR only because sound_06f38a (below) is not in symbols.txt: its bytes count to func_8c06f368. */
int func_8c06f368(int ch)
{
    return sound_b_8C452C60[ch].no;
}
/* 0x8C06F38A, 44 bytes: not in symbols.txt (hidden inside func_8c06f368's extent) */
int sound_06f38a(int ch)
{
    return sound_b_8C452C60[ch].vol;
}
void bgm_load(int no, int ch)
{
    BgmChan *b;
    int x;
    int y;
    int n;
    int req[6];
    int err;
    int ret;
    int z;
    int i;

    err = 0;
    b = &sound_b_8C452C60[ch];
    n = 1;
    for (i = 0; i < n; i++) {
        ret = file_load_afs(4, no, b->buf[0], 0, 0);
        err |= ret;
    }
    b->req = err;
    b->f38 = 1;
    b->state = 1;
    sound_06f058(ch);
}
void sound_06f444(void)
{
    int i;
    int x;
    int y;
    int z;
    BgmChan *b;
    float t;

    for (i = 0; i < 3; i++) {
        b = &sound_b_8C452C60[i];
        switch (b->state) {
        case 0:
            break;
        case 1:
            if (file_load_done(b->req) == 1) {
                b->f14 = file_065c5c(b->req);
                ADXT_StartMem(b->adxt, b->buf[0]);
                sound_06f694(b->adxt, b->vol);
                b->state = 2;
            }
            break;
        case 2:
            if (b->fade_cnt > 0) {
                b->fade_cnt--;
                t = (float)b->fade_cnt / b->fade_len;
                b->vol = ((float)b->fade_from - b->fade_to) * t + b->fade_to;
                sound_06f694(b->adxt, b->vol);
            }
            break;
        }
    }
}
int sound_06f558(int v)
{
    return (v - 255) / 1.02f + -30.0f;
}
void bgm_volume_fade(int ch, int vol, int frames)
{
    BgmChan *b;
    int unused;

    b = &sound_b_8C452C60[ch];
    if (frames == 0) {
        bgm_set_volume(ch, vol);
        return;
    }
    frames /= 33;
    b->fade_from = b->vol;
    b->fade_to = sound_06f558(vol);
    b->fade_len = frames;
    b->fade_cnt = frames;
}
void bgm_set_volume(int ch, int vol)
{
    BgmChan *b;

    b = &sound_b_8C452C60[ch];
    b->vol = sound_06f558(vol);
    sound_06f694(b->adxt, b->vol);
}
void sound_06f64c(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        ADXT_Destroy(sound_b_8C452C60[i].adxt);
    }
}
void sound_06f694(void *adxt, int vol)
{
    if (vol <= -280) {
        vol = -999;
    }
    lib_8c0c55ee(adxt, vol);
}
void sound_init(void)
{
    void *mb;
    void *mb2;
    int x;
    int y;
    int ret;
    int fh;
    void *p;
    void *p2;
    int z;
    int w;
    int size;

    sound_06fb26();
    fh = file_open(3, D_8C07AA7C, 0, 0, 0);
    p = file_load_get_ptr(fh);
    size = file_065c5c(fh);
    sdLibInit(0, 0, 0);
    sdMemBlkCreate(&mb);
    sdMemBlkSetPrm(mb, p, size, -1, 0);
    sdDrvInit(mb);
    sdMemBlkDestroy(mb);
    sys_free(p);
    sdMemBlkSetTransferMode(0);
    fh = file_open(3, D_8C07AA88, 0, 0, 0);
    p2 = file_load_get_ptr(fh);
    size = file_065c5c(fh);
    sdMemBlkCreate(&mb2);
    sdMemBlkSetPrm(mb2, p2, size, -1, 0);
    ret = lib_8c0ca51c(mb2);
    sdMemBlkDestroy(mb2);
    sys_free(p2);
    sound_load_banks();
    sdMemBlkSetTransferMode(1);
    lib_8c0ce316();
    sdSysSetSlotMax(20, 32, 12);
    ADXT_Init();
}
void sound_load_banks(void)
{
    void *mb;
    int x;
    int y;
    void *h;
    int i;
    int n;
    int size;
    BankFile *e;
    int z;

    sdMemBlkSetTransferMode(0);
    n = 2;
    for (i = 0; i < n; i++) {
        e = &D_8C08C268[i];
        h = file_065ad8(e->name, &size);
        sdMemBlkCreate(&mb);
        sdMemBlkSetPrm(mb, h, size, -1, 0);
        sdBankDownload(mb, e->a, e->b);
        sdMemBlkDestroy(mb);
        sys_free(h);
    }
    sdMemBlkSetTransferMode(1);
}
/* link: sound_06e7bc */
