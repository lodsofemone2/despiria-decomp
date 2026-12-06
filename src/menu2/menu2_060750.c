/* menu2_060750.c -- translation unit menu2_060750 (menu2), 0x8C060750-0x8C062164, 16 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

/* link: all */
#include "types.h"
#include "task.h"
#include <ninja.h>

/* from src/menu2/database_draw_mind_name.c */
typedef struct MenuPos {
    short x, y;
    int pad[3];
} MenuPos;                       /* 16 bytes */

/* Menu2Work: 0x9E8 bytes, task work of database_create; pointer at 8C2EF53C */
typedef struct M2Slot {
    int id;
    float key;                   /* sort key */
} M2Slot;

typedef struct M2Name {
    char name[26];
    unsigned char file[2];       /* 0x1A */
    short glyph[3];              /* 0x1C */
    short sort;                  /* 0x22 */
} M2Name;

typedef struct M2Rect {
    int x0, y0, x1, y1;
} M2Rect;

typedef struct M2Colors {
    int c[4];
} M2Colors;

typedef struct SprQuad {
    float x0, y0, x1, y1;
    float u0, v0, u1, v1;
} SprQuad;

typedef struct TextDesc {
    float x, y, z;
    int flags;                   /* 0x0C */
    int color;                   /* 0x10 */
} TextDesc;

typedef struct M2Work {
    M2Slot items[301];           /* 0x000 */
    int sel[4];                  /* 0x968: [0] list (0 = left, else right tab), [1] row,
                                  * [2] tab column, [3] tab row */
    int top[4];                  /* 0x978: [1] first visible row */
    M2Name *names_tab[2];        /* 0x988 */
    int count_tab[2];            /* 0x990 */
    int num_tab[2];              /* 0x998 */
    char **glyph_tab[2];         /* 0x9A0 */
    M2Name *names;               /* 0x9A8 */
    char **glyphs;               /* 0x9AC */
    int load;                    /* 0x9B0 */
    int load_buf;                /* 0x9B4 */
    int count;                   /* 0x9B8 */
    int msg_font;                /* 0x9BC */
    int f9c0;                    /* 0x9C0: show the stats page */
    Task *model;                 /* 0x9C4 */
    unsigned int motion;         /* 0x9C8 */
    float rot_y;                 /* 0x9CC */
    float rot_x;                 /* 0x9D0 */
    float dist;                  /* 0x9D4 */
    int scroll;                  /* 0x9D8: rows left to scroll, signed */
    TaskFunc prev;               /* 0x9DC */
    TaskFunc next;               /* 0x9E0 */
    int timer;                   /* 0x9E4 */
} M2Work;

extern int B_8C2EDFB0;
extern MenuPos D_8C08B4E4[];
extern M2Work *g_menu2_work;

