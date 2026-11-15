/* func_8c074004.c -- translation unit func_8c074004 (util), 0x8C074004-0x8C074D34, 43 functions
 * (the -optimize=1 LZSS decoder before it is src/util/util_073e6c.c).
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */
/* link: util_074708 */

#include "types.h"

/* item record (g_itemdata, 0x50 bytes) */
typedef struct ItemData {
    short f00;                  /* 0x00 */
    char name[18];              /* 0x02 */
    short type;                 /* 0x14 */
    char desc[34];              /* 0x16 */
    int f38;                    /* 0x38 */
    unsigned short f3c;         /* 0x3C */
    short f3e;                  /* 0x3E */
    short abi;                  /* 0x40: ability record, -1 = none */
    u8 pad42[0x0E];
} ItemData;

/* ability / effect record (g_abidata, 0x58 bytes) */
typedef struct AbiData {
    short f00;                  /* 0x00 */
    char name[20];              /* 0x02 */
    short f16;                  /* 0x16 */
    char desc[34];              /* 0x18 */
    short f3a;                  /* 0x3A */
    short f3c;                  /* 0x3C */
    short f3e;                  /* 0x3E */
    short f40;                  /* 0x40 */
    short f42;                  /* 0x42 */
    u8 pad44[0x10];
    short f54;                  /* 0x54 */
    short f56;                  /* 0x56 */
} AbiData;

typedef struct Stat5 {
    short v0, v1, v2, v3, v4;
} Stat5;

typedef struct Stat7 {
    short v0, v1, v2, v3, v4, v5, v6;
} Stat7;

/* 0x50-byte records behind B_8C6F4884 */
typedef struct Rec4884 {
    short f00;                  /* 0x00 */
    char name[18];              /* 0x02 */
    Stat5 stat;                 /* 0x14 */
    short f1e;                  /* 0x1E */
    short f20;                  /* 0x20 */
    short abi;                  /* 0x22 */
    u8 pad24[0x2A];
    char f4e[2];                /* 0x4E */
} Rec4884;

/* 0x5C-byte records behind battle_b_8C6F4880 */
typedef struct BattleRec {
    u8 pad00[0x20];
    short f20;                  /* 0x20 */
    short f22[6];               /* 0x22: -1 = empty */
    short f2e[2];               /* 0x2E */
    short f32[8];               /* 0x32: -1 = empty */
    u8 pad42[8];
    short f4a[4];               /* 0x4A */
    char f52[3];                /* 0x52 */
    char f55;                   /* 0x55 */
    u8 pad56[6];
} BattleRec;

typedef struct SortEnt {
    int idx;
    float val;
} SortEnt;

extern ItemData *g_itemdata;
extern BattleRec *battle_b_8C6F4880;
extern int D_8C07B2C8[];
void util_073b74(int from, int n, SortEnt *ent);
extern int D_8C08D214[];
extern int D_8C08D254[];
int toupper(int c);
int rand(void);
void *memset(void *p, int c, unsigned int n);
extern Stat7 D_8C07B304[];
extern int D_8C07B3AC[];
extern int D_8C07B3DC[];
int strcmp(const char *a, const char *b);
extern Rec4884 *util_b_8C6F4884;
extern char D_8C07B276[];        /* "\x81\x40\x81\x40\x81H\x81H\x81H\x81\x40\x81\x40" (fullwidth "  ???  ") */
extern char D_8C07B285[];        /* 13 rows of 5 bytes */
int gamedata_04c7c8(int c);
extern AbiData *g_abidata;

extern char D_8C07B25C[];        /* "00/07/28A" (build date) */
extern char D_8C07B266[];        /* "FIN" */
extern char D_8C07B26C[];        /* "VER %s %s" */
extern char D_8C07B2FC[];        /* "PVR" */
extern char D_8C07B300[];        /* "SFD" */

void njPrint(unsigned int loc, const char *fmt, ...);
short util_074312(int i);
short util_074338(int i);
short util_0742c8(int i);
char *util_0742a2(int i);
int util_074498(int c);

