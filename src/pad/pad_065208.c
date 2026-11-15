/* pad_065208.c -- translation unit pad_065208 (pad), 0x8C065208-0x8C06810C, 88 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */
/* link: pad_065208 */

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
extern volatile int g_file_ring_head;
extern char D_8C07A388[];
extern volatile int B_8C2EF624;
extern FileRequest g_file_ring[32];

void *memset(void *s, int c, unsigned int n);
char *strcpy(char *d, const char *s);
unsigned int strlen(const char *s);
int strcmp(const char *a, const char *b);
void ADXF_LoadPartition(int ptid, char *fname, void *dir, void *ptinfo);
int movie_072e0e(int bits, int a, int b);
void lib_8c0c6ab8(int adxf);
void file_065fb0(void);
void file_065dac(char *path);
void file_065f88(int afs);
int lib_8c0c692e(char *name, int mode);
int lib_8c0c6a0c(int afs, int entry);
void error_report(int code, char *name);
int ADXF_GetFsizeByte(int adxf);
int ADXF_GetFsizeSct(int adxf);
int ADXF_GetStat(int adxf);
int ADXF_ReadNw32(int adxf, int nsct, void *buf);
void *sys_malloc(int size);
void sys_free(void *p);
void util_073e6c(void *src, int size, void *dst, int work);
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

int movie_072db8(int v);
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
void sys_066718(void);
extern int B_8C386538;
extern int B_8C38653C;
VmuDrive *sys_066500(int drive);
extern int D_8C08BAF0;
extern int D_8C08BAF4;
extern int D_8C08BAF8;
extern int D_8C08BAFC;
extern PadState *g_pad;
extern int *B_8C386508;
extern char *D_8C08BB00[];
extern char *D_8C08BB0C[];
extern PadState *g_pad;

typedef struct TextDesc {
    float x, y, z;
    int flags;                  /* 0x0C */
    int color;                  /* 0x10 */
} TextDesc;

int save_vmu_info(int drive);
extern char D_8C08B8A4[];
int gamedata_04deb2(void);
int saveload_05ebb0(void *rec);
int sys_066950(int drive);
void print_text_desc(char *text, TextDesc *desc);
void task_kill(Task *task);
Task *task_create(int prio, int work_size, TaskFunc update, int d, int layer, int f, int g, int h);
int sys_0707a4(void);
void dennou_create(void);
void sys_066c78(Task *task);
extern Uint8 D_8C08C9F0[];
void sys_0666c0(int drive);
Sint32 sys_066744(Sint32 drive, Sint32 op, Sint32 stat, Uint32 param);
Sint32 sys_066820(Sint32 drive, Sint32 op, Sint32 count, Uint32 max);
void pad_065726(int port, int code);


/* from src/pad/pad_065726.c */
extern int B_8C555CFC;
extern int B_8C555CE0;

int sys_070752(void);
void sound_06fc00(void);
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

ScVm *script_0674ba(void);
int gd_var_get(int id);
int script_06cd1e(int id);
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
void script_067f9a(ScVm *vm);
void script_067ffc(ScVm *vm);
void script_067498(void);
void script_06cc10(int *p);
void script_06cbcc(int *p);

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
void field_049f0c(void);
int file_load_done(unsigned int bits);

void pad_065208(void)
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

void pad_065260(void)
{
    FileRequest *r;
    unsigned int i;
    int unused;

    g_file_ring_head = 0;
    B_8C2EF624 = 0;
    r = g_file_ring;
    for (i = 0; i < 32; i++) {
        memset(r, 0, 112);
        r->state = 0;
        r++;
    }
    file_065fb0();
}

void pad_0652c0(void)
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

/* NEAR 48: instructions identical; the literal pools differ. The original never dumps a pool
 * after the error `return` of the AFS branch (0x8C065448) and instead dumps one mid-block after
 * error_report(2, ...) (bra 0x8C0654D4) and at the case 2 label; ours dumps after that return,
 * which shifts every pool load up to case 2. */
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
                file_065f88(r->afs);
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
                file_065f88(0);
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
                util_073e6c(r->buffer, r->size, r->data, 0x16800);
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
void pad_065726(int port, int code)
{
    if (code == -23 || code == -33) {
        B_8C555CFC |= 8;
        B_8C555CE0 = 1;
        if ((sys_070752() & 4) == 0) {
            sound_06fc00();
            lib_8c0d0594();
        }
    }
    return;
}
/* NEAR 7: only the ring-head wrap differs: after `g_file_ring_head++` the original reloads
 * the pool address for the `== 32` test (and resets through r0/r2); ours reuses the address
 * register loaded by the `bit = 1 << ...` statement. volatile, `+= 1`, `= + 1`, pre/post
 * increment and `bit = 1 << head++` do not give it (file_load_service's lone `B++` matches). */
