/* saveload_create.c -- translation unit saveload_create (saveload), 0x8C05E880-0x8C060750, 30 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */
/* link: all */


#include "types.h"
#include "task.h"
#include "pad.h"
#include <ninja.h>

typedef struct SlPos {
    short x, y;
} SlPos;

typedef struct SlRect {
    int x0, y0, x1, y1;
} SlRect;

/* VMU file info filled by buGetFileInfo: 0x14 bytes */
typedef struct SlFile {
    int f_00;
    char f_04[6];
    char name[10];           /* 0x0A */
} SlFile;

/* VMU drive state returned by vmu_get_drive */
typedef struct SlDrive {
    short f_00;
    char pad02[0x10 - 2];
    int f_10;                /* 0x10: 11 = busy? */
    char pad14[0x4C - 0x14];
    int ready;               /* 0x4C */
} SlDrive;

typedef struct TextDesc {
    float x, y, z;
    int flags;               /* 0x0C */
    int color;               /* 0x10 */
} TextDesc;

typedef struct SlTableEntry {
    short x, y;
    char *name;              /* 0x04 */
    char *desc;              /* 0x08 */
} SlTableEntry;

/* 8-byte record checked by saveload_validate_record */
typedef struct SlRecord {
    int f_00;
    char f_04;               /* 0..17 */
    char f_05;               /* 1..99 */
    short f_06;
} SlRecord;

/* SaveLoadWork: 0xC4 bytes, task work of saveload_create; pointer at 8C2EF534 */
typedef struct SlState {
    int mode;                /* 0x00: 1 = save */
    int f_04;                /* 0x04 */
    int base;                /* 0x08 */
    int page;                /* 0x0C */
    int col;                 /* 0x10 */
    int row;                 /* 0x14 */
    int cursor;              /* 0x18 */
    int choice;              /* 0x1C: overwrite prompt yes/no */
    int load_slot;           /* 0x20 */
    int loaded;              /* 0x24 */
    void *buf;               /* 0x28 */
    SlFile entry[4];         /* 0x2C */
    int status[4];           /* 0x7C */
    SlRecord rec[4];         /* 0x8C */
    int retry;               /* 0xAC */
    char *msg;               /* 0xB0 */
    Task *fade;              /* 0xB4 */
    TaskFunc prev;           /* 0xB8 */
    TaskFunc next;           /* 0xBC */
    int flash;               /* 0xC0 */
} SlState;

extern SlState *B_8C2EF534;
extern unsigned int B_8C555CE8;   /* frame counter */
extern NJS_POINT3 D_8C079CDC;
extern SlTableEntry D_8C079C04[];
extern char D_8C08B8A4[];         /* VMU file name, slot digit at [11] */
extern char *D_8C08B8B4[];       /* saveload messages */
extern char *D_8C08B8EC[];
extern char D_8C079CF4[];         /* "Lv %2d" */
extern char D_8C079CFC[];         /* "SAVE" */
extern char D_8C079D04[];         /* "LOAD" */
extern int B_8C2EF538;
extern SlPos D_8C08B8E8[];        /* header position */
extern float D_8C08B8F4;
extern char D_8C079D0C[];
extern unsigned int B_8C555CFC;
extern NJS_POINT3 D_8C079CE8;

Task *task_create(int prio, int work_size, TaskFunc update, TaskFunc destroy, int layer, int f, int g, int h);
void task_kill(Task *task);
void *sys_malloc(int size);
void sys_free(void *p);
void *memset(void *p, int c, unsigned int n);
int master_get_save_drive(void);
int gd_save_block_count(void);
Task *fade_create(int frames, char r, char g, char b, char a, char to_r, char to_g, char to_b, char to_a,
                  NJS_POINT3 pos, NJS_POINT3 size);
