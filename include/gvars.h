/* gvars.h -- game globals that the original declared as members of one struct (map pass 3).
 * Hand-written (not generated). SHC keeps the pool address of a plain `extern T g` in a register
 * across statements; for a member of an extern struct it re-fetches the pool word at every
 * access, and a `short` array member loads with `mov.w @(r0,rN)` and no `exts.w`. Where the ROM
 * shows that, the C must use these structs (evidence per struct below; docs/compiler.md).
 * The plain declarations in globals.h (g_memory_roster, g_flash_alpha, g_movie_flags, ...) name
 * the same addresses and stay for compatibility. */
#ifndef DESPIRIA_GVARS_H
#define DESPIRIA_GVARS_H

#include "types.h"
#include "task.h"
#include "gamedata.h"

/* 8C2EDF68: the master globals, 40 bytes (master_create; synth_st_level_change_movie: g_movie_flags only
 * matches as a member) */
typedef struct MasterVars {
    /* 0x00 */ s32 state;                /* 8C2EDF68 g_master_state */
    /* 0x04 */ Task *field_task;         /* 8C2EDF6C g_field_task */
    /* 0x08 */ Task *battle_task;        /* 8C2EDF70 */
    /* 0x0C */ u32 movie_flags;          /* 8C2EDF74 g_movie_flags: bit0 = movie playing */
    /* 0x10 */ s32 f10;
    /* 0x14 */ s32 f14;                  /* 8C2EDF7C */
    /* 0x18 */ s32 f18;                  /* 8C2EDF80 */
    /* 0x1C */ s32 f1C;
    /* 0x20 */ s32 f20;
    /* 0x24 */ s32 load_mask;            /* 8C2EDF8C */
} MasterVars;
extern MasterVars B_8C2EDF68;

/* an ARGB colour word that is also edited byte by byte (NJS_COLOR's layout) */
typedef union ArgbWord {
    u32 color;
    struct {
        u8 b, g, r, a;
    } argb;
} ArgbWord;

/* 8C2EDF90: the menu line colours (dennou menu_draw_corner_lines_ex: NEAR 35 -> MATCH as members; as two
 * scalars a pool address is reused across stores). The debug colour editor sysmenu_st_debug_colors edits
 * them byte by byte (`.light.argb.a` = 8C2EDF93 ...) and only matches through these members. */
typedef struct LineColors {
    /* 0x00 */ ArgbWord light;           /* 8C2EDF90 */
    /* 0x04 */ ArgbWord dark;            /* 8C2EDF94 */
    /* 0x08 */ u8 mode;                  /* 8C2EDF98: 0..2 (sysmenu_st_debug_colors) */
} LineColors;
extern LineColors menu_b_8C2EDF90;

/* 8C2EDFB0: the player status block (dennou menu_build_mind_list, synth_st_swap / synth_st_inherit_confirm /
 * synth_st_create_confirm: the roster and field-mind arrays only match as members, no exts.w) */
typedef struct PlayerData {
    /* 0x000 */ s32 flags;
    /* 0x004 */ s16 lv;                  /* 8C2EDFB4 g_alua_level */
    /* 0x006 */ s16 hp;
    /* 0x008 */ s16 f_08;
    /* 0x00A */ s16 f_0A;
    /* 0x00C */ s16 f_0C;
    /* 0x00E */ s16 exp;
    /* 0x010 */ s32 f_10;
    /* 0x014 */ s32 f_14;
    /* 0x018 */ s32 money;               /* 8C2EDFC8 g_money */
    /* 0x01C */ s16 equip[4];
    /* 0x024 */ u8 discovered[9];        /* 8C2EDFD4 g_mind_discovered */
    /* 0x02D */ u8 unk_02D[1];
    /* 0x02E */ u16 mem_size;            /* 8C2EDFDE g_memory_size */
    /* 0x030 */ s16 roster[6];           /* 8C2EDFE0 g_memory_roster */
    /* 0x03C */ s16 field_minds[2];      /* 8C2EDFEC g_field_minds */
    /* 0x040 */ u8 unk_040[0x96];
    /* 0x0D6 */ MindRecord minds[66];    /* 8C2EE086 g_minds */
} PlayerData;
extern PlayerData menu_b_8C2EDFB0;

/* 8C555CE8: frame counter, screen flash colour and alpha (synth_st_level_change_result, mind_special_show: the
 * pool word of the flash alpha is re-fetched at every access) */
typedef struct FrameVars {
    /* 0x00 */ u32 count;                /* 8C555CE8 frame counter */
    /* 0x04 */ u32 flash_color;          /* 8C555CEC g_flash_color */
    /* 0x08 */ f32 flash_alpha;          /* 8C555CF0 g_flash_alpha */
} FrameVars;
extern FrameVars menu_b_8C555CE8;

#endif /* DESPIRIA_GVARS_H */
