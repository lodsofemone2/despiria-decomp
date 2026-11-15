/* util_073e6c.c -- translation unit util_073e6c (util), 0x8C073E6C-0x8C074004, 3 functions:
 * a resumable LZSS decoder (Okumura's LZSS: 4 KB ring buffer, start position N - F = 0xFEE,
 * 12-bit offset + 4-bit length + THRESHOLD 2). This file was built with optimisation on
 * (no parameter spills, filled delay slots, r8-r14 locals), unlike the rest of the game. */
/* shc: -optimize=1 */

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

/* NEAR 13: r1/r5 swapped (state base vs size); tried a do-while pointer loop, size as the
 * reassigned 2nd parameter, a state pointer local, -speed (worse) */
void util_073e6c(int *src, int unused, u8 *dst, int limit)
{
    int i;
    int size;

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

/* NEAR 120: control flow, pools and the copy loops are the original's; the register
 * allocation differs (orig: mask 0xFFF in r14 loaded before the call, s r13, i r12, dst r11,
 * n r10, src r9, 0 in r8, the constant 0x100 spilled to @(12,r15)); declaration order does not
 * move it */
int pos_parse(void)
{
    int k, c, j, r, left;
    u8 *ring;
    char *src;
    int n;
    u8 *dst;
    int i;
    Lzss *s;
    unsigned short flags;

    util_073a2a();
    s = &B_8C6F4858;
    n = 0;
    flags = s->flags;
    ring = B_8C6F3840;
    r = s->r;
    left = s->left;
    src = (char *)s->src;
    dst = s->dst;
    for (;;) {
        if (((flags >>= 1) & 256) == 0) {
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
            r &= N - 1;
            if (n > s->limit) {
                break;
            }
        } else {
            i = (u8)*src++;
            j = (u8)*src++;
            i |= (j & 0xF0) << 4;
            j = (j & 0x0F) + THRESHOLD;
            if (i + j >= N - 1 || j + r >= N - 1) {
                for (k = 0; k <= j; k++) {
                    c = ring[i++ & (N - 1)];
                    *dst++ = c;
                    if (--left < 0) {
                        goto end;
                    }
                    ring[r++] = c;
                    r &= N - 1;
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
    s->r = r;
    s->flags = flags;
    s->src = (u8 *)src;
    s->dst = dst;
    s->left = left;
    return 0;
end:
    *dst = 0;
    B_8C6F4854 = util_073a3c();
    return 1;
}

