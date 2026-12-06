/* pad_065208.c -- translation unit pad_065208 (pad), 0x8C065208-0x8C0664B4, 33 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */
/* link: all */


#include "types.h"
#include <shinobi.h>
#include "task.h"
#include "pad.h"

/* file request ring entry (include/file.h FileRequest, with the field types this file needs) */
typedef struct FileRequest {
    GDFS gdfs;                  /* 0x00 */
    int adxf;                   /* 0x04: ADXF handle */
    int state;                  /* 0x08: 1 queued, 2 reading, 3 done, 4 post-process, 6 unpack */
    int afs;                    /* 0x0C */
    char name[32];              /* 0x10 */
    int entry;                  /* 0x30 */
    void *buffer;               /* 0x34 */
    void *dest;                 /* 0x38 */
    void *data;                 /* 0x3C */
    int size;                   /* 0x40 */
    int size_aligned;           /* 0x44 */
    int sectors;                /* 0x48 */
    int param;                  /* 0x4C: post-process kind */
    int f_050;                  /* 0x50 */
    int f_054;                  /* 0x54 */
    int unk_058;                /* 0x58 */
    int timer;                  /* 0x5C: frames spent reading */
    int is_afs;                 /* 0x60 */
    int packed;                 /* 0x64 */
    int f_068;                  /* 0x68 */
    int retries;                /* 0x6C */
} FileRequest;

typedef struct AfsPartition {
    int ptid;
    char *fname;
    void *dir;
    void *ptinfo;
} AfsPartition;

extern AfsPartition D_8C07A208[];
/* The ring head is a struct member: file_load_name/afs reload its pool word for the wrap
 * test after `head++` (a plain or volatile int keeps the address register). */
typedef struct { int head; } FileRingHead;
extern FileRingHead g_file_ring_head;
extern char D_8C07A388[];
extern volatile int B_8C2EF624;
extern FileRequest g_file_ring[32];

void *memset(void *s, int c, unsigned int n);
char *strcpy(char *d, const char *s);
unsigned int strlen(const char *s);
int strcmp(const char *a, const char *b);
void ADXF_LoadPartition(int ptid, char *fname, void *dir, void *ptinfo);
int next_set_bit_cyclic(int bits, int a, int b);
void lib_8c0c6ab8(int adxf);
void file_reset_root_dir(void);
void file_change_dir(char *path);
void file_set_dir_noop(int afs);
int lib_8c0c692e(char *name, int mode);
int lib_8c0c6a0c(int afs, int entry);
void error_report(int code, char *name);
int ADXF_GetFsizeByte(int adxf);
int ADXF_GetFsizeSct(int adxf);
int ADXF_GetStat(int adxf);
int ADXF_ReadNw32(int adxf, int nsct, void *buf);
void *sys_malloc(int size);
void sys_free(void *p);
void lzss_init(void *src, int size, void *dst, int work);
void tex_upload_from_file(char *buf, int type, int slot, int b);
void model_bind_textures(FileRequest *r);
void model_bind_textures2(FileRequest *r);
int pos_parse(void);

extern char B_8C2F0520[];
extern char B_8C360520[];
extern void *B_8C71F4B0;
extern char *B_8C385020[];
extern int B_8C386224;
extern char D_8C07A38C[];
extern int B_8C2F0428[];
extern int B_8C2F049C[];
extern int D_8C08C97C[];

typedef struct SysTexRef {
    int f_00;
    int f_04;
    int *dst;                   /* 0x08 */
} SysTexRef;


extern int D_8C08B9EC[];
extern int D_8C0C496C[];
extern SysTexRef D_8C08BA60[];
extern int D_8C0C493C[12];
extern int B_8C6F4898;
extern int B_8C6F489C;
extern NJS_TEXMEMLIST *D_8C16B5FC;
extern Uint32 D_8C16B600;

