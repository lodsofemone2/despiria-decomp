/* battle_ai_06d3d4.c -- translation unit battle_ai_06d3d4 (battle_ai), 0x8C06D3D4-0x8C06E638, 31 functions:
 * the battle AI script commands (sc_ai_*). Split from script_get_string.c in map pass 5: that file
 * ends after battle_ai_post_cmd (its second pool is dumped after its own rts only at a file end).
 * Workflow: docs/WORKFLOW.md. */
/* link: all */

#include "types.h"
#include "task.h"


/* one glyph quad for a typed-text object (32 bytes) */
typedef struct Glyph {
    float x0;                    /* 0x00 */
    float y0;                    /* 0x04 */
    float x1;                    /* 0x08 */
    float y1;                    /* 0x0C */
    float uv[4];                 /* 0x10: font_glyph_uv */
} Glyph;

typedef struct Rect {
    int x, y, w, h;
} Rect;

/* sprite parameters of a portrait effect (FxWork.u.spr) */
typedef struct FxSprite {
    short w, h;                  /* 0x00 */
    short cx, cy;                /* 0x04 */
    short u, v;                  /* 0x08 */
    short uw, vh;                /* 0x0C */
    short slot;                  /* 0x10 */
    short f12;                   /* 0x12 */
} FxSprite;

/* portrait effect work, script_fx_attach */
typedef struct FxWork {
    int pad00[2];
    int f08;                     /* 0x08 */
    union {
        FxSprite spr;            /* 0x0C: types 1, 2 */
        struct {
            int x, y;            /* 0x0C: type 3 (move) */
            int dx, dy;          /* 0x14 */
            int f1c;             /* 0x1C */
        } mv;
    } u;
    int f20;                     /* 0x20 */
    int f24;                     /* 0x24 */
    int f28;                     /* 0x28 */
    int f2c;                     /* 0x2C */
    int f30;                     /* 0x30 */
    int ang[5];                  /* 0x34 */
} FxWork;

/* popup_text_create's argument */
typedef struct PopupText {
    char *text;                  /* 0x00 */
    short win;                   /* 0x04 */
    short vertical;              /* 0x06 */
} PopupText;  /* frame counter (random seed) */
extern int battle_b_8C2EB9E0;
extern int battle_b_8C2EB9D8;    /* enemy group */
extern void *B_8C2EB9DC;         /* enemy message text */
/* AI candidate lists (-1 terminated) and their lengths: one struct at 8C452950 */
typedef struct AiLists {
    short l950[6];
    short l95c[3];
    short l962[3];
    short l968[7];
    short l976[7];
    short l984[7];
    short l992[7];
    short n9a0;
    short n9a2;
    short n9a4;
    short n9a6;
    short n9a8;
} AiLists;
extern AiLists battle_b_8C452950;       /* AI command names (from 130) */
extern char *D_8C08C244[];       /* AI error messages */
extern short B_8C2EC6F8;         /* battle turn */
typedef struct AiState {
    unsigned int flags[2];       /* 8C2EBA38: 64 flags */
    unsigned char vars[16];      /* 8C2EBA40 */
} AiState;

extern AiState B_8C2EBA38;
extern int B_8C452A34;           /* AI iterator: position */
extern int B_8C452A38;           /* target set */
extern int B_8C452A3C;

typedef struct Rgba8 {
    unsigned char r, g, b, a;
} Rgba8;

/* print_text_desc's descriptor */
typedef struct TextDesc {
    float x;                     /* 0x00 */
    float y;                     /* 0x04 */
    float z;                     /* 0x08 */
    int f0c;                     /* 0x0C */
    u32 col;                     /* 0x10 */
    int f14;                     /* 0x14 */
} TextDesc;

typedef struct MsgWin {
    Task *task;                  /* 0x00 */
    Task *task2;                 /* 0x04 */
} MsgWin;

/* SC01 file header: offsets from the file start */
typedef struct ScHeader {
    char magic[4];               /* 0x00 'SC01' */
    int code;                    /* 0x04 */
    int f08;                     /* 0x08 */
    int labels;                  /* 0x0C */
    int str_index;               /* 0x10 */
    int str_data;                /* 0x14 */
} ScHeader;