char *mind_get_name(int font);
void print_text_c(char *text, int x, int y, int flags, int color);
void menu_draw_corner_lines(int item);
Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);
void task_kill(Task *task);
void dennou_slide_set(float a, float b);
float dennou_slide_get_speed(void);
float dennou_slide_step(void);
void pad_suspend(void);
void database_st_top(Task *task);
void database_destroy(Task *task);
void database_st_transition(Task *task);
void menu_get_panel_pos(int item, int *x, int *y);
void menu_draw_cursor_bar(int x, int y, int w, int h);
extern char *D_8C08B904[];
extern char *D_8C08B908[];
extern char D_8C079F88[];         /* "%3d/%3d" */
extern char D_8C079F6C[];         /* placeholder dashes */
int sprintf(char *buf, const char *fmt, ...);
unsigned long strlen(const char *s);
void draw_ascii_string(char *s, int x, int y, int z, int color);
void menu_draw_scroll_arrows(int x, int y, int w, int top, int count, int rows);
int dict_get_level(int id);
int dict_is_unread(int id);
void text_render_desc(char *text, TextDesc *desc, float scale);
void draw_ascii_string_desc(char *text, TextDesc *desc);
void text_render_glyphs(char *text, TextDesc *desc, int count);
extern char *D_8C08B8FC[];
extern char *D_8C08B900[];
extern unsigned int B_8C555CE8;   /* frame counter */
#include "pad.h"
int file_load_done(int handle);
int dict_has_alt_image(int id);
void menu_load_preview_tex(int *handle, int *buf, int file, int a);
int tex_slot_ready(int tex);
void draw_sprite_uv_c(SprQuad *q, int tex, float z, int attr);
void draw_vgradient(M2Rect *rect, float z, int col0, int col1);
int gene_family_color(int c);
int gd_found_test(int id);
extern M2Colors D_8C079FA0;
extern char D_8C079F90[];
extern M2Name *B_8C6F4890;
extern M2Name *B_8C6F4894;
extern char **B_8C6F4898;
extern char **B_8C6F489C;
extern unsigned short B_8C2EDF84;
extern unsigned short B_8C2EDF86;
extern unsigned short B_8C2EDF88;
extern unsigned short B_8C2EDF8A;
void sort_items(int a, int n, M2Slot *list);
void mind_sort_list_by_key(M2Work *w, int a);
void draw_dialog_box(int a, int b);
void se_play(int id);
int menu_cursor_move(int *p, int a, int b, int c);
void database_st_entries(Task *task);
void database_st_mind_grid(Task *task);
void database_st_close(Task *task);
void database_change_state(Task *task, TaskFunc next);
void database_draw_top_menu(int item);
int menu_scroll_cursor_move(int *row, int *top, int a, int b, int c, int d, int e, int max);
void dict_clear_unread(int id);
int model_slot_load0(int id, int a);
void database_draw_entry_list(int item);
void database_draw_entry_text(int item);
void database_draw_entry_pic(int item);
void database_draw_mind_grid(void);
void database_st_top(Task *task);
void database_st_mind_viewer(Task *task);

typedef struct M2Obj {
    u8 pad00[0x4C];
    float alpha;                 /* 0x4C */
    u8 pad50[0x5C - 0x50];
    int show;                    /* 0x5C */
    u8 pad60[0x6C - 0x60];
    int state;                   /* 0x6C: motion state */
} M2Obj;

typedef struct M2Mind {
    u8 pad00[0x24];
    short abil[22];              /* 0x24 */
} M2Mind;                        /* 0x50 */

extern M2Mind *B_8C6F4884;
extern unsigned char D_8C079FB0[];
void menu_draw_ability_list(int a, short *abil);
void menu_draw_mind_base_card(int a, M2Mind *m);
void menu_draw_release_effect(int a, int id);
Task *model_create(float scale, int a, Vec3f pos);
void movie_cam_set_target(float x, float y, float z);
void movie_cam_set_orbit(float ry, float rx, float dist);
void movie_cam_reset(void);
void model_set_motion(M2Obj *obj, int motion);
void model_slot_free(int slot);
int abs(int n);
void database_draw_mind_name(int item);