int file_load_name(int afs, char *name, void *dest, int size, int param)
{
    FileRequest *r;
    int bit;

    r = &g_file_ring[g_file_ring_head];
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
    bit = 1 << g_file_ring_head;
    g_file_ring_head++;
    if (g_file_ring_head == 32) {
        g_file_ring_head = 0;
    }
    return bit;
}

/* NEAR 8: only the ring-head wrap differs: after `g_file_ring_head++` the original reloads
 * the pool address for the `== 32` test (and resets through r0/r2); ours reuses the address
 * register loaded by the `bit = 1 << ...` statement. volatile, `+= 1`, `= + 1`, pre/post
 * increment and `bit = 1 << head++` do not give it (file_load_service's lone `B++` matches). */
int file_load_afs(int afs, int entry, void *dest, int size, int param)
{
    FileRequest *r;
    int bit;

    r = &g_file_ring[g_file_ring_head];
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
    bit = 1 << g_file_ring_head;
    g_file_ring_head++;
    if (g_file_ring_head == 32) {
        g_file_ring_head = 0;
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

    file_065f88(afs);
    r = &g_file_ring[g_file_ring_head];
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
    bit = 1 << g_file_ring_head;
    return bit;
}
void *file_065ad8(char *name, int *psize)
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
void file_065b5c(int req, int v)
{
    g_file_ring[movie_072e0e(req, 0, 1)].is_afs = v;
}
void file_065b90(int req, int v)
{
    g_file_ring[movie_072e0e(req, 0, 1)].packed = v;
}
void file_065bc4(int req, int v)
{
    g_file_ring[movie_072e0e(req, 0, 1)].f_068 = v;
}
void func_8c065bf8(int req, int v)
{
    g_file_ring[movie_072e0e(req, 0, 1)].entry = v;
}
void *file_load_get_ptr(int req)
{
    return g_file_ring[movie_072e0e(req, 0, 1)].data;
}
int file_065c5c(int req)
{
    return g_file_ring[movie_072e0e(req, 0, 1)].size;
}
void file_065c90(int req, int v)
{
    g_file_ring[movie_072e0e(req, 0, 1)].param = v;
}
void file_load_set_slot(int req, int a, int b)
{
    FileRequest *r;

    r = &g_file_ring[movie_072e0e(req, 0, 1)];
    r->f_050 = a;
    r->f_054 = b;
}
/* NEAR 9: the original keeps i in r3 from `1 << i` for the ring index (mov #112,r0; mul.l r0,r3);
 * ours reloads i. Nested ifs, && forms, operand orders tried. */
int file_load_done(unsigned int bits)
{
    int ok;
    unsigned int i;
    int unused;

    ok = 1;
    for (i = 0; i < 32; i++) {
        if (((1 << i) & bits) && g_file_ring[i].state != 3) {
            return 0;
        }
    }
    return 1;
}
int file_065d5c(void)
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
void file_065dac(char *path)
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
char **func_8c065e32(char *path)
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
void file_065f88(int afs)
{
    return;
    file_065dac(D_8C07A38C); /* disabled: unreachable, but pr is still saved */
}
int file_065f9e(void)
{
    return B_8C386224;
}
void file_065fb0(void)
{
    B_8C386224 = 0;
    file_065dac(D_8C07A38C);
}
void func_8c065fcc(int i, int v)
{
    B_8C2F0428[i] = v;
    B_8C2F049C[i] = D_8C08C97C[i];
}
void sys_066000(void)
{
    int unused[6];
}
void sys_066008(void)
{
    int i;
    int v;
    SysTexRef *p;

    for (i = 0; i < 29; i++) {
        if (D_8C08B9EC[i]) {
            v = D_8C0C496C[i];
            B_8C2F0428[i] = v;
            B_8C2F049C[i] = movie_072db8(v);
        }
    }
    p = D_8C08BA60;
    for (i = 0; i < sizeof(D_8C0C493C) / sizeof(D_8C0C493C[0]); i++) {
        *p->dst = D_8C0C493C[i];
        p++;
    }
    movie_072db8(B_8C6F4898);
    movie_072db8(B_8C6F489C);
}
char *sys_0660c8(char *p)
{
    int unused;

    p += 4;
    p += *(int *)p + 4;
    p += 4;
    p += *(int *)p + 4;
    return p;
}
/* NEAR 15 (2 in substance): the original starts the loop body with an empty pool-dump point
 * (`bra 0x8C066112; nop`), like open problem 2; tried `;`, `{}`, `if (1)`, do-while(0),
 * `continue` forms and `&&`. */
void sys_0660fa(NJS_PVRHEADERDATA *surface, int gidx)
{
    NJS_TEXMEMLIST *t;
    int found;
    unsigned int i;

    found = -1;
    for (i = 0; i < D_8C16B600; i++) {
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
        size = (int)sys_0660c8(p) - (int)p - (int)data + (int)p;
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
        p = sys_0660c8(p);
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
void sys_06647a(void)
{
    gdFsEntryErrFuncAll((GDFS_ERRFUNC)pad_065726, 0);
}
void sys_066494(int slot)
{
    tex_upload_from_file(B_8C360520, 1, slot, 0);
}
void sys_0664b4(void)
{
    memset(B_8C386228, 0, sizeof(B_8C386228));
    buInit(122, 3, 0, sys_066718);
}
void sys_0664d6(void)
{
    do {
    } while (buExit());
}
VmuDrive *sys_066500(int drive)
{
    return &B_8C386228[drive];
}
int sys_06651c(int drive, char *fname, void *buf)
{
    return buLoadFile(drive, fname, buf, 0);
}
int sys_06654c(int drive, char *fname, void *buf, int nblock)
{
    SYS_RTC_DATE date;
    char unused[96];

    syRtcGetDate(&date);
    return buSaveFile(drive, fname, buf, nblock, (BUS_TIME *)&date, 0x80000000);
}
int func_8c0665b4(int drive, char *fname)
{
    return buDeleteFile(drive, fname);
}
void sys_0665dc(int drive)
{
    VmuDrive *d;

    d = &B_8C386228[drive];
    if (d->work) {
        return;
    }
    d->work = sys_malloc(d->worksize);
    buMountDisk(drive, d->work, d->worksize);
}
void sys_066644(int drive)
{
    VmuDrive *d;

    d = &B_8C386228[drive];
    d->count = 0;
    d->max = 0;
}
void func_8c066666(int drive)
{
    VmuDrive *d;
    int unused;

    d = &B_8C386228[drive];
    if (d->work == 0) {
        return;
    }
    if (buUnmount(drive) == 0) {
        sys_free(d->work);
        sys_0666c0(drive);
    }
}
void sys_0666c0(int drive)
{
    VmuDrive *d;

    d = &B_8C386228[drive];
    d->count = 0;
    d->max = 0;
    d->op = 0;
    d->ready = 0;
    d->formatted = 0;
    d->work = 0;
    memset(&d->info, 0, sizeof(d->info));
}
void sys_066718(void)
{
    int unused;

    buSetCompleteCallback(sys_066744);
    buSetProgressCallback(sys_066820);
}
Sint32 sys_066744(Sint32 drive, Sint32 op, Sint32 stat, Uint32 param)
{
    VmuDrive *d;
    int ret;

    d = &B_8C386228[drive];
    switch (op) {
    case 18:
        d->connected = 1;
        d->worksize = (stat << 9) + 32;
        d->capacity = stat;
        sys_0665dc(drive);
        break;
    case 1:
        if (stat == 0) {
            d->ready = 1;
            if ((ret = buGetDiskInfo(drive, &d->info)) == 0) {
                d->formatted = 1;
            }
            d->stat = 0;
        }
        break;
    case 2:
        if (d->work) {
            sys_free(d->work);
        }
        sys_0666c0(drive);
        d->connected = 0;
        break;
    default:
        d->stat = stat;
        buGetDiskInfo(drive, &d->info);
    }
    d->op = 0;
    return 0;
}
Sint32 sys_066820(Sint32 drive, Sint32 op, Sint32 count, Uint32 max)
{
    VmuDrive *d;

    d = &B_8C386228[drive];
    d->count = count;
    d->max = max;
    d->op = op;
    return 0;
}
/* NEAR 2 = MATCH once symbols.txt names njPrintColor (0x8C0DCA5A, today njPrintSize+0xC) */
void func_8c06685c(int x, int y, int drive)
{
    VmuDrive *d;
    BUS_DISKINFO *info;

    d = sys_066500(drive);
    info = &d->info;
    njPrintColor(0xFFC0C080);
    njPrint(NJM_LOCATION(x, y), "MEM #%d", drive);
    njPrintColor(0xFFC0C0C0);
    y++;
    if (d->ready) {
        if (d->formatted) {
            njPrint(NJM_LOCATION(x, y), "%4dFREE", info->free_user_blocks);
        } else {
            njPrint(NJM_LOCATION(x, y), "UNFORMAT");
        }
    } else if (d->op == 1) {
        njPrint(NJM_LOCATION(x, y), "CHECKING");
    } else {
        njPrint(NJM_LOCATION(x, y), "--------");
    }
}
int sys_066950(int drive)
{
    VmuDrive *d;

    d = &B_8C386228[drive];
    return d->info.free_blocks;
}
void sys_066974(void)
{
    int ret;

    if (++D_8C08BAF0 > 12) {
        if (buStat(0) != 0) {
            return;
        }
        ret = pdVmsLcdWrite(1, D_8C08C9F0, 1);
        if (ret) {
        }
        D_8C08BAF0 = 0;
    }
}
/* NEAR 97 (one root cause): in both `else if (g_pad->repeat & ...)` tests the original reloads
 * &g_pad from a new pool word (0x8C066A4C, 0x8C066A74); ours reuses r3 from the `if` test, and the
 * register choice of everything after shifts. Tried `!= 0`, g_pad[0]/(*g_pad), else { if },
 * `x = x + 1`, `PadState * volatile g_pad`. */
void func_8c0669c8(void)
{
    int j;
    int i;
    int ox;
    int oy;

    if (g_pad->pressed & PAD_RTRIG) {
        D_8C08BAFC -= 2;
    }
    if (g_pad->pressed & PAD_LTRIG) {
        D_8C08BAFC += 2;
    }
    if (D_8C08BAFC < 4) {
        D_8C08BAFC = 16;
    }
    if (D_8C08BAFC > 16) {
        D_8C08BAFC = 4;
    }
    if (g_pad->repeat & PAD_LEFT) {
        D_8C08BAF4--;
    } else if (g_pad->repeat & PAD_RIGHT) {
        D_8C08BAF4++;
    }
    if (g_pad->repeat & PAD_UP) {
        D_8C08BAF8--;
    } else if (g_pad->repeat & PAD_DOWN) {
        D_8C08BAF8++;
    }
    if (D_8C08BAF4 < 0) {
        D_8C08BAF4 = 0;
    }
    if (D_8C08BAF4 >= 48) {
        D_8C08BAF4 = 47;
    }
    if (D_8C08BAF8 < 0) {
        D_8C08BAF8 = 0;
    }
    if (D_8C08BAF8 >= 32) {
        D_8C08BAF8 = 31;
    }
    if (g_pad->pressed & PAD_Y) {
        D_8C08C9F0[D_8C08BAF8 * 48 + D_8C08BAF4] ^= 15;
    }
    ox = 64 / D_8C08BAFC;
    oy = 64 / D_8C08BAFC;
    njPrintSize(D_8C08BAFC);
    njPrint(NJM_LOCATION(ox + D_8C08BAF4, oy + D_8C08BAF8), "_");
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 48; j++) {
            if (D_8C08C9F0[i * 48 + j]) {
                njPrint(NJM_LOCATION(j + ox, i + oy), "*");
            } else {
                njPrint(NJM_LOCATION(j + ox, i + oy), " ");
            }
        }
    }
    njPrintSize(16);
}
void sys_066bf8(void)
{
    int unused;
    Task *t;

    if (sys_0707a4() & 1) {
        dennou_create();
        return;
    }
    t = task_create(0, 8, sys_066c78, 0, 9, 0, 3, 0);
    B_8C386508 = t->work;
    memset(B_8C386508, 0, 8);
}
/* NEAR 15: after `if (B_8C386508[1] != 0)` the original treats r3 (the loaded B_8C386508) as free
 * (`mov #1,r3` for desc.flags) and reloads it for the `== 0x1001` test; ours keeps it and shifts
 * to r2. Same family as func_8c0669c8's else-if reload. Tried `if (x)`, ternary, swapped
 * if/else, empty then-branch. */
void sys_066c78(Task *task)
{
    unsigned int i;

    if (B_8C386508[0] <= 0) {
        int st0;
        int st1;

        B_8C386508[0] = 7;
        st0 = save_vmu_info(0);
        st1 = save_vmu_info(1);
        if (st0 != 2 && st1 != 2) {
            if (st0 < 0x1000 || st1 < 0x1000) {
                goto quit;
            }
            if (st0 == 0x1002 || st1 == 0x1002) {
                B_8C386508[1] = 0x1002;
            } else {
                B_8C386508[1] = 0x1001;
            }
        }
    } else {
        B_8C386508[0]--;
    }
    if (B_8C386508[1] != 0) {
        int unused;
        TextDesc desc;

        desc.x = 128.0f;
        desc.y = 128.0f;
        desc.z = -10.0f;
        desc.flags = 1;
        desc.color = -1;
        if (B_8C386508[1] == 0x1001) {
            i = 0;
        } else {
            i = 1;
        }
        desc.x = 320 - (int)strlen(D_8C08BB00[i]) * 24 / 2 / 2;
        print_text_desc(D_8C08BB00[i], &desc);
        desc.y += 24.0f;
        for (i = 0; i < 6; i++) {
            desc.y += 24.0f;
            desc.x = 320 - (int)strlen(D_8C08BB0C[i]) * 24 / 2 / 2;
            print_text_desc(D_8C08BB0C[i], &desc);
        }
    }
    if (g_pad->pressed & PAD_START) {
        goto quit;
    }
    return;
quit:
    task_kill(task);
    dennou_create();
}
int save_vmu_info(int drive)
{
    VmuDrive *d;
    Sint32 free;
    Sint32 ret;
    Sint32 i;
    Sint32 count;
    Sint32 last;
    Sint32 unused[6];
    char buf[512];

    d = sys_066500(drive);
    if (d->connected == 0) {
        return 0x1001;
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        D_8C08B8A4[11] = i + '0';
        ret = buIsExistFile(drive, D_8C08B8A4);
        if (ret == -1) {
            return 2;
        }
        if (ret == 0) {
            count++;
            last = i;
        }
    }
    if (count) {
        if (count == 1) {
            D_8C08B8A4[11] = last + '0';
            memset(buf, 0, 512);
            buLoadFileEx(drive, D_8C08B8A4, buf, 1, 1);
            while (buStat(drive) == -1) {
            }
            if (buGetLastError(drive) == 0 && saveload_05ebb0(buf + 128) == 1) {
                return 1;
            }
        } else if (count == 4) {
            for (i = 0; i < 4; i++) {
                D_8C08B8A4[11] = i + '0';
                memset(buf, 0, 512);
                buLoadFileEx(drive, D_8C08B8A4, buf, 1, 1);
                while (buStat(drive) == -1) {
                }
                if (buGetLastError(drive) == 0 && saveload_05ebb0(buf + 128) == 1) {
                    return 1;
                }
            }
            return 0x1002;
        } else {
            return 1;
        }
    }
    free = sys_066950(drive);
    if (free >= gamedata_04deb2()) {
        return 0;
    }
    return 0x1002;
}
int sys_0670e8(int drive)
{
    return sys_066500(drive)->connected;
}
int sys_06710a(int drive)
{
    return sys_066500(drive)->op;
}
int sys_067128(int drive)
{
    return sys_066500(drive)->ready;
}
void sys_067148(int drive, int op)
{
    B_8C386228[drive].op = op;
}
void sys_067168(int a, int b)
{
    B_8C386538 = a;
    B_8C38653C = b;
}
/* NEAR 4: in the clearing loop the original loads the constant 0 before the array address
 * (`mov #0,r3; mov.l pool,r0`); ours loads the address first. Tried NULL casts, Uint32 i. */
void script_system_create(void)
{
    ScVm *vm;
    Task *task;
    unsigned int i;

    task = task_create(1, 44, script_task_update, 0, 9, 0, 3, 0);
    if (task == 0) {
        return;
    }
    for (i = 0; i < 5; i++) {
        g_script_ctx[i] = 0;
        B_8C386520[i] = 0;
    }
    B_8C386534 = 0;
    for (i = 0; i < 1; i++) {
        g_script_ctx[i] = vm = sys_malloc(sizeof(ScVm));
        script_ctx_init(vm, i);
        vm->f_000 = B_8C386538;
        vm->f_002 = B_8C38653C;
        script_load_event(vm);
    }
    field_create();
}
void func_8c067274(Task *task)
{
    void *obj;
    int unused;

    obj = task->obj;
}
void func_8c067286(void)
{
    if (B_8C2EF5AC[0].pressed & PAD_UP) {
        D_8C08BB84++;
    }
    if (B_8C2EF5AC[0].pressed & PAD_DOWN) {
        D_8C08BB84--;
    }
    if (D_8C08BB84 < 0) {
        D_8C08BB84 = 0;
    }
    if (D_8C08BB84 > 11) {
        D_8C08BB84 = 11;
    }
    if (B_8C2EF5AC[0].pressed & PAD_LEFT) {
        D_8C08BB88++;
    }
    if (B_8C2EF5AC[0].pressed & PAD_RIGHT) {
        D_8C08BB88--;
    }
    if (D_8C08BB88 < 0) {
        D_8C08BB88 = 0;
    }
    if (D_8C08BB88 > 11) {
        D_8C08BB88 = 11;
    }
    njPrint(NJM_LOCATION(2, 3), D_8C07A7FC, D_8C08BB54[D_8C08BB84], D_8C08BB54[D_8C08BB88]);
}
void func_8c067348(void)
{
    njColorBlendingMode(0, D_8C08BB24[D_8C08BB84]);
    njColorBlendingMode(1, D_8C08BB24[D_8C08BB88]);
}
/* NEAR 15: after `if ((vm = g_script_ctx[i]) != 0)` the original reloads vm from the stack for
 * the flags test and takes the next free register at each else-if (r1, r2, r3); ours reuses
 * r3. Same family as func_8c0669c8 / sys_066c78 (value reuse across a conditional branch). */
void script_task_update(Task *task)
{
    unsigned int i;
    int unused1;
    ScVm *vm;
    int unused2;
    void *work;
    int unused3;

    work = task->work;
    if (B_8C386534 == 1) {
        return;
    }
    for (i = 0; i < 5; i++) {
        if ((vm = g_script_ctx[i]) != 0) {
            if (vm->flags & 0x20) {
                script_load_event(g_script_ctx[i]);
            } else if (vm->flags & 0x40) {
                if (file_load_done(vm->load_req) == 1) {
                    script_on_loaded(vm);
                    field_049f0c();
                    vm->flags = 0;
                }
            } else if (vm->flags == 8) {
                script_battle_hook(vm);
                if (vm->flags == 0) {
                    script_run(vm);
                }
            } else {
                script_run(vm);
            }
        }
    }
}
void func_8c06745c(void)
{
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if (g_script_ctx[i]) {
            sys_free(g_script_ctx[i]);
        }
    }
}
void script_067498(void)
{
    B_8C386534 = 1;
}
void script_0674b0(void)
{
    B_8C386534 = 0;
}
ScVm *script_0674ba(void)
{
    return g_script_ctx[0];
}
int *script_0674d0(void)
{
    return &script_0674ba()->pos[gd_var_get(0)];
}
int script_0674f8(void)
{
    Task *t;

    t = script_0674ba()->fade;
    if (((ScObj *)t->obj)->visible == 0) {
        return 0;
    }
    return 1;
}
int script_067538(void)
{
    return script_0674ba()->f_4C4;
}
int script_06754e(void)
{
    return script_06cd1e(script_0674ba()->f_378);
}
void script_battle_hook(ScVm *vm)
{
    FieldWork *fw;

    fw = g_field_task->work;
    if (fw->state == 3) {
        vm->flags = 0;
        vm->pc = *vm->entry;
        if (fw->f_1A == 2) {
            vm->vars[8] = 999;
        } else {
            vm->vars[8] = fw->f_16;
        }
        vm->vars[7] = fw->f_1A;
        fw->state = 4;
    }
}
void script_ctx_init(ScVm *vm, unsigned short id)
{
    int unused1;
    int unused2;
    NJS_POINT3 pos;
    NJS_POINT3 size;

    memset(vm, 0, sizeof(ScVm));
    if (id != 999) {
        pos = D_8C07A804;
        size = D_8C07A810;
        vm->fade = fade_create(1, 0, 0, 0, 0, 0, 0, 0, 0, pos, size);
        vm->letterbox = letterbox_create();
    }
    vm->flags = 0;
    vm->pc = 0;
    vm->id = id;
    vm->f_370 = 0;
    vm->data = 0;
    vm->f_378 = 1;
}
void script_0676e0(ScVm *vm)
{
    int unused1;
    int unused2;
    Task *t;

    if ((t = vm->f_3F0) != 0) {
        task_kill(t);
    }
    if ((t = vm->fade) != 0) {
        task_kill(t);
    }
    script_free(vm);
    script_067f9a(vm);
    script_067ffc(vm);
}
void script_load_event(ScVm *vm)
{
    int unused[4];

    if (vm->data) {
        script_free(vm);
    }
    vm->load_req = file_load_afs(9, vm->f_000, 0, 0, 0);
    vm->flags = 0x40;
}
void script_on_loaded(ScVm *vm)
{
    ScHeader *hdr;
    char *base;
    unsigned short ev;

    hdr = file_load_get_ptr(vm->load_req);
    vm->data = hdr;
    vm->sp = vm->stack;
    base = (char *)hdr;
    vm->code = (unsigned char *)(base + hdr->code);
    vm->entry = (short *)(base + hdr->entry);
    vm->labels = (short *)(base + hdr->labels);
    vm->f_018 = base + hdr->f_10;
    vm->f_01C = base + hdr->f_14;
    if ((ev = vm->entry[1]) != 0xFFFF) {
        vm->pc = ev;
        script_run(vm);
        vm->flags = 0;
    }
    vm->pc = vm->entry[vm->f_002];
}
void script_free(ScVm *vm)
{
    if (vm->data) {
        sys_free(vm->data);
    }
}
/* NEAR 6: (1) the switch's compare-chain default jumps to a `bra` at the switch end (0x8C0679FC)
 * in the original; ours threads it straight to the loop end (tried `default: break;`, cases
 * with `continue`); (2) the g_field_task reload in case 62 takes r1 where ours takes r3 (the
 * conditional-branch register family, see func_8c0669c8). */
