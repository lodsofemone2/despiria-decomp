/* sys_init.c -- translation unit sys_init (sys), 0x8C0702F0-0x8C0709BC, 16 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

#include "types.h"
#include "globals.h"
#include <ninja.h>

extern void shinobi_init(void);
extern void sound_06fb7c(int a, int b, int c);
extern void mem_0702a8(void);
extern void gfx_init(void);
extern void sound_init(void);
extern void sys_071bdc(void);
extern void file_065dac(void *tbl);
extern void pad_065208(void);
extern void pad_064c24(void);
extern void sys_066008(void);
extern void sound_06fb26(void);
extern void pad_065260(void);
extern void lib_8c0d7348(Uint32 color);
extern void gfx_clear_flag(void);

extern u32 sys_b_8C555CFC;
extern int D_8C07AEE4[];
extern NJS_MATRIX B_8C656180[];
extern NJS_VERTEX_BUF B_8C657180[];
extern Float B_8C655E58[];
extern NJS_VIEW B_8C655FF0;
extern NJS_LIGHT B_8C555D00;
extern NJS_CAMERA movie_b_8C555CA0;
extern int B_8C555CF4;
extern int B_8C555CF8;

void sys_070870(void);
void sys_07045c(void);
void sys_0707b4(int a, int b);

void sys_init(void)
{
    shinobi_init();
    g_soft_reset = 0;
    sys_b_8C555CFC |= 2;
    njSetBorderColor(0);
    sound_06fb7c(52, 0, 1);
    njSetVSyncFunction(mem_0702a8);
    gfx_init();
    sys_0707b4(440, 400);
    sound_init();
    sys_071bdc();
    file_065dac(D_8C07AEE4);
    pad_065208();
    pad_064c24();
    sys_066008();
    sys_070870();
    sys_07045c();
}
int func_8c0703a4(int a, int b, int c, int d, int e)
{
    int n;
    int one;

    n = 0;
    one = 500;
    if (a < 0) {
        n += one;
    } else {
        n += a * 4;
    }
    if (b < 0) {
        n += one;
    } else {
        n += b * 4;
    }
    if (c < 0) {
        n += one;
    } else {
        n += c * 4;
    }
    if (d < 0) {
        n += one;
    } else {
        n += d * 4;
    }
    if (e < 0) {
        n += one;
    } else {
        n += e * 4;
    }
    n += 352;
    return n;
}
void sys_07045c(void)
{
    sound_06fb26();
    njInitMatrix(B_8C656180, 64, 1);
    njInit3D(B_8C657180, 10000);
    njInitShape(B_8C655E58);
    njInitView(&B_8C655FF0);
    njCreateLight(&B_8C555D00, 1);
    njSetLightColor(&B_8C555D00, 1.0f, 1.0f, 1.0f);
    njInitCamera(&movie_b_8C555CA0);
    njTranslateCameraPosition(&movie_b_8C555CA0, 0.0f, 0.0f, 100.0f);
    njSetView(&B_8C655FF0);
    pad_065260();
    B_8C555CF4 = -1;
    B_8C555CF8 = 0;
    njControl3D(4);
    njSetConstantAttr(0xFFFFFFFF, 0x00602000);
}
void sys_07054c(void)
{
    lib_8c0d7348(g_flash_color);
    njExecuteFade(g_flash_alpha);
    gfx_clear_flag();
}
void sys_070584(int a, int b)
{
    B_8C555CF4 = b;
    B_8C555CF8 = a;
}
void game_reset_init(void) { } /* STUB 0x8C0705A4 176 bytes */
void game_init(void) { } /* STUB 0x8C070654 22 bytes */
s32 game_frame(void) { return 0; } /* STUB 0x8C07066A 182 bytes */
void sys_070720(void) { } /* STUB 0x8C070720 50 bytes */
void sys_070752(void) { } /* STUB 0x8C070752 42 bytes */
void sys_07077c(void) { } /* STUB 0x8C07077C 24 bytes */
void func_8c070794(void) { } /* STUB 0x8C070794 16 bytes */
void sys_0707a4(void) { } /* STUB 0x8C0707A4 16 bytes */
void sys_0707b4(int a, int b) { } /* STUB 0x8C0707B4 188 bytes */
void sys_070870(void) { } /* STUB 0x8C070870 16 bytes */
void sys_070880(void) { } /* STUB 0x8C070880 316 bytes */
