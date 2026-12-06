/* synth_create.c -- translation unit synth_create (synth), 0x8C051884-0x8C057DC0, 50 functions.
 * The Mind synthesis terminal: Enhance / Create / Swap / Release (decomp-notes-synth.md).
 * All 50 functions match; one source file (bsr and pools run through the whole range).
 * Workflow: docs/WORKFLOW.md. */
/* link: all */

#include "types.h"
#include "task.h"
#include "gamedata.h"
#include "pad.h"

#include <math.h>

typedef struct Rect {
    s32   x, y, w, h;
} Rect;

/* game data block (menu_b_8C2EDFB0), only what this file touches */
typedef struct SynGameData {
    u8    unk_00[0x18];
    s32   money;                 /* 0x18 */
    u8    unk_1c[0x12];
    u16   count;                 /* 0x2E: Memory size */
    s16   party[6];              /* 0x30: Memory roster (g_memory_roster) */
    s16   field[2];              /* 0x3C: Minds out in the field (g_field_minds) */
    u8    unk_40[0x96];
    MindRecord minds[66];        /* 0xD6 */
} SynGameData;

/* NJS_POINT3COL */
typedef struct SynPoint3Col {
    Vec3f *p;
    u32   *col;
    void  *tex;
    u32    num;
} SynPoint3Col;

/* sprite placement block (built, not passed on) */
typedef struct SynSprite {
    float x, y, z;
    s32   a, b;
    s32   pad;
} SynSprite;

/* menu panel rectangle (16 bytes), menu_d_8C08B4E4[] */
typedef struct MenuRect {
    s16   x, y, w, h;
    s16   ox, oy;
    s16   pad[2];
} MenuRect;

/* seven stats (ATK, DEF, SPD, HP, MP, ...) */
typedef struct SynStats {
    s16   v[7];
} SynStats;

/* Mind definition record (80 bytes), util_b_8C6F4884[] */
typedef struct MindDef {
    u8    unk_00[0x24];
    s16   abilities[5];          /* 0x24 */
    u8    unk_2e[0x1A];
    s16   kind;                  /* 0x48: 13 = can mutate on creation */
    u8    unk_4a[6];
} MindDef;

/* bank list entry */
typedef struct SynBank {
    s32   slot;
    f32   key;
} SynBank;

/* synth task work area (0xA78 bytes), task->work; include/menu.h SynthWork */
typedef struct SynWork {
    SynBank bank[67];            /* 0x000: ended by {-1, -1.0} */
    u8    unk_218[1704];         /* 0x218 */
    s32   cursor[8];             /* 0x8C0 */
    s32   cursor_target[8];      /* 0x8E0 */
    s32   cursor_aux[8];         /* 0x900: [7] = bank count (0x91C) */
    s32   load_handle;           /* 0x920 */
    s32   tex_handle;            /* 0x924: sprite texture load (AFS 8 entry 7) */
    s32   model_handle;          /* 0x928: terminal model loads, or-ed */
    u8    unk_92C[8];            /* 0x92C */
    Task *mind_model_task;       /* 0x934 */
    TaskFunc return_state;       /* 0x938: update to return to from the detail view */
    u8    unk_93C[4];            /* 0x93C */
    s32   genes_edit[12];        /* 0x940 */
    s32   genes_orig[12];        /* 0x970 */
    s16   cells[12];             /* 0x9A0 */
    u8    unk_9B8[4];            /* 0x9B8 */
    s32   changed_mask;          /* 0x9BC */
    s32   slot;                  /* 0x9C0 */
    s32   old_slot;              /* 0x9C4 */
    s32   new_slot;              /* 0x9C8 */
    s32   new_ability_count;     /* 0x9CC */
    u8    unk_9D0[20];           /* 0x9D0 */
    s32   cost;                  /* 0x9E4 */
    s32   side_view;             /* 0x9E8 */
    SynStats stat_delta;         /* 0x9EC: new - old */
    SynStats new_stats;          /* 0x9FA */
    s32   result_id;             /* 0xA08 */
    f32   enhance_t;             /* 0xA0C */
    s32   anim_step;             /* 0xA10 */
    s32   special;               /* 0xA14 */
    f32   ring_anim;             /* 0xA18 */
    f32   menu_anim;             /* 0xA1C */
    f32   side_anim;             /* 0xA20 */
    Task *obj_tasks[14];         /* 0xA24 */
    TaskFunc trans_fn[2];        /* 0xA5C */
    u8    unk_A64[12];           /* 0xA64 */
    s32   sort_mode;             /* 0xA70 */
    s32   sort_label_frames;     /* 0xA74 */
} SynWork;

/* model object (task->obj) */
typedef struct ModelObj {
    u8    unk_00[0x4C];
    f32   alpha;                 /* 0x4C */
    u8    unk_50[0xC];
    s32   visible;               /* 0x5C */
    s32   f60;                   /* 0x60 */
} ModelObj;

/* {family, score} pair sorted by sort_items (synth_select_result_mind) */
typedef struct SynRank {
    s32   family;
    f32   score;
} SynRank;

extern SynWork *g_synth_work;            /* 8C2EF51C */
extern MindRecord g_minds[66];           /* 8C2EE086 */
extern s32 D_8C08B3B0[];
extern MindDef *util_b_8C6F4884;         /* Mind definition table */
extern MenuRect D_8C08B714;              /* enhance progress bar rect */
extern char *D_8C08B3AC[];               /* "enhance done" message */
extern char *D_8C08B460[];               /* sort mode labels */
extern char *D_8C08B394[];
extern char *D_8C08B398[];
extern char *D_8C08B3A8[];               /* "finish" label of the inherit list */
extern char *D_8C08B448[];               /* confirm prompts per kind */
extern char *D_8C08B458[];
extern char *D_8C08B45C[];
extern char *D_8C08B3A0[];               /* money suffix */
extern char *D_8C08B39C[];                /* ability list title */
extern char *D_8C08B428[];               /* top-menu description, two lines per item */
extern MenuRect menu_d_8C08B4E4[];       /* panel rects */
extern float D_8C08B414;                 /* gene orb ring radius */
extern SynGameData menu_b_8C2EDFB0;      /* 8C2EDFB0 */
/* 8C555CE8: frame counter, screen flash colour and alpha; reloaded at every access, so members */
typedef struct SynFrame {
    u32   count;                 /* 0x0 */
    u32   flash_color;           /* 0x4: g_flash_color */
    f32   flash_alpha;           /* 0x8: menu_b_8C555CE8.flash_alpha */
} SynFrame;
extern SynFrame menu_b_8C555CE8;
extern char *D_8C08B404[];               /* top-menu item labels */
extern s32 D_8C08B3C0[];                 /* movie frame counts (synth_play_result_movie) */
extern s32 D_8C08B3D0[];                 /* synth_mind_cost */
extern s32 g_money;                      /* 8C2EDFC8 */
/* master globals (B_8C2EDF68, 40 bytes); g_movie_flags only matches as a member */
typedef struct SynMaster {
    s32   state;                 /* 0x00 */
    Task *field_task;            /* 0x04 */
    Task *battle_task;           /* 0x08 */
    u32   movie_flags;           /* 0x0C: g_movie_flags, bit0 = movie playing */
} SynMaster;
extern SynMaster B_8C2EDF68;
/* pad pointer: reloaded at every access, so a struct member (g_pad) */
typedef struct SynPad {
    PadState *cur;
} SynPad;
extern SynPad B_8C2EF608;                /* 8C2EF608: g_pad */
extern u16 g_memory_size;                /* 8C2EDFDE */
extern s16 g_memory_roster[6];           /* 8C2EDFE0 */
extern s16 g_field_minds[2];             /* 8C2EDFEC */                 /* per-family score bias (synth_select_result_mind) */

void *memset(void *dst, int c, unsigned long n);
Task *task_create(int prio, int work_size, TaskFunc update, int d, int layer, int f, int g, int h);
void task_kill(Task *t);
void menu_panels_init_slide(void);
void dennou_slide_set(float a, float b);
s32 tex_slot_load_afs(s32 afs, s32 entry, s32 slot);
void file_load_set_packed(s32 h, s32 b);
s32 model_slot_load_parts(s32 afs, s32 a, s32 b, s32 c, s32 slot);