/* a battle-AI candidate (8 bytes): lists of 9 filled by battle_ai_collect_cands / battle_ai_score_candidates */
typedef struct AiCand {
    int id;                      /* 0x00: -1 ends the list */
    float d;                     /* 0x04 */
} AiCand;

extern AiCand sc_b_8C4529AC[];   /* AI iterator candidates */

/* battle unit (0x194 bytes), battle_unit_by_ai_id */
typedef struct BtlUnit {
    char pad000[0x0C];
    short f0c, f0e, f10;         /* 0x00C */
    short pad012[6];
    short f1e, f20, f22;         /* 0x01E */
    short pad024[55];
    short f92;                   /* 0x092 */
    short pad094[20];
    short fbc;                   /* 0x0BC */
    short pad0be[19];
    short fe4;                   /* 0x0E4 */
    short pad0e6;
    short fe8;                   /* 0x0E8 */
    short pad0ea[11];
    short f100, f102, f104, f106; /* 0x100 */
} BtlUnit;

/* enemy table entry (44 bytes), *battle_b_8C6F4888 */
typedef struct EnemyData {
    char pad00[0x12];
    short f12;                   /* 0x12 */
    short f14;                   /* 0x14 */
    short f16;
    short f18;                   /* 0x18 */
    short f1a;                   /* 0x1A */
    short f1c;                   /* 0x1C */
    char pad1e[0x2C - 0x1E];
} EnemyData;

/* ability table entry (88 bytes), *g_abidata */
typedef struct AbiData {
    char pad00[0x14];
    short f14;                   /* 0x14 */
    short f16;                   /* 0x16 */
    char pad18[0x3A - 0x18];
    short f3a;                   /* 0x3A */
    short pad3c[2];
    short f40;                   /* 0x40 */
    short f42;                   /* 0x42 */
    char pad44[0x54 - 0x44];
    short f54;                   /* 0x54 */
    short pad56;
} AbiData;

extern EnemyData *battle_b_8C6F4888;
extern AbiData *g_abidata;