Task *database_create(int *result)
{
    Task *task;
    int unused;

    task = task_create(0, sizeof(M2Work), database_st_top, database_destroy, 9, 0, 3, 0);
    if (task == NULL) {
        return NULL;
    }
    task->user_ptr = result;
    *result = 0;
    g_menu2_work = task->work;
    return task;
}
void database_st_close(Task *task)
{
    task_kill(task);
}
void database_destroy(Task *task)
{
    int unused;

    if (task->user_ptr != NULL) {
        *(int *)task->user_ptr = 1;
    }
}
void database_change_state(Task *task, TaskFunc next)
{
    g_menu2_work->prev = task->update;
    g_menu2_work->next = next;
    task->update = database_st_transition;
    dennou_slide_set(1.0f, -1.0f / 6.0f);
}
void database_st_transition(Task *task)
{
    float f;

    pad_suspend();
    if (dennou_slide_get_speed() < 0.0f) {
        f = dennou_slide_step();
        if (g_menu2_work->prev != NULL) {
            g_menu2_work->prev(task);
        }
        if (f <= 0.0f) {
            dennou_slide_set(0.0f, 1.0f / 9.0f);
        }
    } else {
        if (g_menu2_work->next != NULL) {
            g_menu2_work->next(task);
        }
        if (dennou_slide_step() >= 1.0f) {
            dennou_slide_set(1.0f, 0.0f);
            task->update = g_menu2_work->next;
        }
    }
}
void database_draw_top_menu(int item)
{
    int i;
    int n;
    int unused1;
    int unused2;
    int x;
    int y;

    n = 3;
    menu_draw_corner_lines(item);
    menu_get_panel_pos(item, &x, &y);
    x += 12;
    y += 12;
    print_text_c(D_8C08B904[0], x, y, 0, -1);
    y += 24;
    menu_draw_cursor_bar(x, y + g_menu2_work->sel[0] * 24, 144, 24);
    for (i = 0; i < n; i++) {
        print_text_c(D_8C08B908[i], x, i * 24 + y, 1, -1);
    }
}
void database_draw_entry_list(int item)
{
    int i;
    int ok;
    int id;
    int unused1;
    int top;
    int color;
    int unused2;
    int x;
    int y;
    int unused3;
    int unused4;
    int off;
    float scale;
    char buf[16];
    int unused5;
    TextDesc desc;
    int ox;

    menu_get_panel_pos(item, &x, &y);
    sprintf(buf, D_8C079F88, g_menu2_work->top[1] + 1, g_menu2_work->count);
    draw_ascii_string(buf, x + 168, y - 24, -20, -1);
    color = -1;
    if (g_menu2_work->sel[0] == 0) {
        off = 0;
    } else {
        off = 180;
    }
    menu_draw_cursor_bar(x, y + g_menu2_work->sel[1] * 24, 288, 24);
    top = g_menu2_work->top[1] - g_menu2_work->sel[1];
    menu_draw_scroll_arrows(x + 288, y, 360, top, g_menu2_work->count, 15);
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 0;
    desc.color = color;
    for (i = 0; i < 15; i++) {
        id = g_menu2_work->items[i + top].id;
        ok = dict_get_level(id + off);
        desc.y = i * 24 + y;
        scale = 1.0f;
        if (ok) {
            ox = -((int)strlen(g_menu2_work->names[id].name) / 2.0f / 2.0f * scale * 24.0f) + 144.0f;
            if (dict_is_unread(id + off)) {
                color = 0xFFD8D880;
            } else {
                color = -1;
            }
            if (i != g_menu2_work->sel[1]) {
                color -= 0x505050;
            }
            desc.x = x + ox;
            desc.color = color;
            text_render_desc(g_menu2_work->names[id].name, &desc, scale);
        } else {
            desc.x = x;
            desc.color = 0xFFA0A0A0;
            text_render_desc(D_8C079F6C, &desc, scale);
        }
    }
    return;
}
void database_draw_entry_text(int item)
{
    int unused1;
    int ok;
    int id;
    int unused2;
    int unused3;
    int unused4;
    int unused5;
    int x;
    int y;
    int unused6;
    int unused7;
    int off;
    int unused8;
    int unused9;
    TextDesc desc;
    int unused10;

    g_menu2_work->timer = 999;
    menu_get_panel_pos(item, &x, &y);
    if (g_menu2_work->sel[0] == 0) {
        off = 0;
    } else {
        off = 180;
    }
    desc.x = x;
    desc.y = y;
    desc.z = -10.0f;
    desc.flags = 0;
    desc.color = -1;
    id = g_menu2_work->items[g_menu2_work->top[1]].id;
    if ((ok = dict_get_level(id + off)) != 0) {
        if (dict_is_unread(id + off)) {
            desc.x = x + 16;
            desc.y = y + 160;
            desc.color = (unsigned int)(njCos((int)(B_8C555CE8 * 8 * 65536.0f / 360.0f)) * 40.0f + 210.0f) << 24 | 0x00FFFFFF;
            draw_ascii_string_desc(D_8C08B900[0], &desc);
        } else {
            ok = g_menu2_work->names[id].glyph[ok - 1];
            if (ok != 0) {
                if (off == 180) {
                    y += 72;
                }
                desc.x = x;
                desc.y = y;
                if ((g_pad_work.cur->pressed & 4) && g_menu2_work->timer != 0) {
                    g_menu2_work->timer = 999;
                }
                if (g_menu2_work->timer++ > 999) {
                    g_menu2_work->timer = 999;
                }
                text_render_glyphs(g_menu2_work->glyphs[ok], &desc, g_menu2_work->timer);
            }
        }
    } else {
        desc.x = x + 64;
        desc.y = y + 160;
        draw_ascii_string_desc(D_8C08B8FC[0], &desc);
    }
}
void database_draw_entry_pic(int item)
{
    int unused1;
    int flag;
    int unused2;
    int unused3;
    int unused4;
    int unused5;
    int x;
    int y;
    int w;
    int h;
    int id;
    int tex;
    SprQuad q;

    if (g_menu2_work->load != 0) {
        if (file_load_done(g_menu2_work->load) == 1) {
            g_menu2_work->load = 0;
        }
        return;
    }
    if (g_menu2_work->sel[0] == 0) {
        id = 0;
    } else {
        id = 180;
    }
    id += g_menu2_work->items[g_menu2_work->top[1]].id;
    if (dict_get_level(id) == 0 || dict_is_unread(id)) {
        return;
    }
    if (dict_has_alt_image(id)) {
        flag = 1;
    } else {
        flag = 0;
    }
    if ((flag = g_menu2_work->names[id].file[flag]) != 0) {
        menu_load_preview_tex(&g_menu2_work->load, &g_menu2_work->load_buf, flag, 1);
    }
    if (g_menu2_work->load != 0) {
        if (file_load_done(g_menu2_work->load) == 1) {
            g_menu2_work->load = 0;
        }
        return;
    }
    menu_get_panel_pos(item, &x, &y);
    w = h = 256;
    tex = 32;
    if (tex_slot_ready(tex) == 1) {
        q.x0 = x;
        q.y0 = y;
        q.x1 = x + w;
        q.y1 = y + h;
        q.u0 = q.v0 = 0.0f;
        q.u1 = q.v1 = 1.0f;
        draw_sprite_uv_c(&q, tex, -20.0f, -1);
    }
}
/* The rect is filled by one comma expression (map pass 3; four statements were NEAR). */
void database_draw_mind_grid(void)
{
    int j;
    int unused1;
    int i;
    int id;
    M2Rect unused2;
    int x0;
    int y0;
    int w2;
    int h2;
    float ys[2];
    int unused3;
    int colw;
    int rowh;
    int ox;
    char *text;
    float scale;
    float fade;
    int w;
    int unused4;
    TextDesc desc;
    M2Rect rect;
    M2Colors colors;
    int col;

    x0 = 32;
    y0 = 32;
    x0 += 12;
    y0 += 12;
    y0 += 24;
    w2 = 288;
    h2 = 360;
    colw = 144;
    rowh = 22;
    scale = 0.8f;
    w = scale * 168.0f;
    fade = dennou_slide_step();
    ys[0] = fade * (y0 + 480.0f) - 480.0f;
    ys[1] = fade * (y0 - 480.0f) + 480.0f;
    menu_draw_cursor_bar(g_menu2_work->sel[2] * colw + x0, ys[0] + g_menu2_work->sel[3] * rowh, w, rowh);
    i = 0;
    for (j = 0; j < 4; j++) {
        colors = D_8C079FA0;
        rect.x0 = j * colw + x0, rect.y0 = ys[j & 1], rect.x1 = j * colw + x0 + w, rect.y1 = ys[j & 1] + rowh * 17;
        col = gene_family_color(colors.c[j]) & 0x00FFFFFF | 0x80000000;
        draw_vgradient(&rect, -40.0f, 0x20303030, col);
    }
    desc.x = x0;
    desc.y = y0;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    for (; i < 66; i++) {
        id = g_menu2_work->items[i].id;
        if (gd_found_test(id) == 1) {
            text = mind_get_name(id);
            desc.color = -1;
        } else {
            text = D_8C079F90;
            desc.color = 0xFFA0A0A0;
        }
        ox = scale * 24.0f / 2 * 7.0f - (int)strlen(text) / 2.0f / 2.0f * scale * 24.0f;
        desc.x = i % 4 * colw + x0 + ox;
        desc.y = ys[i % 2] + i / 4 * rowh;
        text_render_desc(text, &desc, scale);
    }
}
void database_draw_mind_name(int item)
{
    int *gd;
    int x;
    int y;
    int unused;

    gd = &B_8C2EDFB0;
    x = D_8C08B4E4[item].x;
    y = D_8C08B4E4[item].y;
    x += 12;
    y += 12;
    print_text_c(mind_get_name(g_menu2_work->msg_font), x, y, 0, -1);
    y += 24;
    menu_draw_corner_lines(item);
}
void database_sort_entries(M2Slot *list, M2Name *names, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        list[i].id = i;
        list[i].key = names->sort;
        names++;
    }
    sort_items(0, n, list);
}
/* NEAR: database_change_state is reached with bsr here because 06111c (NEAR) is 6 bytes short (orig: jsr,
 * just out of bsr range); and the `else if (g_pad->pressed & 2)` branch uses r3 (orig r2, as in
 * saveload save_check_file). */