void synth_update(Task *task);
void synth_start_transition(Task *task, TaskFunc next);
void synth_st_top_menu(Task *task);
void synth_st_enhance_pick(Task *task);
void synth_st_enhance_genes(Task *task);
void synth_st_level_change_confirm(Task *task);
void synth_st_level_change_movie(Task *task);
void synth_st_level_change_result(Task *task);
void synth_st_inherit_select(Task *task);
void synth_st_inherit_confirm(Task *task);
void synth_st_enhance_sweep(Task *task);
void synth_st_enhance_confirm(Task *task);
void synth_st_decompose_pick(Task *task);
void synth_st_decompose_confirm(Task *task);
void synth_st_decompose_drain(Task *task);
void synth_st_create_genes(Task *task);
void synth_st_create_confirm(Task *task);
void synth_st_create_movie(Task *task);
void mind_special_show(Task *task);
void synth_st_swap(Task *task);
void synth_st_detail_view(Task *task);
void synth_close(Task *task);
void objdraw_panorama_set_color(u32 color);
int file_load_done(int h);
s32 sprite_anim_bind(const char *a, const char *b, s32 slot);
void model_apply_transform(Task *t);
s32 gene_color(s32 i);
void argb_to_floats(s32 m, float *x, float *y, float *z, float *w);
void model_set_pos(void *obj, float x, float y, float z);
void tex_slot_free(s32 slot);
void pad_suspend(void);
float dennou_slide_get_speed(void);
Task *model_create(Vec3f pos, float scale, s32 flags);
s32 mind_rank_from_genes(s32 *genes);
void sort_items(s32 a, s32 n, void *list);
s32 mind_from_rank_element(s32 id, s32 n);
s32 gd_mind_is_owned(s32 id);
void bgm_pause(s32 a, s32 b);
void movie_play_afs(s32 a, s32 b, s32 c, s32 d);
void movie_set_loop(s32 a, s32 b);
void movie_set_video_sw(s32 a, s32 b);
s32 mind_get_rank(s32 id);
s32 menu_build_mind_list(SynBank *w, s32 mode);
void gd_minds_reorder(SynBank *w, s32 n);
void se_play(s32 id);
void menu_draw_release_effect(s32 rect, s32 id);
void menu_draw_ability_cards(s32 rect, MindRecord *m);
void menu_draw_mind_name_panel(s32 rect, s32 id);
s32 mind_get_rank_special(s32 id);
void menu_draw_mind_base_card(s32 rect, MindDef *def);
void gd_item_add(s32 id, s32 n);
void draw_rect_4color(Rect *r, float z, u32 c0, u32 c1, u32 c2, u32 c3);
void draw_line(s32 x0, s32 y0, s32 x1, s32 y1, float z, u32 c0, u32 c1);
s32 gd_roster_find_mind_id(s32 id);
s32 gd_field_pair_find_mind_id(s32 id);
void gd_mind_remove_by_id(s32 id);
void gd_mind_sort_abilities(s32 slot);
void menu_draw_slot_name_panel(s32 rect, s32 slot);
void menu_draw_slot_ability_cards(s32 rect, s32 slot);
void gd_mind_compact_abilities(s32 slot);
s32 movie_is_active(s32 a);
void gd_found_set(s32 id);
void gd_cells_add_all(s16 *cells);
void gd_mind_set_genes(s32 slot, s32 *genes);
void mind_get_base_stats(s32 id, SynStats *st);
void gene_calc_stat_bonuses(SynStats *st, s16 *genes);
void stat5_add(SynStats *dst, SynStats *a, SynStats *b);
void stat7_clamp(SynStats *st);
void gd_mind_get_stats(s32 slot, SynStats *st);
void stat5_sub(SynStats *a, SynStats *b, SynStats *delta);
s32 menu_poll_yesno(s32 cur);
void gd_money_add(s32 n);
s32 gd_found_test(s32 id);
void gd_mind_init_genes32(s32 slot, s32 id, s32 *genes);
void gd_found_clear(s32 id);
s32 gd_mind_ability_count(s32 slot);
s32 menu_cursor_move_se(s32 *cur, s32 a, s32 lo, s32 hi, s32 se);
void menu_cursor_move_step(s32 *val, s32 a, s32 lo, s32 hi, s32 se);
s32 gd_mind_find_or_free_slot(s32 id);
s32 gd_mind_slot_is_empty(s32 fam);
s32 gd_mind_gene_sum(s32 slot);
s32 gd_mind_get_dead(s32 slot);
void draw_dialog_box(s32 page, s32 b);
void menu_draw_mind_card(s32 rect, MindRecord *m, s32 changed);
void menu_draw_ability_list(s32 rect, s16 *abilities);
s32 gd_minds_compact(void);
s32 gd_roster_first_free(void);
s32 gd_field_pair_first_free(void);
void menu_cursor_step_back(s32 *cur, s32 *target);
s32 model_slot_load0(s32 id, s32 b);
void menu_draw_scroll_arrows(s32 x, s32 y, s32 h, s32 top, s32 count, s32 rows);
s32 text_center_x16(char *s, s32 w);
void draw_ascii_string_desc(char *s, SynSprite *desc);
char *mind_get_name(s32 id);
void text_render_desc(char *s, SynSprite *desc, float scale);
s32 gd_mind_owned_count(void);
void sys_msg_show(s32 id);
void gd_cells_get_all(s16 *cells);
s32 gd_mind_has_ability(s32 slot, s32 ab);
void menu_draw_color_swatch(float x, float y, float z, u32 icon);
char *ability_get_desc(s32 ab);
void print_text_wrapped0(char *s, s32 x, s32 y, s32 a, s32 col, s32 n);
s16 ability_get_mp_cost(s32 ab);
s16 ability_get_scope(s32 ab);
s32 battle_target_scope_text(s32 scope, char *buf);
void print_text_ex(char *s, s32 x, s32 y, s32 z, s32 a, s32 col);
char *strcat(char *dst, const char *src);
s32 int_digit_count(s32 n);
void format_sjis_int_padded(char *buf, s32 n, s32 digits);
s32 mind_is_special(s32 id);
s32 text_center_x24(char *s, s32 w);
void menu_draw_cursor_bar_z(s32 x, s32 y, s32 z, s32 w, s32 h);
void menu_draw_framed_rect_z(Rect *r, float z, s32 style, u32 color);
s32 gd_item_get(s32 id);
u32 battle_ability_tab_color(s32 ability);
char *ability_get_name(s32 ability);
void menu_get_panel_base_pos(int item, int *x, int *y);
s32 gd_mind_gene_capacity(void);
Task *sprite_create_child_a(s32 slot, s32 id, float x, float y, float z, u32 color);
char *gene_get_name(s32 gene);
s32 gene_family_color(s32 family);
void menu_draw_framed_rect_tint(s32 *r, float z, s32 style, s32 color, u32 color2);
unsigned long strlen(const char *s);
void menu_draw_scaled_box(Rect *r, s32 style, u32 color, float t);
void print_text_desc(char *s, SynSprite *desc);
float njSin(int a);
float njCos(int a);
int rand(void);
void njDrawPoint3D(SynPoint3Col *p, int n, int attr);
int sprintf(char *buf, const char *fmt, ...);
void menu_get_panel_pos(int item, int *x, int *y);
void sprite_create_a(s32 slot, s32 id, float x, float y, float z);
float dennou_slide_get(void);
void menu_draw_scaled_box_z(Rect *r, float z, s32 style, u32 color, float t);
void draw_ascii_string(char *s, int x, int y, int z, int color);
void print_text_c(char *text, int x, int y, int flags, int color);
s32 menu_cursor_move(s32 *cur, s32 a, s32 lo, s32 hi);
s32 menu_scroll_cursor_move(s32 *cur, s32 *target, s32 a, s32 b, s32 c, s32 d, s32 lo, s32 hi);
float dennou_slide_step(void);
void model_slot_free(s32 slot);

Task *synth_create(s32 *done)
{
    Task *task;

    task = task_create(0, 0xA78, synth_update, 0, 9, 0, 3, 0);
    if (!task) {
        return 0;
    }
    {
        s32 tex;
        s32 unused;

        task->user_ptr = done;
        g_synth_work = task->work;
        memset(g_synth_work, 0, 0xA78);
        *done = 0;
        menu_panels_init_slide();
        dennou_slide_set(1.0f, 0.0f);
        g_synth_work->tex_handle = tex = tex_slot_load_afs(8, 7, 26);
        file_load_set_packed(tex, 1);
        g_synth_work->model_handle = model_slot_load_parts(8, 0, 1, -1, 10);
        g_synth_work->model_handle |= model_slot_load_parts(8, 2, 3, -1, 11);
        g_synth_work->model_handle |= model_slot_load_parts(8, 8, 9, -1, 12);
        g_synth_work->ring_anim = 0.0f;
        g_synth_work->cursor[0] = g_synth_work->cursor_target[0] = 1;
        g_synth_work->sort_mode = 0;
        return task;
    }
}
void synth_update(Task *task)
{
    s32 i;
    float x;
    float y;
    float z;
    s32 unused;
    Task *obj;
    float px;
    float py;
    float pz;
    float pw;
    float off;

    x = -5.4f;
    y = 24.0f;
    z = -5.0f;
    if (g_synth_work->ring_anim < 1.0f) {
        g_synth_work->ring_anim += 1.0f / 12.0f;
        if (g_synth_work->ring_anim > 1.0f) {
            g_synth_work->ring_anim = 1.0f;
        }
        i = 255.0f - g_synth_work->ring_anim * 170.0f;
        objdraw_panorama_set_color(i << 16 | i << 8 | i | 0xFF000000);
    }
    if (g_synth_work->tex_handle) {
        if (file_load_done(g_synth_work->tex_handle) == 1) {
            sprite_anim_bind("sprite", "synthe", 26);
            g_synth_work->tex_handle = 0;
        }
    }
    if (g_synth_work->model_handle) {
        if (file_load_done(g_synth_work->model_handle) == 1) {
        g_synth_work->model_handle = 0;
        obj = task_create(4, 0, model_apply_transform, 0, 3, 10, 3, 0);
        obj->pos.x = x;
        obj->pos.y = y;
        obj->pos.z = z;
        ((ModelObj *)obj->obj)->visible = 1;
        g_synth_work->obj_tasks[0] = obj;
        obj = task_create(4, 0, model_apply_transform, 0, 3, 12, 3, 0);
        obj->pos.x = x;
        obj->pos.y = -10.0f;
        obj->pos.z = z;
        ((ModelObj *)obj->obj)->visible = 1;
        g_synth_work->obj_tasks[13] = obj;
        for (i = 0; i < 12; i++) {
            off = 0.3f;
            obj = task_create(4, 0, model_apply_transform, 0, 3, 11, 3, 0);
            obj->pos.x = x;
            obj->pos.y = y;
            obj->pos.z = z;
            obj->rot.y = i * 30;
            ((ModelObj *)obj->obj)->visible = 1;
            argb_to_floats(gene_color(i), &px, &py, &pz, &pw);
            model_set_pos(((ModelObj *)obj->obj), px + off, py + off, pz + off);
            g_synth_work->obj_tasks[i + 1] = obj;
        }
        synth_start_transition(task, synth_st_top_menu);
        dennou_slide_set(0.0f, 1.0f / 12.0f);
        }
    }
}
void synth_close(Task *task)
{
    Task *obj;
    s32 i;

    if (task->user_ptr) {
        *(s32 *)task->user_ptr = 1;
    }
    objdraw_panorama_set_color(0xFFFFFFFF);
    for (i = 0; i < 14; i++) {
        if ((obj = g_synth_work->obj_tasks[i]) != 0) {
            ((ModelObj *)obj->obj)->visible = 0;
            task_kill(obj);
        }
    }
    tex_slot_free(26);
    tex_slot_free(26);
    model_slot_free(10);
    model_slot_free(11);
    model_slot_free(12);
    task_kill(task);
}
void synth_transition_update(Task *task);