void script_run(ScVm *vm)
{
    unsigned char op;
    unsigned char *code;
    int unused1;
    int unused2;

    if (vm->f_370 > 0) {
        vm->f_370--;
        return;
    }
    code = vm->code;
    for (;;) {
        if (vm->flags & 2) {
            vm->flags ^= 2;
            return;
        }
        op = code[vm->pc];
        if (op < 22) {
            script_op_arith(vm);
        } else if (op < 38) {
            script_op_compare(vm);
        } else if (op >= 64) {
            script_op_command(vm);
        } else {
            switch (op) {
            case 46:
                vm->pc = vm->labels[*(unsigned short *)(code + vm->pc + 2)];
                break;
            case 47:
                *vm->sp++ = vm->pc + 4;
                vm->pc = vm->entry[*(unsigned short *)(code + vm->pc + 2)];
                break;
            case 48:
                vm->sp--;
                vm->pc = *vm->sp;
                break;
            case 50:
                vm->f_370 = code[vm->pc + 1];
                vm->pc += 2;
                vm->flags = 2;
                break;
            case 62:
                vm->pc += 2;
                vm->flags = 10;
                if (vm->id != 999 && g_field_task) {
                    *(int *)g_field_task->work = 1;
                }
                break;
            }
        }
    }
}
/* NEAR 6: r2/r3 swapped from the first instruction on (zero init, vm loads): register state
 * inherited from the predecessor (script_run is NEAR). */