/* script context (0x4CC bytes), include/script.h ScriptCtx */
typedef struct Script {
    short event;                 /* 0x000 */
    short entry;                 /* 0x002 */
    struct ScHeader *file;       /* 0x004: the loaded SC01 file */
    short *pc;                   /* 0x008 */
    void *labels;                /* 0x00C */
    unsigned short *code;        /* 0x010 */
    void *f014;                  /* 0x014 */
    unsigned short *str_index;   /* 0x018 */
    unsigned short *str_data;    /* 0x01C */
    int var[10];                 /* 0x020: v9 = command result */
    char pad048[0x60 - 0x48];
    int args[64];                /* 0x060 */
    int argc;                    /* 0x160 */
    int flags;                   /* 0x164: bit0 wait, bit1 yield */
    short f168;                  /* 0x168 */
    short f16a[2];
    short f16e[257];             /* 0x16E */
    int f370;                    /* 0x370 */
    unsigned int cmd_step;       /* 0x374 */
    unsigned short area;         /* 0x378 */
    short pad37a;
    int work[4];                 /* 0x37C: per-command counters, [0] wait */
    Task *portrait[8];           /* 0x38C */
    MsgWin msgwin[8];            /* 0x3AC */
    Task *bg;                    /* 0x3EC: background model */
    Task *choice;                /* 0x3F0 */
    Task *fade;                  /* 0x3F4: screen fade task */
    Task *letterbox;             /* 0x3F8 */
    struct { short x, y; } slot_pos[50]; /* 0x3FC: 1/256 of the map */
    int ctx_param;               /* 0x4C4 */
    int f4c8;                    /* 0x4C8 */
} Script;
Task *task_create(int prio, int size, int a, int b, int c, int d, int e, int f);
void gd_var_set(int var, int value);
void levelup_bounce_text_spawn(Vec3f *pos, char *s, unsigned int col, int frames);
int sprintf(char *buf, const char *fmt, ...);
void text_measure(void *text, int *w, int *h);
void script_box_center_pos(short w, short h, short *pos);
int tex_slot_load_afs(int afs, int entry, int slot);
void se_play_on(short id, int ch);
void bgm_play(int id, int ch);
void bgm_volume_fade(int ch, int vol, int frames);
void bgm_set_volume(int ch, int vol);
void se_set_repeat(short ch, int a, int b);
void se_set_random_pan(short ch, int a, int b);
void se_set_random_pitch(short ch, int a, int b);
void se_set_pan(short ch, int a, int b);
void se_set_vol(short ch, int a, int b);
void se_set_pitch(short ch, int a, int b);
void letterbox_open(Task *t, int frames, int a, int b);
void letterbox_close(Task *t, int frames);
void print_text_c(char *s, int x, int y, int a, int col);
void menu_draw_framed_box(int *rect, int a, u32 c0, u32 c1, u32 c2, u32 c3);
int print_text_wrapped_center(void *s, int x, int y, int a, int b, unsigned int col, int width);
void menu_draw_framed_rect_z(Rect *rect, float z, int style, unsigned int col);
int font_glyph_uv(int font, char *p, Glyph *g);
void saveload_get_savepoint_event(int slot, short *event, short *entry);
void menu_draw_scaled_box_z(int *rect, float z, int style, u32 col, float scale);
void print_text_desc(void *s, TextDesc *desc);
int random_range(int lo, int hi);
void tex_upload_from_file(char *buf, int type, int slot, int b);
char *strcpy(char *dst, const char *src);
void path_set_char_before_ext(char *s, char c);
int file_load_name(int afs, char *name, void *dest, int size, int param);
int file_load_afs(int afs, int entry, void *dest, int size, int param);
int tex_slot_load_file(int file, char *name, int slot);
void movie_set_video_sw(int a, int b);
int movie_play_file(int ch, int file, char *name);
int movie_play_afs(int ch, int afs, int entry, char *name);
void movie_set_no_skip(int ch, int a);
void movie_set_destroy_on_end(int ch, int a);
void movie_set_loop(int ch, int a);
void field_turn_to(Task *t, float angle, int speed);
void fade_set_rect(Task *t, float *rect);
void fade_retarget(Task *t, int frames, int r, int g, int b, int a);
int model_slot_load0(int id, int a);
Task *model_create(float scale, int a, Vec3f pos);
void gd_mind_init_default(int slot, int id);
unsigned int color_lerp_packed(unsigned int a, unsigned int b, float t);
void sys_set_color_clamp(int a, int b);
FxWork *script_fx_attach(Task *t, int type);
int rand(void);
void script_ctx_init(Script *sc, int id);
int battle_ai_own_leader(int id);
int battle_ai_opp_leader(int id);
int battle_ai_usable_ability(int id, int i);
int ability_can_afford_mp(int c, int grp);
int battle_ai_unit_status(int id);
int battle_ai_collect_cands(int set, AiCand *dst);
void battle_ai_score_candidates(int mode, AiCand *list);
void sort_items(int a, int b, AiCand *pos);
void battle_ai_set_action_kind(int kind);
void battle_ai_set_action_args(int tgt, int a);
int battle_ai_get_actor(void);
void battle_ai_set_action_target(int x);
int battle_ai_unit_hp_pct(int i);
int battle_ai_unit_mp_pct(int i);
int battle_ai_unit_damage_taken(int i);
void error_report(int level, char *msg);
BtlUnit *battle_unit_by_ai_id(int unit);
int enemy_get_attack_id(int group, int i);
int enemy_get_held_item(int group, int i);
int item_get_ability(int idx);
int ability_get_kind(int c);
short ability_get_power(int c);
int battle_can_use_ability(int i, int state);
void battle_ai_find_status(Script *sc, short *list);
int battle_ai_unit_is_dead(int i);
void rgba_to_bytes(int src, Rgba8 *col);
void popup_text_create(PopupText *pt, int x, int y);
void popup_text_set_def(int a, int b, int c, int d, int e, int f);

void *script_get_string(Script *sc, int i);

void battle_ai_find_status(Script *sc, short *list)
{
    int c;
    int last;
    int n;
    int unused;

    n = 0;
    while ((c = *list++) != -1) {
        if (battle_ai_unit_status(c)) {
            n++;
            last = c;
        }
    }
    if (n) {
        sc->var[9] = battle_ai_unit_status(last);
        sc->var[8] = last;
        sc->var[7] = n;
    } else {
        sc->var[9] = 0;
    }
}