void database_st_top(Task *task)
{
    int n;
    int unused;

    if (task->user_int == 0) {
        g_menu2_work->names_tab[0] = B_8C6F4890;
        g_menu2_work->glyph_tab[0] = B_8C6F4898;
        g_menu2_work->count_tab[0] = 0x93;
        g_menu2_work->num_tab[0] = 0x99;
        g_menu2_work->names_tab[1] = B_8C6F4894;
        g_menu2_work->glyph_tab[1] = B_8C6F489C;
        g_menu2_work->count_tab[1] = 60;
        g_menu2_work->num_tab[1] = 61;
        g_menu2_work->load = 0;
        task->user_int = 1;
    }
    draw_dialog_box(1, 0);
    n = 3;
    menu_cursor_move(&g_menu2_work->sel[0], 3, 0, n - 1);
    database_draw_top_menu(25);
    if (task->user_int != 0) {
        if (g_pad_work.cur->pressed & 4) {
            g_menu2_work->load = 0;
            g_menu2_work->sel[1] = 0;
            g_menu2_work->top[1] = 0;
            g_menu2_work->timer = 0;
            switch (g_menu2_work->sel[0]) {
            case 0:
                g_menu2_work->names = g_menu2_work->names_tab[0];
                g_menu2_work->glyphs = g_menu2_work->glyph_tab[0];
                g_menu2_work->count = g_menu2_work->count_tab[0];
                database_sort_entries(g_menu2_work->items, g_menu2_work->names_tab[0], g_menu2_work->num_tab[0]);
                g_menu2_work->sel[1] = B_8C2EDF86;
                g_menu2_work->top[1] = B_8C2EDF84;
                database_change_state(task, database_st_entries);
                break;
            case 1:
                g_menu2_work->names = g_menu2_work->names_tab[1];
                g_menu2_work->glyphs = g_menu2_work->glyph_tab[1];
                g_menu2_work->count = g_menu2_work->count_tab[1];
                database_sort_entries(g_menu2_work->items, g_menu2_work->names_tab[1], g_menu2_work->num_tab[1]);
                g_menu2_work->sel[1] = B_8C2EDF8A;
                g_menu2_work->top[1] = B_8C2EDF88;
                database_change_state(task, database_st_entries);
                break;
            case 2:
                g_menu2_work->sel[2] = 0;
                g_menu2_work->sel[3] = 0;
                mind_sort_list_by_key(g_menu2_work, 0);
                database_change_state(task, database_st_mind_grid);
                break;
            }
            se_play(0x81);
        } else if (g_pad_work.cur->pressed & 2) {
            database_change_state(task, database_st_close);
            se_play(0x82);
        }
    }
}
/* The forced pool dump in the final `scroll == 0` test lands where the ROM has it only with
 * `a && b` + a nested `if (pressed & 4)` here: three nested ifs dump it 2 instructions early
 * (the nesting costs nothing in bytes but counts toward SHC's pool-distance budget). */
