/* gamedata_04b4b4.c -- translation unit gamedata_04b4b4 (gamedata), 0x8C04B4B4-0x8C04E050, 84 functions.
 * Game data: the party/Mind table (menu_b_8C2EDFB0), story flags, items and the save image.
 * All 85 functions match; one source file (pools and bsr run through the whole range).
 * Workflow: docs/WORKFLOW.md. */
/* link: all */


#include "types.h"

#include <stdio.h>
#include <shinobi.h>

/* the crt string functions are declared here, not through <string.h>: with SHC's <string.h>
 * strcpy becomes the inline helper call (r0/r1), the game calls the library strcpy */
void *memset(void *dst, int c, unsigned long n);
void *memcpy(void *dst, const void *src, unsigned long n);
char *strcpy(char *dst, const char *src);

/* one party character record (62 bytes), menu_b_8C2EDFB0.chars[] */
typedef struct GdChar {
    short id;                    /* 0x00: -1 = empty slot */
    short f02;                   /* 0x02 */
    short f04;                   /* 0x04 */
    short f06;                   /* 0x06 */
    short hpmax;                 /* 0x08 */
    short hp;                    /* 0x0A */
    short mpmax;                 /* 0x0C */
    short mp;                    /* 0x0E */
    short f10;                   /* 0x10 */
    short f12;                   /* 0x12 */
    short v[5];                  /* 0x14 */
    short eq[12];                /* 0x1E */
    short f36;                   /* 0x36 */
    short f38;                   /* 0x38 */
    short f3a;                   /* 0x3A */
    char  f3c;                   /* 0x3C */
} GdChar;                        /* 0x3E */

typedef struct GameData {
    int   f00;                   /* 0x00 */
    short level;                 /* 0x04 */
    short f06;                   /* 0x06 */
    short f08;                   /* 0x08 */
    short f0a;                   /* 0x0A */
    short f0c;                   /* 0x0C */
    short f0e;                   /* 0x0E */
    short f10;                   /* 0x10 */
    short f12;                   /* 0x12 */
    unsigned int exp;            /* 0x14 */
    int   money;                 /* 0x18: g_money */
    short f1c;                   /* 0x1C */
    short f1e;                   /* 0x1E */
    short f20;                   /* 0x20 */
    short f22;                   /* 0x22 */
    unsigned char found[9];      /* 0x24: mind discovered bits (g_mind_discovered) */
    char  pad2d;
    unsigned short count;        /* 0x2E */
    short party[6];              /* 0x30 */
    short reserve[2];            /* 0x3C */
    unsigned char dict[150];     /* 0x40: 4-bit state per dictionary entry */
    GdChar chars[66];            /* 0xD6 */
} GameData;                      /* 0x10D4 */


/* stat block: base stats, deltas, equipment totals */
typedef struct GdStats {
    short f06;                   /* 0x00 */
    short f08;                   /* 0x02 */
    short f0a;                   /* 0x04 */
    short f0c;                   /* 0x06 */
    short f0e;                   /* 0x08 */
    short f10;                   /* 0x0A */
    short f12;                   /* 0x0C */
} GdStats;

/* mind definition record (80 bytes), util_b_8C6F4884[] */
typedef struct MindDef {
    short id;                    /* 0x00 */
    char  pad02[18];
    short f14;                   /* 0x14 */
    short f16;                   /* 0x16 */
    short f18;                   /* 0x18 */
    short f1a;                   /* 0x1A */
    short f1c;                   /* 0x1C */
    short f1e;                   /* 0x1E */
    short f20;                   /* 0x20 */
    short pad22;
    short v[5];                  /* 0x24 */
    short eq[12];                /* 0x2E */
    short f46;                   /* 0x46 */
    short f48;                   /* 0x48 */
    char  pad4a[6];
} MindDef;                       /* 0x50 */


/* sort list entry: index + key (sort_items sorts by key) */
typedef struct GdSortEnt {
    int idx;
    float key;
} GdSortEnt;

extern GameData B_8C2EDFB0;
extern MindDef *util_b_8C6F4884;

/* item definition record (80 bytes), g_itemdata[] */
typedef struct ItemDef {
    char  pad00[0x42];
    short pct;                   /* 0x42: max-HP bonus in percent */
    short f06;                   /* 0x44 */
    short f08;                   /* 0x46 */
    short f0a;                   /* 0x48 */
    short f10;                   /* 0x4A */
    short f12;                   /* 0x4C */
    char  pad4e[2];
} ItemDef;                       /* 0x50 */

extern ItemDef *g_itemdata;

char mind_get_rank(int id);
void gene_calc_stat_bonuses(GdStats *b, short *eq);
void stat7_clamp(GdStats *b);
void gd_equip_stats(short *equip, GdStats *base, GdStats *out);
void sort_items(int first, int n, GdSortEnt *list);
int item_get_flags(int id);
int item_get_type(int id);
int script_get_ctx_param(void);
void format_playtime(char *dst, int time);
extern unsigned char D_8C08B238[];
extern unsigned char D_8C08CFF2[];
extern unsigned char D_8C08D012[];
extern unsigned short D_8C08B248[];
/* screen scale / origin (0x8C08B264) */
/* story flags, game variables and item counts: g_story_flags (0x8C2EF084) */
typedef struct GdFlags {
    unsigned char story[256];    /* 0x000 */
    int gvars[8];                /* 0x100: g_gvars */
    int items[144];              /* 0x120: g_items */
    int f360;                    /* 0x360 */
    int playtime;                /* 0x364: g_play_time */
    int f368;                    /* 0x368 */
    unsigned short bits[64];     /* 0x36C: g_bitflags16 */
    unsigned char f3ec[160];     /* 0x3EC */
} GdFlags;                       /* 0x48C */