void battle_ai_pick_best_unit(Script *sc, int a, int b)
{
    int res;
    int d;
    AiCand list[9];

    res = battle_ai_collect_cands(b, list);
    battle_ai_score_candidates(a, list);
    sort_items(0, res, list);
    d = list[0].d;
    if (d < 0) {
        d = -d;
    }
    sc->var[9] = d;
    sc->var[8] = list[0].id;
}

void sc_ai_random_candidate(Script *sc)
{
    int n;
    short *p;
    short *list;

    p = list = battle_b_8C452950.l950;
    n = 0;
    while (*p++ != -1) {
        n++;
    }
    sc->var[9] = list[rand() % n];
}

void sc_ai_candidates(Script *sc)
{
    int n;
    short *p;
    short *list;

    switch (sc->args[0]) {
    case 0:
        p = list = battle_b_8C452950.l95c;
        break;
    case 1:
        p = list = battle_b_8C452950.l962;
        break;
    case 2:
        p = list = battle_b_8C452950.l968;
        break;
    case 3:
        p = list = battle_b_8C452950.l976;
        break;
    }
    n = 0;
    while (*p++ != -1) {
        n++;
    }
    if (n == 0) {
        sc->var[9] = -1;
    } else {
        sc->var[9] = list[rand() % n];
    }
}

void sc_ai_do_action(Script *sc)
{
    int v;
    int x;
    int kind;
    int tgt;
    char *err;

    err = 0;
    kind = sc->args[0];
    tgt = sc->args[1];
    battle_ai_set_action_kind(kind);
    battle_ai_set_action_args(tgt, sc->args[3]);
    v = sc->args[2];
    x = battle_ai_get_actor();
    if (v >= 100) {
        switch (v) {
        case 100:
            break;
        case 101:
            x = battle_ai_own_leader(x);
            break;
        case 105:
            x = battle_ai_opp_leader(x);
            break;
        default:
            break;
        }
    } else {
        x = v;
    }
    battle_ai_set_action_target(x);
    switch (kind) {
    case 1:
        if (tgt < 0 || tgt >= 3) {
            err = D_8C08C244[1];
        }
        break;
    case 6:
        if (tgt < 0 || tgt >= 3) {
            err = D_8C08C244[2];
        }
        break;
    case 2:
        if (tgt < 0) {
            err = D_8C08C244[3];
        }
        break;
    case 3:
        if (tgt < 0) {
            err = D_8C08C244[5];
        }
        break;
    case 7:
    case 8:
    case 5:
    case 4:
        break;
    default:
        err = D_8C08C244[0];
    }
    if (err) {
        error_report(3, err);
    }
}

void sc_ai_get_unit_a(Script *sc)
{
    int unused;
    int idx;

    idx = sc->args[0];
    if (idx < 100) {
        sc->var[9] = battle_ai_unit_hp_pct(idx);
        sc->var[8] = idx;
    } else {
        battle_ai_pick_best_unit(sc, 0, idx);
    }
}

void sc_ai_get_unit_b(Script *sc)
{
    int unused;
    int idx;

    idx = sc->args[0];
    if (idx < 100) {
        sc->var[9] = battle_ai_unit_hp_pct(idx);
        sc->var[8] = idx;
    } else {
        battle_ai_pick_best_unit(sc, 1, idx);
    }
}

void sc_ai_get_unit_c(Script *sc)
{
    int unused;
    int idx;

    idx = sc->args[0];
    if (idx < 100) {
        sc->var[9] = battle_ai_unit_mp_pct(idx);
        sc->var[8] = idx;
    } else {
        battle_ai_pick_best_unit(sc, 2, idx);
    }
}

void sc_ai_get_unit_d(Script *sc)
{
    int unused;
    int idx;

    idx = sc->args[0];
    if (idx < 100) {
        sc->var[9] = battle_ai_unit_mp_pct(idx);
        sc->var[8] = idx;
    } else {
        battle_ai_pick_best_unit(sc, 3, idx);
    }
}