int reloc_offsets(int v);
void tex_slot_free(int slot);
void tex_slot_set_size(NJS_PVRHEADERDATA *pvrh, int gidx);
void tex_slot_set_flag(int gidx, int flag);
NJS_TEXLIST *model_slot_data(int slot);
NJS_TEXMEMLIST *tex_cache_find(int gidx, int *hit);
void tex_desc_init(NJS_TEXMEMLIST *tex);
void tex_desc_clear(NJS_TEXMEMLIST *tex);
extern NJS_TEXLIST D_8C0810A4;
extern Sint32 B_8C71F388;

/* VMU drive state (8 drives, 0x5C each) */
typedef struct VmuDrive {
    unsigned short ready;       /* 0x00: mounted and readable */
    short formatted;            /* 0x02: buGetDiskInfo succeeded */
    int stat;                   /* 0x04 */
    int count;                  /* 0x08: progress */
    int max;                    /* 0x0C */
    int op;                     /* 0x10: operation in progress */
    BUS_DISKINFO info;          /* 0x14 */
    int connected;              /* 0x4C */
    void *work;                 /* 0x50: buMountDisk work area */
    int worksize;               /* 0x54 */
    int capacity;               /* 0x58 */
} VmuDrive;

extern VmuDrive B_8C386228[8];
void vmu_init_callbacks(void);
extern int B_8C386538;
extern int B_8C38653C;
VmuDrive *vmu_get_drive(int drive);
extern int D_8C08BAF0;
extern int D_8C08BAF4;
extern int D_8C08BAF8;
extern int D_8C08BAFC;
extern int *B_8C386508;
extern char *D_8C08BB00[];
extern char *D_8C08BB0C[];

typedef struct TextDesc {
    float x, y, z;
    int flags;                  /* 0x0C */
    int color;                  /* 0x10 */
} TextDesc;

int save_vmu_info(int drive);
extern char D_8C08B8A4[];
int gd_save_block_count(void);
int saveload_validate_record(void *rec);
int vmu_get_free_blocks(int drive);
void print_text_desc(char *text, TextDesc *desc);
void task_kill(Task *task);
Task *task_create(int prio, int work_size, TaskFunc update, int d, int layer, int f, int g, int h);
int sys_get_boot_flags(void);
void dennou_create(void);
void vmu_boot_check_update(Task *task);
extern Uint8 D_8C08C9F0[];
void vmu_clear_drive(int drive);
Sint32 vmu_complete_callback(Sint32 drive, Sint32 op, Sint32 stat, Uint32 param);
Sint32 vmu_progress_callback(Sint32 drive, Sint32 op, Sint32 count, Uint32 max);
void file_gdfs_error_callback(int port, int code);


/* from src/pad/file_gdfs_error_callback.c */
extern int B_8C555CFC;
extern int B_8C555CE0;

int sys_get_reset_flags(void);
void sbExitSystem(void);
void lib_8c0d0594(void);
/* from src/script/script_op_compare.c */
typedef struct ScOperand {
    unsigned short op;      /* 0x0 */
    unsigned short idx;     /* 0x2 */
    int value;              /* 0x4 */
    unsigned short len;     /* 0x8 */
} ScOperand;

typedef struct ScVm {
    short f_000;            /* 0x0: event file (AFS 9 entry) */
    short f_002;            /* 0x2: entry index */
    void *data;             /* 0x04: loaded event file */
    short *sp;              /* 0x08: call stack (into stack[]) */
    unsigned char *code;    /* 0x0C */
    short *entry;           /* 0x10: start pc of the event */
    short *labels;          /* 0x14 */
    char *f_018;            /* 0x18 */
    char *f_01C;            /* 0x1C */
    int vars[16];           /* 0x20: v0..v15 */
    int args[64];           /* 0x60: decoded command arguments */
    unsigned int nargs;     /* 0x160 */
    unsigned int flags;     /* 0x164: 0x20 reload event, 0x40 loading, 8 battle */
    unsigned short pc;      /* 0x168 */
    unsigned short cmd_pc;  /* 0x16A */
    unsigned short id;      /* 0x16C */
    short stack[257];       /* 0x16E */
    int f_370;              /* 0x370 */
    int cmd_step;           /* 0x374 */
    unsigned short f_378;   /* 0x378 */
    char pad37A[0x38C - 0x37A];
    int f_38C[8];           /* 0x38C */
    int f_3AC[8][2];        /* 0x3AC */
    int pad3EC;
    Task *f_3F0;            /* 0x3F0 */
    Task *fade;             /* 0x3F4 */
    Task *letterbox;        /* 0x3F8 */
    int pos[50];            /* 0x3FC: per-slot packed position */
    int f_4C4;              /* 0x4C4 */
    int load_req;           /* 0x4C8: file_load_* request bits */
} ScVm;                     /* 0x4CC */