extern GdFlags g_story_flags;
extern unsigned int g_options;

/* one Mind in the save image (36 bytes) */
typedef struct SaveChar {
    char id;                     /* 0x00 */
    unsigned char f02;           /* 0x01 */
    unsigned char f04;           /* 0x02 */
    unsigned char f06;           /* 0x03 */
    short hpmax;                 /* 0x04 */
    short hp;                    /* 0x06 */
    short mpmax;                 /* 0x08 */
    short mp;                    /* 0x0A */
    unsigned char f10;           /* 0x0C */
    unsigned char f12;           /* 0x0D */
    char v[5];                   /* 0x0E */
    unsigned char eq[12];        /* 0x13 */
    unsigned char f36;           /* 0x1F */
    unsigned char f38;           /* 0x20 */
    char f3a;                    /* 0x21 */
    char f3c;                    /* 0x22 */
} SaveChar;                      /* 0x24 */

/* GameData in the save image */
typedef struct SaveGame {
    unsigned short f00;          /* 0x00 */
    char level;                  /* 0x02 */
    unsigned char f06;           /* 0x03 */
    unsigned char f08;           /* 0x04 */
    unsigned char f0a;           /* 0x05 */
    short f0c;                   /* 0x06 */
    short f0e;                   /* 0x08 */
    short f10;                   /* 0x0A */
    short f12;                   /* 0x0C */
    unsigned int exp;            /* 0x10 */
    int money;                   /* 0x14 */
    short f1c;                   /* 0x18 */
    short f1e;                   /* 0x1A */
    short f20;                   /* 0x1C */
    short f22;                   /* 0x1E */
    unsigned char found[9];      /* 0x20 */
    unsigned char count;         /* 0x29 */
    char party[6];               /* 0x2A */
    char reserve[2];             /* 0x30 */
    unsigned char dict[150];     /* 0x32 */
    SaveChar chars[66];          /* 0xC8 */
} SaveGame;                      /* 0xA10 */

/* save data block (follows the 0x280-byte VMS file header in the backup image) */
typedef struct SaveFile {
    int playtime;                /* 0x000 */
    char f004;                   /* 0x004 */
    char level;                  /* 0x005 */
    unsigned char option;        /* 0x006 */
    char pad007;
    unsigned char story[256];    /* 0x008 */
    char gvars[8];               /* 0x108 */
    unsigned short items[144];   /* 0x110 */
    unsigned short bits[64];     /* 0x230 */
    unsigned char f2b0[160];     /* 0x2B0 */
    SaveGame game;               /* 0x350 */
} SaveFile;                      /* 0xD60 */

int gd_item_get(int id);
void gd_item_add(int id, int n);
void gd_mind_init_default(int slot, int id);
void gd_found_set(int id);
int gd_mind_find_or_free_slot(int id);
int gd_mind_slot_id(int slot);
int dict_get_raw(int id);
int gd_hp_max(void);
int gd_save_block_count(void);