void sc_ai_get_unit_e(Script *sc)
{
    int unused;
    int idx;

    idx = sc->args[0];
    if (idx < 100) {
        sc->var[9] = battle_ai_unit_damage_taken(idx);
        sc->var[8] = idx;
    } else {
        battle_ai_pick_best_unit(sc, 4, idx);
    }
}

void sc_ai_pick_target(Script *sc)
{
    int mode;
    int n;
    int x;
    int i;

    x = battle_ai_get_actor();
    mode = sc->args[0];
    switch (mode) {
    case 102:
        x = battle_ai_own_leader(x) + 1;
        n = 2;
        break;
    case 103:
        x = battle_ai_own_leader(x) + 5;
        n = 8;
        break;
    case 106:
        x = battle_ai_opp_leader(x) + 1;
        n = 2;
        break;
    case 107:
        x = battle_ai_opp_leader(x) + 5;
        n = 8;
        break;
    default:
        n = 0;
    }
    for (i = 0; i < n; i++, x++) {
        if (battle_unit_by_ai_id(x)->fe8 == 0) {
            sc->var[9] = x;
            return;
        }
    }
    sc->var[9] = -1;
}

void sc_ai_query_value(Script *sc)
{
    int mode;
    int v;
    int x;
    int unused;

    x = battle_ai_get_actor();
    mode = sc->args[0];
    switch (mode) {
    case 102:
        v = battle_b_8C452950.n9a2;
        break;
    case 103:
        v = battle_b_8C452950.n9a6;
        break;
    case 104:
        v = battle_b_8C452950.n9a2 + battle_b_8C452950.n9a6;
        break;
    case 106:
        v = battle_b_8C452950.n9a4;
        break;
    case 107:
        v = battle_b_8C452950.n9a8;
        break;
    case 108:
        v = battle_b_8C452950.n9a4 + battle_b_8C452950.n9a8;
        break;
    }
    sc->var[9] = v;
}

void sc_ai_enemy_stat(Script *sc)
{
    int idx;
    EnemyData *e;
    int v;

    idx = enemy_get_attack_id(battle_b_8C2EB9E0, sc->args[0]);
    if (idx == -1) {
        sc->var[9] = -1;
        return;
    }
    e = &battle_b_8C6F4888[idx];
    switch (sc->args[1]) {
    case 0:
        v = e->f18;
        break;
    case 1:
        v = e->f1a;
        break;
    case 2:
        v = e->f1c;
        break;
    case 3:
        v = e->f14;
        break;
    case 4:
        v = e->f12;
        break;
    default:
        v = -1;
        break;
    }
    sc->var[9] = v;
}

void sc_ai_skill_info(Script *sc)
{
    AbiData *a;
    int id;
    int v;

    id = sc->args[0];
    if (id == -1) {
        v = -1;
    } else {
        a = &g_abidata[id];
        switch (sc->args[1]) {
        case 0:
            v = a->f14;
            break;
        case 1:
            v = a->f16;
            break;
        case 3:
            v = a->f40;
            break;
        case 2:
            v = a->f3a;
            break;
        case 4:
            v = a->f42;
            break;
        case 5:
            v = a->f54;
            break;
        }
    }
    sc->var[9] = v;
}

void sc_ai_enemy_type(Script *sc)
{
    int idx;

    if ((idx = enemy_get_held_item(battle_b_8C2EB9E0, sc->args[0])) == -1) {
        sc->var[9] = idx;
    } else {
        sc->var[9] = item_get_ability(idx);
    }
}

void sc_ai_select_target(Script *sc)
{
    int mode;
    int x;

    mode = sc->args[0];
    if (mode >= 100) {
        switch (mode) {
        case 100:
            x = battle_ai_get_actor();
            break;
        case 101:
            x = battle_ai_own_leader(battle_ai_get_actor());
            break;
        case 105:
            x = battle_ai_opp_leader(battle_ai_get_actor());
            break;
        case 102:
            battle_ai_find_status(sc, battle_b_8C452950.l95c);
            return;
        default:
            x = battle_ai_get_actor();
        }
    } else {
        x = mode;
    }
    sc->var[9] = battle_ai_unit_status(x);
    sc->var[8] = x;
}

