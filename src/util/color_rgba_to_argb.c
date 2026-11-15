/* color_rgba_to_argb.c -- translation unit color_rgba_to_argb (util), 0x8C072FF8-0x8C073E6C, 25 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

#include "types.h"

/* from src/util/color.c */
typedef struct Color {
    unsigned char c[4];
} Color;

unsigned int color_rgba_to_argb(unsigned int rgba)
{
    return ((rgba >> 8) & 0x00FFFFFF) | ((rgba << 24) & 0xFF000000);
}
void util_073024(Color *dst, float t, Color target)
{
    dst->c[3] = ((float)target.c[3] - (float)dst->c[3]) * t + dst->c[3];
    dst->c[2] = ((float)target.c[2] - (float)dst->c[2]) * t + dst->c[2];
    dst->c[1] = ((float)target.c[1] - (float)dst->c[1]) * t + dst->c[1];
    dst->c[0] = ((float)target.c[0] - (float)dst->c[0]) * t + dst->c[0];
}
void util_0730f0(void) { } /* STUB 0x8C0730F0 256 bytes */
void util_0731f0(void) { } /* STUB 0x8C0731F0 60 bytes */
void util_07322c(void) { } /* STUB 0x8C07322C 224 bytes */
void util_07330c(void) { } /* STUB 0x8C07330C 212 bytes */
void util_0733e0(void) { } /* STUB 0x8C0733E0 82 bytes */
void util_073432(void) { } /* STUB 0x8C073432 74 bytes */
void util_07347c(void) { } /* STUB 0x8C07347C 64 bytes */
void util_0734bc(void) { } /* STUB 0x8C0734BC 72 bytes */
void util_073504(void) { } /* STUB 0x8C073504 74 bytes */
void util_07354e(void) { } /* STUB 0x8C07354E 94 bytes */
void format_playtime(s32 p0, s32 p1) { } /* STUB 0x8C0735AC 160 bytes */
void func_8c07364c(void) { } /* STUB 0x8C07364C 112 bytes */
void util_0736bc(void) { } /* STUB 0x8C0736BC 136 bytes */
s32 random_range(s32 p0, s32 p1) { return 0; } /* STUB 0x8C073744 60 bytes */
void util_073780(void) { } /* STUB 0x8C073780 64 bytes */
void util_0737c0(void) { } /* STUB 0x8C0737C0 584 bytes */
void func_8c073a08(void) { } /* STUB 0x8C073A08 34 bytes */
void util_073a2a(void) { } /* STUB 0x8C073A2A 18 bytes */
void util_073a3c(void) { } /* STUB 0x8C073A3C 56 bytes */
void util_073a74(void) { } /* STUB 0x8C073A74 200 bytes */
void func_8c073b3c(void) { } /* STUB 0x8C073B3C 56 bytes */
void util_073b74(void) { } /* STUB 0x8C073B74 580 bytes */
void func_8c073db8(void) { } /* STUB 0x8C073DB8 180 bytes */
/* link: util_073024 */