void gd_init(void)
{
    GdFlags *flags;
    GameData *g;
    char *p;
    int i;

    flags = &g_story_flags;
    memset(flags, 0, sizeof(GdFlags));
    g = &B_8C2EDFB0;
    p = (char *)g;
    for (i = 0; i < sizeof(GameData); i++) {
        p[i] = 0;
    }
    g->level = 1;
    g->f06 = 20;
    g->f08 = 15;
    g->f0a = 10;
    g->f0c = g->f0e = 100;
    g->f10 = 30;
    g->f12 = 30;
    g->count = 2;
    for (i = 0; i < 66; i++) {
        g->chars[i].id = -1;
    }
    g->f1c = -1;
    g->f1e = -1;
    g->f20 = 46;
    g->f22 = -1;
    gd_item_add(g->f20, 1);
    for (i = 0; i < 6; i++) {
        g->party[i] = -1;
    }
    for (i = 0; i < 2; i++) {
        g->reserve[i] = -1;
    }
    g->reserve[0] = g->party[0] = 0;
    g->reserve[1] = g->party[1] = 1;
    gd_mind_init_default(0, 0);
    gd_mind_init_default(1, 7);
}
void gd_set_player_hp_status_exp(int f0e, int f00, int f14)
{
    GameData *g;

    g = &B_8C2EDFB0;
    g->f0e = f0e;
    g->f00 = f00;
    g->exp = f14;
}
void gd_set_player_stats(int level, int f0c, int f06, int f08, int f0a, int f10, int f12)
{
    GameData *g;

    g = &B_8C2EDFB0;
    g->level = level;
    g->f0c = f0c;
    g->f06 = f06;
    g->f08 = f08;
    g->f0a = f0a;
    g->f10 = f10;
    g->f12 = f12;
}
void gd_add_player_stats(GdStats *d)
{
    GameData *g;

    g = &B_8C2EDFB0;
    g->f06 += d->f06;
    g->f08 += d->f08;
    g->f0a += d->f0a;
    g->f10 += d->f10;
    g->f12 += d->f12;
    g->f0c += d->f0c;
}
int gd_is_party_full_health(void)
{
    int unused;
    int i;
    int k;
    GdChar *c;

    if (B_8C2EDFB0.f0e != gd_hp_max()) {
        return 0;
    }
    if (B_8C2EDFB0.f00) {
        return 0;
    }
    for (i = 0; i < B_8C2EDFB0.count; i++) {
        if ((k = B_8C2EDFB0.party[i]) >= 0) {
            c = &B_8C2EDFB0.chars[k];
            if (c->f3a != 0) {
                continue;
            }
            if (c->hp != c->hpmax) {
                return 0;
            }
            if (c->mp != c->mpmax) {
                return 0;
            }
        }
    }
    return 1;
}
/* per-level value table (gd_mind_gene_capacity), levels 1..42 */
const unsigned short D_8C0793C8[42] = {
    12, 14, 16, 18, 20, 22, 25, 28, 32, 36,
    40, 45, 50, 56, 64, 72, 80, 90, 100, 110,
    125, 140, 160, 180, 200, 225, 250, 280, 310, 340,
    370, 400, 430, 460, 500, 550, 600, 675, 750, 850,
    1000, 1188
};
int gd_mind_gene_capacity(void)
{
    int lv;

    lv = B_8C2EDFB0.level;
    if (lv > 42) {
        lv = 42;
    }
    return D_8C0793C8[lv - 1];
}
void gd_mind_init(int slot, int id, short *eq)
{
    GdChar *c;
    MindDef *r;
    int i;
    GdStats st;

    c = &B_8C2EDFB0.chars[slot];
    r = &util_b_8C6F4884[id];
    gd_found_set(id);
    c->id = r->id;
    c->f02 = r->f14;
    c->f04 = r->f16;
    c->f06 = r->f18;
    c->mp = r->f1c;
    c->hp = r->f1a;
    c->f10 = r->f1e;
    c->f12 = r->f20;
    c->f36 = r->f46;
    c->f38 = r->f48;
    c->f3a = 0;
    c->f3c = mind_get_rank(r->id);
    for (i = 0; i < 12; i++) {
        c->eq[i] = eq[i];
    }
    for (i = 0; i < 5; i++) {
        c->v[i] = r->v[i];
    }
    gene_calc_stat_bonuses(&st, eq);
    st.f06 += r->f14;
    if (st.f06 < 0) {
        st.f06 = 0;
    }
    st.f08 += r->f16;
    if (st.f08 < 0) {
        st.f08 = 0;
    }
    st.f0a += r->f18;
    if (st.f0a < 0) {
        st.f0a = 0;
    }
    st.f0c += r->f1a;
    st.f0e += r->f1c;
    stat7_clamp(&st);
    c->f02 = st.f06;
    c->f04 = st.f08;
    c->f06 = st.f0a;
    c->hpmax = c->hp = st.f0c;
    c->mpmax = c->mp = st.f0e;
}
int gd_minds_compact(void)
{
    GdChar *src;
    GdChar *dst;
    int pidx[6];
    int ridx[2];
    int i;
    int n;

    for (i = 0; i < 6; i++) {
        pidx[i] = gd_mind_slot_id(B_8C2EDFB0.party[i]);
    }
    for (i = 0; i < 2; i++) {
        ridx[i] = gd_mind_slot_id(B_8C2EDFB0.reserve[i]);
    }
    dst = src = &B_8C2EDFB0.chars[65];
    n = 0;
    for (i = 0; i < 66; i++) {
        if (src->id != -1) {
            if (dst->id != src->id) {
                *dst = *src;
            }
            dst--;
            n++;
        }
        src--;
    }
    for (i = n; i < 66; i++) {
        dst->id = -1;
        dst--;
    }
    for (i = 0; i < 6; i++) {
        if (pidx[i] >= 0) {
            B_8C2EDFB0.party[i] = gd_mind_find_or_free_slot(pidx[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        if (ridx[i] >= 0) {
            B_8C2EDFB0.reserve[i] = gd_mind_find_or_free_slot(ridx[i]);
        }
    }
    return n;
}
int gd_minds_reorder(GdSortEnt *list, int n)
{
    GdChar *dst;
    int unused;
    int pidx[6];
    int ridx[2];
    GdChar buf[66];
    int i;
    int ret;

    for (i = 0; i < 6; i++) {
        pidx[i] = gd_mind_slot_id(B_8C2EDFB0.party[i]);
    }
    for (i = 0; i < 2; i++) {
        ridx[i] = gd_mind_slot_id(B_8C2EDFB0.reserve[i]);
    }
    for (i = 0; i < 66; i++) {
        buf[i] = B_8C2EDFB0.chars[i];
        B_8C2EDFB0.chars[i].id = -1;
    }
    dst = &B_8C2EDFB0.chars[66 - n];
    ret = 0;
    for (i = 0; i < n; i++) {
        *dst = buf[list[i].idx];
        dst++;
    }
    for (i = 0; i < 6; i++) {
        if (pidx[i] >= 0) {
            B_8C2EDFB0.party[i] = gd_mind_find_or_free_slot(pidx[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        if (ridx[i] >= 0) {
            B_8C2EDFB0.reserve[i] = gd_mind_find_or_free_slot(ridx[i]);
        }
    }
    return ret;
}
void gd_mind_init_default(int slot, int id)
{
    gd_mind_init(slot, id, util_b_8C6F4884[id].eq);
}
void gd_mind_init_genes32(int slot, int id, int *src)
{
    int i;
    short eq[12];

    for (i = 0; i < 12; i++) {
        eq[i] = src[i];
    }
    gd_mind_init(slot, id, eq);
}
void gd_memory_set_from_ids(int *list)
{
    int i;
    int k;

    for (i = 0; i < 6; i++) {
        if ((k = *list) >= 0) {
            B_8C2EDFB0.party[i] = gd_mind_find_or_free_slot(k);
        } else {
            B_8C2EDFB0.party[i] = -1;
        }
        list++;
    }
}
int gd_mind_find_or_free_slot(int id)
{
    GdChar *p;
    int i;
    int free;

    p = B_8C2EDFB0.chars;
    free = -1;
    for (i = 0; i < 66; i++) {
        if (B_8C2EDFB0.chars[i].id == id) {
            return i;
        }
        if (free < 0) {
            if (B_8C2EDFB0.chars[i].id < 0) {
                free = i;
            }
        }
    }
    return free;
}
int gd_mind_is_owned(int id)
{
    int i;

    for (i = 0; i < 66; i++) {
        if (B_8C2EDFB0.chars[i].id == id) {
            return 1;
        }
    }
    return 0;
}
int gd_roster_find_mind_id(int id)
{
    GameData *t;
    int i;
    int unused;
    int k;

    t = &B_8C2EDFB0;
    for (i = 0; i < t->count; i++) {
        k = t->party[i];
        if (k >= 0 && t->chars[k].id == id) {
            return i;
        }
    }
    return -1;
}
int gd_mind_slot_id(int slot)
{
    if (slot < 0) {
        return slot;
    }
    return B_8C2EDFB0.chars[slot].id;
}
int gd_field_pair_find_mind_id(int id)
{
    GameData *t;
    int i;
    int unused;
    int k;

    t = &B_8C2EDFB0;
    for (i = 0; i < 2; i++) {
        k = t->reserve[i];
        if (k >= 0 && t->chars[k].id == id) {
            return i;
        }
    }
    return -1;
}
int gd_field_pair_find_slot(int id)
{
    GameData *t;
    int i;
    int unused;
    int k;

    t = &B_8C2EDFB0;
    for (i = 0; i < 2; i++) {
        if (t->reserve[i] == id) {
            return i;
        }
    }
    return -1;
}
int gd_roster_first_free(void)
{
    GameData *t;
    int i;
    int unused;

    t = &B_8C2EDFB0;
    for (i = 0; i < t->count; i++) {
        if (t->party[i] < 0) {
            return i;
        }
    }
    return -1;
}
int gd_field_pair_first_free(void)
{
    GameData *t;
    int i;
    int unused;

    t = &B_8C2EDFB0;
    for (i = 0; i < 2; i++) {
        if (t->reserve[i] < 0) {
            return i;
        }
    }
    return -1;
}
int gd_mind_gene_sum(int slot)
{
    int i;
    int sum;

    sum = 0;
    for (i = 0; i < 12; i++) {
        sum += B_8C2EDFB0.chars[slot].eq[i];
    }
    return sum;
}
void gd_mind_set_genes(int slot, int *src)
{
    int i;

    for (i = 0; i < 12; i++) {
        B_8C2EDFB0.chars[slot].eq[i] = *src++;
    }
}
void gd_mind_swap_slots(int a, int b)
{
    GdChar tmp;

    tmp = B_8C2EDFB0.chars[a];
    B_8C2EDFB0.chars[a] = B_8C2EDFB0.chars[b];
    B_8C2EDFB0.chars[b] = tmp;
}
void gd_mind_remove_by_id(int id)
{
    GdChar *p;
    int i;
    int j;
    int unused;

    p = B_8C2EDFB0.chars;
    for (i = 0; i < 66; i++) {
        if (B_8C2EDFB0.chars[i].id == id) {
            B_8C2EDFB0.chars[i].id = -1;
            for (j = 0; j < B_8C2EDFB0.count; j++) {
                if (B_8C2EDFB0.party[j] == i) {
                    B_8C2EDFB0.party[j] = -1;
                }
            }
            for (j = 0; j < 2; j++) {
                if (B_8C2EDFB0.reserve[j] == i) {
                    B_8C2EDFB0.reserve[j] = -1;
                }
            }
        }
    }
}
int gd_mind_slot_is_empty(int slot)
{
    if (B_8C2EDFB0.chars[slot].id == -1) {
        return 1;
    }
    return 0;
}
int gd_mind_needs_hp_heal(int slot)
{
    GdChar *c;

    if (slot < 0) {
        return 0;
    }
    c = &B_8C2EDFB0.chars[slot];
    if (c->f3a == 0 && c->hp < c->hpmax) {
        return 1;
    }
    return 0;
}
int gd_mind_needs_mp_heal(int slot)
{
    GdChar *c;

    if (slot < 0) {
        return 0;
    }
    c = &B_8C2EDFB0.chars[slot];
    if (c->f3a == 0 && c->mp < c->mpmax) {
        return 1;
    }
    return 0;
}
int gd_mind_is_dead(int slot)
{
    GdChar *c;

    if (slot < 0) {
        return 0;
    }
    c = &B_8C2EDFB0.chars[slot];
    if (c->f3a == 1) {
        return 1;
    }
    return 0;
}
int gd_roster_dead_count(void)
{
    int i;
    int k;
    int n;

    n = 0;
    for (i = 0; i < B_8C2EDFB0.count; i++) {
        if ((k = B_8C2EDFB0.party[i]) >= 0 && B_8C2EDFB0.chars[k].f3a == 1) {
            n++;
        }
    }
    return n;
}
int gd_mind_owned_count(void)
{
    int i;
    int n;

    n = 0;
    for (i = 0; i < 66; i++) {
        if (B_8C2EDFB0.chars[i].id >= 0) {
            n++;
        }
    }
    return n;
}
float gd_mind_hp_ratio(int slot)
{
    return (float)B_8C2EDFB0.chars[slot].hp / B_8C2EDFB0.chars[slot].hpmax;
}
float gd_mind_mp_ratio(int slot)
{
    return (float)B_8C2EDFB0.chars[slot].mp / B_8C2EDFB0.chars[slot].mpmax;
}
void gd_mind_get_stats(int slot, GdStats *out)
{
    GdChar *c;

    c = &B_8C2EDFB0.chars[slot];
    out->f06 = c->f02;
    out->f08 = c->f04;
    out->f0a = c->f06;
    out->f0c = c->hpmax;
    out->f0e = c->mpmax;
}
int gd_mind_ability_count(int slot)
{
    int i;
    int n;
    GdChar *c;

    c = &B_8C2EDFB0.chars[slot];
    n = 0;
    for (i = 0; i < 5; i++) {
        if (c->v[i] >= 0) {
            n++;
        }
    }
    return n;
}
void gd_mind_compact_abilities(int slot)
{
    int i;
    int n;
    GdChar *src;
    GdChar *dst;

    dst = src = &B_8C2EDFB0.chars[slot];
    n = 0;
    for (i = 0; i < 5; i++) {
        if (src->v[i] >= 0) {
            dst->v[n++] = src->v[i];
        }
    }
    for (i = n; i < 5; i++) {
        dst->v[i] = -1;
    }
}
void gd_mind_sort_abilities(int slot)
{
    int i;
    int k;
    GdChar *c;
    GdSortEnt ent[5];

    c = &B_8C2EDFB0.chars[slot];
    for (i = 0; i < 5; i++) {
        if ((k = c->v[i]) < 0) {
            k = 999;
        }
        ent[i].key = k;
    }
    sort_items(0, 5, ent);
    for (i = 0; i < 5; i++) {
        if ((k = ent[i].key) == 999) {
            k = -1;
        }
        c->v[i] = k;
    }
}
int gd_mind_has_ability(int slot, int id)
{
    GdChar *c;
    int i;

    c = &B_8C2EDFB0.chars[slot];
    for (i = 0; i < 5; i++) {
        if (c->v[i] == id) {
            return 1;
        }
    }
    return 0;
}
void gd_mind_set_dead(int slot, int val)
{
    int unused;
    GdChar *c;

    c = &B_8C2EDFB0.chars[slot];
    c->f3a = val;
}
int gd_mind_get_dead(int slot)
{
    return B_8C2EDFB0.chars[slot].f3a;
}
void gd_mind_set_hp_mp(int slot, int hp, int mp)
{
    int unused;
    GdChar *c;

    c = &B_8C2EDFB0.chars[slot];
    c->hp = hp;
    c->mp = mp;
}
void gd_found_set(int id)
{
    int byte;
    int bit;

    byte = id / 8;
    bit = id % 8;
    B_8C2EDFB0.found[byte] |= 1 << bit;
}
void gd_found_clear(int id)
{
    int byte;
    int bit;

    byte = id / 8;
    bit = id % 8;
    B_8C2EDFB0.found[byte] &= ~(1 << bit);
}
int gd_found_test(int id)
{
    int byte;
    int bit;

    if (id >= 66 || id < 0) {
        return 0;
    }
    byte = id / 8;
    bit = 1 << id % 8;
    if (B_8C2EDFB0.found[byte] & bit) {
        return 1;
    }
    return 0;
}
void gd_mind_stat_grades(GdChar *c, char *out)
{
    int d;
    char tbl[8] = "FEDCBAS";

    d = 37;
    *out++ = tbl[c->f02 / d];
    *out++ = tbl[c->f04 / d];
    *out++ = tbl[c->f06 / d];
    d = 143;
    *out++ = tbl[c->hpmax / d];
    d = 143;
    *out++ = tbl[c->mpmax / d];
    *out++ = ' ';
    d = (c->f02 + c->f04 + c->f06 + c->hpmax + c->mpmax) / 395;
    *out++ = tbl[d];
    *out = 0;
}
/* total-stat thresholds for the overall grade (gd_mind_overall_grade) */
const int D_8C079424[7] = {
    224, 332, 469, 707, 1142, 1999, 9999
};
int gd_mind_overall_grade(GdChar *c)
{
    int i;
    int sum;

    sum = 0;
    sum += c->f02;
    sum += c->f04;
    sum += c->f06;
    sum += c->hpmax;
    sum += c->mpmax;
    for (i = 0; ; i++) {
        if (sum <= D_8C079424[i]) {
            break;
        }
    }
    return i;
}
void gd_mind_total_grade(GdChar *c, char *out)
{
    char tbl[8] = "FEDCBAS";

    *out++ = tbl[gd_mind_overall_grade(c)];
    *out = 0;
}
void gd_clamp_player_stat_deltas(GdStats *d)
{
    GameData *g;
    int lim;

    g = &B_8C2EDFB0;
    lim = 255 - B_8C2EDFB0.f06;
    if (lim < d->f06) {
        d->f06 = lim;
    }
    lim = 255 - B_8C2EDFB0.f08;
    if (lim < d->f08) {
        d->f08 = lim;
    }
    lim = 255 - B_8C2EDFB0.f0a;
    if (lim < d->f0a) {
        d->f0a = lim;
    }
    lim = 999 - B_8C2EDFB0.f0c;
    if (lim < d->f0c) {
        d->f0c = lim;
    }
}
void gd_cells_get_all(short *out)
{
    int i;

    for (i = 0; i < 12; i++) {
        *out++ = gd_item_get(i + 111);
    }
}
void gd_cells_add_all(short *in)
{
    int i;

    for (i = 0; i < 12; i++) {
        gd_item_add(i + 111, *in++);
    }
}
int gd_bitflag16_test(int idx, int bit)
{
    if (idx < 0 || idx >= 64) {
        return 0;
    }
    if (g_story_flags.bits[idx] & 1 << bit) {
        return 1;
    }
    return 0;
}
int gd_item_get(int id)
{
    return g_story_flags.items[id];
}
void gd_item_set(int id, int n)
{
    g_story_flags.items[id] = n;
}
int gd_var_get(int id)
{
    return g_story_flags.gvars[id];
}
void gd_var_set(int id, int v)
{
    g_story_flags.gvars[id] = v;
}
void gd_item_add(int id, int n)
{
    int flags;
    int k;
    int max;

    flags = item_get_flags(id);
    k = id;
    if (id >= 144) {
        return;
    }
    g_story_flags.items[k] += n;
    if (!(flags & 8)) {
        if (g_story_flags.items[k] >= 1) {
            g_story_flags.items[k] = 1;
        }
    }
    if (g_story_flags.items[k] < 0) {
        g_story_flags.items[k] = 0;
    } else {
        if (id >= 111 && id < 123) {
            max = 999;
        } else {
            max = 99;
        }
        if (g_story_flags.items[k] > max) {
            g_story_flags.items[k] = max;
        }
    }
}
void gd_item_consume(int id)
{
    if (item_get_flags(id) & 16) {
        gd_item_add(id, -1);
    }
}
int gd_player_add_hp_pct(int pct)
{
    int unused;
    int max;

    max = gd_hp_max();
    pct = pct * max / 100;
    B_8C2EDFB0.f0e += pct;
    if (B_8C2EDFB0.f0e > 999) {
        B_8C2EDFB0.f0e = 999;
    } else if (B_8C2EDFB0.f0e < 0) {
        B_8C2EDFB0.f0e = 0;
    }
    if (B_8C2EDFB0.f0e > max) {
        B_8C2EDFB0.f0e = max;
    }
    return pct;
}
void gd_unit_add_hp(int slot, int n)
{
    if (slot < 0) {
        return;
    }
    if (slot == 999) {
        B_8C2EDFB0.f0e += n;
        if (B_8C2EDFB0.f0e > gd_hp_max()) {
            B_8C2EDFB0.f0e = gd_hp_max();
        } else if (B_8C2EDFB0.f0e < 0) {
            B_8C2EDFB0.f0e = 0;
        }
    } else {
        B_8C2EDFB0.chars[slot].hp += n;
        if (B_8C2EDFB0.chars[slot].hp > B_8C2EDFB0.chars[slot].hpmax) {
            B_8C2EDFB0.chars[slot].hp = B_8C2EDFB0.chars[slot].hpmax;
        } else if (B_8C2EDFB0.chars[slot].hp < 0) {
            B_8C2EDFB0.chars[slot].hp = 0;
        }
    }
}
int gd_unit_is_hp_full(int slot)
{
    if (slot < 0) {
        return 0;
    }
    if (slot == 999) {
        if (B_8C2EDFB0.f0e == gd_hp_max()) {
            return 1;
        }
    } else if (B_8C2EDFB0.chars[slot].hp == B_8C2EDFB0.chars[slot].hpmax) {
        return 1;
    }
    return 0;
}
void gd_mind_add_mp(int slot, int n)
{
    B_8C2EDFB0.chars[slot].mp += n;
    if (B_8C2EDFB0.chars[slot].mp > B_8C2EDFB0.chars[slot].mpmax) {
        B_8C2EDFB0.chars[slot].mp = B_8C2EDFB0.chars[slot].mpmax;
    } else if (B_8C2EDFB0.chars[slot].mp < 0) {
        B_8C2EDFB0.chars[slot].mp = 0;
    }
}
int gd_mind_is_mp_full(int slot)
{
    if (slot < 0) {
        return 0;
    }
    if (B_8C2EDFB0.chars[slot].mp == B_8C2EDFB0.chars[slot].mpmax) {
        return 1;
    }
    return 0;
}
void gd_money_add(int n)
{
    B_8C2EDFB0.money += n;
    if (B_8C2EDFB0.money < 0) {
        B_8C2EDFB0.money = 0;
    } else if (B_8C2EDFB0.money > 9999999) {
        B_8C2EDFB0.money = 9999999;
    }
}
void gd_exp_add(int n)
{
    B_8C2EDFB0.exp += n;
    if (B_8C2EDFB0.exp < 0) {
        B_8C2EDFB0.exp = 0;
    } else if (B_8C2EDFB0.exp > 99999) {
        B_8C2EDFB0.exp = 99999;
    }
}
int gd_is_item_equipped(int id)
{
    GameData *g;

    g = &B_8C2EDFB0;
    if (g->f1c == id || g->f1e == id || g->f20 == id || g->f22 == id) {
        return 1;
    }
    return 0;
}
int gd_equip_toggle(int id)
{
    GameData *g;
    int max;
    int ret;

    g = &B_8C2EDFB0;
    ret = 1;
    switch (item_get_type(id)) {
    case 10:
        if (g->f1c == id) {
            g->f1c = -1;
            ret = 0;
        } else {
            g->f1c = id;
        }
        break;
    case 11:
        if (g->f1e == id) {
            g->f1e = -1;
            ret = 0;
        } else {
            g->f1e = id;
        }
        break;
    case 12:
        if (g->f20 == id) {
            g->f20 = -1;
            ret = 0;
        } else {
            g->f20 = id;
        }
        break;
    case 13:
        if (g->f22 == id) {
            g->f22 = -1;
            ret = 0;
        } else {
            g->f22 = id;
        }
        break;
    }
    max = gd_hp_max();
    if (g->f0e > max) {
        g->f0e = max;
    }
    return ret;
}
void gd_equip_get_all(short *out)
{
    GameData *g;

    g = &B_8C2EDFB0;
    out[0] = g->f1c;
    out[1] = g->f1e;
    out[2] = g->f20;
    out[3] = g->f22;
}
void gd_equip_set(int id)
{
    GameData *g;
    int max;

    g = &B_8C2EDFB0;
    switch (item_get_type(id)) {
    case 10:
        g->f1c = id;
        break;
    case 11:
        g->f1e = id;
        break;
    case 12:
        g->f20 = id;
        break;
    case 13:
        g->f22 = id;
        break;
    }
    max = gd_hp_max();
    if (g->f0e > max) {
        g->f0e = max;
    }
}
void gd_player_get_base_stats(GdStats *out)
{
    GameData *g;

    g = &B_8C2EDFB0;
    out->f0c = g->f0c;
    out->f06 = g->f06;
    out->f08 = g->f08;
    out->f0a = g->f0a;
    out->f10 = g->f10;
    out->f12 = g->f12;
}
int gd_hp_max(void)
{
    GdStats base;
    GdStats total;
    short equip[4];

    gd_player_get_base_stats(&base);
    gd_equip_get_all(equip);
    gd_equip_stats(equip, &base, &total);
    return total.f0c;
}
void gd_equip_preview_set(short *equip, int id)
{
    switch (item_get_type(id)) {
    case 10:
        equip[0] = id;
        break;
    case 11:
        equip[1] = id;
        break;
    case 12:
        equip[2] = id;
        break;
    case 13:
        equip[3] = id;
        break;
    }
}
void gd_equip_prune_missing(void)
{
    GameData *g;
    int k;

    g = &B_8C2EDFB0;
    k = g->f1c;
    if (k != -1) {
        if (!gd_item_get(k)) {
            g->f1c = -1;
        }
    }
    k = g->f1e;
    if (k != -1) {
        if (!gd_item_get(k)) {
            g->f1e = -1;
        }
    }
    k = g->f20;
    if (k != -1) {
        if (!gd_item_get(k)) {
            g->f20 = -1;
        }
    }
    k = g->f22;
    if (k != -1) {
        if (!gd_item_get(k)) {
            g->f22 = -1;
        }
    }
}
void gd_equip_stats(short *equip, GdStats *base, GdStats *out)
{
    ItemDef *item;
    short *p;
    short id;
    short unused;
    int i;
    int pct;

    *out = *base;
    pct = 0;
    p = equip;
    for (i = 0; i < 4; i++) {
        if ((id = *p++) != -1) {
            item = &g_itemdata[id];
            pct += item->pct;
            out->f06 += item->f06;
            out->f08 += item->f08;
            out->f0a += item->f0a;
            out->f10 += item->f10;
            out->f12 += item->f12;
        }
    }
    out->f0c += out->f0c * pct / 100;
    if (out->f06 > 255) {
        out->f06 = 255;
    }
    if (out->f08 > 255) {
        out->f08 = 255;
    }
    if (out->f0a > 255) {
        out->f0a = 255;
    }
    if (out->f10 > 255) {
        out->f10 = 255;
    }
    if (out->f12 > 255) {
        out->f12 = 255;
    }
    if (out->f0c > 999) {
        out->f0c = 999;
    }
}
void gd_equip_bonuses(short *equip, GdStats *out)
{
    ItemDef *item;
    short *p;
    short id;
    short unused;
    int i;
    int pct;

    memset(out, 0, sizeof(GdStats));
    pct = 0;
    p = equip;
    for (i = 0; i < 4; i++) {
        if ((id = *p++) != -1) {
            item = &g_itemdata[id];
            out->f0c += item->pct;
            out->f06 += item->f06;
            out->f08 += item->f08;
            out->f0a += item->f0a;
            out->f10 += item->f10;
            out->f12 += item->f12;
        }
    }
    stat7_clamp(out);
}
void *gd_party_name_level(void *buf)
{
    SaveFile *save;
    GdFlags *flags;
    GameData *gd;
    GdChar *src;
    SaveGame *sg;
    SaveChar *dst;
    BUS_BACKUPFILEHEADER bh;
    int i;
    int j;
    void *out;
    char tmp[32];

    save = syMalloc(sizeof(SaveFile));
    flags = &g_story_flags;
    gd = &B_8C2EDFB0;
    save->playtime = flags->playtime;
    save->f004 = flags->f368;
    save->level = gd->level;
    save->option = g_options;
    for (i = 0; i < 256; i++) {
        save->story[i] = flags->story[i];
    }
    for (i = 0; i < 8; i++) {
        save->gvars[i] = flags->gvars[i];
    }
    for (i = 0; i < 144; i++) {
        save->items[i] = flags->items[i];
    }
    for (i = 0; i < 64; i++) {
        save->bits[i] = flags->bits[i];
    }
    for (i = 0; i < 160; i++) {
        save->f2b0[i] = flags->f3ec[i];
    }
    sg = &save->game;
    sg->f00 = gd->f00;
    sg->level = gd->level;
    sg->f06 = gd->f06;
    sg->f08 = gd->f08;
    sg->f0a = gd->f0a;
    sg->f0c = gd->f0c;
    sg->f0e = gd->f0e;
    sg->f10 = gd->f10;
    sg->f12 = gd->f12;
    sg->exp = gd->exp;
    sg->money = gd->money;
    sg->f1c = gd->f1c;
    sg->f1e = gd->f1e;
    sg->f20 = gd->f20;
    sg->f22 = gd->f22;
    for (i = 0; i < 9; i++) {
        sg->found[i] = gd->found[i];
    }
    sg->count = gd->count;
    for (i = 0; i < 6; i++) {
        sg->party[i] = gd->party[i];
    }
    for (i = 0; i < 2; i++) {
        sg->reserve[i] = gd->reserve[i];
    }
    for (i = 0; i < 150; i++) {
        sg->dict[i] = gd->dict[i];
    }
    src = gd->chars;
    dst = sg->chars;
    for (i = 0; i < 66; i++) {
        dst->id = src->id;
        dst->f02 = src->f02;
        dst->f04 = src->f04;
        dst->f06 = src->f06;
        dst->hpmax = src->hpmax;
        dst->hp = src->hp;
        dst->mpmax = src->mpmax;
        dst->mp = src->mp;
        dst->f10 = src->f10;
        dst->f12 = src->f12;
        for (j = 0; j < 5; j++) {
            dst->v[j] = src->v[j];
        }
        for (j = 0; j < 12; j++) {
            dst->eq[j] = src->eq[j];
        }
        dst->f36 = src->f36;
        dst->f38 = src->f38;
        dst->f3a = src->f3a;
        dst->f3c = src->f3c;
        src++;
        dst++;
    }
    memset(&bh, 0, sizeof(bh));
    sprintf(tmp, "Lv%02d ", gd->level);
    format_playtime(tmp + 5, g_story_flags.playtime);
    strcpy(bh.vms_comment, tmp);
    strcpy(bh.btr_comment, "\x83\x66\x83\x58\x83\x73\x83\x8A\x83\x41"); /* "deSPIRIA" in katakana (SJIS) */
    memcpy(bh.game_name, D_8C08B238, 16);
    bh.icon_palette = D_8C08CFF2;
    bh.icon_data = D_8C08D012;
    bh.icon_num = 1;
    bh.icon_speed = 1;
    bh.visual_data = 0;
    bh.visual_type = 0;
    bh.save_data = save;
    bh.save_size = sizeof(SaveFile);
    if (buf == 0) {
        out = syMalloc(gd_save_block_count() * 512);
    } else {
        out = buf;
    }
    buMakeBackupFileImage(out, &bh);
    syFree(save);
    return out;
}
void gd_save_image_load(char *buf)
{
    GdFlags *flags;
    GameData *gd;
    SaveFile *save;
    GdChar *dst;
    SaveGame *sg;
    SaveChar *src;
    int i;
    int j;

    save = (SaveFile *)(buf + 0x280);
    flags = &g_story_flags;
    gd = &B_8C2EDFB0;
    flags->playtime = save->playtime;
    flags->f368 = save->f004;
    g_options = save->option;
    for (i = 0; i < 256; i++) {
        flags->story[i] = save->story[i];
    }
    for (i = 0; i < 144; i++) {
        flags->items[i] = save->items[i];
    }
    for (i = 0; i < 64; i++) {
        flags->bits[i] = save->bits[i];
    }
    for (i = 0; i < 160; i++) {
        flags->f3ec[i] = save->f2b0[i];
    }
    sg = &save->game;
    gd->f00 = sg->f00;
    gd->level = sg->level;
    gd->f06 = sg->f06;
    gd->f08 = sg->f08;
    gd->f0a = sg->f0a;
    gd->f0c = sg->f0c;
    gd->f0e = sg->f0e;
    gd->f10 = sg->f10;
    gd->f12 = sg->f12;
    gd->exp = sg->exp;
    gd->money = sg->money;
    gd->f1c = sg->f1c;
    gd->f1e = sg->f1e;
    gd->f20 = sg->f20;
    gd->f22 = sg->f22;
    for (i = 0; i < 9; i++) {
        gd->found[i] = sg->found[i];
    }
    gd->count = sg->count;
    for (i = 0; i < 6; i++) {
        gd->party[i] = sg->party[i];
    }
    for (i = 0; i < 2; i++) {
        gd->reserve[i] = sg->reserve[i];
    }
    for (i = 0; i < 150; i++) {
        gd->dict[i] = sg->dict[i];
    }
    dst = gd->chars;
    src = sg->chars;
    for (i = 0; i < 66; i++) {
        dst->id = src->id;
        dst->f02 = src->f02;
        dst->f04 = src->f04;
        dst->f06 = src->f06;
        dst->hpmax = src->hpmax;
        dst->hp = src->hp;
        dst->mpmax = src->mpmax;
        dst->mp = src->mp;
        dst->f10 = src->f10;
        dst->f12 = src->f12;
        for (j = 0; j < 5; j++) {
            dst->v[j] = src->v[j];
        }
        for (j = 0; j < 12; j++) {
            dst->eq[j] = src->eq[j];
        }
        dst->f36 = src->f36;
        dst->f38 = src->f38;
        dst->f3a = src->f3a;
        dst->f3c = src->f3c;
        dst++;
        src++;
    }
}
int gd_save_block_count(void)
{
    return buCalcBackupFileSize(1, 0, 3424);
}
int dict_get_raw(int id)
{
    int v;

    v = B_8C2EDFB0.dict[id / 2];
    if (!(id & 1)) {
        v >>= 4;
    }
    return v & 15;
}
void dict_set_state(int id, char st)
{
    int unused;
    int v;

    v = B_8C2EDFB0.dict[id / 2];
    if (!(id & 1)) {
        st <<= 4;
        v &= 15;
    } else {
        v &= 240;
    }
    B_8C2EDFB0.dict[id / 2] = v | st;
}
int dict_get_level(int id)
{
    return dict_get_raw(id) & 3;
}
int dict_get_state(int id)
{
    return dict_get_raw(id) & 7;
}
int dict_has_alt_image(int id)
{
    return dict_get_raw(id) & 4;
}
int dict_is_unread(int id)
{
    return dict_get_raw(id) & 8;
}
void dict_clear_unread(int id)
{
    dict_set_state(id, dict_get_raw(id) & ~8);
}
int gd_has_area_map(void)
{
    int k;

    k = D_8C08B248[script_get_ctx_param()];
    if (k == 999) {
        return 0;
    }
    if (gd_item_get(k)) {
        return 1;
    }
}