void sc_ai_unit_stat(Script *sc)
{
    int unused0;
    int unused1;
    BtlUnit *u;

    u = battle_unit_by_ai_id(sc->args[0]);
    if (u == 0) {
        sc->var[9] = -1;
        return;
    }
    if (u->fe8 == 0) {
        sc->var[9] = -1;
        return;
    }
    switch (sc->args[1]) {
    case 0:
        sc->var[9] = u->f1e;
        break;
    case 1:
        sc->var[9] = u->f20;
        break;
    case 2:
        sc->var[9] = u->f22;
        break;
    case 3:
        sc->var[9] = u->f104;
        break;
    case 4:
        sc->var[9] = u->f106;
        break;
    case 5:
        sc->var[9] = u->fe4;
        break;
    case 6:
        sc->var[9] = u->fbc;
        break;
    case 7:
        sc->var[9] = u->f0c;
        break;
    case 8:
        sc->var[9] = u->f0e;
        break;
    case 9:
        sc->var[9] = u->f10;
        break;
    case 10:
        sc->var[9] = u->f100;
        break;
    case 11:
        sc->var[9] = u->f102;
        break;
    case 12:
        sc->var[9] = u->f92;
        break;
    }
}

void sc_ai_find_unit(Script *sc)
{
    int found;
    int c;
    int best;
    int v;
    short *p;

    p = battle_b_8C452950.l950;
    best = -1;
    for (;;) {
        c = *p++;
        if (c == -1) {
            break;
        }
        if (ability_get_kind(c) == sc->args[1]) {
            v = ability_get_power(c);
            if (v > best) {
                best = v;
                found = c;
            }
        }
    }
    if (best >= 0) {
        sc->var[9] = 1;
        sc->var[8] = found;
    } else {
        sc->var[9] = 0;
    }
}

void sc_ai_count_state(Script *sc)
{
    int i;
    int n;
    int state;

    state = sc->args[0];
    if (state == 100) {
        sc->var[9] = battle_b_8C452950.n9a0;
        return;
    }
    n = 0;
    for (i = 0; i < 5; i++) {
        if (battle_can_use_ability(i, state) == 1) {
            n++;
        }
    }
    sc->var[9] = n;
}

void sc_ai_get_turn(Script *sc)
{
    sc->var[9] = B_8C2EC6F8;
}

void sc_ai_set_message(Script *sc)
{
    B_8C2EB9DC = script_get_string(sc, sc->args[0]);
}

void sc_ai_flag_set(Script *sc)
{
    int b;
    int w;
    int n;

    if ((n = sc->args[0]) > 63) {
        return;
    }
    if (n < 0) {
        error_report(3, D_8C08C244[7]);
    }
    w = n / 32;
    b = n % 32;
    B_8C2EBA38.flags[w] |= 1 << b;
}

void sc_ai_flag_clear(Script *sc)
{
    int b;
    int w;
    int n;

    if ((n = sc->args[0]) > 63) {
        return;
    }
    if (n < 0) {
        error_report(3, D_8C08C244[7]);
    }
    w = n / 32;
    b = n % 32;
    B_8C2EBA38.flags[w] &= ~(1 << b);
}

void sc_ai_flag_test(Script *sc)
{
    int b;
    int w;
    int n;

    if ((n = sc->args[0]) > 63) {
        return;
    }
    if (n < 0) {
        error_report(3, D_8C08C244[7]);
    }
    w = n / 32;
    b = n % 32;
    if (B_8C2EBA38.flags[w] & (1 << b)) {
        sc->var[9] = 1;
    } else {
        sc->var[9] = 0;
    }
}

void sc_ai_var_set(Script *sc)
{
    int n;

    if ((n = sc->args[0]) > 15) {
        return;
    }
    if (n < 0) {
        error_report(3, D_8C08C244[6]);
    }
    B_8C2EBA38.vars[n] = sc->args[1];
}

void sc_ai_var_get(Script *sc)
{
    int n;

    if ((n = sc->args[0]) > 15) {
        return;
    }
    if (n < 0) {
        error_report(3, D_8C08C244[6]);
    }
    sc->var[9] = B_8C2EBA38.vars[n];
}

