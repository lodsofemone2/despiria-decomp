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

extern void sound_06fd04(void);
extern void sound_06fc50(void);
extern void sys_070a74(void);
extern void sound_06ff60(void *buf, int size);
extern void gfx_reset(void);
extern void movie_072ab4(void);
extern int sys_070ea8(void);
extern void master_create(void);
extern void sys_0664b4(void);
extern void sound_06f8e8(void);
extern void sys_071c16(void);
extern void pad_read(void);
extern void sound_06fd9c(void);
extern int task_run_all(int a);
extern void file_load_service(void);
extern void movie_service(void);
extern void overlay_draw(void);
extern void debug_show_memory(void);
extern void sound_06f8fc(void);
extern void error_display(void);
extern void sound_06ffe0(void);
extern void sys_066974(void);
extern void mwPlyFinishSofdec(void);
extern void sdSysFinish(void);
extern void sys_0664d6(void);
extern void sound_06fc00(void);

extern u8 B_8C555E58[];
extern u32 D_8C08C2A0;
extern u32 D_8C08C2A4;
extern Uint16 D_8C07C098[];
extern NJS_TEXINFO B_8C6F3580;
extern NJS_TEXNAME B_8C6F35AC[];
extern NJS_TEXLIST B_8C6F35B8[];

void sys_070870(void);
void sys_070880(int x, int y, int w, int h, Uint16 *tex);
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
void game_reset_init(void)
{
    sound_06fd04();
    sound_06fc50();
    sys_070a74();
    sound_06ff60(B_8C555E58, 0x100000);
    gfx_reset();
    movie_072ab4();
    njInitPrint(0, 0, 0);
    sys_070ea8();
    master_create();
    sys_0664b4();
    sound_06f8e8();
    njPrintSize(16);
    sys_071c16();
    njSetEORCallBackFunction(sys_07054c);
}
void game_init(void)
{
    sys_init();
    game_reset_init();
    return;
}
/* NEAR 29: the inner condition reloads &g_pad from the pool in the original (ours reuses
 * r3); the rest is the 2-byte knock-on (pool offsets). Tried && (33), != 0, 8 & x,
 * g_pad[0]., (*g_pad)., a PadState *[] alias. */
s32 game_frame(void)
{
    pad_read();
    if ((g_pad->held & 0x606) == 0x606) {
        if (g_pad->pressed & 8) {
            g_soft_reset = 1;
        }
    }
    sound_06fd9c();
    task_run_all(0);
    file_load_service();
    movie_service();
    overlay_draw();
    debug_show_memory();
    sound_06f8fc();
    error_display();
    sound_06ffe0();
    sys_066974();
    D_8C08C2A0 ^= 1;
    return 1;
}
void sys_070720(void)
{
    mwPlyFinishSofdec();
    njExitPrint();
    sdSysFinish();
    njExitTexture();
    sys_0664d6();
    sound_06fc00();
    return;
}
u32 sys_070752(void)
{
    return sys_b_8C555CFC;
}
void sys_07077c(u32 flags)
{
    D_8C08C2A4 |= flags;
}
void func_8c070794(u32 v)
{
    D_8C08C2A4 = v;
}
u32 sys_0707a4(void)
{
    return D_8C08C2A4;
}
void sys_0707b4(int x, int y)
{
    Uint16 *tex;
    int unused;

    tex = D_8C07C098;
    njSetTextureInfo(&B_8C6F3580, tex, 0x901, 128, 32);
    njSetTextureName(B_8C6F35AC, &B_8C6F3580, (Uint32)tex, 0x40800000);
    B_8C6F35B8->textures = B_8C6F35AC;
    B_8C6F35B8->nbTexture = 1;
    njLoadTexture(B_8C6F35B8);
    sys_070880(x, y, 128, 32, tex);
    njWaitVSync();
    sys_070880(x, y, 128, 32, tex);
    njWaitVSync();
    sys_070880(x, y, 128, 32, tex);
    njWaitVSync();
}
void sys_070870(void)
{
    njReleaseTexture(B_8C6F35B8);
}
void sys_070880(int x, int y, int w, int h, Uint16 *tex)
{
    int i;
    NJS_TEXTURE_VTX vtx[4];

    for (i = 0; i < 4; i++) {
        vtx[i].col = 0xFFFFFFFF;
        vtx[i].z = 4.0f;
    }
    vtx[0].x = x;
    vtx[0].y = y;
    vtx[2].x = x + w;
    vtx[2].y = y;
    vtx[3].x = x + w;
    vtx[3].y = y + h;
    vtx[1].x = x;
    vtx[1].y = y + h;
    vtx[0].u = 0.0f;
    vtx[0].v = 0.0f;
    vtx[1].u = 0.0f;
    vtx[1].v = 1.0f;
    vtx[2].u = 1.0f;
    vtx[2].v = 0.0f;
    vtx[3].u = 1.0f;
    vtx[3].v = 1.0f;
    njDrawTexture(vtx, 4, (Uint32)tex, 1);
}