void script_decode_operand(ScVm *vm, ScOperand *opnd)
{
    unsigned char b;
    int unused;
    int zero;
    unsigned char *p;

    zero = 0;
    p = &vm->code[vm->pc];
    opnd->op = *p++;
    b = *p++;
    opnd->idx = (b >> 4) & 15;
    script_operand_value(vm, p, b & 15, opnd);
}
void script_op_arith(ScVm *vm)
{
    ScOperand opnd;

    script_decode_operand(vm, &opnd);
    switch (opnd.op) {
    case 0:
        break;
    case 10:
        vm->vars[opnd.idx]++;
        break;
    case 11:
        vm->vars[opnd.idx]--;
        break;
    case 12:
        vm->vars[opnd.idx] = opnd.value;
        break;
    case 13:
        vm->vars[opnd.idx] += opnd.value;
        break;
    case 14:
        vm->vars[opnd.idx] -= opnd.value;
        break;
    case 15:
        vm->vars[opnd.idx] *= opnd.value;
        break;
    case 16:
        vm->vars[opnd.idx] /= opnd.value;
        break;
    case 17:
        vm->vars[opnd.idx] %= opnd.value;
        break;
    case 18:
        vm->vars[opnd.idx] &= opnd.value;
        break;
    case 19:
        vm->vars[opnd.idx] |= opnd.value;
        break;
    case 20:
        vm->vars[opnd.idx] ^= opnd.value;
        break;
    case 21:
        vm->vars[opnd.idx] = -opnd.value;
        break;
    }
    vm->pc += opnd.len + 2;
}
void script_op_compare(ScVm *vm)
{
    ScOperand opnd;
    int result;
    int v;

    result = 1;
    script_decode_operand(vm, &opnd);
    vm->pc += opnd.len + 2;
    v = vm->vars[opnd.idx];
    switch (opnd.op) {
    case 0x20:
        if (v == opnd.value) result = 0;
        break;
    case 0x21:
        if (v >= opnd.value) result = 0;
        break;
    case 0x22:
        if (v <= opnd.value) result = 0;
        break;
    case 0x23:
        if (v > opnd.value) result = 0;
        break;
    case 0x24:
        if (v < opnd.value) result = 0;
        break;
    case 0x25:
        if (v != opnd.value) result = 0;
        break;
    }
    if (result) {
        vm->pc = vm->labels[*(unsigned short *)(vm->code + vm->pc)];
    } else {
        vm->pc += 2;
    }
}
/* NEAR 8: in the handler-table test/call the original never reuses the index register for the
 * loaded pointer (`mov.l @(r0,r3),r2; tst r2,r2`); ours does (`r3`). Tried `!= 0`,
 * `(*tbl[i])(vm)`, int/unsigned op. The empty then-branch `if (flags & 1) { } else` gives the
 * original `bt; bra` + pool dump. */
