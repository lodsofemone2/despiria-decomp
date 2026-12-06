/* sys_init.c -- translation unit sys_init (sys), 0x8C0702F0-0x8C0709BC, 16 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */
/* link: all */

#include "types.h"
#include "globals.h"
#include <ninja.h>

extern void shinobi_init(void);
extern void sbInitSystem(int a, int b, int c);
extern void sys_vsync_callback(void);
extern void gfx_init(void);
extern void sound_init(void);
extern void movie_init_sofdec(void);
extern void file_change_dir(void *tbl);
extern void file_load_partitions(void);
extern void pad_init(void);
extern void sys_init_data_tables(void);
extern void sb_init_heap(void);
extern void file_load_init(void);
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

extern void sys_msg_clear(void);
extern void error_clear(void);
extern void dialog_box_close(void);
extern void mem_init(void *buf, int size);
extern void gfx_reset(void);
extern void movie_cam_init(void);
extern int task_init(void);
extern void master_create(void);
extern void vmu_init(void);
extern void sound_ports_init(void);
extern void movie_init_players(void);
extern void pad_read(void);
extern void sys_msg_draw(void);
extern int task_run_all(int a);
extern void file_load_service(void);
extern void movie_service(void);
extern void overlay_draw(void);
extern void debug_show_memory(void);
extern void sound_update(void);
extern void error_display(void);
extern void sound_06ffe0(void);
extern void vmu_update_lcd(void);
extern void mwPlyFinishSofdec(void);
extern void sdSysFinish(void);
extern void vmu_exit(void);
extern void sbExitSystem(void);

extern u8 B_8C555E58[];
extern u32 D_8C08C2A0;
extern u32 D_8C08C2A4;
extern Uint16 D_8C07C098[];
extern NJS_TEXINFO B_8C6F3580;
extern NJS_TEXNAME B_8C6F35AC[];
extern NJS_TEXLIST B_8C6F35B8[];

void sys_free_boot_banner(void);
void draw_texture_rect(int x, int y, int w, int h, Uint16 *tex);
void sys_init_3d(void);
void sys_draw_boot_banner(int a, int b);

void sys_init(void)
{
    shinobi_init();
    g_soft_reset = 0;
    sys_b_8C555CFC |= 2;
    njSetBorderColor(0);
    sbInitSystem(52, 0, 1);
    njSetVSyncFunction(sys_vsync_callback);
    gfx_init();
    sys_draw_boot_banner(440, 400);
    sound_init();
    movie_init_sofdec();
    file_change_dir(D_8C07AEE4);
    file_load_partitions();
    pad_init();
    sys_init_data_tables();
    sys_free_boot_banner();
    sys_init_3d();
}
int sys_calc_vtx_buf_size(int a, int b, int c, int d, int e)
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
void sys_init_3d(void)
{
    sb_init_heap();
    njInitMatrix(B_8C656180, 64, 1);
    njInit3D(B_8C657180, 10000);
    njInitShape(B_8C655E58);
    njInitView(&B_8C655FF0);
    njCreateLight(&B_8C555D00, 1);
    njSetLightColor(&B_8C555D00, 1.0f, 1.0f, 1.0f);
    njInitCamera(&movie_b_8C555CA0);
    njTranslateCameraPosition(&movie_b_8C555CA0, 0.0f, 0.0f, 100.0f);
    njSetView(&B_8C655FF0);
    file_load_init();
    B_8C555CF4 = -1;
    B_8C555CF8 = 0;
    njControl3D(4);
    njSetConstantAttr(0xFFFFFFFF, 0x00602000);
}
void sys_eor_callback(void)
{
    lib_8c0d7348(g_flash_color);
    njExecuteFade(g_flash_alpha);
    gfx_clear_flag();
}
void sys_set_color_clamp(int a, int b)
{
    B_8C555CF4 = b;
    B_8C555CF8 = a;
}
void game_reset_init(void)
{
    sys_msg_clear();
    error_clear();
    dialog_box_close();
    mem_init(B_8C555E58, 0x100000);
    gfx_reset();
    movie_cam_init();
    njInitPrint(0, 0, 0);
    task_init();
    master_create();
    vmu_init();
    sound_ports_init();
    njPrintSize(16);
    movie_init_players();
    njSetEORCallBackFunction(sys_eor_callback);
}
void game_init(void)
{
    sys_init();
    game_reset_init();
    return;
}
s32 game_frame(void)
{
    pad_read();
    if ((g_pad_work.cur->held & 0x606) == 0x606) {
        if (g_pad_work.cur->pressed & 8) {
            g_soft_reset = 1;
        }
    }
    sys_msg_draw();
    task_run_all(0);
    file_load_service();
    movie_service();
    overlay_draw();
    debug_show_memory();
    sound_update();
    error_display();
    sound_06ffe0();
    vmu_update_lcd();
    D_8C08C2A0 ^= 1;
    return 1;
}
void sys_shutdown(void)
{
    mwPlyFinishSofdec();
    njExitPrint();
    sdSysFinish();
    njExitTexture();
    vmu_exit();
    sbExitSystem();
    return;
}
u32 sys_get_reset_flags(void)
{
    return sys_b_8C555CFC;
}
void sys_or_boot_flags(u32 flags)
{
    D_8C08C2A4 |= flags;
}
void sys_set_boot_flags(u32 v)
{
    D_8C08C2A4 = v;
}
u32 sys_get_boot_flags(void)
{
    return D_8C08C2A4;
}
void sys_draw_boot_banner(int x, int y)
{
    Uint16 *tex;
    int unused;

    tex = D_8C07C098;
    njSetTextureInfo(&B_8C6F3580, tex, 0x901, 128, 32);
    njSetTextureName(B_8C6F35AC, &B_8C6F3580, (Uint32)tex, 0x40800000);
    B_8C6F35B8->textures = B_8C6F35AC;
    B_8C6F35B8->nbTexture = 1;
    njLoadTexture(B_8C6F35B8);
    draw_texture_rect(x, y, 128, 32, tex);
    njWaitVSync();
    draw_texture_rect(x, y, 128, 32, tex);
    njWaitVSync();
    draw_texture_rect(x, y, 128, 32, tex);
    njWaitVSync();
}
void sys_free_boot_banner(void)
{
    njReleaseTexture(B_8C6F35B8);
}
void draw_texture_rect(int x, int y, int w, int h, Uint16 *tex)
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
