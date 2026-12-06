/* func_8c074004.c -- translation unit func_8c074004 (util), 0x8C074004-0x8C074D34, 43 functions
 * (the -optimize=1 LZSS decoder before it is src/util/util_073e6c.c).
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */
/* link: all */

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
void sort_items(int from, int n, SortEnt *ent);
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
int gd_found_test(int c);
extern AbiData *g_abidata;

extern char D_8C07B25C[];        /* "00/07/28A" (build date) */
extern char D_8C07B266[];        /* "FIN" */
extern char D_8C07B26C[];        /* "VER %s %s" */
extern char D_8C07B2FC[];        /* "PVR" */
extern char D_8C07B300[];        /* "SFD" */

void njPrint(unsigned int loc, const char *fmt, ...);
short ability_get_kind(int i);
short ability_get_power(int i);
short ability_get_scope(int i);
char *ability_get_desc(int i);
int mind_get_rank(int c);

void debug_print_version(int x, int y)
{
    njPrint(((x) << 16) | (y), D_8C07B26C, D_8C07B25C, D_8C07B266);
}
int item_is_equipment(int i)
{
    int type = g_itemdata[i].type;

    if (type == 10 || type == 11 || type == 12 || type == 13) {
        return 1;
    }
    return 0;
}
char *item_get_name(int i)
{
    return g_itemdata[i].name;
}
char *item_get_desc(int i)
{
    return g_itemdata[i].desc;
}
int item_get_type(int i)
{
    return g_itemdata[i].type;
}
int item_get_power(int i)
{
    int abi = g_itemdata[i].abi;

    if (abi < 0) {
        return -1;
    }
    return ability_get_power(abi);
}
short item_get_effect_kind(int i)
{
    int abi = g_itemdata[i].abi;

    if (abi < 0) {
        return -1;
    }
    return ability_get_kind(abi);
}
int item_get_scope(int i)
{
    int abi = g_itemdata[i].abi;

    if (abi < 0) {
        return -1;
    }
    return ability_get_scope(abi);
}
int item_get_price(int i)
{
    return g_itemdata[i].f38;
}
int item_get_flags(int i)
{
    return g_itemdata[i].f3c;
}
short item_get_max_count(int i)
{
    return g_itemdata[i].f3e;
}
short item_get_ability(int i)
{
    return g_itemdata[i].abi;
}
char *ability_get_name(int i)
{
    return g_abidata[i].name;
}
char *ability_get_desc(int i)
{
    return g_abidata[i].desc;
}
short ability_get_scope(int i)
{
    return g_abidata[i].f3a;
}
short ability_get_mp_cost(int i)
{
    return g_abidata[i].f3e;
}
short ability_get_kind(int i)
{
    return g_abidata[i].f16;
}
short ability_get_power(int i)
{
    return g_abidata[i].f42;
}
short abil_get_element(int i)
{
    return g_abidata[i].f54;
}
int ability_can_afford_mp(int i, int v)
{
    if (i < 0) {
        return 0;
    }
    if (v >= g_abidata[i].f3e) {
        return 1;
    }
    return 0;
}
char *mind_get_name(int i)
{
    if (i < 0) {
        return D_8C07B276;
    }
    return util_b_8C6F4884[i].name;
}
char *mind_get_release_desc(int i)
{
    if (i < 0) {
        return D_8C07B276;
    }
    return ability_get_desc(util_b_8C6F4884[i].abi);
}
void mind_get_base_stats(int i, Stat5 *out)
{
    Rec4884 *p;

    p = &util_b_8C6F4884[i];
    out->v0 = p->stat.v0;
    out->v1 = p->stat.v1;
    out->v2 = p->stat.v2;
    out->v3 = p->stat.v3;
    out->v4 = p->stat.v4;
}

int mind_get_rank(int c)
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
int mind_get_rank_special(int c)
{
    int r;
    int t;

    r = mind_get_rank(c);
    r = D_8C07B285[r * 5 + 4];
    if (gd_found_test(r) == 1) {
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
int mind_is_special(int c)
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
char mind_from_rank_element(int i, int j)
{
    return D_8C07B285[i * 5 + j - 12];
}
int mind_rank_from_genes(int *a)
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
void mind_sort_list_by_key(SortEnt *ent, int j)
{
    int i;
    Rec4884 *p;

    p = util_b_8C6F4884;
    for (i = 0; i < 66; i++) {
        ent[i].idx = i;
        ent[i].val = p->f4e[j];
        p++;
    }
    sort_items(0, 66, ent);
}
int enemy_get_bgm_track(int i)
{
    int v = battle_b_8C6F4880[i].f55;

    if (v < 0) {
        v = 0;
    }
    return v + 79;
}
short enemy_get_held_item(int i, int j)
{
    return battle_b_8C6F4880[i].f4a[j];
}
/* Returns int (exts.b). `&rec.f52[0]` (not the decayed array) keeps p in r0. */
int enemy_get_attack_id(int i, int j)
{
    int unused;
    char *p;

    p = &battle_b_8C6F4880[i].f52[0];
    return p[j];
}
void enemy_pick_roster_parts(int i, int *out)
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
    sort_items(0, n1, ent1);
    n2 = 0;
    for (k = 0; k < 8; k++) {
        if (p->f32[k] != -1) {
            ent2[n2].idx = p->f32[k];
            ent2[n2++].val = rand();
        }
    }
    sort_items(0, n2, ent2);
    cnt = p->f20 - cnt;
    for (k = 0; k < cnt; k++) {
        out[ent1[k].idx] = ent2[k].idx;
    }
}
int mind_class_name(int i)
{
    return D_8C08D214[i];
}
int gene_get_name(int i)
{
    return D_8C08D254[i];
}
/* file name extension: 0 = "PVR", 1 = "SFD" */
int filename_ext_kind(char *name)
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
void stat5_add(Stat5 *a, Stat5 *b, Stat5 *out)
{
    out->v0 = a->v0 + b->v0;
    out->v1 = a->v1 + b->v1;
    out->v2 = a->v2 + b->v2;
    out->v3 = a->v3 + b->v3;
    out->v4 = a->v4 + b->v4;
}
void stat5_sub(Stat5 *a, Stat5 *b, Stat5 *out)
{
    out->v0 = a->v0 - b->v0;
    out->v1 = a->v1 - b->v1;
    out->v2 = a->v2 - b->v2;
    out->v3 = a->v3 - b->v3;
    out->v4 = a->v4 - b->v4;
}
void gene_calc_stat_bonuses(Stat7 *out, short *mul)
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
void stat7_clamp(Stat7 *s)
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
int item_type_se(int i)
{
    int r;

    switch (item_get_type(i)) {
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
int gene_color(int i)
{
    return D_8C07B3AC[i];
}
int gene_family_color(int i)
{
    return D_8C07B3DC[i];
}