void fade_retarget(Task *task, int frames, char r, char g, char b, char a);
void dennou_slide_set(float a, float b);
float dennou_slide_get_speed(void);
float dennou_slide_step(void);
void pad_suspend(void);
void menu_draw_framed_quad(int a, int b, int c, int d, int e, int f, int g, int h, int i);
int vmu_get_free_blocks(int drive);
int buGetFileInfo(int drive, char *name, SlFile *info);
SlDrive *vmu_get_drive(int drive);
void print_text_desc(char *text, TextDesc *desc);
void draw_ascii_string_desc(char *text, TextDesc *desc);
void draw_rect_4color(SlRect *rect, float z, int c0, int c1, int c2, int c3);
void menu_draw_framed_rect_z(SlRect *rect, float z, int n, int color);
int buStat(int drive);
int buLoadFileEx(int drive, char *name, void *buf, int a, int b);
void se_play(int id);
int menu_cursor_move(int *p, int a, int b, int c);
void master_set_save_drive(int drive);
int master_get_save_slot(void);
int vmu_get_op(int drive);
int vmu_is_connected(int drive);
void sys_msg_show(int id);
int buGetLastError(int drive);
void vmu_set_op(int drive, int a);
void saveload_st_save_done(Task *task);
void saveload_st_save_wait(Task *task);
void save_overwrite_prompt(Task *task);
void master_set_save_slot(int slot);
void save_check_file(Task *task);
void saveload_st_load_done(Task *task);
int saveload_max_playtime_slot(void);
int buAnalyzeBackupFileImage(void *info, void *image);
void gd_save_image_load(void *buf);
void saveload_st_load_wait(Task *task);
void vmu_load_file(int drive, char *name, void *buf);
int sys_msg_get_id(void);
void draw_ascii_string(char *s, int x, int y, int z, int color);
void menu_draw_cursor_bar_z(int x, int y, int z, int w, int h);
int menu_poll_yesno(int choice);
void gd_party_name_level(void *buf);
void vmu_save_file(int drive, char *name, void *buf, int size);
void vmu_reset_progress(int drive);
void saveload_st_save_scan(Task *task);
void saveload_st_save_select(Task *task);
void saveload_st_load_scan(Task *task);
void format_playtime(char *buf, int time);
int sprintf(char *buf, const char *fmt, ...);
unsigned long strlen(const char *s);

float dennou_slide_get(void);
void saveload_draw_file_panel(int x, int y, int slot);
void menu_draw_scaled_box(SlRect *rect, int n, int color, float alpha);
void draw_sprite_rect(SlRect *rect, float z, int color);
void saveload_change_state(Task *task, TaskFunc next);
void saveload_st_transition(Task *task);
void saveload_st_pick_socket(Task *task);
void saveload_destroy(Task *task);
void saveload_update(Task *task);