void synth_start_transition(Task *task, TaskFunc next)
{
    g_synth_work->trans_fn[0] = task->update;
    g_synth_work->trans_fn[1] = next;
    task->update = synth_transition_update;
    dennou_slide_set(1.0f, -1.0f / 6.0f);
}
void synth_transition_update(Task *task)
{
    float t;

    pad_suspend();
    if (dennou_slide_get_speed() < 0.0f) {
        t = dennou_slide_step();
        if (g_synth_work->trans_fn[0]) {
            g_synth_work->trans_fn[0](task);
        }
        if (t <= 0.0f) {
            dennou_slide_set(0.0f, 1.0f / 12.0f);
        }
    } else {
        if (g_synth_work->trans_fn[1]) {
            g_synth_work->trans_fn[1](task);
        }
        if (dennou_slide_step() >= 1.0f) {
            dennou_slide_set(1.0f, 0.0f);
            task->update = g_synth_work->trans_fn[1];
        }
    }
}
void synth_cursor_reset(s32 n)
{
    g_synth_work->cursor[n] = 0;
    g_synth_work->cursor_target[n] = 0;
    g_synth_work->cursor_aux[n] = 0;
}
void synth_cursor_set(s32 n, s32 v)
{
    g_synth_work->cursor[n] = g_synth_work->cursor_target[n] = v;
}
void synth_genes_clear(void)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        g_synth_work->genes_edit[i] = 0;
        g_synth_work->genes_orig[i] = 0;
    }
}
void synth_genes_load_from_slot(s32 slot)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        g_synth_work->genes_edit[i] = g_synth_work->genes_orig[i] = g_minds[slot].genes[i];
    }
}
s32 synth_genes_sum(s32 *genes)
{
    s32 i;
    s32 sum;

    sum = 0;
    for (i = 0; i < 12; i++) {
        sum += genes[i];
    }
    return sum;
}
s32 synth_mind_model_ready(void)
{
    Task *obj;
    Vec3f pos;

    if (g_synth_work->load_handle) {
        if (file_load_done(g_synth_work->load_handle) == 1) {
            if (g_synth_work->side_view == 0) {
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = -30.0f;
                g_synth_work->mind_model_task = obj = model_create(pos, 1.0f, 0);
                obj->scale.x = 1.5f;
                obj->scale.y = 1.5f;
                obj->scale.z = 1.5f;
            } else {
                pos.x = -8.5f;
                pos.y = 1.0f;
                pos.z = -5.0f;
                g_synth_work->mind_model_task = obj = model_create(pos, 1.0f, 0);
                obj->scale.x = 1.0f;
                obj->scale.y = 1.0f;
                obj->scale.z = 1.0f;
            }
            ((ModelObj *)obj->obj)->alpha = 1.0f;
            g_synth_work->load_handle = 0;
        } else {
            return 0;
        }
    }
    return 1;
}
s32 synth_select_result_mind(s32 *genes)
{
    s32 i;
    s32 n;
    s32 id;
    s32 r;
    SynRank rank[5];

    memset(rank, 0, sizeof(rank));
    id = mind_rank_from_genes(genes);
    for (i = 0; i < 12; i++) {
        rank[i / 3].family = i / 3;
        rank[i / 3].score -= (float)genes[i];
    }
    rank[4].family = -1;
    sort_items(0, 4, rank);
    n = 1;
    for (i = 0; i < 11; i++) {
        if (rank[i].score == rank[i + 1].score) {
            n++;
        } else {
            break;
        }
    }
    if (n > 1) {
        for (i = 0; i < n; i++) {
            rank[i].score += (float)D_8C08B3B0[rank[i].family];
        }
        sort_items(0, n, rank);
    }
    for (i = 0; i < n; i++) {
        r = mind_from_rank_element(id, rank[i].family + 12);
        if (!gd_mind_is_owned(r)) {
            return r;
        }
    }
    return mind_from_rank_element(id, rank[0].family + 12);
}
void synth_play_result_movie(void)
{
    s32 movie;

    switch (g_synth_work->cursor[0]) {
    case 0:
        movie = 3;
        break;
    case 1:
        if (g_synth_work->special == 1) {
            movie = 2;
        } else {
            movie = 0;
        }
        break;
    }
    bgm_pause(0, 1);
    bgm_pause(1, 1);
    movie_play_afs(0, 14, movie, D_8C08B3C0[movie]);
    movie_set_loop(0, 0);
    movie_set_video_sw(0, 1);
    B_8C2EDF68.movie_flags |= 1;
}
s32 synth_mind_cost(s32 id)
{
    return D_8C08B3D0[mind_get_rank(id)];
}
s32 synth_mind_list_update(void)
{
    s32 tmp;
    float pos;

    g_synth_work->cursor_aux[7] = menu_build_mind_list(g_synth_work->bank, 0x1000);
    if (g_synth_work->side_anim > 0.0f) {
        g_synth_work->side_anim -= 0.125f;
        if (g_synth_work->side_anim <= 0.0f) {
            g_synth_work->side_anim = 0.0f;
        }
        pos = ((float)g_synth_work->cursor[5] - (float)g_synth_work->cursor_target[5]) * g_synth_work->side_anim + (float)g_synth_work->cursor_target[5];
        if (g_synth_work->side_anim <= 0.5f) {
            g_synth_work->cursor[5] = g_synth_work->cursor_target[5];
        }
    } else if (g_synth_work->cursor[5] == 1 && (B_8C2EF608.cur->pressed & 0x20000)) {
        if (++g_synth_work->sort_mode == 8) {
            g_synth_work->sort_mode = 1;
        }
        g_synth_work->sort_label_frames = 20;
        tmp = menu_build_mind_list(g_synth_work->bank, g_synth_work->sort_mode);
        gd_minds_reorder(g_synth_work->bank, tmp);
        menu_build_mind_list(g_synth_work->bank, g_synth_work->sort_mode | 0x1000);
        se_play(0x81);
    } else if (menu_cursor_move(&g_synth_work->cursor_target[5], 4, 0, 1)) {
        g_synth_work->side_anim = 1.0f;
    } else if (g_synth_work->cursor[5] == 0) {
        menu_cursor_move(&g_synth_work->cursor[6], 3, 0, g_memory_size - 1);
    } else if (g_synth_work->cursor_aux[7]) {
        menu_scroll_cursor_move(&g_synth_work->cursor[7], &g_synth_work->cursor_target[7], 32, 16, 0, 5, 0, g_synth_work->cursor_aux[7] - 1);
    }
    if (g_synth_work->cursor[5] == 0) {
        return g_memory_roster[g_synth_work->cursor[6]];
    }
    return g_synth_work->bank[g_synth_work->cursor_target[7]].slot;
}
void synth_draw_warning_badge(s32 kind)
{
    Rect r;
    s32 x;
    s32 y;
    s32 z;
    s32 w;
    s32 h;
    s32 spr;
    s32 spr_blink;

    z = -50;
    menu_get_panel_pos(35, &x, &y);
    x += 96, y += 0xD0;
    switch (kind) {
    case 0:
        spr = 9;
        spr_blink = 12;
        break;
    case 1:
        spr = 10;
        spr_blink = 13;
        break;
    case 2:
        spr = 11;
        spr_blink = 14;
        break;
    }
    sprite_create_a(26, spr, x, y, z - 2);
    if ((menu_b_8C555CE8.count & 31) > 15) {
        sprite_create_a(26, spr_blink, x, y, z);
    }
}
void synth_draw_money_box(s32 unused)
{
    SynGameData *gd;
    s32 x;
    s32 y;
    s32 z;
    s32 w;
    char buf[16];
    Rect r;
    float t;

    gd = &menu_b_8C2EDFB0;
    w = 0x90;
    x = 0x140 - w / 2;
    y = 0x130;
    z = -20;
    t = dennou_slide_get();
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = 24;
    menu_draw_scaled_box_z(&r, z - 2, 1, 0xC0020202, t);
    if (t == 1.0f) {
        sprintf(buf, "$%7d", gd->money);
        draw_ascii_string(buf, x + 8, y, z, -1);
    }
}
void synth_draw_header(void)
{
    char *str;
    Rect r;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    float z;
    float t;
    s32 item;

    x = 0x80;
    y = 40;
    w = 0x9C;
    h = 36;
    z = -20.0f;
    item = g_synth_work->cursor[0];
    t = dennou_slide_get();
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    menu_draw_scaled_box_z(&r, z - 2.0f, 4, 0xC0020202, t);
    if (t == 1.0f) {
        str = D_8C08B404[item];
        print_text_c(str, x + 6, y + 6, 0, -1);
    }
}
void synth_draw_gene_ring_3d(void)
{
    Task *o;
    Task *center;
    s32 i;
    s32 j;
    float px;
    float py;
    float pz;
    float yoff;
    s32 v;
    s32 n;
    u32 cols[100];
    Vec3f pts[100];
    SynPoint3Col p3c;
    u32 col;
    float a;
    float t;
    float spread;
    float s;
    float d;
    float q;

    t = dennou_slide_get();
    center = g_synth_work->obj_tasks[0];
    center->pos.y = 24.0f - t * 18.0f;
    o = g_synth_work->obj_tasks[13];
    o->pos.y = t * 16.0f + -10.0f;
    o->rot.y = center->rot.y;
    yoff = -11.0f;
    n = 12;
    for (i = 0; i < n; i++) {
        o = g_synth_work->obj_tasks[i + 1];
        o->rot.y = center->rot.y + i * 30;
        o->pos.x = center->pos.x;
        o->pos.y = center->pos.y + yoff;
        a = (int)((o->rot.y + 90.0f) * 65536.0f / 360.0f);
        ((ModelObj *)o->obj)->alpha = njSin(a) * 0.35f + 0.65f;
        v = g_synth_work->genes_edit[i];
        if (v) {
            col = (s32)(((ModelObj *)o->obj)->alpha * 255.0f) << 24 | 0x00FFFFFF;
            px = center->pos.x - njCos(a) * D_8C08B414;
            pz = center->pos.z + njSin(a) * D_8C08B414;
            py = o->pos.y + 8.0f;
            spread = (float)v / 99.0f * 9.0f;
            if (spread < 4.0f) {
                spread = 4.0f;
            }
            p3c.p = pts;
            p3c.col = cols;
            p3c.tex = 0;
            p3c.num = v;
            for (j = 0; j < v; j++) {
                d = (float)rand() / 32768.0f * spread - spread / 2.0f;
                pts[j].y = d + py + -2.5f;
                s = 0.5f;
                if ((q = fabs(d) - spread / 2.0f) > -0.5f) {
                    s *= q;
                }
                pts[j].x = px + (float)rand() / 32768.0f * s - s / 2.0f;
                pts[j].z = pz;
                cols[j] = col;
            }
            njDrawPoint3D(&p3c, v, 64);
        }
    }
}
void synth_draw_menu_wheel(s32 rect)
{
    s32 i;
    s32 n;
    s32 sel;
    s32 unused;
    s32 cx;
    s32 cy;
    s32 z;
    s32 sx;
    s32 sy;
    s32 sz;
    float rad;
    float ang;
    float scale;
    float pos;
    SynSprite spr;
    s32 cur;
    s32 tgt;

    cx = menu_d_8C08B4E4[rect].x;
    cy = menu_d_8C08B4E4[rect].y;
    z = -30;
    n = 4;
    spr.x = cx;
    spr.y = cy;
    spr.z = -10.0f;
    spr.a = 1;
    spr.b = -1;
    sel = g_synth_work->cursor[0];
    tgt = g_synth_work->cursor_target[0];
    cur = g_synth_work->cursor[0];
    if (cur == 3 && tgt == 0) {
        cur = -1;
    }
    if (cur == 0 && tgt == 3) {
        cur = 4;
    }
    pos = ((float)cur - (float)tgt) * g_synth_work->menu_anim + (float)tgt;
    rad = dennou_slide_get();
    ang = 90.0f - pos * 90.0f;
    scale = 72.0f;
    for (i = 0; i < 4; i++) {
        sx = cx - njCos(ang * 65536.0f / 360.0f) * scale * rad * 1.6f;
        sy = cy - njSin(ang * 65536.0f / 360.0f) * scale * rad;
        if (sel == i) {
            sz = z + 5;
        } else {
            sz = z;
        }
        sprite_create_a(26, i, sx, sy, sz);
        if (sel == i && g_synth_work->menu_anim == 0.0f) {
            sprite_create_a(26, i + 5, sx, sy, sz + 1);
        }
        ang += 90.0f;
    }
    sprite_create_a(26, 4, cx, cy - scale * rad, z + 10);
}
void synth_draw_menu_desc(s32 rect)
{
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 z;
    Rect r;
    s32 item;
    MenuRect *mr;
    float t;
    SynSprite desc;
    float a;
    float b;
    s32 cx;

    mr = &menu_d_8C08B4E4[rect];
    x = mr->x;
    y = mr->y;
    w = mr->w;
    h = mr->h;
    z = -30;
    item = g_synth_work->cursor[0];
    cx = w / 2 + x;
    t = dennou_slide_get();
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    menu_draw_scaled_box(&r, 0, 0xC0020202, t);
    if (t == 1.0f) {
        x += 12;
        y += 12;
        desc.x = x;
        desc.y = y;
        desc.z = z;
        desc.a = 1;
        desc.b = -1;
        a = g_synth_work->menu_anim;
        b = 1.0f - g_synth_work->menu_anim;
        if (a) {
            desc.y = y;
            desc.b = (u32)(a * 255.0f) << 24 | 0x00FFFFFF;
            desc.x = cx - (s32)strlen(D_8C08B428[item * 2]) / 2 * 24 / 2;
            print_text_desc(D_8C08B428[item * 2], &desc);
            desc.y += 24.0f;
            desc.x = cx - (s32)strlen(D_8C08B428[item * 2 + 1]) / 2 * 24 / 2;
            print_text_desc(D_8C08B428[item * 2 + 1], &desc);
        }
        if (b) {
            item = g_synth_work->cursor_target[0];
            desc.y = y;
            desc.b = (u32)(b * 255.0f) << 24 | 0x00FFFFFF;
            desc.x = cx - (s32)strlen(D_8C08B428[item * 2]) / 2 * 24 / 2;
            print_text_desc(D_8C08B428[item * 2], &desc);
            desc.y += 24.0f;
            desc.x = cx - (s32)strlen(D_8C08B428[item * 2 + 1]) / 2 * 24 / 2;
            print_text_desc(D_8C08B428[item * 2 + 1], &desc);
        }
    }
}
/* NEAR 12: register choice r3/r2 vs r2/r0 for y and sp*i in the first gene-value
 * draw_ascii_string (the second one matches); tried lh + y, col = col - shift */