void database_st_entries(Task *task)
{
    int n;
    int pad1;
    int pad2;
    int old;

    draw_dialog_box(6, 0);
    old = g_menu2_work->top[1];
    if (g_menu2_work->scroll == 0) {
        if (menu_scroll_cursor_move(&g_menu2_work->sel[1], &g_menu2_work->top[1], 32, 16, 0, 14, 0,
                        g_menu2_work->count - 1) == 0) {
            if (g_pad_work.cur->repeat & 0x80) {
                g_menu2_work->scroll = 15;
            } else if (g_pad_work.cur->repeat & 0x40) {
                g_menu2_work->scroll = -15;
            }
        }
    }
    if (g_menu2_work->scroll != 0) {
        if (g_menu2_work->scroll > 0) {
            g_menu2_work->top[1]++;
            g_menu2_work->scroll--;
        } else {
            g_menu2_work->top[1]--;
            g_menu2_work->scroll++;
        }
        n = g_menu2_work->top[1] - g_menu2_work->sel[1];
        if (n < 0) {
            if (g_menu2_work->sel[1] > 0) {
                g_menu2_work->sel[1]--;
            } else {
                g_menu2_work->top[1] = g_menu2_work->sel[1];
                g_menu2_work->scroll = 0;
            }
        } else if (n > g_menu2_work->count - 16) {
            if (g_menu2_work->sel[1] < 14) {
                g_menu2_work->sel[1]++;
            } else {
                g_menu2_work->top[1] = g_menu2_work->count + g_menu2_work->sel[1] - 15;
                g_menu2_work->scroll = 0;
            }
        }
        if (old != g_menu2_work->top[1]) {
            se_play(0x84);
        }
    }
    n = g_menu2_work->items[g_menu2_work->top[1]].id;
    if (g_menu2_work->sel[0]) {
        n += 180;
    }
    if (old != g_menu2_work->top[1]) {
        g_menu2_work->timer = 0;
    }
    if (dict_get_level(n) && dict_is_unread(n)) {
        if (g_pad_work.cur->pressed & 4) {
            se_play(0x81);
            dict_clear_unread(n);
            g_menu2_work->timer = 0;
        }
    }
    database_draw_entry_list(30);
    database_draw_entry_text(31);
    if (g_menu2_work->sel[0] == 0) {
        database_draw_entry_pic(32);
    }
    if ((g_pad_work.cur->pressed & 2) && g_menu2_work->scroll == 0) {
        if (g_menu2_work->sel[0] == 0) {
            B_8C2EDF86 = g_menu2_work->sel[1];
            B_8C2EDF84 = g_menu2_work->top[1];
        } else {
            B_8C2EDF8A = g_menu2_work->sel[1];
            B_8C2EDF88 = g_menu2_work->top[1];
        }
        database_change_state(task, database_st_top);
        se_play(0x82);
    }
}