void script_decode_operand(ScVm *vm, ScOperand *opnd);
void script_operand_value(ScVm *vm, unsigned char *p, unsigned short type, ScOperand *opnd);
extern ScVm *g_script_ctx[5];
extern Task *g_field_task;

typedef struct FieldWork {
    int state;              /* 0x00: 3 battle requested, 4 battle running */
    char pad04[0x12];
    short f_16;             /* 0x16 */
    char pad18[0x02];
    unsigned short f_1A;    /* 0x1A */
} FieldWork;

typedef struct ScObj {
    char pad00[0x5C];
    int visible;            /* 0x5C */
} ScObj;

ScVm *script_get_main_ctx(void);
int gd_var_get(int id);
int script_area_to_group(int id);
extern int B_8C386520[5];
extern int B_8C386534;
extern PadState B_8C2EF5AC[];
extern int D_8C08BB84;
extern int D_8C08BB88;
extern int D_8C08BB54[];
extern int D_8C08BB24[];
extern char D_8C07A7FC[];
void script_task_update(Task *task);
void script_ctx_init(ScVm *vm, unsigned short id);
void script_free(ScVm *vm);
void script_op_arith(ScVm *vm);
void script_op_compare(ScVm *vm);
void script_op_command(ScVm *vm);
void script_decode_args(ScVm *vm);
void battle_ai_pre_cmd(ScVm *vm, int op);
void battle_ai_post_cmd(ScVm *vm, int op);
extern void (*D_8C08C0C4[])(ScVm *vm);
extern void (*D_8C08BBA4[])(ScVm *vm);
void script_portraits_clear(ScVm *vm);
void script_msgwins_close_all(ScVm *vm);
void script_pause(void);
void script_task_kill_ptr(int *p);
void script_msgwin_close(int *p);

typedef struct TexSize {
    int type;
    unsigned short w;
    unsigned short h;
} TexSize;
Task *fade_create(int frames, char r, char g, char b, char a, char to_r, char to_g, char to_b, char to_a,
                  NJS_POINT3 pos, NJS_POINT3 size);
Task *letterbox_create(void);
extern NJS_POINT3 D_8C07A804;
extern NJS_POINT3 D_8C07A810;

typedef struct ScHeader {
    int f_00;
    int entry;              /* 0x04: offsets from the file start */
    int labels;             /* 0x08 */
    int code;               /* 0x0C */
    int f_10;               /* 0x10 */
    int f_14;               /* 0x14 */
} ScHeader;
void script_load_event(ScVm *vm);
void script_on_loaded(ScVm *vm);
void script_battle_hook(ScVm *vm);
void script_run(ScVm *vm);
void field_create(void);
void field_set_script_wait(void);
int file_load_done(unsigned int bits);

void file_load_partitions(void)
{
    AfsPartition *p;
    int i;
    int n;

    n = 24;
    p = D_8C07A208;
    for (i = 0; i < n; i++) {
        if (p->ptinfo) {
            ADXF_LoadPartition(p->ptid, p->fname, p->dir, p->ptinfo);
        }
        p++;
    }
}

void file_load_init(void)
{
    FileRequest *r;
    unsigned int i;
    int unused;

    g_file_ring_head.head = 0;
    B_8C2EF624 = 0;
    r = g_file_ring;
    for (i = 0; i < 32; i++) {
        memset(r, 0, 112);
        r->state = 0;
        r++;
    }
    file_reset_root_dir();
}

