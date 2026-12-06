/* movie_072db8.c -- translation unit movie_072db8 (movie), 0x8C072DB8-0x8C072FF8, 6 functions.
 * Split from sys_071bdc.c in map pass 5 (config/tu_overrides.csv: the file head gives movie_cam_pad_update its
 * r3 entry register / movie_cam_apply its own end pool). Workflow: docs/WORKFLOW.md. */
/* link: all */

#include "types.h"

int reloc_offsets(unsigned int *list)
{
    int n;
    int base;

    n = 0;
    base = (int)list;
    for (;; n++, list++) {
        if (*list > 0xFFFFFF) {
            if (*list != 0xFFFFFFFF) {
                break;
            }
        } else {
            *list += base;
        }
    }
    return n;
}
int next_set_bit_cyclic(unsigned int mask, int bit, int step)
{
    unsigned int i;

    if ((~(1 << bit) & mask) == 0) {
        return bit;
    }
    for (i = 1; i < 32; i++) {
        bit += step;
        if (bit > 31) {
            bit = 0;
        } else if (bit < 0) {
            bit = 31;
        }
        if ((1 << bit) & mask) {
            break;
        }
    }
    return bit;
}
/* out is a byte-colour struct (script_get_string's Rgba8): with named fields SHC re-reads the
 * low byte of col from the stack after each shift, as the original does; `unsigned char *out`
 * with out[3]..out[0] reuses the shifted register (was NEAR 6). */
typedef struct Rgba8 {
    unsigned char r, g, b, a;
} Rgba8;

void rgba_to_bytes(unsigned int col, Rgba8 *out)
{
    out->a = col;
    col >>= 8;
    out->b = col;
    col >>= 8;
    out->g = col;
    col >>= 8;
    out->r = col;
}
/* argb_to_floats + argb_pack_argb: argb_pack_argb (0x8C072F44, 92 bytes incl. pool) is a hidden
 * function (found by tools/split.py). */
void argb_to_floats(unsigned int col, float *r, float *g, float *b, float *a)
{
    *a = (float)(col >> 24 & 0xFF) / 255.0f;
    *r = (float)(col >> 16 & 0xFF) / 255.0f;
    *g = (float)(col >> 8 & 0xFF) / 255.0f;
    *b = (float)(col & 0xFF) / 255.0f;
}
void argb_pack_argb(unsigned char a, unsigned char r, unsigned char g, unsigned char b, unsigned int *out)
{
    *out = (a << 24 & 0xFF000000) | (r << 16 & 0xFF0000) | (g << 8 & 0xFF00) | (b & 0xFF);
}
void rgba_pack_argb(unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned int *out)
{
    *out = (a << 24 & 0xFF000000) | (r << 16 & 0xFF0000) | (g << 8 & 0xFF00) | (b & 0xFF);
}