void database_st_mind_grid(Task *task)
{
    int id;
    int max;

    draw_dialog_box(7, 0);
    if (g_menu2_work->sel[3] < 16) {
        max = 3;
    } else {
        max = 1;
    }
    if (menu_cursor_move(&g_menu2_work->sel[2], 5, 0, max) == 0) {
        if (g_menu2_work->sel[2] >= 2) {
            max = 15;
        } else {
            max = 16;
        }
        menu_cursor_move(&g_menu2_work->sel[3], 3, 0, max);
    }
    database_draw_mind_grid();
    id = g_menu2_work->sel[2] + g_menu2_work->sel[3] * 4;
    if (id >= 66) {
        id = -1;
    } else {
        id = g_menu2_work->items[id].id;
    }
    if (g_pad_work.cur->pressed & 0x204) {
        if (gd_found_test(id) == 0) {
            se_play(0x83);
            return;
        }
        se_play(0x81);
        g_menu2_work->load = model_slot_load0(id, 0);
        g_menu2_work->msg_font = id;
        g_menu2_work->f9c0 = 1;
        task->update = database_st_mind_viewer;
        return;
    }
    if (g_pad_work.cur->pressed & 2) {
        database_change_state(task, database_st_top);
        se_play(0x82);
    }
}
/* g_pad as the struct member g_pad_work.cur: the ROM reloads its pool word between the two
 * statements (compiler.md, struct-member globals). */
