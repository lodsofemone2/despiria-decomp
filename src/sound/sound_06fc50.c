/* sound_06fc50.c -- translation unit sound_06fc50 (sound), 0x8C06FC50-0x8C06FF60, 8 functions.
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

void error_clear(void)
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
void sys_msg_clear(void)
{
    B_8C555C78 = 0;
}
void sys_msg_size(int id, int *width, int *lines)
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
void sys_msg_draw(void)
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
        sys_msg_size(B_8C555C78, &w, &h);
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
        if (g_pad_work.cur->pressed & 0x060E) {
            B_8C555C78 = 0;
        }
        pad_suspend();
    }
}
void sys_msg_show(s32 id)
{
    B_8C555C78 = id;
}
s32 sys_msg_get_id(void)
{
    return B_8C555C78;
}