Task *saveload_create(int *result, int mode)
{
    Task *task;
    NJS_POINT3 unused;
    NJS_POINT3 pos;
    NJS_POINT3 size;

    task = task_create(0, sizeof(SlState), saveload_update, saveload_destroy, 9, 0, 3, 0);
    if (task == NULL) {
        return NULL;
    }
    task->user_ptr = result;
    *result = 0;
    B_8C2EF534 = task->work;
    memset(B_8C2EF534, 0, sizeof(SlState));
    B_8C2EF534->mode = mode;
    B_8C2EF534->base = master_get_save_drive();
    B_8C2EF534->page = 0;
    pos = D_8C079CDC;
    size = D_8C079CE8;
    B_8C2EF534->fade = fade_create(1, 0, 0, 0, 0, 0, 0, 0, 0, pos, size);
    fade_retarget(B_8C2EF534->fade, 8, 0, 0, 0, 120);
    B_8C2EF534->buf = sys_malloc(gd_save_block_count() << 9);
    saveload_change_state(task, saveload_st_pick_socket);
    dennou_slide_set(0.0f, 1.0f / 9.0f);
    return task;
}
void saveload_destroy(Task *task)
{
    int unused;

    task_kill(B_8C2EF534->fade);
    sys_free(B_8C2EF534->buf);
    if (task->user_ptr != NULL) {
        *(int *)task->user_ptr = task->user_int;
    }
}
void saveload_update(Task *task)
{
    task->update = saveload_st_pick_socket;
}
void saveload_change_state(Task *task, TaskFunc next)
{
    B_8C2EF534->prev = task->update;
    B_8C2EF534->next = next;
    task->update = saveload_st_transition;
    dennou_slide_set(1.0f, -1.0f / 6.0f);
}
void saveload_st_transition(Task *task)
{
    float f;

    pad_suspend();
    if (dennou_slide_get_speed() < 0.0f) {
        f = dennou_slide_step();
        if (B_8C2EF534->prev != NULL) {
            B_8C2EF534->prev(task);
        }
        if (f <= 0.0f) {
            dennou_slide_set(0.0f, 1.0f / 9.0f);
        }
    } else {
        if (B_8C2EF534->next != NULL) {
            B_8C2EF534->next(task);
        }
        if (dennou_slide_step() >= 1.0f) {
            dennou_slide_set(1.0f, 0.0f);
            task->update = B_8C2EF534->next;
        }
    }
}
void saveload_get_savepoint_event(int i, short *x, short *y)
{
    *x = D_8C079C04[i].x;
    *y = D_8C079C04[i].y + 29;
}
int saveload_validate_record(SlRecord *rec)
{
    if (rec->f_05 < 1 || rec->f_05 > 99) {
        return 0;
    }
    if (rec->f_04 < 0 || (unsigned int)rec->f_04 >= 18) {
        return 0;
    }
    return 1;
}
void saveload_draw_vgrad_box(int a, int b, int c, int d, int e, int f)
{
    menu_draw_framed_quad(a, b, c, d, 2, e, e, f, f);
}
void save_write(int drive)
{
    int i;
    int ret;
    int free;
    int status;
    int size;

    size = gd_save_block_count();
    free = vmu_get_free_blocks(drive);
    for (i = 0; i < 4; i++) {
        D_8C08B8A4[11] = i + '0';
        ret = buGetFileInfo(drive, D_8C08B8A4, &B_8C2EF534->entry[i]);
        if (ret == 0) {
            status = 1;
        } else if (free >= size) {
            free -= size;
            status = 0;
        } else {
            status = 2;
        }
        B_8C2EF534->status[i] = status;
    }
}
void saveload_set_message(int msg)
{
    B_8C2EF534->msg = D_8C08B8B4[msg];
}
int saveload_get_drive(void)
{
    return B_8C2EF534->base + B_8C2EF534->page * 4;
}
void saveload_set_grid_cursor(int n)
{
    B_8C2EF534->col = n % 2;
    B_8C2EF534->row = n / 2;
}
int saveload_any_slot_used(void)
{
    int i;
    int unused;

    for (i = 0; i < 4; i++) {
        if (B_8C2EF534->entry[i].f_00 != 0) {
            return 1;
        }
    }
    return 0;
}
void saveload_draw_socket_row(int x, int y, int drive)
{
    SlDrive *p;
    int unused;
    TextDesc desc;
    int color;

    p = vmu_get_drive(drive);
    if (p->ready == 1) {
        color = -1;
    } else {
        color = 0xFF808080;
    }
    desc.x = x;
    desc.y = y;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = color;
    print_text_desc(D_8C08B8EC[drive], &desc);
}
void saveload_draw_socket_box(int x, int y, int w, int h, int page)
{
    int i;
    int idx;
    SlRect unused;
    SlRect frame;
    float fade;
    SlRect rect;
    int color;

    fade = dennou_slide_get();
    frame.x0 = x - 4;
    frame.y0 = y - 4;
    frame.x1 = w + 8;
    frame.y1 = h + 8;
    menu_draw_scaled_box(&frame, 2, 0xC0020202, fade);
    if (fade != 1.0f) {
        return;
    }
    for (i = 0; i < 2; i++) {
        idx = page * 2 + i;
        saveload_draw_socket_row(x, i * 24 + y, idx);
        if (idx == saveload_get_drive()) {
            rect.x0 = x;
            rect.y0 = i * 24 + y;
            rect.x1 = x + 120;
            rect.y1 = (i + 1) * 24 + y;
            color = ((int)(njCos((int)(B_8C555CE8 * 12 * 65536.0f / 360.0f)) * 64.0f) + 191) << 24 | 0x00FF5050;
            draw_sprite_rect(&rect, -20.0f, color);
        }
    }
}
void saveload_draw_file_panel(int x, int y, int slot)
{
    int w;
    int h;
    int color;
    int unused1;
    char *name;
    char buf[32];
    SlRecord *rec;
    int unused2;
    TextDesc desc;
    float alpha;
    float step;
    SlRect rect;

    alpha = dennou_slide_get();
    step = 0.25f;
    if ((slot + 1) * step < alpha) {
        alpha = 1.0f;
    } else {
        alpha = alpha - slot * step;
        if (alpha < 0.0f) {
            alpha = 0.0f;
        } else {
            alpha /= step;
        }
    }
    if (alpha == 0.0f) {
        return;
    }
    w = 240;
    h = 120;
    switch (B_8C2EF534->status[slot]) {
    case 0:
    case 1:
        color = 0xA0101060;
        if (slot == B_8C2EF534->cursor) {
            color += (int)(njCos((int)(B_8C555CE8 * 12 * 65536.0f / 360.0f)) * 20.0f) << 24 | 0x00101020;
        }
        break;
    case 2:
    case 3:
        color = 0xFF010101;
        break;
    }
    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = w;
    rect.y1 = h;
    menu_draw_scaled_box(&rect, 2, color, alpha);
    if (alpha != 1.0f) {
        return;
    }
    desc.x = x + 12;
    desc.y = y + 12;
    desc.z = -20.0f;
    desc.flags = 1;
    desc.color = -1;
    name = B_8C2EF534->entry[slot].name;
    switch (B_8C2EF534->status[slot]) {
    case 0:
        desc.x = w / 2 + x - 36;
        desc.y = h / 2 + y - 12;
        print_text_desc(D_8C08B8B4[8], &desc);
        break;
    case 1:
        rec = &B_8C2EF534->rec[slot];
        if (saveload_validate_record(rec) == 0) {
            desc.x = w / 2 + x - (int)strlen(D_8C08B8B4[12]) * 24 / 2 / 2;
            desc.y = h / 2 + y - 12;
            print_text_desc(D_8C08B8B4[12], &desc);
        } else {
            print_text_desc(D_8C079C04[rec->f_04].name, &desc);
            desc.y += 24.0f;
            print_text_desc(D_8C079C04[rec->f_04].desc, &desc);
            desc.y += 24.0f;
            sprintf(buf, D_8C079CF4, rec->f_05);
            desc.x = x + 12;
            draw_ascii_string_desc(buf, &desc);
            desc.y += 24.0f;
            desc.x = x + 96;
            format_playtime(buf, rec->f_00);
            draw_ascii_string_desc(buf, &desc);
        }
        break;
    case 3:
        desc.x = w / 2 + x - (int)strlen(D_8C08B8B4[12]) * 24 / 2 / 2;
        desc.y = h / 2 + y - 12;
        print_text_desc(D_8C08B8B4[12], &desc);
        break;
    case 2:
        desc.x = w / 2 + x - 36;
        desc.y = h / 2 + y - 12;
        print_text_desc(D_8C08B8B4[9], &desc);
        break;
    }
}
/* The rect is one comma expression (as in menu_draw_cursor_rect): four statements give r2/r0 for
 * `y + h` where the ROM has r3/r2 (was NEAR 11; map pass 3). */
