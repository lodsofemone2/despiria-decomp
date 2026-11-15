/* sound_06f8e8.c -- translation unit sound_06f8e8 (sound), 0x8C06F8E8-0x8C06FFF8, 18 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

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

void sound_06f8e8(void)
{
    sound_06ea08();
    sound_06eff4();
}
void sound_06f8fc(void)
{
    sound_06ea6c();
    sound_06f444();
}
void sound_06f920(int stereo)
{
    if (stereo == 0) {
        B_8C2EDF78 = 0;
        sdSndSetPanMode(0);
    } else {
        B_8C2EDF78 = 1;
        sdSndSetPanMode(1);
    }
}
void main(void)
{
    while (1) {
        game_init();
        while (1) {
            if (game_frame() < 0) {
                break;
            }
            njRenderStart();
            njFlipFrameBuffer();
            pdExecPeripheralServer();
            if (g_soft_reset != 0) {
                if (!(sys_070752() & 4)) {
                    g_soft_reset = 0;
                    movie_stop_all();
                    sdSndStopAll();
                    sound_06ec88();
                    sound_06f64c();
                    sys_0664d6();
                    njWaitVSync();
                    njWaitVSync();
                    njExitPrint();
                    njReleaseTextureAll();
                    pad_0652c0();
                    lib_8c0ce316();
                    if (sys_b_8C555CFC & 10) {
                        sys_070720();
                        lib_8c0d0594();
                    } else {
                        memset(&g_soft_reset, 0, 32);
                        sys_b_8C555CFC |= 2;
                        sys_07045c();
                        game_reset_init();
                    }
                }
            }
        }
        sys_070720();
        lib_8c0d0594();
    }
}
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
void sound_06fc50(void)
{
    B_8C555C70 = 0;
    B_8C555C74 = 0;
}
void error_display(void)
{
    if (B_8C555C70 != 0) {
        if ((menu_b_8C555CE8 & 31) >= 15) {
            njPrint(0x000F000E, D_8C07AAAC);
        }
        njPrint(0x000C000F, D_8C07AAB4, D_8C08C28C[B_8C555C70]);
        njPrint(0x000C0010, D_8C07AABC, B_8C555C74);
    }
}
void error_report(s32 code, char *msg)
{
    B_8C555C70 = code;
    B_8C555C74 = msg;
}
void sound_06fd04(void)
{
    B_8C555C78 = 0;
}
void sound_06fd1c(int id, int *width, int *lines)
{
    int i;
    char *s;
    int len;
    int n;
    int max;

    max = n = 0;
    for (i = 0; i < 3; i++) {
        if ((s = D_8C07AAC4[id].line[i]) != 0) {
            len = strlen(s);
            if (max < len) {
                max = len;
            }
            n++;
        }
    }
    max /= 2;
    *width = max;
    *lines = n;
}
void sound_06fd9c(void)
{
    int i;
    char *s;
    int unused;
    TextDesc desc;
    int col;
    ErrRect rect;
    int x;
    int y;
    int w;
    int h;
    int z;
    int style;

    if (B_8C555C78 != 0) {
        col = 0xD0101010;
        sound_06fd1c(B_8C555C78, &w, &h);
        w *= 24;
        h *= 24;
        x = 320 - w / 2;
        y = 240 - h / 2;
        z = -7;
        style = 1;
        desc.x = x;
        desc.y = y;
        desc.z = z;
        desc.a = 1;
        desc.b = -1;
        for (i = 0; i < 3; i++) {
            desc.y = i * 24 + y;
            if ((s = D_8C07AAC4[B_8C555C78].line[i]) != 0) {
                print_text_desc(s, &desc);
            }
        }
        rect.x0 = x - 12;
        rect.y0 = y - 12;
        rect.x1 = x + w + 12;
        rect.y1 = y + h + 12;
        draw_rect_4color(&rect, z - 2, col, col, col, col);
        draw_window_frame_inset(&rect, style, z - 1, -1);
        if (g_pad->pressed & 0x060E) {
            B_8C555C78 = 0;
        }
        pad_064f0c();
    }
}
void sound_06ff2a(s32 id)
{
    B_8C555C78 = id;
}
s32 sound_06ff50(void)
{
    return B_8C555C78;
}
/* sound_06ff60..sound_06ffe0 (+ the unlisted sound_06ffd0) MATCH compiled as their own file; match.py
 * shows NEAR 8 only because sound_06ffd0 is not in symbols.txt (its 16 bytes count to sound_06ff60). */
int sound_06ff60(void *heap, int size)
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
/* 0x8C06FFD0, 16 bytes: not in symbols.txt (hidden inside sound_06ff60's extent) */
void sound_06ffd0(void)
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
/* link: sound_06f920 */