void database_st_mind_viewer(Task *task)
{
    int x;
    int y;
    Task *model;

    draw_dialog_box(8, 0);
    if (g_menu2_work->f9c0) {
        menu_draw_ability_list(27, B_8C6F4884[g_menu2_work->msg_font].abil);
        menu_draw_mind_base_card(28, &B_8C6F4884[g_menu2_work->msg_font]);
        menu_draw_release_effect(21, g_menu2_work->msg_font);
        database_draw_mind_name(26);
    }
    if (g_menu2_work->load) {
        if (file_load_done(g_menu2_work->load) == 1) {
            Vec3f pos;

            g_menu2_work->model = model = model_create(1.0f, 0, pos);
            model->scale.x = 1.0f;
            model->scale.y = 1.0f;
            model->scale.z = 1.0f;
            ((M2Obj *)model->obj)->alpha = 1.0f;
            g_menu2_work->load = 0;
            g_menu2_work->motion = 0;
            movie_cam_set_target(model->pos.x, model->pos.y, model->pos.z);
            g_menu2_work->rot_y = g_menu2_work->rot_x = 0.0f;
            g_menu2_work->dist = 30.0f;
        } else {
            return;
        }
    }
    model = g_menu2_work->model;
    x = g_pad_work.cur->f_020;
    y = g_pad_work.cur->f_022;
    if (abs(x) <= 2) {
        if (g_pad_work.cur->held & 0x80) {
            x = 50;
        } else if (g_pad_work.cur->held & 0x40) {
            x = -50;
        }
    }
    if (abs(y) <= 2) {
        if (g_pad_work.cur->held & 0x10) {
            y = -50;
        } else if (g_pad_work.cur->held & 0x20) {
            y = 50;
        }
    }
    if (abs(x) >= 30) {
        g_menu2_work->rot_y += x / 10.0f;
        if (g_menu2_work->rot_y >= 360.0f) {
            g_menu2_work->rot_y -= 360.0f;
        }
        if (g_menu2_work->rot_y < 0.0f) {
            g_menu2_work->rot_y += 360.0f;
        }
    }
    if (abs(y) >= 30) {
        if (g_pad_work.cur->held & 0x10000) {
            g_menu2_work->dist += y / 40.0f;
            if (g_menu2_work->dist > 50.0f) {
                g_menu2_work->dist = 50.0f;
            }
            if (g_menu2_work->dist < 25.0f) {
                g_menu2_work->dist = 25.0f;
            }
        } else {
            g_menu2_work->rot_x += y / 20.0f;
            if (g_menu2_work->rot_x > 50.0f) {
                g_menu2_work->rot_x = 50.0f;
            }
            if (g_menu2_work->rot_x < -50.0f) {
                g_menu2_work->rot_x = -50.0f;
            }
        }
    }
    movie_cam_set_orbit(g_menu2_work->rot_y, g_menu2_work->rot_x, g_menu2_work->dist);
    if (g_pad_work.cur->pressed & 0x200) {
        g_menu2_work->f9c0 ^= 1;
    }
    if (g_pad_work.cur->pressed & 4) {
        M2Obj *obj;

        obj = model->obj;
        if (obj->state == 0 || obj->state == 3) {
            g_menu2_work->motion++;
            if (g_menu2_work->motion >= 5) {
                g_menu2_work->motion = 0;
            }
            model_set_motion(obj, D_8C079FB0[g_menu2_work->motion]);
        }
    } else if (g_pad_work.cur->pressed & 2) {
        se_play(0x82);
        ((M2Obj *)g_menu2_work->model->obj)->show = 0;
        model_slot_free(0);
        task_kill(g_menu2_work->model);
        task->update = database_st_mind_grid;
        movie_cam_reset();
    }
}