void func_8c074004(int x, int y)
{
    njPrint(((x) << 16) | (y), D_8C07B26C, D_8C07B25C, D_8C07B266);
}
int util_074040(int i)
{
    int type = g_itemdata[i].type;

    if (type == 10 || type == 11 || type == 12 || type == 13) {
        return 1;
    }
    return 0;
}
char *util_074088(int i)
{
    return g_itemdata[i].name;
}
char *util_0740ac(int i)
{
    return g_itemdata[i].desc;
}
int util_0740d6(int i)
{
    return g_itemdata[i].type;
}
int util_074100(int i)
{
    int abi = g_itemdata[i].abi;

    if (abi < 0) {
        return -1;
    }
    return util_074338(abi);
}
short util_074148(int i)
{
    int abi = g_itemdata[i].abi;

    if (abi < 0) {
        return -1;
    }
    return util_074312(abi);
}
int util_074190(int i)
{
    int abi = g_itemdata[i].abi;

    if (abi < 0) {
        return -1;
    }
    return util_0742c8(abi);
}
int util_0741d8(int i)
{
    return g_itemdata[i].f38;
}
int util_0741fc(int i)
{
    return g_itemdata[i].f3c;
}
short util_07422a(int i)
{
    return g_itemdata[i].f3e;
}
short util_074254(int i)
{
    return g_itemdata[i].abi;
}
char *util_07427a(int i)
{
    return g_abidata[i].name;
}
char *util_0742a2(int i)
{
    return g_abidata[i].desc;
}
short util_0742c8(int i)
{
    return g_abidata[i].f3a;
}
short util_0742ea(int i)
{
    return g_abidata[i].f3e;
}
short util_074312(int i)
{
    return g_abidata[i].f16;
}
short util_074338(int i)
{
    return g_abidata[i].f42;
}
short util_07435a(int i)
{
    return g_abidata[i].f54;
}
int util_074382(int i, int v)
{
    if (i < 0) {
        return 0;
    }
    if (v >= g_abidata[i].f3e) {
        return 1;
    }
    return 0;
}
char *util_0743ca(int i)
{
    if (i < 0) {
        return D_8C07B276;
    }
    return util_b_8C6F4884[i].name;
}
char *util_074404(int i)
{
    if (i < 0) {
        return D_8C07B276;
    }
    return util_0742a2(util_b_8C6F4884[i].abi);
}
void util_07444c(int i, Stat5 *out)
{
    Rec4884 *p;

    p = &util_b_8C6F4884[i];
    out->v0 = p->stat.v0;
    out->v1 = p->stat.v1;
    out->v2 = p->stat.v2;
    out->v3 = p->stat.v3;
    out->v4 = p->stat.v4;
}

int util_074498(int c)
{
    int i;

    for (i = 0; i < 65; i++) {
        if (D_8C07B285[i] == c) {
            break;
        }
    }
    if (i == 65) {
        return 12;
    }
    return i / 5;
}
int util_0744f8(int c)
{
    int r;
    int t;

    r = util_074498(c);
    r = D_8C07B285[r * 5 + 4];
    if (gamedata_04c7c8(r) == 1) {
        return r;
    }
    t = D_8C07B285[4 * 5 + 4];
    if (r == t) {
        return -1;
    }
    t = D_8C07B285[3 * 5 + 4];
    if (r == t) {
        return -1;
    }
    return r;
}
int util_074578(int c)
{
    int i;

    for (i = 0; i < 13; i++) {
        if (D_8C07B285[i * 5 + 4] == c) {
            return 1;
        }
    }
    if (c == 63) {
        return 1;
    }
    return 0;
}
char util_0745ce(int i, int j)
{
    return D_8C07B285[i * 5 + j - 12];
}
int util_0745f8(int *a)
{
    int i;
    int sum;

    sum = 0;
    for (i = 0; i < 12; i++) {
        sum += a[i];
    }
    for (i = 0; i < 13; i++) {
        if (D_8C07B2C8[i] > sum) {
            break;
        }
    }
    return i;
}
void util_074660(SortEnt *ent, int j)
{
    int i;
    Rec4884 *p;

    p = util_b_8C6F4884;
    for (i = 0; i < 66; i++) {
        ent[i].idx = i;
        ent[i].val = p->f4e[j];
        p++;
    }
    util_073b74(0, 66, ent);
}
int util_0746d4(int i)
{
    int v = battle_b_8C6F4880[i].f55;

    if (v < 0) {
        v = 0;
    }
    return v + 79;
}
short util_074708(int i, int j)
{
    return battle_b_8C6F4880[i].f4a[j];
}
/* NEAR 4: returns int (the ROM's exts.b after the load; with `char` it is missing). Left: the
 * original keeps p in r0 and loads j into r3 for mov.b @(r0,r3); ours reloads p into r3 and j into
 * r0. Tried *(p + j), *(j + p), (int)p[j], signed char *p, assignment inside the index, a char
 * local in place of `unused` (map pass 3). Its register state also shifts func_8c074768. */
