/* sound_06fa9c.c -- translation unit sound_06fa9c (sound), 0x8C06FA9C-0x8C06FC50, 4 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */
/* link: all */

#include "types.h"
#include "globals.h"
#include <machine.h>

void sound_06ea08(void);
void sound_06eff4(void);
void sound_06ea6c(void);
void sound_06f444(void);
void sdSndSetPanMode(int mode);
int game_init(void);
int game_frame(void);
void njRenderStart(void);
void njFlipFrameBuffer(void);
void pdExecPeripheralServer(void);
int sys_070752(void);
void movie_stop_all(void);
void sdSndStopAll(void);
void sound_06ec88(void);
void sound_06f64c(void);
void sys_0664d6(void);
void njWaitVSync(void);
void njExitPrint(void);
void njReleaseTextureAll(void);
void pad_0652c0(void);
void lib_8c0ce316(void);
void sys_070720(void);
void lib_8c0d0594(void);
void sys_07045c(void);
void game_reset_init(void);
void *memset(void *p, int c, unsigned int n);
int gdFsInit(int files, unsigned char *work, int buffers, unsigned char *curdir);
void sys_06647a(void);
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
void sound_06fc00(void);
void sound_06fb26(void);
void sound_06fa9c(void);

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
void pad_064f0c(void);
void sound_06fd1c(int id, int *width, int *lines);

extern s32 B_8C2EDF78;
extern s32 sys_b_8C555CFC;

void sound_06fa9c(void)
{
    unsigned char *wk;
    unsigned char *dir;
    int err;
    int i;

    wk = (unsigned char *)(((unsigned int)B_8C552EE4 & 0xffffffe0) + 0x20);
    dir = (unsigned char *)(((unsigned int)B_8C554278 & 0xffffffe0) + 0x20);
    for (i = 8; i > 0; i--) {
        err = gdFsInit(8, wk, 150, dir);
        if (err == -23 || err == -33) {
            sound_06fc00();
            lib_8c0d0594();
        } else if (err == 0) {
            break;
        }
    }
    if (i == 0) {
        sound_06fc00();
        lib_8c0d0594();
    }
    sys_06647a();
}
void sound_06fb26(void)
{
    lib_8c0ce2bc((void *)((((unsigned int)_BSG32_BGN | 0x80000000) & 0xffffffe0) + 0x20),
                 (((unsigned int)_BSG32_BGN & 0xe0000000) | 0x0d000000)
                     - ((((unsigned int)_BSG32_BGN | 0x80000000) & 0xffffffe0) + 0x20));
}
void sound_06fb7c(int mode, int frame, int count)
{
    set_imask(15);
    syHwInit();
    sound_06fb26();
    njSetTextureMemorySize(0x15C000);
    njInitSystem(mode, frame, count);
    syHwInit2();
    pdInitPeripheral(0, B_8C53AEA4, B_8C546EC4);
    syRtcInit();
    set_imask(0);
    sound_06fa9c();
}
void sound_06fc00(void)
{
    gdFsFinish();
    syRtcFinish();
    pdExitPeripheral();
    njExitSystem();
    lib_8c0ce316();
    syHwFinish();
    set_imask(15);
}
