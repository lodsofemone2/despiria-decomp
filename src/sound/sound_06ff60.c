/* sound_06ff60.c -- translation unit sound_06ff60 (sound), 0x8C06FF60-0x8C06FFF8, 3 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */
/* link: all */

#include "types.h"
#include "globals.h"
#include <machine.h>

void se_open_ports(void);
void bgm_create_all(void);
void se_update(void);
void bgm_update(void);
void sdSndSetPanMode(int mode);
int game_init(void);
int game_frame(void);
void njRenderStart(void);
void njFlipFrameBuffer(void);
void pdExecPeripheralServer(void);
int sys_get_reset_flags(void);
void movie_stop_all(void);
void sdSndStopAll(void);
void se_close_ports(void);
void bgm_destroy_all(void);
void vmu_exit(void);
void njWaitVSync(void);
void njExitPrint(void);
void njReleaseTextureAll(void);
void file_load_stop_all(void);
void lib_8c0ce316(void);
void sys_shutdown(void);
void lib_8c0d0594(void);
void sys_init_3d(void);
void game_reset_init(void);
void *memset(void *p, int c, unsigned int n);
int gdFsInit(int files, unsigned char *work, int buffers, unsigned char *curdir);
void sys_init_gdfs_err_cb(void);
void syHwInit(void);
void syHwInit2(void);
void syHwFinish(void);
void lib_8c0ce2bc(void *heap, unsigned int size);
void njSetTextureMemorySize(unsigned int size);
void njInitSystem(int mode, int frame, int count);
void njExitSystem(void);
void pdInitPeripheral(int logic, unsigned char *recvbuf, unsigned char *sendbuf);
void pdExitPeripheral(void);
void syRtcInit(void);
void syRtcFinish(void);
void gdFsFinish(void);
void sbExitSystem(void);
void sb_init_heap(void);
void sb_init_gdfs(void);

extern unsigned char *_BSG32_BGN;
extern unsigned char B_8C552EE4[];   /* gdfswork */
extern unsigned char B_8C554278[];   /* gdfscurdir */
extern unsigned char B_8C53AEA4[];   /* gMapleRecvBuf */
extern unsigned char B_8C546EC4[];   /* gMapleSendBuf */
extern s32 B_8C555C70;
extern char *B_8C555C74;
extern s32 B_8C555C78;
extern u32 menu_b_8C555CE8;
extern char D_8C07AAAC[];           /* "ERROR!!" */
extern char D_8C07AAB4[];           /* "-%s-" */
extern char D_8C07AABC[];           /* "--%s--" */
typedef struct ErrMsg {
    char *line[3];
} ErrMsg;
extern ErrMsg D_8C07AAC4[];         /* message lines per id */
extern char *D_8C08C28C[];          /* error names */

typedef struct ErrRect {
    int x0, y0, x1, y1;
} ErrRect;

typedef struct TextDesc {
    float x, y, z;
    int a;
    int b;
} TextDesc;

typedef struct MemBlock {
    struct MemBlock *next;
    struct MemBlock *prev;
    int id;
    int size;
} MemBlock;
extern MemBlock *mem_d_8C08C29C;

void njPrint(unsigned int loc, const char *fmt, ...);
unsigned int strlen(const char *s);
void print_text_desc(char *s, TextDesc *desc);
void draw_rect_4color(ErrRect *rect, float z, int c0, int c1, int c2, int c3);
void draw_window_frame_inset(ErrRect *rect, int style, float z, int col);
void pad_suspend(void);
void sys_msg_size(int id, int *width, int *lines);

extern s32 B_8C2EDF78;
extern s32 sys_b_8C555CFC;

/* mem_init..sound_06ffe0 (with the hidden mem_reset_list) MATCH as their own file. The same list
 * head (D_8C08C29C) is mem_alloc's: these may be the start of mem.c (open: mem_alloc does not
 * match after them either, docs/compiler.md open problem 1). */
int mem_init(void *heap, int size)
{
    if (heap == 0) {
        return 0;
    }
    if (size < 0) {
        return 0;
    }
    mem_d_8C08C29C->prev = mem_d_8C08C29C->next = (MemBlock *)(((int)heap + 15) & ~15);
    mem_d_8C08C29C->id = -999;
    mem_d_8C08C29C->prev->next = mem_d_8C08C29C;
    mem_d_8C08C29C->prev->prev = mem_d_8C08C29C;
    mem_d_8C08C29C->prev->id = 0;
    mem_d_8C08C29C->prev->size = size;
    return 1;
}
/* 0x8C06FFD0, 16 bytes: hidden function */
void mem_reset_list(void)
{
    mem_d_8C08C29C->prev = mem_d_8C08C29C->next = mem_d_8C08C29C;
}
void sound_06ffe0(void)
{
    int a;
    int b;
    int c;
    int d;

    d = c = 0;
    a = 0;
}