void saveload_draw_file_grid(int px, int py)
{
    SlRect rect;
    int i;
    int x;
    int y;
    int w;
    int h;
    float fade;
    int color;

    fade = dennou_slide_get();
    for (i = 0; i < 4; i++) {
        saveload_draw_file_panel(px + i % 2 * 272, i / 2 * 152 + py, i);
    }
    if (fade != 1.0f) {
        return;
    }
    w = 240;
    h = 120;
    x = B_8C2EF534->cursor % 2 * 272 + px;
    y = B_8C2EF534->cursor / 2 * 152 + py;
    rect.x0 = x, rect.y0 = y, rect.x1 = x + w, rect.y1 = y + h;
    color = ((int)(njCos((int)(B_8C555CE8 * 6 * 65536.0f / 360.0f)) * 64.0f) + 191) << 24 | 0x00FF5050;
    draw_sprite_rect(&rect, -30.0f, color);
}
void saveload_draw_header(int x, int y)
{
    SlRect rect;
    int unused;
    TextDesc desc;
    int w;
    char *msg;
    int color;
    int n;

    x += 48;
    w = 432;
    if (B_8C2EF534->mode == 1) {
        color = 0xA04040A0;
    } else {
        color = 0xA0A04040;
    }
    if ((n = B_8C2EF534->flash) > 0) {
        n *= 6;
        color += n << 16 | n << 8 | n;
    }
    rect.x0 = 0;
    rect.y0 = y;
    rect.x1 = 640;
    rect.y1 = y + 48;
    draw_rect_4color(&rect, -40.0f, color, color, color, color);
    rect.x0 = x + 8;
    rect.y0 = y - 16;
    rect.x1 = x + 88;
    rect.y1 = y + 8;
    menu_draw_framed_rect_z(&rect, -20.0f, 1, 0xC0020202);
    desc.x = rect.x0;
    desc.y = y - 16;
    desc.z = -10.0f;
    desc.flags = 1;
    desc.color = -1;
    if (B_8C2EF534->mode == 1) {
        draw_ascii_string_desc(D_8C079CFC, &desc);
    } else {
        draw_ascii_string_desc(D_8C079D04, &desc);
    }
    if ((msg = B_8C2EF534->msg) != NULL) {
        desc.x = w / 2 + x - (int)strlen(msg) / 2 * 24 / 2;
        desc.y = y + 12;
        print_text_desc(msg, &desc);
    }
}
int save_load_file(void)
{
    int i;
    int unused1;
    int unused2;
    int drive;
    SlDrive *dev;
    char unused3[20];
    int ret;
    int stat;

    if (B_8C2EF534->loaded == 0) {
        for (i = 0; i < 4; i++) {
            memset(&B_8C2EF534->rec[i], 0, sizeof(SlRecord));
        }
        B_8C2EF534->loaded = 1;
        B_8C2EF538 = 0;
    }
    drive = saveload_get_drive();
    dev = vmu_get_drive(drive);
    stat = buStat(drive);
    if (dev->ready == 0) {
        se_play(0x83);
        return 1;
    }
    if (dev->f_00 == 0) {
        return 0;
    }
    if (stat == -1) {
        return 0;
    } else if (B_8C2EF538 == 1 && stat == 0) {
        B_8C2EF534->rec[B_8C2EF534->load_slot - 1] = *(SlRecord *)((char *)B_8C2EF534->buf + 128);
        if (saveload_validate_record(&B_8C2EF534->rec[B_8C2EF534->load_slot - 1]) == 0) {
            B_8C2EF534->status[B_8C2EF534->load_slot - 1] = 3;
        }
    }
    while (B_8C2EF534->load_slot < 4) {
        if (B_8C2EF534->status[B_8C2EF534->load_slot] == 1) {
            memset(B_8C2EF534->buf, 0, 512);
            D_8C08B8A4[11] = B_8C2EF534->load_slot + '0';
            ret = buLoadFileEx(drive, D_8C08B8A4, B_8C2EF534->buf, 1, 1);
            B_8C2EF538 = 1;
            B_8C2EF534->load_slot++;
            return 0;
        }
        B_8C2EF534->load_slot++;
    }
    return 2;
}
void saveload_st_pick_socket(Task *task)
{
    int x;
    int y;
    int w;
    int h;
    int z;
    int sx;
    int sy;
    int unused1;
    int unused2;
    int i;
    int unused3;
    int flag;
    int drive;
    int unused4[6];

    if (B_8C2EF534->mode == 1) {
        flag = 0;
    } else {
        flag = 1;
    }
    menu_cursor_move(&B_8C2EF534->base, 3, 0, 1);
    x = D_8C08B8E8[0].x;
    y = D_8C08B8E8[0].y;
    z = -20;
    saveload_set_message(7);
    saveload_draw_header(x, y);
    w = 120;
    h = 48;
    y += 72;
    for (i = 0; i < 1; i++) {
        sx = (i & 1) * (w + 32) + x;
        sy = (i >> 1) * (h + 32) + y;
        saveload_draw_socket_box(320 - w / 2, 240 - h / 2, w, h, i);
    }
    drive = saveload_get_drive();
    master_set_save_drive(drive);
    if (vmu_get_op(drive) == 0) {
        if (g_pad_work.cur->pressed & 4) {
            if (vmu_is_connected(drive) == 1) {
                se_play(0x81);
                save_write(drive);
                B_8C2EF534->load_slot = 0;
                B_8C2EF534->loaded = 0;
                if (B_8C2EF534->mode == 1) {
                    saveload_change_state(task, saveload_st_save_scan);
                } else {
                    saveload_change_state(task, saveload_st_load_scan);
                }
            } else {
                if (B_8C2EF534->mode == 1) {
                    sys_msg_show(14);
                } else {
                    sys_msg_show(12);
                }
                se_play(0x83);
            }
            return;
        }
    }
    if (g_pad_work.cur->pressed & 2) {
        se_play(0x82);
        task->user_int = 1;
        task_kill(task);
        D_8C08B8F4 = 0.1f;
    }
}
void saveload_st_save_scan(Task *task)
{
    int x;
    int y;

    x = D_8C08B8E8[0].x;
    y = D_8C08B8E8[0].y;
    saveload_draw_header(x, y);
    switch (save_load_file()) {
    case 0:
        break;
    case 1:
        saveload_change_state(task, saveload_st_pick_socket);
        dennou_slide_set(0.0f, 1.0f / 9.0f);
        break;
    case 2:
        saveload_set_grid_cursor(master_get_save_slot());
        saveload_change_state(task, saveload_st_save_select);
        dennou_slide_set(0.0f, 1.0f / 15.0f);
        break;
    }
}
void saveload_st_save_wait(Task *task)
{
    int x;
    int y;
    int unused1;
    int unused2;
    int unused3;
    int drive;
    SlDrive *dev;
    int unused4;
    int unused5;
    int err;
    int stat;

    x = D_8C08B8E8[0].x;
    y = D_8C08B8E8[0].y;
    sys_msg_show(15);
    drive = saveload_get_drive();
    dev = vmu_get_drive(drive);
    if (dev->ready == 0) {
        se_play(0x83);
        task->update = saveload_st_pick_socket;
        B_8C555CFC &= ~4;
        sys_msg_show(16);
        return;
    }
    saveload_draw_header(x, y);
    y += 88;
    saveload_draw_file_grid(x, y);
    if (buStat(drive) == 0) {
        se_play(0x81);
        B_8C555CFC &= ~4;
        task->update = saveload_st_save_done;
        B_8C2EF534->flash = 14;
        B_8C2EF534->rec[B_8C2EF534->cursor] = *(SlRecord *)((char *)B_8C2EF534->buf + 640);
        B_8C2EF534->status[B_8C2EF534->cursor] = 1;
        saveload_set_message(11);
        sys_msg_show(0);
        return;
    } else if (B_8C2EF534->retry++ >= 120) {
        err = buGetLastError(drive);
        stat = buStat(drive);
        sys_msg_show(11);
        vmu_set_op(drive, 0);
        B_8C555CFC &= ~4;
        se_play(0x83);
        task->update = saveload_st_pick_socket;
    }
}
void saveload_st_save_done(Task *task)
{
    int x;
    int y;

    x = D_8C08B8E8[0].x;
    y = D_8C08B8E8[0].y;
    saveload_draw_header(x, y);
    y += 88;
    saveload_draw_file_grid(x, y);
    if (B_8C2EF534->flash > 0) {
        B_8C2EF534->flash--;
    } else if (g_pad_work.cur->pressed & 0x60E) {
        saveload_change_state(task, saveload_st_pick_socket);
        se_play(0x81);
    }
}
void save_overwrite_prompt(Task *task)
{
    int x;
    int y;
    int unused1;
    int unused2;
    int unused3;
    int drive;
    SlDrive *dev;
    int sel;
    int ox;
    int oy;
    SlRect rect;

    x = D_8C08B8E8[0].x;
    y = D_8C08B8E8[0].y;
    drive = saveload_get_drive();
    dev = vmu_get_drive(drive);
    if (dev->ready == 0) {
        se_play(0x83);
        task->update = saveload_st_pick_socket;
        return;
    }
    menu_cursor_move(&B_8C2EF534->choice, 4, 0, 1);
    ox = 196;
    oy = 44;
    rect.x0 = x + ox;
    rect.y0 = y + oy;
    rect.x1 = ox + x + 120;
    rect.y1 = oy + y + 24;
    menu_draw_framed_rect_z(&rect, -20.0f, 1, 0xC0020202);
    draw_ascii_string(D_8C079D0C, x + ox + 8, y + oy, -10, -1);
    menu_draw_cursor_bar_z(x + ox + B_8C2EF534->choice * 56 + 8, y + oy, -12, 48, 24);
    saveload_draw_header(x, y);
    y += 88;
    saveload_draw_file_grid(x, y);
    switch (sel = menu_poll_yesno(B_8C2EF534->choice)) {
    case 1:
        se_play(0x81);
        gd_party_name_level(B_8C2EF534->buf);
        vmu_save_file(drive, D_8C08B8A4, B_8C2EF534->buf, gd_save_block_count());
        vmu_reset_progress(drive);
        B_8C2EF534->retry = 0;
        saveload_set_message(6);
        task->update = saveload_st_save_wait;
        B_8C555CFC |= 4;
        break;
    case 2:
        se_play(0x82);
        saveload_set_message(2);
        task->update = saveload_st_save_select;
        break;
    }
}
/* The `bra next; nop` before the switch is a constant-false if with the switch in its else
 * branch (RESIDUE: probably a disabled debug test, `if (DEBUG) { } else { ... }`): the jump to
 * the else label keeps SHC's register tracking (r0 = &B_8C2EF534 from the store), unlike the
 * label-binding forms (`while (0) { }`, `goto l; l:`, `if (1) { } else { }`: NEAR 2). Braced
 * bodies on cases 2 and 1 make cases 1 and 0 reload B_8C2EF534 as the original does. */