void file_load_stop_all(void)
{
    GDFS h;
    FileRequest *r;
    unsigned int i;
    int unused;

    h = gdFsGetWorkHn();
    if (h) {
        gdFsStopRd(h);
        gdFsClose(h);
    }
    r = g_file_ring;
    for (i = 0; i < 32; i++) {
        if (r->adxf) {
            lib_8c0c6ab8(r->adxf);
            r->adxf = 0;
        }
        r++;
    }
}

/* The literal pools: the original dumps one behind a `bra` to the next instruction after
 * error_report(2, ...) and another behind one at the case 2 label, and so skips the free dump
 * point after the AFS error `return`. Each `bra` is a source construct: `goto fail; fail:` and an
 * empty `while (0) { }` (an `if (1) { } else { }` gives the same bytes); nothing more natural
 * was found. Without them the pool goes after the AFS `return` (NEAR 48). */
void file_load_service(void)
{
    FileRequest *r;
    unsigned int i;
    int unused1;
    int unused2;
    int stat;

    for (i = 0; i < 32; i++) {
        r = &g_file_ring[B_8C2EF624];
        switch (r->state) {
        case 1:
            if (r->is_afs == 0) {
                file_set_dir_noop(r->afs);
                if ((r->adxf = lib_8c0c692e(r->name, 0)) == 0) {
                    error_report(1, r->name);
                    return;
                }
                if (r->size == 0) {
                    r->size = ADXF_GetFsizeByte(r->adxf);
                }
                r->sectors = ADXF_GetFsizeSct(r->adxf);
                r->size_aligned = r->sectors << 11;
            } else {
                file_set_dir_noop(0);
                if ((r->adxf = lib_8c0c6a0c(r->afs, r->entry)) == 0) {
                    error_report(1, r->name);
                    return;
                }
                if (r->size == 0) {
                    r->size = ADXF_GetFsizeByte(r->adxf);
                }
                r->sectors = ADXF_GetFsizeSct(r->adxf);
                r->size_aligned = r->sectors << 11;
            }
            if ((r->buffer = r->dest) == 0) {
                if ((r->buffer = sys_malloc(r->size_aligned + 32)) == 0) {
                    error_report(2, r->name);
                    goto fail; /* RESIDUE: goto l; l: -- an empty bra to the next statement */
                fail:
                    lib_8c0c6ab8(r->adxf);
                    r->adxf = 0;
                    r->state = 1;
                    return;
                }
            }
            r->data = r->buffer;
            if (r->packed) {
                r->buffer = B_8C2F0520;
            }
            ADXF_ReadNw32(r->adxf, r->sectors, r->buffer);
            r->state = 2;
            r->timer = 0;
            return;
        case 2:
            while (0) { /* RESIDUE: while (0) { } -- an empty bra next; nop */
            }
            stat = ADXF_GetStat(r->adxf);
            r->timer++;
            if (r->timer >= 240 || stat == 4) {
                lib_8c0c6ab8(r->adxf);
                r->adxf = 0;
                if (r->dest == 0) {
                    sys_free(r->data);
                }
                r->retries++;
                r->state = 1;
                return;
            }
            if (stat != 3) {
                return;
            }
            lib_8c0c6ab8(r->adxf);
            r->adxf = 0;
            if (r->packed) {
                lzss_init(r->buffer, r->size, r->data, 0x16800);
                r->buffer = r->data;
                r->state = 6;
                return;
            }
            *(char *)((int)r->buffer + r->size) = 0;
        case 4:
            switch (r->param) {
            case 0:
                r->state = 3;
                break;
            case 1:
            case 4:
            case 5:
                if (r->f_068 == 1) {
                    njMemCopy32(B_8C360520, B_8C71F4B0, 0x1020);
                }
                tex_upload_from_file((char *)B_8C71F4B0, r->param, r->f_050, r->f_054);
                r->state = 3;
                break;
            case 2:
                model_bind_textures(r);
                r->state = 3;
                break;
            case 3:
                model_bind_textures2(r);
                r->state = 3;
                break;
            }
            break;
        case 6:
            if (pos_parse() == 1) {
                r->state = 4;
            }
            return;
        }
        B_8C2EF624++;
        if (B_8C2EF624 == 32) {
            B_8C2EF624 = 0;
        }
    }
}
void file_gdfs_error_callback(int port, int code)
{
    if (code == -23 || code == -33) {
        B_8C555CFC |= 8;
        B_8C555CE0 = 1;
        if ((sys_get_reset_flags() & 4) == 0) {
            sbExitSystem();
            lib_8c0d0594();
        }
    }
    return;
}
int file_load_name(int afs, char *name, void *dest, int size, int param)
{
    FileRequest *r;
    int bit;

    r = &g_file_ring[g_file_ring_head.head];
    memset(r, 0, sizeof(FileRequest));
    r->afs = afs;
    r->packed = 0;
    r->f_068 = 0;
    strcpy(r->name, name);
    if (name) {
        if (strcmp(&r->name[(int)strlen(r->name) - 3], D_8C07A388) == 0) {
            r->packed = 1;
        }
    }
    r->retries = 0;
    r->dest = dest;
    r->size = size;
    r->state = 1;
    r->param = param;
    r->is_afs = 0;
    bit = 1 << g_file_ring_head.head;
    g_file_ring_head.head++;
    if (g_file_ring_head.head == 32) {
        g_file_ring_head.head = 0;
    }
    return bit;
}

