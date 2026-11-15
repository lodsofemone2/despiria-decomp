/* LEAD, not linked: pos_parse best hand form (round 2, script worker). Whole TU file; `s` pointer
 * dropped, every s->x is B_8C6F4858.x. NEAR 71 before map fix B, NEAR 67 with util_073ff6 (appended
 * below). Test: python3 tools/match.py util_073e6c --src docs/leads/pos_parse_near71.c */
/* util_073e6c.c -- translation unit util_073e6c (util), 0x8C073E6C-0x8C074004, 3 functions:
 * a resumable LZSS decoder (Okumura's LZSS: 4 KB ring buffer, start position N - F = 0xFEE,
 * 12-bit offset + 4-bit length + THRESHOLD 2). This file was built with optimisation on
 * (no parameter spills, filled delay slots, r8-r14 locals), unlike the rest of the game. */
/* shc: -optimize=1 */
/* link: islands */

#include "types.h"

#define N 4096
#define F 18
#define THRESHOLD 2

typedef struct Lzss {
    u8 *src;                    /* 0x00 */
    u8 *dst;                    /* 0x04 */
    u8 *dst0;                   /* 0x08 */
    int size;                   /* 0x0C */
    int left;                   /* 0x10 */
    int limit;                  /* 0x14: bytes per call */
    unsigned short flags;       /* 0x18 */
    int r;                      /* 0x1C */
} Lzss;

extern u8 B_8C6F3840[N];        /* ring buffer */
extern Lzss B_8C6F4858;
extern int B_8C6F4854;
extern int B_8C6F4864;
void util_073a2a(void);
int util_073a3c(void);

/* `register int size` puts size in r5 (the original's; plain int gives r1/r5 swapped). */
void util_073e6c(int *src, int unused, u8 *dst, int limit)
{
    int i;
    register int size;

    for (i = 0; i < N; i++) {
        B_8C6F3840[i] = 0;
    }
    size = *src++;
    B_8C6F4858.src = (u8 *)src;
    B_8C6F4858.dst = dst;
    B_8C6F4858.dst0 = dst;
    B_8C6F4858.size = size;
    B_8C6F4858.left = size;
    B_8C6F4858.limit = limit;
    B_8C6F4858.flags = 0;
    B_8C6F4858.r = N - F;
}


int util_073e9e(void)
{
    return B_8C6F4864;
}

/* NEAR 94 (was 120): `mask` (N - 1, set before the util_073a2a call so it lives in r14 as in the
 * ROM) and `bit` (256, set after the header loads: the ROM's stack slot @(12,r15)) are locals; the
 * pools of util_073e6c/util_073e9e then match. Left: s is a scratch register here (ROM r13) and
 * left a callee-saved one (ROM r5); s assigned before the call gets r14 instead; declaration
 * order, `register` (worse), s->limit via the global do not give the ROM's priority order. */
int pos_parse(void)
{
    int k, c, j, r, left;
    u8 *ring;
    char *src;
    int n;
    u8 *dst;
    int i;
    unsigned short flags;
    int mask;
    int bit;

    mask = N - 1;
    util_073a2a();
    n = 0;
    flags = B_8C6F4858.flags;
    ring = B_8C6F3840;
    r = B_8C6F4858.r;
    left = B_8C6F4858.left;
    src = (char *)B_8C6F4858.src;
    dst = B_8C6F4858.dst;
    bit = 256;
    for (;;) {
        if (((flags >>= 1) & bit) == 0) {
            flags = *src++ | 0xFF00;
        }
        if (flags & 1) {
            c = *src++;
            *dst++ = c;
            if (--left < 0) {
                goto end;
            }
            n++;
            ring[r++] = c;
            r &= mask;
            if (n > B_8C6F4858.limit) {
                break;
            }
        } else {
            i = (u8)*src++;
            j = (u8)*src++;
            i |= (j & 0xF0) << 4;
            j = (j & 0x0F) + THRESHOLD;
            if (i + j >= mask || j + r >= mask) {
                for (k = 0; k <= j; k++) {
                    c = ring[i++ & (mask)];
                    *dst++ = c;
                    if (--left < 0) {
                        goto end;
                    }
                    ring[r++] = c;
                    r &= mask;
                    n++;
                }
            } else {
                for (k = 0; k <= j; k++) {
                    c = ring[i++];
                    *dst++ = c;
                    if (--left < 0) {
                        goto end;
                    }
                    n++;
                    ring[r++] = c;
                }
            }
        }
    }
    B_8C6F4858.r = r;
    B_8C6F4858.flags = flags;
    B_8C6F4858.src = (u8 *)src;
    B_8C6F4858.dst = dst;
    B_8C6F4858.left = left;
    return 0;
end:
    *dst = 0;
    B_8C6F4854 = util_073a3c();
    return 1;
}

void util_073ff6(void)
{
}