int util_074738(int i, int j)
{
    int unused;
    char *p;

    p = battle_b_8C6F4880[i].f52;
    return p[j];
}
/* NEAR 23: first allocations only (r2/r1 vs r3/r2 in the prologue); instruction-identical
 * when compiled without util_074738 before it, so it follows util_074738's NEAR. */
void func_8c074768(int i, int *out)
{
    BattleRec *p;
    int cnt;
    int n2;
    int n1;
    int k;
    SortEnt ent2[8];
    SortEnt ent1[6];

    p = &battle_b_8C6F4880[i];
    cnt = n1 = 0;
    for (k = 0; k < 6; k++) {
        if (p->f22[k] != -1) {
            out[k] = p->f22[k];
            cnt++;
        } else {
            out[k] = -1;
            ent1[n1].idx = k;
            ent1[n1++].val = rand();
        }
    }
    if (cnt >= p->f20) {
        return;
    }
    util_073b74(0, n1, ent1);
    n2 = 0;
    for (k = 0; k < 8; k++) {
        if (p->f32[k] != -1) {
            ent2[n2].idx = p->f32[k];
            ent2[n2++].val = rand();
        }
    }
    util_073b74(0, n2, ent2);
    cnt = p->f20 - cnt;
    for (k = 0; k < cnt; k++) {
        out[ent1[k].idx] = ent2[k].idx;
    }
}
int func_8c074982(int i)
{
    return D_8C08D214[i];
}
int util_0749a2(int i)
{
    return D_8C08D254[i];
}
/* file name extension: 0 = "PVR", 1 = "SFD" */
int util_0749ba(char *name)
{
    char ext[12];
    int i;

    for (;;) {
        if (*name++ == '.') {
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        ext[i] = toupper(*name++);
        if (ext[i] == 0) {
            break;
        }
    }
    ext[i] = 0;
    if (strcmp(ext, D_8C07B2FC) == 0) {
        return 0;
    }
    if (strcmp(ext, D_8C07B300) == 0) {
        return 1;
    }
}
void util_074a82(Stat5 *a, Stat5 *b, Stat5 *out)
{
    out->v0 = a->v0 + b->v0;
    out->v1 = a->v1 + b->v1;
    out->v2 = a->v2 + b->v2;
    out->v3 = a->v3 + b->v3;
    out->v4 = a->v4 + b->v4;
}
void util_074ade(Stat5 *a, Stat5 *b, Stat5 *out)
{
    out->v0 = a->v0 - b->v0;
    out->v1 = a->v1 - b->v1;
    out->v2 = a->v2 - b->v2;
    out->v3 = a->v3 - b->v3;
    out->v4 = a->v4 - b->v4;
}
void util_074b42(Stat7 *out, short *mul)
{
    int unused1;
    int m;
    int i;
    int unused2;
    Stat7 *p;

    memset(out, 0, sizeof(Stat7));
    p = D_8C07B304;
    for (i = 0; i < 12; i++) {
        m = mul[i];
        out->v0 += p->v0 * m;
        out->v1 += p->v1 * m;
        out->v2 += p->v2 * m;
        out->v3 += p->v3 * m;
        out->v4 += p->v4 * m;
        p++;
    }
}
void util_074bf6(Stat7 *s)
{
    if (s->v0 > 255) {
        s->v0 = 255;
    } else if (s->v0 < 0) {
        s->v0 = 0;
    }
    if (s->v1 > 255) {
        s->v1 = 255;
    } else if (s->v1 < 0) {
        s->v1 = 0;
    }
    if (s->v2 > 255) {
        s->v2 = 255;
    } else if (s->v2 < 0) {
        s->v2 = 0;
    }
    if (s->v5 > 255) {
        s->v5 = 255;
    }
    if (s->v6 > 255) {
        s->v6 = 255;
    }
    if (s->v3 > 999) {
        s->v3 = 999;
    }
    if (s->v4 > 999) {
        s->v4 = 999;
    }
}
int crt_074caa(int i)
{
    int r;

    switch (util_0740d6(i)) {
    case 10:
        r = 100;
        break;
    case 11:
        r = 101;
        break;
    case 12:
    case 13:
        r = 102;
        break;
    default:
        r = 0;
    }
    return r;
}
int crt_074cf8(int i)
{
    return D_8C07B3AC[i];
}
int crt_074d10(int i)
{
    return D_8C07B3DC[i];
}
