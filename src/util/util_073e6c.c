/* util_073e6c.c -- translation unit util_073e6c (util), 0x8C073E6C-0x8C074004, 4 functions:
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
unsigned int util_073a3c(void);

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

/* NEAR 5 (was 90): the original's use pattern, derived from the ROM register table: the ring
 * buffer and the Lzss state are addressed through the globals (SHC keeps their addresses in r4 /
 * r13), `left--;` is a statement of its own in all three paths (ROM left in r5, not callee-saved),
 * the flag byte goes through c (Okumura's `flags = c | 0xff00`, ROM r7), n++ after the ring store
 * in all three paths, r loaded before flags (header order now matters). Left: the scheduling of
 * j = (j & 0x0F) + 2 against i + j (ROM: and/or first, add #2 late; 4 halfwords + 1). */
int pos_parse(void)
{
    int k, c, j, r, left;
    char *src;
    int n;
    u8 *dst;
    int i;
    unsigned short flags;
    int mask;
    int bit;

    mask = N - 1;
    util_073a2a();
    r = B_8C6F4858.r;
    flags = B_8C6F4858.flags;
    n = 0;
    left = B_8C6F4858.left;
    src = (char *)B_8C6F4858.src;
    dst = B_8C6F4858.dst;
    bit = 256;
    for (;;) {
        if (((flags >>= 1) & bit) == 0) {
            c = *src++;
            flags = c | 0xFF00;
        }
        if (flags & 1) {
            c = *src++;
            *dst++ = c;
            left--;
            if (left < 0) {
                goto end;
            }
            B_8C6F3840[r++] = c;
            r &= mask;
            n++;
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
                    c = B_8C6F3840[i++ & mask];
                    *dst++ = c;
                    left--;
                    if (left < 0) {
                        goto end;
                    }
                    B_8C6F3840[r++] = c;
                    r &= mask;
                    n++;
                }
            } else {
                for (k = 0; k <= j; k++) {
                    c = B_8C6F3840[i++];
                    *dst++ = c;
                    left--;
                    if (left < 0) {
                        goto end;
                    }
                    B_8C6F3840[r++] = c;
                    n++;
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
