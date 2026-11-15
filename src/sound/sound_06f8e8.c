/* sound_06f8e8.c -- translation unit sound_06f8e8 (sound), 0x8C06F8E8-0x8C06FFF8, 18 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

#include "types.h"
#include "globals.h"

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
void sound_06fa9c(void) { } /* STUB 0x8C06FA9C 138 bytes */
void sound_06fb26(void) { } /* STUB 0x8C06FB26 86 bytes */
void sound_06fb7c(void) { } /* STUB 0x8C06FB7C 132 bytes */
void sound_06fc00(void) { } /* STUB 0x8C06FC00 80 bytes */
void sound_06fc50(void) { } /* STUB 0x8C06FC50 24 bytes */
void error_display(void) { } /* STUB 0x8C06FC68 132 bytes */
void error_report(s32 p0, s32 p1) { } /* STUB 0x8C06FCEC 24 bytes */
void sound_06fd04(void) { } /* STUB 0x8C06FD04 24 bytes */
void sound_06fd1c(void) { } /* STUB 0x8C06FD1C 128 bytes */
void sound_06fd9c(void) { } /* STUB 0x8C06FD9C 398 bytes */
void sound_06ff2a(void) { } /* STUB 0x8C06FF2A 38 bytes */
void sound_06ff50(void) { } /* STUB 0x8C06FF50 16 bytes */
void sound_06ff60(void) { } /* STUB 0x8C06FF60 128 bytes */
void sound_06ffe0(void) { } /* STUB 0x8C06FFE0 24 bytes */
/* link: sound_06f920 */