void synth_draw_gene_editor(s32 rect)
{
    s32 i;
    s32 cur;
    s32 diff;
    s32 v;
    s32 lh;
    s32 g;
    s32 cap;
    s32 total;
    s32 col;
    s32 shift;
    s32 x;
    s32 y;
    s32 z;
    s32 unused;
    s32 sp;
    float f;
    char buf[32];
    s16 *cells;
    SynSprite desc;
    float base;

    menu_get_panel_pos(rect, &x, &y);
    z = -20;
    f = 1.0f;
    lh = f * 24.0f;
    cap = gd_mind_gene_capacity();
    total = synth_genes_sum(g_synth_work->genes_edit);
    sprite_create_child_a(26, 15, x, y, z + 4, -1);
    sprite_create_child_a(26, 16, x + 80, y, z + 4, -1);
    col = (u32)(njCos((float)(menu_b_8C555CE8.count * 8) * 65536.0f / 360.0f) * 16.0f) + 16;
    col = col << 16 | col << 8 | col;
    col += 0xFFC01010;
    ((ModelObj *)sprite_create_child_a(6, 1, x + 0xA8, y, z + 5, col)->obj)->f60 = 0x80;
    if (synth_genes_sum(g_synth_work->genes_orig) == total && total != 0) {
        col = 0xFFD0D060;
    } else {
        col = -1;
    }
    if (total == cap) {
        col = 0xFFFF3333;
    }
    sprintf(buf, "%4d", cap - total);
    draw_ascii_string(buf, x + 0x118, y + 64, z + 5, col);
    cur = g_synth_work->cursor[2];
    cells = g_synth_work->cells;
    y += 16;
    x += 16;
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.a = 1;
    desc.b = -1;
    g = g_synth_work->cursor[2] - 2;
    sp = 60;
    {
        s32 d;

        d = g_synth_work->cursor[2] - g_synth_work->cursor_target[2];
        if (d > 1) {
            d = -1;
        } else if (d < -1) {
            d = 1;
        }
        base = (1.0f - g_synth_work->ring_anim) * d;
        base = base * sp + x;
    }
    for (i = 0; i < 5; i++, g++) {
        Rect r;
        s32 c;

        v = fabs((float)(i * sp) - (float)(sp * 2 + x) + base);
        if ((float)v > (float)sp * 0.9f) {
            v *= 2.5f;
        }
        if (v > 255) {
            v = 255;
        }
        shift = v << 24;
        if (g < 0) {
            g += 12;
        } else if (g == 12) {
            g = 0;
        }
        desc.x = (float)(i * sp) + base + 24.0f;
        desc.b = -1 - shift;
        print_text_desc(gene_get_name(g), &desc);
        diff = g_synth_work->genes_edit[g] - g_synth_work->genes_orig[g];
        v = g_synth_work->genes_edit[g];
        sprintf(buf, "%3d", v);
        if (v && v == g_synth_work->genes_orig[g]) {
            col = 0xFFD0D060;
        } else {
            col = -1;
        }
        if (v == 99) {
            col = 0xFFFF3333;
        }
        col -= shift;
        draw_ascii_string(buf, (float)(i * sp) + base + 12.0f, y + lh, z, col);
        sprintf(buf, "%3d", cells[g] - diff);
        col = -1 - shift;
        draw_ascii_string(buf, (float)(i * sp) + base + 12.0f, y + lh + 24, z, col);
        col = -1 - shift;
        c = gene_family_color(g / 3) - shift;
        r.x = desc.x - 12.0f;
        r.y = desc.y;
        r.w = desc.x + 40.0f;
        r.h = desc.y + 72.0f;
        menu_draw_framed_rect_tint(&r.x, z - 2, 1, c, col);
    }
    {
        Task *t;
        float a;

        t = g_synth_work->obj_tasks[0];
        a = (g_synth_work->cursor_target[2] - g_synth_work->cursor[2]) * 30;
        if (a > 30.0f) {
            a -= 360.0f;
        } else if (a < -30.0f) {
            a += 360.0f;
        }
        t->rot.y = (float)(-(g_synth_work->cursor[2] * 360) / 12) - a * (1.0f - g_synth_work->ring_anim);
    }
    synth_draw_gene_ring_3d();
}
void synth_draw_mind_genes(s32 rect)
{
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 i;
    s32 slot;
    s16 *genes;
    SynSprite desc;
    char buf[16];
    Rect r;
    float t;

    w = 0x138;
    h = 84;
    t = dennou_slide_get();
    menu_get_panel_base_pos(rect, &x, &y);
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    menu_draw_scaled_box_z(&r, -30.0f, 1, 0xC0020202, t);
    if (t != 1.0f) {
        return;
    }
    slot = g_synth_work->slot;
    desc.x = (w - 120) / 2 + x;
    desc.y = (h - 24) / 2 + y;
    desc.z = -10.0f;
    desc.a = 1;
    desc.b = -1;
    if (slot < 0) {
        desc.a = 1;
        print_text_desc("\x82\x64\x82\x6c\x82\x6f\x82\x73\x82\x78", &desc);
        return;
    }
    x += 12;
    y += 6;
    genes = g_minds[slot].genes;
    desc.x = x;
    desc.y = y;
    desc.z = -10.0f;
    desc.a = 0;
    desc.b = -1;
    for (i = 0; i < 12; i++) {
        desc.x = i / 3 * 72 + x;
        desc.y = i % 3 * 24 + y;
        sprintf(buf, "%2d", *genes++);
        draw_ascii_string(buf, desc.x + 32.0f, desc.y, -20, -1);
        print_text_desc(gene_get_name(i), &desc);
    }
}
void synth_draw_cell_counts(s32 rect)
{
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 z;
    s32 i;
    s32 slot;
    s32 unused;
    SynSprite desc;
    char buf[16];
    Rect r;
    u32 col;
    s32 n;

    z = -10;
    w = 0x178;
    h = 84;
    menu_get_panel_pos(rect, &x, &y);
    r.x = x;
    r.y = y;
    r.w = x + w;
    r.h = y + h;
    menu_draw_framed_rect_z(&r, z - 2, 1, 0xC0020202);
    x += 12;
    y += 6;
    slot = g_synth_work->slot;
    if (slot < 0) {
        return;
    }
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.a = 0;
    desc.b = -1;
    for (i = 0; i < 12; i++) {
        desc.x = i / 3 * 88 + x;
        desc.y = i % 3 * 24 + y;
        n = gd_item_get(i + 111);
        sprintf(buf, "%3d", n);
        if (n == 999) {
            col = 0xFFFF3333;
        } else {
            col = -1;
        }
        draw_ascii_string(buf, desc.x + 32.0f, desc.y, desc.z, col);
        print_text_desc(gene_get_name(i), &desc);
    }
}
void synth_draw_bank_abilities(s32 unused0)
{
    MindRecord *m;
    SynGameData *gd;
    s32 x;
    s32 y;
    s32 i;
    s32 id;
    s32 unused1;
    s32 lh;
    s32 unused2;
    SynSprite desc;

    gd = &menu_b_8C2EDFB0;
    x = 0x168;
    y = 0x118;
    lh = 24;
    print_text_c(D_8C08B39C[0], x, y, 0, -1);
    y += lh;
    id = g_synth_work->bank[g_synth_work->cursor_target[1]].slot;
    m = &gd->minds[id];
    desc.x = x;
    desc.y = y;
    desc.z = -10.0f;
    desc.a = 1;
    desc.b = -1;
    for (i = 0; i < 5; i++) {
        id = m->abilities[i];
        if (id >= 0) {
            desc.b = battle_ability_tab_color(id);
            desc.y = i * 24 + y;
            print_text_desc(ability_get_name(id), &desc);
        }
    }
}
void synth_draw_confirm_dialog(s32 unused, s32 kind)
{
    s32 sel;
    SynSprite desc;
    Rect r;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 z;
    s32 style;
    u32 col;
    s32 digits;
    char buf[64];
    s32 len;
    float t;

    w = strlen(D_8C08B448[kind]);
    h = 48;
    if (kind == 3 || kind == 2) {
        h = 64;
        digits = int_digit_count(g_synth_work->cost);
        format_sjis_int_padded(buf, g_synth_work->cost, digits);
        strcat(buf, D_8C08B3A0[0]);
        len = strlen(buf);
        if (w < len) {
            w = len;
        }
    } else if (kind == 1) {
        if (mind_is_special(g_minds[g_synth_work->slot].id) == 1) {
            h += 48;
        }
    }
    w *= 12;
    x = 0x140 - w / 2;
    y = 0xF0 - h / 2;
    z = -10;
    col = 0xC0020202;
    style = 1;
    t = dennou_slide_get();
    r.x = x - 12;
    r.y = y - 12;
    r.w = w + 24;
    r.h = h + 24;
    menu_draw_scaled_box_z(&r, z - 2, style, col, t);
    if (t != 1.0f) {
        return;
    }
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.a = 1;
    desc.b = -1;
    desc.x = text_center_x24(D_8C08B448[kind], w) + x;
    print_text_desc(D_8C08B448[kind], &desc);
    if (kind == 3 || kind == 2) {
        desc.y += 24.0f;
        desc.x = text_center_x24(buf, w) + x;
        print_text_desc(buf, &desc);
        y += 24;
    } else if (kind == 1 && h > 48) {
        desc.x = text_center_x24(D_8C08B45C[0], w) + x;
        desc.y += 24.0f;
        print_text_desc(D_8C08B45C[0], &desc);
        desc.x = text_center_x24(D_8C08B458[0], w) + x;
        desc.y += 24.0f;
        print_text_desc(D_8C08B458[0], &desc);
        y += 48;
    }
    y += 24;
    draw_ascii_string("YES NO", 0x110, y, z, -1);
    sel = g_synth_work->cursor[3];
    menu_draw_cursor_bar_z(sel * 56 + 0x110, y, z - 1, 48, 24);
}
void synth_draw_inherit_desc(s32 unused)
{
    SynGameData *gd;
    MindRecord *m;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 z;
    s32 unused1;
    s32 unused2;
    s32 ab;
    s32 sel;
    s32 lh;
    char buf[16];
    s32 col;
    SynSprite desc;
    float t;
    Rect r;

    gd = &menu_b_8C2EDFB0;
    x = 48;
    y = 120;
    w = 0xD8;
    h = 96;
    z = -20;
    t = dennou_slide_get();
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    menu_draw_scaled_box(&r, 1, 0xC0020202, t);
    x += 12;
    y += 12;
    lh = 24;
    m = &gd->minds[g_synth_work->old_slot];
    col = -1;
    desc.x = x;
    desc.y = y;
    desc.z = z;
    desc.a = 1;
    desc.b = col;
    sel = g_synth_work->cursor[4] - 1;
    if (sel < 0) {
        desc.x = x;
        desc.y = y + 24;
        print_text_desc(D_8C08B3A8[0], &desc);
        return;
    }
    ab = m->abilities[sel];
    print_text_wrapped0(ability_get_desc(ab), x, y, 1, col, 8);
    y += lh * 2;
    sprintf(buf, "MP%3d", ability_get_mp_cost(ab));
    draw_ascii_string(buf, x, y, -20, col);
    col = battle_target_scope_text(ability_get_scope(ab), buf);
    print_text_ex(buf, x + 96, y, z, 1, col);
}
void synth_draw_inherit_list(s32 unused)
{
    MindRecord *m;
    SynGameData *gd;
    s32 x;
    s32 y;
    s32 z;
    s32 i;
    s32 unused1;
    s32 ab;
    s32 unused2;
    s32 unused3;
    s32 lh;
    u32 col;
    SynSprite desc;
    s32 old_slot;
    s32 new_slot;
    Rect frame;
    Rect title;

    desc.x = 48.0f;
    desc.y = 56.0f;
    desc.z = -10.0f;
    desc.a = 0;
    desc.b = -1;
    title.x = desc.x - 6.0f;
    title.y = desc.y - 6.0f;
    title.w = 0xE4;
    title.h = 36;
    menu_draw_scaled_box_z(&title, desc.z - 2.0f, 4, 0xC0020202, 1.0f);
    print_text_desc(D_8C08B398[0], &desc);
    gd = &menu_b_8C2EDFB0;
    x = 84;
    y = 0x100;
    lh = 24;
    z = -30;
    menu_draw_cursor_bar_z(x, g_synth_work->cursor[4] * 24 + y, z, 0x90, 24);
    new_slot = g_synth_work->new_slot;
    old_slot = g_synth_work->old_slot;
    m = &gd->minds[old_slot];
    desc.x = x;
    desc.y = y;
    desc.z = z + 1;
    desc.a = 1;
    desc.b = -1;
    print_text_desc(D_8C08B394[0], &desc);
    desc.y += lh;
    for (i = 0; i < 5; i++) {
        ab = m->abilities[i];
        if (ab >= 0) {
            if (gd_mind_has_ability(new_slot, ab) == 1) {
                desc.b = 0xFF808080;
            } else {
                desc.b = -1;
            }
            menu_draw_color_swatch(x - 16, desc.y + 4.0f, desc.z, battle_ability_tab_color(ab));
            print_text_desc(ability_get_name(ab), &desc);
            desc.y += lh;
        }
    }
    col = 0xC0020202;
    frame.x = x - 24;
    frame.y = y - 6;
    frame.w = x + 0xA8;
    frame.h = desc.y + 6.0f;
    menu_draw_framed_rect_z(&frame, z - 2, 1, 0xC0020202);
}
void synth_st_top_menu(Task *task)
{
    s32 n;
    s32 sel;
    s32 i;
    s32 j;

    n = 4;
    if (g_synth_work->menu_anim == 0.0f) {
        sel = g_synth_work->cursor[0];
        if (B_8C2EF608.cur->repeat & 0x40) {
            sel--;
        } else if (B_8C2EF608.cur->repeat & 0x80) {
            sel++;
        }
        if (sel < 0) {
            sel = 3;
        } else if (sel >= 4) {
            sel = 0;
        }
        if (sel != g_synth_work->cursor[0]) {
            se_play(97);
            g_synth_work->menu_anim = 1.0f;
            g_synth_work->cursor_target[0] = sel;
        }
    } else {
        g_synth_work->menu_anim -= 1.0f / 6.0f;
        if (g_synth_work->menu_anim <= 0.0f) {
            g_synth_work->menu_anim = 0.0f;
            g_synth_work->cursor[0] = g_synth_work->cursor_target[0];
        }
    }
    synth_draw_menu_wheel(33);
    synth_draw_menu_desc(48);
    if (g_synth_work->menu_anim != 0.0f) {
        return;
    }
    if (B_8C2EF608.cur->pressed & 4) {
        i = gd_mind_owned_count();
        if (!i && g_synth_work->cursor[0] != 1) {
            sys_msg_show(8);
            se_play(0x83);
            return;
        }
        switch (g_synth_work->cursor[0]) {
        case 0:
            gd_cells_get_all(g_synth_work->cells);
            synth_cursor_reset(1);
            g_synth_work->cursor_aux[1] = menu_build_mind_list(g_synth_work->bank, 0x1000);
            synth_start_transition(task, synth_st_enhance_pick);
            g_synth_work->sort_label_frames = 0;
            se_play(0x81);
            break;
        case 3:
            synth_cursor_reset(1);
            g_synth_work->cursor_aux[1] = menu_build_mind_list(g_synth_work->bank, 0x1000);
            synth_start_transition(task, synth_st_decompose_pick);
            g_synth_work->sort_label_frames = 0;
            se_play(0x81);
            break;
        case 1:
            for (i = 0; i < 13; i++) {
                for (j = 12; j <= 15; j++) {
                    if (!gd_mind_is_owned(mind_from_rank_element(i, j))) {
                        goto found;
                    }
                }
            }
        found:
            if (i == 13) {
                sys_msg_show(5);
                se_play(0x83);
            } else {
                gd_cells_get_all(g_synth_work->cells);
                synth_genes_clear();
                synth_cursor_set(2, 1);
                synth_start_transition(task, synth_st_create_genes);
                se_play(0x81);
            }
            break;
        case 2:
            synth_start_transition(task, synth_st_swap);
            g_synth_work->sort_label_frames = 0;
            se_play(0x81);
            break;
        }
        synth_cursor_reset(5);
        synth_cursor_reset(6);
        synth_cursor_reset(7);
        return;
    } else if (B_8C2EF608.cur->pressed & 2) {
        se_play(0x82);
        synth_start_transition(task, synth_close);
    }
}
void synth_draw_memory_list(s32 rect)
{
    SynGameData *gd;
    s32 r[4];
    s32 x;
    s32 y;
    s32 z;
    s32 slot;
    s32 i;
    u32 col;
    s32 unused;
    u32 frame_col;
    float scale;
    s32 lh;
    SynSprite desc;
    u32 c1;
    u32 c0;

    gd = &menu_b_8C2EDFB0;
    lh = 20;
    menu_d_8C08B4E4[rect].y = 0x88;
    menu_d_8C08B4E4[rect].h = lh * (gd->count + 1);
    scale = (float)lh / 24.0f;
    if (g_synth_work->cursor[5] == 0) {
        z = -30;
        col = -1;
    } else {
        z = -50;
        col = 0xFFA0A0A0;
    }
    menu_get_panel_pos(rect, &x, &y);
    x -= (0.5f - fabs(g_synth_work->side_anim - 0.5f)) * 56.0f;
    c1 = c0 = 0xC0020202;
    r[0] = x;
    r[1] = y;
    r[2] = menu_d_8C08B4E4[rect].w + x;
    r[3] = menu_d_8C08B4E4[rect].h + y;
    frame_col = 0xFFC07010;
    if (col == -1) {
    } else {
        frame_col = 0xFF804000;
    }
    menu_draw_framed_rect_tint(r, z, 6, c1, frame_col);
    sprite_create_child_a(6, 35, x, y - 20, z + 5, frame_col);
    x += 12;
    y += 12;
    if (g_synth_work->cursor[5] == 0) {
        menu_draw_cursor_bar_z(x, g_synth_work->cursor[6] * lh + y, z + 2.5f, lh * 7, lh);
    }
    desc.x = x;
    desc.y = y;
    desc.z = z + 5.0f;
    desc.a = 1;
    desc.b = col;
    for (i = 0; i < gd->count; i++) {
        slot = gd->party[i];
        desc.y = lh * i + y;
        if (slot < 0) {
            desc.b = col;
            text_render_desc("\x81\x7c\x81\x7c\x81\x7c\x81\x7c\x81\x7c\x81\x7c\x81\x7c", &desc, scale);
        } else {
            if (gd->minds[slot].dead != 0) {
                desc.b = 0xFFFF3333;
            } else {
                desc.b = col;
            }
            text_render_desc(mind_get_name(gd->minds[slot].id), &desc, scale);
        }
    }
}
void synth_draw_bank_list(s32 rect)
{
    SynGameData *gd;
    Rect r;
    s32 x;
    s32 y;
    s32 z;
    s32 unused1;
    s32 unused2;
    s32 i;
    s32 top;
    s32 id;
    u32 col;
    u32 text_col;
    u32 frame_col;
    float scale;
    s32 lh;
    SynSprite desc;
    u32 c1;
    u32 c0;

    gd = &menu_b_8C2EDFB0;
    menu_get_panel_pos(rect, &x, &y);
    x += (0.5f - fabs(g_synth_work->side_anim - 0.5f)) * 56.0f;
    c1 = c0 = 0xC0020202;
    if (g_synth_work->cursor[5] == 1) {
        z = -30;
        col = -1;
    } else {
        z = -50;
        col = 0xFFA0A0A0;
    }
    frame_col = 0xFFA0A0C0;
    r.x = x;
    r.y = y;
    r.w = menu_d_8C08B4E4[rect].w + x;
    r.h = menu_d_8C08B4E4[rect].h + y;
    if (col == -1) {
    } else {
        frame_col = 0xFF707080;
    }
    sprite_create_child_a(6, 36, x + 96, y - 18, z + 5, frame_col);
    menu_draw_framed_rect_tint(&r.x, z, 5, c1, frame_col);
    y += 12;
    x += 12;
    lh = 20;
    scale = (float)lh / 24.0f;
    if (g_synth_work->cursor[5] == 1) {
        menu_draw_cursor_bar_z(x, g_synth_work->cursor[7] * lh + y, z + 2.5f, lh * 7, lh);
    }
    top = g_synth_work->cursor_target[7] - g_synth_work->cursor[7];
    menu_draw_scroll_arrows(lh * 7 + x, y, lh * 6, top, g_synth_work->cursor_aux[7], 6);
    desc.x = x;
    desc.y = y;
    desc.z = z + 5.0f;
    desc.a = 1;
    desc.b = text_col;
    for (i = 0; i < 6; i++) {
        if (top + i >= g_synth_work->cursor_aux[7]) {
            break;
        }
        if (gd->minds[g_synth_work->bank[top + i].slot].dead != 0) {
            desc.b = 0xFFFF3333;
        } else {
            desc.b = col;
        }
        id = g_synth_work->bank[top + i].key;
        desc.y = lh * i + y;
        text_render_desc(mind_get_name(id), &desc, scale);
    }
    if (g_synth_work->sort_label_frames > 0) {
        g_synth_work->sort_label_frames--;
        desc.x = x + 84;
        desc.y = lh * 6 + y + 4;
        desc.z = z + 4;
        desc.a = 1;
        desc.b = col;
        r.x = desc.x - 6.0f;
        r.y = desc.y;
        r.w = desc.x + 54.0f;
        r.h = desc.y + 24.0f;
        menu_draw_framed_rect_tint(&r.x, desc.z - 2.0f, 1, c1, frame_col);
        desc.x += text_center_x16(D_8C08B460[g_synth_work->sort_mode], 48);
        draw_ascii_string_desc(D_8C08B460[g_synth_work->sort_mode], &desc);
    }
}
void synth_st_swap(Task *task)
{
    s32 i;
    s32 blink;
    s32 m;
    s32 sel;
    s32 unused;
    s32 idx;

    synth_draw_header();
    if (g_synth_work->cursor[5] == 1) {
        draw_dialog_box(12, 0);
    } else {
        draw_dialog_box(11, 0);
    }
    synth_mind_list_update();
    blink = njCos((float)(menu_b_8C555CE8.count * 16) * 65536.0f / 360.0f) * 8.0f;
    synth_draw_memory_list(44);
    synth_draw_bank_list(45);
    if (dennou_slide_get() == 1.0f) {
        u32 col1;
        u32 col2;
        float ya;
        float yb;
        float amp;
        s32 h;

        amp = 3.0f;
        ya = yb = (s32)(njCos((float)(menu_b_8C555CE8.count * 8) * 65536.0f / 360.0f) * amp) + amp;
        if (g_synth_work->cursor[5] == 0) {
            col1 = -1;
            col2 = 0x50FFFFFF;
            yb = 0.0f;
        } else {
            col1 = 0x50FFFFFF;
            col2 = -1;
            ya = 0.0f;
        }
        sprite_create_child_a(26, 17, 236.0f, 160.0f - ya, -20.0f, col1);
        h = (g_memory_size + 1) * 20;
        ((ModelObj *)sprite_create_child_a(26, 17, 140.0f, h + yb + 160.0f, -20.0f, col2)->obj)->f60 = 0xC0;
    }
    if (g_synth_work->cursor[5] == 0) {
        sel = menu_b_8C2EDFB0.party[g_synth_work->cursor[6]];
    } else {
        sel = g_synth_work->bank[g_synth_work->cursor_target[7]].slot;
    }
    if (sel >= 0) {
        menu_draw_mind_card(16, &g_minds[sel], 0);
        menu_draw_ability_list(15, g_minds[sel].abilities);
    } else {
        menu_draw_mind_card(16, 0, 0);
        menu_draw_ability_list(15, 0);
    }
    if (g_synth_work->side_anim != 0.0f) {
        return;
    }
    if (B_8C2EF608.cur->pressed & 2) {
        se_play(0x82);
        synth_start_transition(task, synth_st_top_menu);
    } else if (B_8C2EF608.cur->pressed & 4) {
        if (g_synth_work->cursor[5] == 0) {
            idx = g_synth_work->cursor[6];
            m = menu_b_8C2EDFB0.party[idx];
            if (m >= 0) {
                MindRecord tmp;

                for (i = 0; i < 2; i++) {
                    if (menu_b_8C2EDFB0.field[i] == m) {
                        menu_b_8C2EDFB0.field[i] = -1;
                    }
                }
                tmp = g_minds[m];
                g_minds[m].id = -1;
                g_minds[65 - gd_minds_compact()] = tmp;
                menu_b_8C2EDFB0.party[idx] = -1;
                se_play(0x81);
            } else {
                se_play(0x83);
            }
        } else {
            s32 field;

            if (g_synth_work->cursor_aux[7] == 0) {
                return;
            }
            m = gd_roster_first_free();
            if (m == -1) {
                se_play(0x83);
                sys_msg_show(4);
            } else {
                menu_b_8C2EDFB0.party[m] = g_synth_work->bank[g_synth_work->cursor_target[7]].slot;
                field = gd_field_pair_first_free();
                if (field != -1) {
                    menu_b_8C2EDFB0.field[field] = menu_b_8C2EDFB0.party[m];
                }
                se_play(0x81);
                if (g_synth_work->bank[g_synth_work->cursor_target[7] + 1].slot == -1) {
                    menu_cursor_step_back(&g_synth_work->cursor[7], &g_synth_work->cursor_target[7]);
                }
            }
        }
    } else if ((B_8C2EF608.cur->pressed & 0x200) && sel >= 0) {
        g_synth_work->load_handle = model_slot_load0(g_minds[sel].id, 0);
        g_synth_work->return_state = task->update;
        g_synth_work->slot = sel;
        g_synth_work->side_view = 1;
        se_play(0x81);
        synth_start_transition(task, synth_st_detail_view);
    }
}
void synth_st_enhance_pick(Task *task)
{
    s32 unused1;
    s32 unused2;
    s32 unused3;
    s32 sel;

    synth_draw_header();
    if (g_synth_work->cursor[5] == 1) {
        draw_dialog_box(10, 0);
    } else {
        draw_dialog_box(9, 0);
    }
    sel = synth_mind_list_update();
    synth_draw_memory_list(44);
    synth_draw_bank_list(45);
    if (sel >= 0) {
        menu_draw_ability_list(37, g_minds[sel].abilities);
        menu_draw_mind_card(35, &g_minds[sel], 0);
    } else {
        menu_draw_ability_list(37, 0);
        menu_draw_mind_card(35, 0, 0);
    }
    if (sel >= 0 && gd_mind_gene_sum(sel) >= gd_mind_gene_capacity()) {
        synth_draw_warning_badge(1);
    }
    if (g_synth_work->side_anim != 0.0f) {
        return;
    }
    if (B_8C2EF608.cur->pressed & 2) {
        se_play(0x82);
        synth_start_transition(task, synth_st_top_menu);
    } else if (sel >= 0) {
        if (B_8C2EF608.cur->pressed & 4) {
            if (gd_mind_get_dead(sel) == 1) {
                se_play(0x83);
                sys_msg_show(2);
            } else if (gd_mind_gene_sum(sel) >= gd_mind_gene_capacity()) {
                se_play(0x83);
                sys_msg_show(1);
            } else {
                se_play(0x81);
                synth_cursor_set(2, 1);
                synth_genes_load_from_slot(sel);
                g_synth_work->slot = sel;
                synth_start_transition(task, synth_st_enhance_genes);
                return;
            }
            se_play(0x83);
        } else if (B_8C2EF608.cur->pressed & 0x200) {
            g_synth_work->load_handle = model_slot_load0(g_minds[sel].id, 0);
            g_synth_work->return_state = task->update;
            g_synth_work->slot = sel;
            g_synth_work->side_view = 1;
            synth_start_transition(task, synth_st_detail_view);
            se_play(0x81);
        }
    }
}
void synth_st_enhance_genes(Task *task)
{
    s32 unused1;
    s32 unused2;
    s16 *cells;
    s32 gi;
    s32 orig;
    s32 max;
    s32 busy;
    s32 cap;
    s32 total;
    s32 unused3;
    s32 id;
    s32 fam;
    s32 new_id;

    synth_draw_header();
    draw_dialog_box(13, 0);
    if (g_synth_work->ring_anim) {
        busy = 1;
        g_synth_work->ring_anim -= 1.0f / 6.0f;
        if (g_synth_work->ring_anim <= 0.0f) {
            g_synth_work->ring_anim = 0.0f;
            g_synth_work->cursor[2] = g_synth_work->cursor_target[2];
        }
    } else {
        busy = menu_cursor_move_se(&g_synth_work->cursor_target[2], 5, 0, 11, 26);
        if (busy) {
            g_synth_work->ring_anim = 1.0f;
        }
    }
    cells = g_synth_work->cells;
    gi = g_synth_work->cursor[2];
    orig = g_synth_work->genes_orig[gi];
    max = cells[gi] + orig;
    cap = gd_mind_gene_capacity();
    total = synth_genes_sum(g_synth_work->genes_edit);
    if (max > 99) {
        max = 99;
    }
    if (cap == total) {
        max = g_synth_work->genes_edit[gi];
    }
    if (!busy) {
        menu_cursor_move_step(&g_synth_work->genes_edit[gi], 8, orig, max, 5);
    }
    if (gd_mind_gene_capacity() < synth_genes_sum(g_synth_work->genes_edit)) {
        g_synth_work->genes_edit[gi] -= synth_genes_sum(g_synth_work->genes_edit) - gd_mind_gene_capacity();
    }
    gi = g_synth_work->slot;
    synth_draw_gene_editor(36);
    menu_draw_ability_list(37, g_minds[gi].abilities);
    menu_draw_mind_card(35, &g_minds[gi], 0);
    id = mind_rank_from_genes(g_synth_work->genes_edit);
    if (id > mind_get_rank(g_minds[gi].id)) {
        new_id = synth_select_result_mind(g_synth_work->genes_edit);
        fam = gd_mind_find_or_free_slot(new_id);
        if (gd_mind_slot_is_empty(fam) == 1) {
            g_synth_work->result_id = new_id;
            g_synth_work->cost = synth_mind_cost(new_id) - synth_mind_cost(g_minds[gi].id);
        } else {
            g_synth_work->result_id = -1;
        }
    } else {
        g_synth_work->result_id = -1;
    }
    total = synth_genes_sum(g_synth_work->genes_edit);
    if (g_synth_work->result_id >= 0 && total != synth_genes_sum(g_synth_work->genes_orig)) {
        synth_draw_warning_badge(2);
    }
    if (B_8C2EF608.cur->pressed & 2) {
        se_play(0x82);
        synth_start_transition(task, synth_st_enhance_pick);
        g_synth_work->sort_label_frames = 0;
    } else if (B_8C2EF608.cur->pressed & 4) {
        if (total != synth_genes_sum(g_synth_work->genes_orig)) {
            se_play(0x81);
            synth_cursor_reset(3);
            if (g_synth_work->result_id >= 0) {
                g_synth_work->cursor[3] = 1;
                task->update = synth_st_level_change_confirm;
            } else {
                task->update = synth_st_enhance_confirm;
            }
        } else {
            sys_msg_show(6);
            se_play(0x83);
        }
    }
}
void synth_st_level_change_confirm(Task *task)
{
    s32 unused1;
    s32 unused2;
    s32 unused3;
    s32 slot;
    s32 r;
    s32 id;
    s32 new_slot;
    char buf[32];
    s32 known;

    synth_draw_header();
    menu_cursor_move(&g_synth_work->cursor[3], 4, 0, 1);
    slot = g_synth_work->slot;
    synth_draw_confirm_dialog(41, 3);
    synth_draw_gene_editor(36);
    menu_draw_ability_list(37, g_minds[slot].abilities);
    synth_draw_money_box(0);
    menu_draw_mind_card(35, &g_minds[slot], 0);
    r = menu_poll_yesno(g_synth_work->cursor[3]);
    switch (r) {
    case 1:
        if (g_money < g_synth_work->cost) {
            se_play(0x83);
            sys_msg_show(22);
            task->update = synth_st_enhance_genes;
            break;
        }
        gd_money_add(-g_synth_work->cost);
        id = g_synth_work->result_id;
        new_slot = gd_mind_find_or_free_slot(id);
        known = gd_found_test(id);
        gd_mind_init_genes32(new_slot, id, g_synth_work->genes_edit);
        if (known != 1) {
            gd_found_clear(id);
        }
        g_synth_work->old_slot = g_synth_work->slot;
        g_synth_work->new_slot = new_slot;
        g_synth_work->new_ability_count = gd_mind_ability_count(new_slot);
        se_play(0x81);
        synth_play_result_movie();
        g_synth_work->load_handle = model_slot_load0(g_synth_work->result_id, 0);
        synth_start_transition(task, synth_st_level_change_movie);
        break;
    case 2:
        synth_cursor_reset(3);
        se_play(0x82);
        task->update = synth_st_enhance_confirm;
        break;
    }
}
void synth_st_level_change_movie(Task *task)
{
    s32 i;

    if (!movie_is_active(0)) {
        gd_found_set(g_synth_work->result_id);
        for (i = 0; i < 12; i++) {
            g_synth_work->cells[i] = -g_synth_work->genes_edit[i] + g_synth_work->genes_orig[i];
        }
        gd_cells_add_all(g_synth_work->cells);
        B_8C2EDF68.movie_flags &= ~1;
        g_synth_work->side_view = 1;
        task->update = synth_st_level_change_result;
        menu_b_8C555CE8.flash_color = 0xFFC0C0C0;
        menu_b_8C555CE8.flash_alpha = 1.0f;
        bgm_pause(0, 0);
        bgm_pause(1, 0);
    }
}
void synth_st_enhance_confirm(Task *task)
{
    s32 unused1;
    s32 unused2;
    s32 unused3;
    s32 slot;
    s32 r;
    SynStats base;
    SynStats stats;
    SynStats old;
    MindRecord *m;

    synth_draw_header();
    menu_cursor_move(&g_synth_work->cursor[3], 4, 0, 1);
    slot = g_synth_work->slot;
    synth_draw_confirm_dialog(38, 0);
    synth_draw_gene_editor(36);
    menu_draw_ability_list(37, g_minds[slot].abilities);
    menu_draw_mind_card(35, &g_minds[slot], 0);
    r = menu_poll_yesno(g_synth_work->cursor[3]);
    switch (r) {
    case 1:
        m = &g_minds[slot];
        gd_mind_set_genes(slot, g_synth_work->genes_edit);
        mind_get_base_stats(m->id, &stats);
        gene_calc_stat_bonuses(&base, m->genes);
        stat5_add(&stats, &base, &stats);
        stat7_clamp(&stats);
        gd_mind_get_stats(slot, &old);
        stat5_sub(&stats, &old, &g_synth_work->stat_delta);
        g_synth_work->new_stats = stats;
        g_synth_work->enhance_t = 0.0f;
        g_synth_work->anim_step = 0;
        g_synth_work->changed_mask = 0;
        se_play(0x81);
        task->update = synth_st_enhance_sweep;
        break;
    case 2:
        se_play(0x82);
        task->update = synth_st_enhance_genes;
        break;
    }
}
void synth_st_level_change_result(Task *task)
{
    s32 unused1;
    s32 x;
    s32 y;
    s32 unused2;
    s32 id;
    s32 slot;
    char buf[32];

    x = 200;
    y = 48;
    if (menu_b_8C555CE8.flash_alpha != 0.0f) {
        menu_b_8C555CE8.flash_alpha -= 0.05f;
        if (menu_b_8C555CE8.flash_alpha < 0.0f) {
            menu_b_8C555CE8.flash_alpha = 0.0f;
        }
    }
    if (!synth_mind_model_ready()) {
        return;
    }
    slot = g_synth_work->new_slot;
    id = g_minds[slot].id;
    menu_draw_slot_name_panel(20, slot);
    menu_draw_ability_list(37, g_minds[slot].abilities);
    menu_draw_mind_card(35, &g_minds[slot], 0);
    if (menu_b_8C555CE8.flash_alpha != 0.0f) {
        return;
    }
    if (B_8C2EF608.cur->pressed & 6) {
        se_play(0x81);
        ((ModelObj *)g_synth_work->mind_model_task->obj)->visible = 0;
        task_kill(g_synth_work->mind_model_task);
        model_slot_free(0);
        g_synth_work->cursor[4] = 1;
        task->update = synth_st_inherit_select;
    }
}
void synth_st_inherit_select(Task *task)
{
    MindRecord *m_old;
    MindRecord *m_new;
    s32 unused1;
    s32 unused2;
    s32 unused3;
    s32 n_new;
    s32 n_old;
    s32 sel;
    char buf[24];

    draw_dialog_box(14, 0);
    n_old = gd_mind_ability_count(g_synth_work->old_slot);
    menu_cursor_move(&g_synth_work->cursor[4], 2, 0, n_old);
    synth_draw_inherit_list(0);
    synth_draw_inherit_desc(0);
    menu_draw_slot_ability_cards(18, g_synth_work->new_slot);
    sel = g_synth_work->cursor[4] - 1;
    m_old = &g_minds[g_synth_work->old_slot];
    m_new = &g_minds[g_synth_work->new_slot];
    n_new = gd_mind_ability_count(g_synth_work->new_slot);
    if (B_8C2EF608.cur->pressed & 4) {
        if (sel < 0) {
            se_play(0x81);
            synth_cursor_reset(3);
            task->update = synth_st_inherit_confirm;
            return;
        }
        if (gd_mind_has_ability(g_synth_work->new_slot, m_old->abilities[sel]) == 1) {
            se_play(0x83);
        } else if (n_new == 5) {
            se_play(0x83);
        } else {
            m_new->abilities[n_new++] = m_old->abilities[sel];
            m_old->abilities[sel] = -1;
            gd_mind_compact_abilities(g_synth_work->old_slot);
            se_play(0x81);
            if (n_new == 5) {
                g_synth_work->cursor[4] = 0;
            }
        }
    } else if (B_8C2EF608.cur->pressed & 2) {
        if (n_new > g_synth_work->new_ability_count) {
            m_old->abilities[n_old] = m_new->abilities[n_new - 1];
            m_new->abilities[n_new - 1] = -1;
            se_play(0x82);
        } else {
            se_play(0x83);
        }
    }
}
void synth_st_inherit_confirm(Task *task)
{
    s32 unused1;
    s32 r;
    char buf[24];
    s32 ri;
    s32 fi;
    s32 id;

    menu_cursor_move(&g_synth_work->cursor[3], 4, 0, 1);
    synth_draw_confirm_dialog(42, 4);
    synth_draw_inherit_list(0);
    synth_draw_inherit_desc(0);
    menu_draw_slot_ability_cards(18, g_synth_work->new_slot);
    r = menu_poll_yesno(g_synth_work->cursor[3]);
    switch (r) {
    case 1:
        id = g_minds[g_synth_work->slot].id;
        ri = gd_roster_find_mind_id(id);
        fi = gd_field_pair_find_mind_id(id);
        gd_mind_remove_by_id(id);
        if (ri != -1) {
            menu_b_8C2EDFB0.party[ri] = g_synth_work->new_slot;
            if (fi != -1) {
                menu_b_8C2EDFB0.field[fi] = g_synth_work->new_slot;
            }
        }
        gd_mind_sort_abilities(g_synth_work->new_slot);
        se_play(0x81);
        task->update = synth_st_top_menu;
        break;
    case 2:
        g_synth_work->cursor[4] = 0;
        se_play(0x82);
        task->update = synth_st_inherit_select;
        break;
    }
}
void synth_st_enhance_sweep(Task *task)
{
    s32 i;
    s32 slot;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 z;
    MindRecord *m;

    synth_draw_header();
    slot = g_synth_work->slot;
    m = &g_minds[slot];
    synth_draw_gene_editor(36);
    menu_draw_ability_list(37, g_minds[slot].abilities);
    menu_draw_mind_card(35, &g_minds[slot], g_synth_work->changed_mask);
    if (g_synth_work->enhance_t < 1.0f) {
        MenuRect *bar;
        u32 col = -1;
        s32 barh;
        s32 se;
        s32 step;
        float thr[6] = { 0.32f, 0.41f, 0.5f, 0.590000033f, 0.77f, 1.5f };

        bar = &D_8C08B714;
        barh = bar->h * g_synth_work->enhance_t;
        se = 39;
        z = -10;
        {
            Rect r;
            u32 c_top;
            u32 c_bot;

            c_top = 0x20FFFFFF;
            c_bot = 0x80FFFFFF;
            r.x = bar->x;
            r.y = bar->y + barh - 16;
            r.w = bar->x + bar->w;
            r.h = bar->y + barh;
            draw_rect_4color(&r, z, c_top, c_top, c_bot, c_bot);
            draw_line(bar->x, bar->y + barh, bar->x + bar->w, bar->y + barh, z, col, col);
        }
        g_synth_work->enhance_t += 0.025f;
        step = g_synth_work->anim_step;
        if (g_synth_work->enhance_t >= thr[step]) {
            s32 old;

            old = g_synth_work->changed_mask;
            switch (step) {
            case 0:
                if (g_synth_work->stat_delta.v[0]) {
                    g_synth_work->changed_mask |= 1;
                }
                m->atk = g_synth_work->new_stats.v[0];
                break;
            case 1:
                if (g_synth_work->stat_delta.v[1]) {
                    g_synth_work->changed_mask |= 2;
                }
                m->def = g_synth_work->new_stats.v[1];
                break;
            case 2:
                if (g_synth_work->stat_delta.v[2]) {
                    g_synth_work->changed_mask |= 4;
                }
                m->spd = g_synth_work->new_stats.v[2];
                break;
            case 3:
                if (g_synth_work->stat_delta.v[3]) {
                    g_synth_work->changed_mask |= 8;
                }
                m->hp_max = m->hp = g_synth_work->new_stats.v[3];
                break;
            case 4:
                if (g_synth_work->stat_delta.v[4]) {
                    g_synth_work->changed_mask |= 16;
                }
                m->mp_max = m->mp = g_synth_work->new_stats.v[4];
                break;
            }
            g_synth_work->anim_step++;
            if (old != g_synth_work->changed_mask) {
                se_play(se);
            }
        }
    } else {
        char *text;
        Rect r;
        float t;
        SynSprite desc;

        text = D_8C08B3AC[0];
        t = dennou_slide_get();
        w = (s32)strlen(text) * 24 / 2 + 24;
        h = 36;
        x = 0x140 - w / 2;
        y = 0xF0 - h / 2;
        z = -10;
        if (t == 1.0f) {
            desc.x = x + 12;
            desc.y = y + 6;
            desc.z = z;
            desc.a = 1;
            desc.b = -1;
            print_text_desc(text, &desc);
        }
        r.x = x;
        r.y = y;
        r.w = w;
        r.h = h;
        menu_draw_scaled_box_z(&r, z - 1, 1, 0xC0020202, t);
        if (B_8C2EF608.cur->pressed & 6) {
            for (i = 0; i < 12; i++) {
                g_synth_work->cells[i] = -g_synth_work->genes_edit[i] + g_synth_work->genes_orig[i];
            }
            gd_cells_add_all(g_synth_work->cells);
            se_play(0x81);
            synth_start_transition(task, synth_st_enhance_pick);
            g_synth_work->sort_label_frames = 0;
            gd_cells_get_all(g_synth_work->cells);
        }
    }
}
void synth_st_decompose_pick(Task *task)
{
    s32 unused1;
    s32 unused2;
    s32 sel;

    synth_draw_header();
    if (g_synth_work->cursor[5] == 1) {
        draw_dialog_box(10, 0);
    } else {
        draw_dialog_box(9, 0);
    }
    sel = synth_mind_list_update();
    synth_draw_memory_list(44);
    synth_draw_bank_list(45);
    g_synth_work->slot = sel;
    synth_draw_mind_genes(46);
    if (sel >= 0) {
        menu_draw_ability_list(37, g_minds[sel].abilities);
        menu_draw_mind_card(35, &g_minds[sel], 0);
    } else {
        menu_draw_ability_list(37, 0);
        menu_draw_mind_card(35, 0, 0);
    }
    if (g_synth_work->side_anim != 0.0f) {
        return;
    }
    if (B_8C2EF608.cur->pressed & 2) {
        se_play(0x82);
        synth_start_transition(task, synth_st_top_menu);
    } else if (sel >= 0) {
        if (B_8C2EF608.cur->pressed & 4) {
            if (gd_mind_get_dead(sel) != 1) {
                se_play(0x81);
                task->update = synth_st_decompose_confirm;
                g_synth_work->slot = sel;
                synth_cursor_reset(3);
                g_synth_work->cursor[3] = 1;
            } else {
                se_play(0x83);
                sys_msg_show(2);
            }
        } else if (B_8C2EF608.cur->pressed & 0x200) {
            g_synth_work->load_handle = model_slot_load0(g_minds[sel].id, 0);
            g_synth_work->return_state = task->update;
            g_synth_work->slot = sel;
            g_synth_work->side_view = 1;
            se_play(0x81);
            synth_start_transition(task, synth_st_detail_view);
        }
    }
}
void synth_st_decompose_confirm(Task *task)
{
    s32 unused1;
    s32 slot;
    s32 r;
    s32 unused2;
    s32 unused3;

    synth_draw_header();
    menu_cursor_move(&g_synth_work->cursor[3], 4, 0, 1);
    slot = g_synth_work->slot;
    synth_draw_mind_genes(46);
    synth_draw_confirm_dialog(39, 1);
    synth_draw_memory_list(44);
    synth_draw_bank_list(45);
    menu_draw_ability_list(37, g_minds[slot].abilities);
    menu_draw_mind_card(35, &g_minds[slot], 0);
    r = menu_poll_yesno(g_synth_work->cursor[3]);
    switch (r) {
    case 1:
        se_play(0x81);
        task->update = synth_st_decompose_drain;
        break;
    case 2:
        se_play(0x82);
        task->update = synth_st_decompose_pick;
    }
}
void synth_st_decompose_drain(Task *task)
{
    s32 unused1;
    s32 unused2;
    s32 i;
    s32 slot;
    s32 step;
    s32 n;
    s32 unused3;
    s16 *genes;
    s32 any;

    synth_draw_header();
    slot = g_synth_work->slot;
    synth_draw_memory_list(44);
    synth_draw_bank_list(45);
    synth_draw_mind_genes(46);
    synth_draw_cell_counts(47);
    if (slot >= 0) {
        menu_draw_ability_list(37, g_minds[slot].abilities);
        menu_draw_mind_card(35, &g_minds[slot], 0);
    } else {
        menu_draw_ability_list(37, 0);
        menu_draw_mind_card(35, 0, 0);
        return;
    }
    step = 1;
    if (B_8C2EF608.cur->held & 4) {
        step *= 4;
    }
    any = 0;
    genes = g_minds[slot].genes;
    for (i = 0; i < 12; i++) {
        if (genes[i] > 0) {
            if (genes[i] < step) {
                n = genes[i];
            } else {
                n = step;
            }
            genes[i] -= n;
            gd_item_add(i + 111, n);
            any = 1;
        }
    }
    if (!any && (B_8C2EF608.cur->pressed & 6)) {
        se_play(0x81);
        gd_mind_remove_by_id(g_minds[g_synth_work->slot].id);
        if (gd_mind_owned_count()) {
            if (g_synth_work->cursor[5] == 1) {
                if (g_synth_work->bank[g_synth_work->cursor_target[7] + 1].slot == -1) {
                    menu_cursor_step_back(&g_synth_work->cursor[7], &g_synth_work->cursor_target[7]);
                }
            }
            task->update = synth_st_decompose_pick;
        } else {
            g_synth_work->slot = -1;
            synth_start_transition(task, synth_st_top_menu);
        }
    }
}
void func_8c057260(s32 unused)
{
}
void synth_st_create_genes(Task *task)
{
    s32 unused1;
    s32 unused2;
    s16 *cells;
    s32 gi;
    s32 fam;
    s32 cap;
    s32 total;
    s32 max;
    s32 busy;

    synth_draw_header();
    draw_dialog_box(15, 0);
    if (g_synth_work->ring_anim) {
        busy = 1;
        g_synth_work->ring_anim -= 1.0f / 6.0f;
        if (g_synth_work->ring_anim <= 0.0f) {
            g_synth_work->ring_anim = 0.0f;
            g_synth_work->cursor[2] = g_synth_work->cursor_target[2];
        }
    } else {
        busy = menu_cursor_move_se(&g_synth_work->cursor_target[2], 5, 0, 11, 26);
        if (busy) {
            g_synth_work->ring_anim = 1.0f;
        }
    }
    cells = g_synth_work->cells;
    gi = g_synth_work->cursor[2];
    max = cells[gi];
    cap = gd_mind_gene_capacity();
    total = synth_genes_sum(g_synth_work->genes_edit);
    if (max > 99) {
        max = 99;
    }
    if (cap == total) {
        max = g_synth_work->genes_edit[gi];
    }
    if (!busy) {
        menu_cursor_move_step(&g_synth_work->genes_edit[gi], 8, 0, max, 5);
    }
    if (gd_mind_gene_capacity() < synth_genes_sum(g_synth_work->genes_edit)) {
        g_synth_work->genes_edit[gi] -= synth_genes_sum(g_synth_work->genes_edit) - gd_mind_gene_capacity();
    }
    total = synth_genes_sum(g_synth_work->genes_edit);
    if (total) {
        gi = synth_select_result_mind(g_synth_work->genes_edit);
    }
    synth_draw_gene_editor(36);
    if (total) {
        if (!gd_found_test(gi)) {
            menu_draw_ability_list(37, (s16 *)2);
        } else {
            menu_draw_ability_list(37, util_b_8C6F4884[gi].abilities);
        }
        menu_draw_mind_base_card(35, &util_b_8C6F4884[gi]);
    } else {
        menu_draw_ability_list(37, 0);
        menu_draw_mind_base_card(35, 0);
    }
    if (total) {
        fam = gd_mind_find_or_free_slot(gi);
        if (!gd_mind_slot_is_empty(fam)) {
            synth_draw_warning_badge(0);
        }
    }
    fam = gd_mind_find_or_free_slot(gi);
    g_synth_work->result_id = gi;
    if (B_8C2EF608.cur->pressed & 2) {
        synth_start_transition(task, synth_st_top_menu);
        se_play(0x82);
    } else if (B_8C2EF608.cur->pressed & 4) {
        if (synth_genes_sum(g_synth_work->genes_edit)) {
            if (!gd_mind_slot_is_empty(fam)) {
                sys_msg_show(3);
                se_play(0x83);
            } else {
                se_play(0x81);
                g_synth_work->cost = synth_mind_cost(gi);
                task->update = synth_st_create_confirm;
                synth_cursor_reset(3);
            }
        } else {
            sys_msg_show(6);
            se_play(0x83);
        }
    } else if ((B_8C2EF608.cur->pressed & 0x200) && total && gd_found_test(gi) == 1) {
        g_synth_work->load_handle = model_slot_load0(gi, 0);
        g_synth_work->return_state = task->update;
        g_synth_work->slot = 1000;
        g_synth_work->side_view = 1;
        synth_start_transition(task, synth_st_detail_view);
        se_play(0x81);
    }
}
void synth_st_create_confirm(Task *task)
{
    s32 unused1;
    s32 unused2;
    s32 unused3;
    s32 r;
    s32 id;
    s32 slot;
    s32 unused4;
    s32 unused5;
    s32 known;
    s32 ri;
    s32 chance;
    s32 sp;
    s32 fam;

    synth_draw_header();
    id = g_synth_work->result_id;
    menu_cursor_move(&g_synth_work->cursor[3], 4, 0, 1);
    synth_draw_gene_editor(36);
    synth_draw_confirm_dialog(40, 2);
    menu_draw_mind_base_card(35, &util_b_8C6F4884[id]);
    if (!gd_found_test(id)) {
        menu_draw_ability_list(37, (s16 *)2);
    } else {
        menu_draw_ability_list(37, util_b_8C6F4884[id].abilities);
    }
    synth_draw_money_box(0);
    r = menu_poll_yesno(g_synth_work->cursor[3]);
    switch (r) {
    case 1:
        if (g_money < g_synth_work->cost) {
            se_play(0x83);
            sys_msg_show(22);
            task->update = synth_st_create_genes;
            break;
        }
        gd_money_add(-g_synth_work->cost);
        gd_minds_compact();
        g_synth_work->special = 0;
        if (gd_item_get(104)) {
            chance = 50;
        } else {
            chance = 10;
        }
        if (rand() % 99 <= chance && gd_found_test(id) == 1 && util_b_8C6F4884[id].kind == 13) {
            sp = mind_get_rank_special(id);
            if (sp >= 0) {
                fam = gd_mind_find_or_free_slot(sp);
                if (gd_mind_slot_is_empty(fam) == 1) {
                    g_synth_work->result_id = id = sp;
                    g_synth_work->special = 1;
                }
            }
        }
        slot = gd_mind_find_or_free_slot(id);
        known = gd_found_test(id);
        gd_mind_init_genes32(slot, id, g_synth_work->genes_edit);
        if (known != 1) {
            gd_found_clear(id);
        }
        ri = gd_roster_first_free();
        if (ri != -1) {
            menu_b_8C2EDFB0.party[ri] = slot;
        }
        se_play(0x81);
        synth_play_result_movie();
        g_synth_work->load_handle = model_slot_load0(g_synth_work->result_id, 0);
        synth_start_transition(task, synth_st_create_movie);
        break;
    case 2:
        se_play(0x82);
        task->update = synth_st_create_genes;
        break;
    }
}
void synth_st_create_movie(Task *task)
{
    s32 i;

    if (!movie_is_active(0)) {
        gd_found_set(g_synth_work->result_id);
        for (i = 0; i < 12; i++) {
            g_synth_work->cells[i] = -g_synth_work->genes_edit[i];
        }
        gd_cells_add_all(g_synth_work->cells);
        B_8C2EDF68.movie_flags &= ~1;
        g_synth_work->side_view = 1;
        synth_start_transition(task, mind_special_show);
        dennou_slide_set(0.0f, 1.0f / 12.0f);
        menu_b_8C555CE8.flash_color = 0xFFC0C0C0;
        menu_b_8C555CE8.flash_alpha = 1.0f;
        bgm_pause(0, 0);
        bgm_pause(1, 0);
    }
}
void mind_special_show(Task *task)
{
    s32 x;
    s32 y;
    s32 id;
    s32 slot;
    u32 col;

    x = 200;
    y = 48;
    id = g_synth_work->result_id;
    if (menu_b_8C555CE8.flash_alpha != 0.0f) {
        menu_b_8C555CE8.flash_alpha -= 1.0f / 20.0f;
        if (menu_b_8C555CE8.flash_alpha < 0.0f) {
            menu_b_8C555CE8.flash_alpha = 0.0f;
        }
    }
    if (!synth_mind_model_ready()) {
        return;
    }
    if (g_synth_work->special && dennou_slide_get() == 1.0f) {
        col = (s32)(njCos((float)(menu_b_8C555CE8.count * 8) * 65536.0f / 360.0f) * 96.0f) + 150 << 24 | 0x00CD784E;
        draw_ascii_string("SPECIAL MIND", 64, 0xC4, -10, col);
    }
    slot = gd_mind_find_or_free_slot(id);
    menu_draw_slot_name_panel(20, slot);
    menu_draw_ability_list(37, g_minds[slot].abilities);
    menu_draw_mind_card(35, &g_minds[slot], 0);
    if (menu_b_8C555CE8.flash_alpha != 0.0f) {
        return;
    }
    if (B_8C2EF608.cur->pressed & 6) {
        se_play(0x82);
        ((ModelObj *)g_synth_work->mind_model_task->obj)->visible = 0;
        task_kill(g_synth_work->mind_model_task);
        model_slot_free(0);
        synth_start_transition(task, synth_st_top_menu);
    }
}
void synth_st_detail_view(Task *task)
{
    s32 i;
    MindRecord tmp;
    s32 id;

    draw_dialog_box(18, 0);
    if (g_synth_work->slot == 1000) {
        id = g_synth_work->result_id;
        for (i = 0; i < 5; i++) {
            tmp.abilities[i] = util_b_8C6F4884[id].abilities[i];
        }
        menu_draw_release_effect(21, id);
        menu_draw_ability_cards(18, &tmp);
        menu_draw_mind_name_panel(20, id);
    } else {
        menu_draw_release_effect(21, g_minds[g_synth_work->slot].id);
        menu_draw_slot_ability_cards(18, g_synth_work->slot);
        menu_draw_slot_name_panel(20, g_synth_work->slot);
    }
    if (!synth_mind_model_ready()) {
        return;
    }
    if (B_8C2EF608.cur->pressed & 0x202) {
        se_play(0x82);
        ((ModelObj *)g_synth_work->mind_model_task->obj)->visible = 0;
        task_kill(g_synth_work->mind_model_task);
        model_slot_free(0);
        synth_start_transition(task, g_synth_work->return_state);
    }
}