int file_load_afs(int afs, int entry, void *dest, int size, int param)
{
    FileRequest *r;
    int bit;

    r = &g_file_ring[g_file_ring_head.head];
    memset(r, 0, sizeof(FileRequest));
    r->afs = afs;
    r->name[0] = 0;
    r->packed = 0;
    r->f_068 = 0;
    if (r->afs == 3) {
        r->packed = 1;
    } else if (r->afs == 7) {
        r->packed = 1;
    }
    r->retries = 0;
    r->dest = dest;
    r->size = size;
    r->state = 1;
    r->param = param;
    r->is_afs = 1;
    r->entry = entry;
    bit = 1 << g_file_ring_head.head;
    g_file_ring_head.head++;
    if (g_file_ring_head.head == 32) {
        g_file_ring_head.head = 0;
    }
    return bit;
}
int file_open(int afs, char *name, void *dest, int size)
{
    Sint32 fsize;
    int unused1;
    int unused2;
    FileRequest *r;
    int bit;

    file_set_dir_noop(afs);
    r = &g_file_ring[g_file_ring_head.head];
    strcpy(r->name, name);
    r->dest = dest;
    if ((r->gdfs = gdFsOpen(r->name, 0)) == 0) {
        error_report(1, r->name);
        return 0;
    }
    if (size == 0) {
        gdFsGetFileSize(r->gdfs, &fsize);
    } else {
        fsize = size;
    }
    r->size = fsize;
    r->sectors = (fsize + 0x7FF) >> 11;
    r->size_aligned = r->sectors << 11;
    if ((r->buffer = r->dest) == 0) {
        if ((r->buffer = sys_malloc(r->size_aligned + 32)) == 0) {
            error_report(2, r->name);
            gdFsClose(r->gdfs);
            return 0;
        }
    }
    r->data = r->buffer;
    gdFsRead(r->gdfs, r->sectors, r->buffer);
    gdFsClose(r->gdfs);
    r->state = 3;
    bit = 1 << g_file_ring_head.head;
    return bit;
}
void *file_read_alloc(char *name, int *psize)
{
    void *buf;
    GDFS h;
    Sint32 n;

    h = gdFsOpen(name, 0);
    if (psize) {
        gdFsGetFileSize(h, &n);
        *psize = n;
    }
    gdFsGetFileSctSize(h, &n);
    buf = sys_malloc(n << 11);
    gdFsRead(h, n, buf);
    gdFsClose(h);
    return buf;
}
void file_load_set_is_afs(int req, int v)
{
    g_file_ring[next_set_bit_cyclic(req, 0, 1)].is_afs = v;
}
void file_load_set_packed(int req, int v)
{
    g_file_ring[next_set_bit_cyclic(req, 0, 1)].packed = v;
}
void file_load_set_cache_tex(int req, int v)
{
    g_file_ring[next_set_bit_cyclic(req, 0, 1)].f_068 = v;
}
void file_load_set_entry(int req, int v)
{
    g_file_ring[next_set_bit_cyclic(req, 0, 1)].entry = v;
}
void *file_load_get_ptr(int req)
{
    return g_file_ring[next_set_bit_cyclic(req, 0, 1)].data;
}
int file_load_get_size(int req)
{
    return g_file_ring[next_set_bit_cyclic(req, 0, 1)].size;
}
void file_load_set_param(int req, int v)
{
    g_file_ring[next_set_bit_cyclic(req, 0, 1)].param = v;
}
void file_load_set_slot(int req, int a, int b)
{
    FileRequest *r;

    r = &g_file_ring[next_set_bit_cyclic(req, 0, 1)];
    r->f_050 = a;
    r->f_054 = b;
}
/* int i against an unsigned bound (cmp/hs; an unsigned i reloads i for the ring index) */
int file_load_done(unsigned int bits)
{
    int ok;
    int i;
    int unused;

    ok = 1;
    for (i = 0; i < sizeof(g_file_ring) / sizeof(g_file_ring[0]); i++) {
        if (((1 << i) & bits) && g_file_ring[i].state != 3) {
            return 0;
        }
    }
    return 1;
}
int file_load_all_done(void)
{
    unsigned int i;
    int st;

    for (i = 0; i < 32; i++) {
        st = g_file_ring[i].state;
        if (st == 0 || st == 3) {
            continue;
        }
        return 0;
    }
    return 1;
}
void file_change_dir(char *path)
{
    int n;
    char buf[32];
    unsigned char c;

    n = 0;
    for (;;) {
        c = *path++;
        if (c == 0) {
            break;
        }
        if (c == '/') {
            buf[n] = 0;
            gdFsChangeDir(buf);
            n = 0;
        } else {
            buf[n++] = c;
        }
    }
    if (n != 0) {
        buf[n] = 0;
        gdFsChangeDir(buf);
    }
}
char **file_list_dir(char *path)
{
    Uint32 i;
    int n;
    char **list;
    char **p;
    char *dst;
    GDFS_DIRREC dir;
    char work[GDFS_DIRREC_SIZE(128)];

    dir = gdFsCreateDirhn(work, 128);
    gdFsLoadDir(path, dir);
    n = dir->dir_num;
    if (n == 2) {
        list = 0;
    } else {
        n -= 2;
        list = B_8C385020;
        p = list;
        for (i = 0; i < 129; i++) {
            *p = 0;
        }
        p = list;
        dst = (char *)&list[(int)(n + 1)];
        for (i = 2; i < dir->dir_num; i++) {
            strcpy(dst, dir->dirrec_tbl[i].fname);
            *p++ = dst;
            dst += 32;
        }
        *p = 0;
    }
    return list;
}
void file_set_dir_noop(int afs)
{
    return;
    file_change_dir(D_8C07A38C); /* disabled: unreachable, but pr is still saved */
}
int file_get_cur_dir(void)
{
    return B_8C386224;
}
void file_reset_root_dir(void)
{
    B_8C386224 = 0;
    file_change_dir(D_8C07A38C);
}
void file_set_data_table(int i, int v)
{
    B_8C2F0428[i] = v;
    B_8C2F049C[i] = D_8C08C97C[i];
}
void sys_066000(void)
{
    int unused[6];
}
void sys_init_data_tables(void)
{
    int i;
    int v;
    SysTexRef *p;

    for (i = 0; i < 29; i++) {
        if (D_8C08B9EC[i]) {
            v = D_8C0C496C[i];
            B_8C2F0428[i] = v;
            B_8C2F049C[i] = reloc_offsets(v);
        }
    }
    p = D_8C08BA60;
    for (i = 0; i < sizeof(D_8C0C493C) / sizeof(D_8C0C493C[0]); i++) {
        *p->dst = D_8C0C493C[i];
        p++;
    }
    reloc_offsets(B_8C6F4898);
    reloc_offsets(B_8C6F489C);
}
char *tex_pvr_next(char *p)
{
    int unused;

    p += 4;
    p += *(int *)p + 4;
    p += 4;
    p += *(int *)p + 4;
    return p;
}
void sys_tex_init_surface(NJS_PVRHEADERDATA *surface, int gidx)
{
    NJS_TEXMEMLIST *t;
    int found;
    unsigned int i;

    found = -1;
    for (i = 0; i < D_8C16B600; i++) {
        if (0) { /* RESIDUE: dead if (0) { x = c; } -- bra next + one register-rotation step */
            found = -1; /* dead code (macro residue): gives the loop-top `bra next` and the
                         * original's register for `found` */
        }
        if (found < 0) {
            if (D_8C16B5FC[i].globalIndex == -1) {
                found = i;
            }
        }
    }
    t = &D_8C16B5FC[found];
    t->globalIndex = gidx;
    njGetTexSurface(t, surface);
    njSetTextureParam(t);
}
void tex_upload_from_file(char *buf, int type, int slot, int b)
{
    NJS_PVRHEADERDATA pvrh;
    NJS_TEXMEMLIST *tex;
    NJS_TEXLIST *list;
    Uint32 gidx;
    int size;
    int wait;
    Uint32 *data;
    int hit;
    char *p;
    int idx;
    int unused;

    p = buf;
    idx = 0;
    for (;;) {
        data = njLoadPvrHeader(&pvrh, &gidx, (Uint32 *)p);
        size = (int)tex_pvr_next(p) - (int)p - (int)data + (int)p;
        if (data == 0) {
            return;
        }
        switch (type) {
        case 1:
        case 5:
            gidx = slot;
            idx = gidx;
            list = &D_8C0810A4;
            tex_slot_free(gidx);
            tex_slot_set_size(&pvrh, gidx);
            break;
        case 4:
            list = model_slot_data(slot);
            break;
        }
        p = tex_pvr_next(p);
        list->textures[idx].texaddr = gidx;
        tex = tex_cache_find(gidx, &hit);
        if (type == 4 && hit == 1) {
            list->textures[idx].texaddr = (Uint32)tex;
            idx++;
            continue;
        }
        tex->globalIndex = gidx;
        if (njGetTexSurface(tex, &pvrh) < 0) {
            tex_desc_clear(tex);
            return;
        }
        njSetTextureParam(tex);
        if (njLoadTexturePartLow(tex, data, 0, size) == -1) {
            njReleaseTextureLow(tex);
            tex_desc_clear(tex);
            return;
        }
        wait = 0;
        while (njLoadTextureFinishDMA() != 1) {
            wait++;
        }
        tex_desc_init(tex);
        list->textures[idx].texaddr = (Uint32)tex;
        B_8C71F388++;
        if (type == 1) {
            tex_slot_set_flag(gidx, 1);
            break;
        } else if (type == 4) {
            idx++;
        } else {
            tex_slot_set_flag(gidx, 1);
            slot++;
        }
    }
}
int afs_find_by_name(int id)
{
    if (id == 26 || id == 27) return 13;
    if (id == 11 || id == 12) return 11;
    if (id == 17 || id == 18) return 19;
    if (id == 20 || id == 21) return 21;
    if (id == 23 || id == 24) return 23;
    if (id == 14 || id == 15) return 17;
    if (id == 29 || id == 30) return 15;
    if (id == 13) return 12;
    if (id == 19) return 20;
    if (id == 22) return 22;
    if (id == 25) return 24;
    if (id == 16) return 18;
    if (id == 28) return 14;
    return -1;
}
void sys_init_gdfs_err_cb(void)
{
    gdFsEntryErrFuncAll((GDFS_ERRFUNC)file_gdfs_error_callback, 0);
}
void tex_upload_cached(int slot)
{
    tex_upload_from_file(B_8C360520, 1, slot, 0);
}
