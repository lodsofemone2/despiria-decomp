/* saveload_create.c -- translation unit saveload_create (saveload), 0x8C05E880-0x8C060750, 29 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

#include "types.h"

/* from src/saveload/saveload_05f464.c */
typedef struct SlRect {
    int x0, y0, x1, y1;
} SlRect;

typedef struct SlState {
    char pad00[0x18];
    int cursor;              /* 0x18 */
} SlState;

extern SlState *B_8C2EF534;
extern unsigned int B_8C555CE8;   /* frame counter */

float dennou_05824e(void);
void saveload_05ef9a(int x, int y, int slot);
float nj_sin(int angle);
void draw_sprite_rect(SlRect *rect, float z, int color);

s32 saveload_create(s32 * p0, s32 p1) { return 0; } /* STUB 0x8C05E880 394 bytes */
void saveload_destroy(void * p0) { } /* STUB 0x8C05EA0A 78 bytes */
void saveload_update(void * p0) { } /* STUB 0x8C05EA58 20 bytes */
void saveload_05ea6c(void) { } /* STUB 0x8C05EA6C 76 bytes */
void saveload_05eab8(void) { } /* STUB 0x8C05EAB8 188 bytes */
void saveload_05eb74(void) { } /* STUB 0x8C05EB74 60 bytes */
void saveload_05ebb0(void) { } /* STUB 0x8C05EBB0 132 bytes */
void save_write(s32 p0) { } /* STUB 0x8C05EC34 170 bytes */
void saveload_05ecde(void) { } /* STUB 0x8C05ECDE 38 bytes */
void saveload_05ed04(void) { } /* STUB 0x8C05ED04 22 bytes */
void saveload_05ed1a(void) { } /* STUB 0x8C05ED1A 58 bytes */
void func_8c05ed54(void) { } /* STUB 0x8C05ED54 74 bytes */
void saveload_05ed9e(void) { } /* STUB 0x8C05ED9E 126 bytes */
void saveload_05ee1c(void) { } /* STUB 0x8C05EE1C 382 bytes */
void saveload_05ef9a(int x, int y, int slot) { } /* STUB 0x8C05EF9A 1226 bytes */
void saveload_05f464(int px, int py)
{
    SlRect rect;
    int i;
    int x;
    int y;
    int w;
    int h;
    float fade;
    int color;

    fade = dennou_05824e();
    for (i = 0; i < 4; i++) {
        saveload_05ef9a(px + i % 2 * 272, i / 2 * 152 + py, i);
    }
    if (fade != 1.0f) {
        return;
    }
    w = 240;
    h = 120;
    x = B_8C2EF534->cursor % 2 * 272 + px;
    y = B_8C2EF534->cursor / 2 * 152 + py;
    rect.x0 = x;
    rect.y0 = y;
    rect.x1 = x + w;
    rect.y1 = y + h;
    color = ((int)(nj_sin((int)(B_8C555CE8 * 6 * 65536.0f / 360.0f)) * 64.0f) + 191) << 24 | 0x00FF5050;
    draw_sprite_rect(&rect, -30.0f, color);
}
void saveload_draw_header(s32 p0, s32 p1, s32 p2) { } /* STUB 0x8C05F5E0 444 bytes */
s32 save_load_file(void) { return 0; } /* STUB 0x8C05F79C 480 bytes */
void saveload_05f97c(void) { } /* STUB 0x8C05F97C 528 bytes */
void saveload_05fb8c(void) { } /* STUB 0x8C05FB8C 152 bytes */
void saveload_05fc24(void) { } /* STUB 0x8C05FC24 432 bytes */
void saveload_05fdd4(void) { } /* STUB 0x8C05FDD4 132 bytes */
void save_overwrite_prompt(void * p0) { } /* STUB 0x8C05FE58 500 bytes */
void saveload_06004c(void) { } /* STUB 0x8C06004C 484 bytes */
void saveload_060230(void) { } /* STUB 0x8C060230 114 bytes */
void saveload_0602a2(void) { } /* STUB 0x8C0602A2 198 bytes */
void saveload_060368(void) { } /* STUB 0x8C060368 340 bytes */
void save_check_file(void * p0) { } /* STUB 0x8C0604BC 488 bytes */
void saveload_0606a4(void) { } /* STUB 0x8C0606A4 172 bytes */