void script_op_command(ScVm *vm)
{
    int unused1;
    int op;
    int unused2;
    unsigned int flags;
    unsigned int pc;

    flags = vm->flags;
    pc = vm->pc;
    op = vm->code[pc];
    if (flags & 1) {
    } else {
        script_decode_args(vm);
        vm->cmd_pc = vm->pc;
        vm->cmd_step = 0;
    }
    if (vm->id == 999) {
        battle_ai_pre_cmd(vm, op);
        if (D_8C08C0C4[op - 64]) {
            D_8C08C0C4[op - 64](vm);
        }
        battle_ai_post_cmd(vm, op);
    } else {
        if (D_8C08BBA4[op - 64]) {
            D_8C08BBA4[op - 64](vm);
        }
    }
    if (vm->flags & 1) {
        vm->pc = pc;
    } else if ((flags & 1) && !(vm->flags & 1)) {
        vm->pc = vm->cmd_pc;
    }
}
void script_decode_args(ScVm *vm)
{
    unsigned char *p;
    unsigned short w;
    ScOperand opnd;
    int k;
    unsigned int n;
    unsigned int i;
    int total;

    i = 0;
    total = 0;
    vm->nargs = n = vm->code[vm->pc + 1];
    p = &vm->code[vm->pc];
    p += 2;
    vm->pc += 2;
    for (k = 0, i = 0; i < n; i++, k--) {
        if (k == 0) {
            k = 4;
            w = *(short *)p;
            p += 2;
            total += 2;
        }
        script_operand_value(vm, p, w & 15, &opnd);
        total += opnd.len;
        p += opnd.len;
        w >>= 4;
        vm->args[i] = opnd.value;
    }
    vm->pc += total;
}
void script_operand_value(ScVm *vm, unsigned char *p, unsigned short type, ScOperand *opnd)
{
    int value;

    opnd->len = 0;
    switch (type) {
    case 11:
        value = 1;
        break;
    case 14:
        value = 0;
        break;
    case 12:
        value = *(short *)p;
        opnd->len = 2;
        break;
    case 13:
        value = *(unsigned short *)p;
        p += 2;
        value |= *(unsigned short *)p << 16;
        opnd->len = 4;
        break;
    default:
        value = vm->vars[type];
        break;
    }
    opnd->value = value;
}
void script_067f9a(ScVm *vm)
{
    int unused;
    int i;

    i = 0;
    for (i = 28; i < 34; i++) {
        tex_slot_free(i);
    }
    for (i = 0; i < 8; i++) {
        script_06cc10(&vm->f_38C[i]);
    }
}
void script_067ffc(ScVm *vm)
{
    int unused;
    int i;

    i = 0;
    for (i = 0; i < 8; i++) {
        script_06cbcc(vm->f_3AC[i]);
    }
}
void script_068040(void)
{
    int i;

    i = 0;
    script_067f9a(g_script_ctx[i]);
    script_067ffc(g_script_ctx[i]);
    script_067498();
}
void script_06806c(TexSize *out, Uint32 gidx)
{
    Uint32 i;
    NJS_TEXSURFACE surf;

    for (i = 0; i < D_8C16B600; i++) {
        if (D_8C16B5FC[i].globalIndex == gidx) {
            surf = D_8C16B5FC[i].texinfo.texsurface;
            out->type = surf.Type;
            out->w = surf.nWidth;
            out->h = surf.nHeight;
            return;
        }
    }
    out->type = out->w = out->h = 0;
}