void sc_ai_iter_begin(Script *sc)
{
    int res;
    int i;
    int lo;
    int n;

    B_8C452A34 = 0;
    B_8C452A38 = sc->args[0];
    B_8C452A3C = sc->args[1];
    if (B_8C452A3C == 5) {
        n = 0;
        lo = battle_ai_own_leader(battle_b_8C2EB9D8) + 1;
        if (B_8C452A38 == 102 || B_8C452A38 == 104) {
            for (i = lo; i < lo + 2; i++) {
                if (battle_ai_unit_is_dead(i) == 1) {
                    sc_b_8C4529AC[n++].id = i;
                }
            }
        }
        lo += 4;
        if (B_8C452A38 == 103 || B_8C452A38 == 104) {
            for (i = lo; i < lo + 8; i++) {
                if (battle_ai_unit_is_dead(i) == 1) {
                    sc_b_8C4529AC[n++].id = i;
                }
            }
        }
        sc_b_8C4529AC[n].id = -1;
    } else {
        res = battle_ai_collect_cands(B_8C452A38, sc_b_8C4529AC);
        battle_ai_score_candidates(B_8C452A3C, sc_b_8C4529AC);
        sort_items(0, res, sc_b_8C4529AC);
    }
}

void sc_ai_iter_reset(Script *sc)
{
    B_8C452A34 = 0;
}

void sc_ai_iter_next(Script *sc)
{
    int d;

    d = sc_b_8C4529AC[B_8C452A34].d;
    if (d < 0) {
        d = -d;
    }
    sc->var[9] = d;
    sc->var[8] = sc_b_8C4529AC[B_8C452A34].id;
    B_8C452A34++;
}

int battle_ai_collect_cands(int set, AiCand *dst)
{
    int i;
    int n;

    n = 1;
    if (set == 100) {
        dst->id = battle_b_8C2EB9D8;
        dst++;
    } else if (set == 101) {
        dst->id = battle_ai_own_leader(battle_b_8C2EB9D8);
        dst++;
    } else if (set == 105) {
        dst->id = battle_ai_opp_leader(battle_b_8C2EB9D8);
        dst++;
    } else if (set == 120) {
        n = 0;
        for (i = 0; ; ) {
            if (battle_b_8C452950.l950[i] == -1) {
                break;
            }
            dst->id = battle_b_8C452950.l950[i++];
            dst++;
            n++;
        }
    } else {
        n = 0;
        if (set == 102 || set == 104) {
            for (i = 0; ; ) {
                if (battle_b_8C452950.l95c[i] == -1) {
                    break;
                }
                dst->id = battle_b_8C452950.l95c[i++];
                dst++;
                n++;
            }
        }
        if (set == 103 || set == 104) {
            for (i = 0; ; ) {
                if (battle_b_8C452950.l968[i] == -1) {
                    break;
                }
                dst->id = battle_b_8C452950.l968[i++];
                dst++;
                n++;
            }
        }
        if (set == 106 || set == 108) {
            for (i = 0; ; ) {
                if (battle_b_8C452950.l962[i] == -1) {
                    break;
                }
                dst->id = battle_b_8C452950.l962[i++];
                dst++;
                n++;
            }
        }
        if (set == 107 || set == 108) {
            for (i = 0; ; ) {
                if (battle_b_8C452950.l976[i] == -1) {
                    break;
                }
                dst->id = battle_b_8C452950.l976[i++];
                dst++;
                n++;
            }
        }
    }
    dst->id = -1;
    return n;
}

void battle_ai_score_candidates(int mode, AiCand *list)
{
    int unused0;
    int id;
    int unused1;
    int unused2;
    int unused3;

    for (; (id = list->id) != -1; list++) {
        switch (mode) {
        case 0:
            list->d = -battle_ai_unit_hp_pct(id);
            break;
        case 1:
            list->d = battle_ai_unit_hp_pct(id);
            break;
        case 2:
            list->d = -battle_ai_unit_mp_pct(id);
            break;
        case 3:
            list->d = battle_ai_unit_mp_pct(id);
            break;
        case 4:
            list->d = -battle_ai_unit_damage_taken(id);
            break;
        case 6:
            list->d = -ability_get_power(id);
            break;
        }
    }
}