void saveload_st_save_select(Task *task)
{
    int x;
    int y;
    int unused[7];
    int drive;
    SlDrive *dev;

    x = D_8C08B8E8[0].x;
    y = D_8C08B8E8[0].y;
    drive = saveload_get_drive();
    dev = vmu_get_drive(drive);
    if (dev->ready == 0) {
        se_play(0x83);
        saveload_change_state(task, saveload_st_pick_socket);
        dennou_slide_set(0.0f, 1.0f / 15.0f);
        return;
    }
    if (menu_cursor_move(&B_8C2EF534->col, 5, 0, 1) == 0) {
        menu_cursor_move(&B_8C2EF534->row, 3, 0, 1);
    }
    B_8C2EF534->cursor = B_8C2EF534->row * 2 + B_8C2EF534->col;
    master_set_save_slot(B_8C2EF534->cursor);
    saveload_set_message(2);
    saveload_draw_header(x, y);
    y += 88;
    saveload_draw_file_grid(x, y);
    if (g_pad_work.cur->pressed & 4) {
        D_8C08B8A4[11] = B_8C2EF534->cursor + '0';
        if (0) { /* RESIDUE: constant-false test, the switch is its else branch */
        } else {
            switch (B_8C2EF534->status[B_8C2EF534->cursor]) {
            case 3:
                se_play(0x83);
                break;
            case 2: {
                sys_msg_show(13);
                se_play(0x83);
                break;
            }
            case 1: {
                B_8C2EF534->choice = 1;
                se_play(0x81);
                saveload_set_message(3);
                task->update = save_overwrite_prompt;
                break;
            }
            case 0: {
                B_8C2EF534->choice = 0;
                se_play(0x81);
                saveload_set_message(4);
                task->update = save_overwrite_prompt;
                break;
            }
            }
        }
    } else if (g_pad_work.cur->pressed & 2) {
        se_play(0x82);
        saveload_change_state(task, saveload_st_pick_socket);
    }
}
int saveload_max_playtime_slot(void)
{
    int i;
    int best;
    unsigned int max;

    best = 0;
    max = 0;
    for (i = 0; i < 4; i++) {
        if (B_8C2EF534->status[i] == 1) {
            if (max < B_8C2EF534->rec[i].f_00) {
                max = B_8C2EF534->rec[i].f_00;
                best = i;
            }
        }
    }
    return best;
}
void saveload_st_load_scan(Task *task)
{
    int x;
    int y;

    x = D_8C08B8E8[0].x;
    y = D_8C08B8E8[0].y;
    saveload_draw_header(x, y);
    switch (save_load_file()) {
    case 0:
        break;
    case 1:
        saveload_change_state(task, saveload_st_pick_socket);
        dennou_slide_set(0.0f, 1.0f / 9.0f);
        break;
    case 2:
        B_8C2EF534->cursor = saveload_max_playtime_slot();
        saveload_set_grid_cursor(B_8C2EF534->cursor);
        saveload_set_message(2);
        saveload_change_state(task, save_check_file);
        dennou_slide_set(0.0f, 1.0f / 15.0f);
        break;
    }
}
void saveload_st_load_wait(Task *task)
{
    int x;
    int y;
    int unused1;
    int unused2;
    int unused3;
    int drive;
    SlDrive *dev;
    char info[104];

    x = D_8C08B8E8[0].x;
    y = D_8C08B8E8[0].y;
    drive = saveload_get_drive();
    dev = vmu_get_drive(drive);
    saveload_draw_header(x, y);
    y += 88;
    saveload_draw_file_grid(x, y);
    if (dev->ready == 0) {
        se_play(0x83);
        task->update = saveload_st_pick_socket;
        sys_msg_show(17);
        return;
    }
    if (dev->f_10 != 11) {
        if (buStat(drive) == 0) {
            if (buAnalyzeBackupFileImage(info, B_8C2EF534->buf) != 0) {
                se_play(0x83);
                B_8C2EF534->flash = -1;
                sys_msg_show(17);
            } else {
                gd_save_image_load(B_8C2EF534->buf);
                B_8C2EF534->flash = 14;
                saveload_set_message(10);
            }
            task->update = saveload_st_load_done;
            return;
        }
    }
}
void save_check_file(Task *task)
{
    int x;
    int y;
    int unused[7];
    int drive;
    int st;
    SlDrive *dev;

    x = D_8C08B8E8[0].x;
    y = D_8C08B8E8[0].y;
    drive = saveload_get_drive();
    dev = vmu_get_drive(drive);
    if (dev->ready == 0) {
        se_play(0x83);
        saveload_change_state(task, saveload_st_pick_socket);
        dennou_slide_set(0.0f, 1.0f / 15.0f);
        return;
    }
    if (menu_cursor_move(&B_8C2EF534->col, 5, 0, 1) == 0) {
        menu_cursor_move(&B_8C2EF534->row, 3, 0, 1);
    }
    B_8C2EF534->cursor = B_8C2EF534->row * 2 + B_8C2EF534->col;
    master_set_save_slot(B_8C2EF534->cursor);
    saveload_set_message(2);
    saveload_draw_header(x, y);
    y += 88;
    saveload_draw_file_grid(x, y);
    if (g_pad_work.cur->pressed & 4) {
        D_8C08B8A4[11] = B_8C2EF534->cursor + '0';
        st = B_8C2EF534->status[B_8C2EF534->cursor];
        if (st == 1) {
            memset(B_8C2EF534->buf, 0, gd_save_block_count() << 9);
            se_play(0x81);
            vmu_load_file(drive, D_8C08B8A4, B_8C2EF534->buf);
            task->update = saveload_st_load_wait;
        } else if (st == 3) {
            sys_msg_show(17);
            se_play(0x83);
        } else {
            sys_msg_show(19);
            se_play(0x83);
        }
    } else if (g_pad_work.cur->pressed & 2) {
        se_play(0x82);
        saveload_change_state(task, saveload_st_pick_socket);
    }
}
void saveload_st_load_done(Task *task)
{
    int x;
    int y;

    x = D_8C08B8E8[0].x;
    y = D_8C08B8E8[0].y;
    saveload_draw_header(x, y);
    y += 88;
    saveload_draw_file_grid(x, y);
    if (B_8C2EF534->flash < 0) {
        if (sys_msg_get_id() == 0) {
            se_play(0x82);
            task->update = save_check_file;
        }
    } else if (B_8C2EF534->flash > 0) {
        B_8C2EF534->flash--;
    } else {
        task->user_int = 2;
        task_kill(task);
    }
}
