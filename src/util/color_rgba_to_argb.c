/* color_rgba_to_argb.c -- translation unit color_rgba_to_argb (util), 0x8C072FF8-0x8C073E6C, 27 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */
/* link: util_07322c */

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
/* util_0730f0 + util_07319e: byte-identical (checked with a by-address compare); util_07319e
 * (0x8C07319E, 82 bytes) is a hidden function (tools/split.py). */
unsigned int util_0730f0(unsigned int a, unsigned int b, float t)
{
    float fb;
    float fa;
    float f;
    unsigned int result;
    int i;

    result = 0;
    for (i = 0; i < 4; i++) {
        fa = (float)(a & 0xFF);
        fb = (float)(b & 0xFF);
        f = (fb - fa) * t + fa;
        result |= (unsigned int)f << (i * 8);
        a >>= 8;
        b >>= 8;
    }
    return result;
}
extern int D_8C07B220[];

int util_07319e(char *digits, int n)
{
    int i;
    int j;
    int sum;

    sum = 0;
    j = 0;
    for (i = n - 1; i >= 0; i--) {
        sum += D_8C07B220[i] * digits[j++];
    }
    return sum;
}
int util_0731f0(int n)
{
    int digits;
    int p;

    p = 10;
    digits = 1;
    while (p <= n) {
        p *= 10;
        digits++;
    }
    return digits;
}
void util_07322c(unsigned short *dst, int value, int ndigits)
{
    int i;
    int j;
    int d;
    int started;

    started = 0;
    j = 0;
    for (i = ndigits - 1; i > 0; i--, j++) {
        d = value / D_8C07B220[i];
        if (started == 0 && d == 0) {
            dst[j] = 0x4081;
        } else {
            started = 1;
            dst[j] = ((d + 0x824F) >> 8 & 0xFF) | ((d + 0x824F) & 0xFF) << 8;
        }
        value -= D_8C07B220[i] * d;
    }
    dst[j++] = ((value + 0x824F) >> 8 & 0xFF) | ((value + 0x824F) & 0xFF) << 8;
    dst[j] = 0;
}
/* NEAR 26: layout identical; from the body after `continue` on, every scratch register is
 * rotated by one (original starts the block with r3, ours with r2). continue / goto / empty-then
 * / nested-if forms all give the same; map pass 3: `!started && !d`, `started = 1, dst[j] = ...`,
 * `started++`, an if-block instead of continue, swapped `|` operands (all NEAR 23..41). */
void util_07330c(unsigned short *dst, int value, int ndigits)
{
    int i;
    int j;
    int d;
    int started;

    started = 0;
    j = 0;
    for (i = ndigits - 1; i > 0; i--) {
        d = value / D_8C07B220[i];
        if (started == 0 && d == 0) {
            continue;
        }
        started = 1;
        dst[j] = ((d + 0x824F) >> 8 & 0xFF) | ((d + 0x824F) & 0xFF) << 8;
        value -= D_8C07B220[i] * d;
        j++;
    }
    dst[j++] = ((value + 0x824F) >> 8 & 0xFF) | ((value + 0x824F) & 0xFF) << 8;
    dst[j] = 0;
}
int util_0733e0(char *list, char *key)
{
    int i;
    int unused;

    for (i = 0; *list != 0; list += 2, i++) {
        if (list[0] == key[0] && list[1] == key[1]) {
            return i;
        }
    }
    return -1;
}
extern int strlen(const char *s);

int util_073432(char *s, int width)
{
    int w;
    int len;

    w = 24;
    len = strlen(s) / 2;
    len *= w;
    return (width - len) / 2;
}
int util_07347c(char *s, int width)
{
    int w;
    int len;

    w = 16;
    len = strlen(s);
    len *= w;
    return (width - len) / 2;
}
char util_0734bc(char *s)
{
    unsigned int i;

    for (i = 0; ; i++) {
        if (s[i] == '.') {
            return s[i - 1];
        } else if (s[i] == 0) {
            return 0;
        }
    }
}
void util_073504(char *s, char c)
{
    unsigned int i;

    for (i = 0; ; i++) {
        if (s[i] == '.') {
            s[i - 1] = c;
            break;
        } else if (s[i] == 0) {
            break;
        }
    }
}
void util_07354e(char *s, char *ext)
{
    unsigned int i;

    for (i = 0; ; i++) {
        if (s[i] == '.') {
            s[i + 1] = ext[0];
            s[i + 2] = ext[1];
            s[i + 3] = ext[2];
            break;
        } else if (s[i] == 0) {
            break;
        }
    }
}
extern int sprintf(char *buf, const char *fmt, ...);
extern int rand(void);
extern char D_8C07B240[];
extern char D_8C07B250[];

void format_playtime(char *buf, int frames)
{
    int h;
    int m;
    int s;

    if (frames < 0) {
        frames = 0;
    }
    frames /= 30;
    if (frames < 360000) {
        h = frames / 3600;
        frames -= 3600 * h;
        m = frames / 60;
        frames -= 60 * m;
        s = frames;
    } else {
        h = 99;
        m = 59;
        s = 59;
    }
    sprintf(buf, D_8C07B240, h, m, s);
}
void func_8c07364c(char *buf, int frames)
{
    int s;
    int c;

    if (frames < 3000) {
        s = frames / 30;
        c = (frames - s * 30) * 3.3333333f;
    } else {
        s = c = 99;
    }
    sprintf(buf, D_8C07B250, s, c);
}
int util_0736bc(unsigned short v)
{
    int i;
    int q;
    int result;
    int div;
    int mul;

    div = 0x1000;
    mul = 1000;
    result = 0;
    for (i = 0; i < 4; i++) {
        q = v / div;
        v -= div * q;
        result += mul * q;
        div >>= 4;
        mul /= 10;
    }
    return result;
}
int random_range(int lo, int hi)
{
    return rand() % (hi - lo + 1) + lo;
}
int util_073780(int n)
{
    int r;

    r = rand() % (n * 2) - n;
    if (r == 0) {
        r = n;
    }
    return r;
}
typedef struct Pos16 {
    short x;
    short y;
} Pos16;

/* NEAR 2: in `pos->y = 480 + y` the original loads the 480 pool constant before y; every
 * operand order / cast tried loads y first. */
void util_0737c0(int mode, Pos16 *pos)
{
    int x;
    int y;

    x = pos->x;
    y = pos->y;
    switch (mode) {
    case 0:
        pos->x = rand() % 576 + 32;
        pos->y = rand() % 432 + 24;
        break;
    case 1:
        pos->x = rand() % 576 + 32;
        break;
    case 2:
        pos->y = rand() % 432 + 24;
        break;
    case 3:
        break;
    case 4:
        pos->x = rand() % 576 + 32;
        if (pos->x < 128.0f || pos->x > 512.0f) {
            pos->y = rand() % 432 + 24;
        } else {
            y = rand() % 48;
            y -= 24.0f;
            if (y > 0) {
                y += 24;
            } else {
                y += 456;
            }
            pos->y = y;
        }
        pos->x += 12;
        pos->y += 12;
        break;
    case 5:
        pos->x = rand() % 832 + -96.0f;
        if (pos->x < 0 || pos->x > 640) {
            pos->y = rand() % 576 + -48.0f;
        } else {
            y = rand() % 48;
            y -= 24.0f;
            if (y > 0) {
                pos->y = 480 + y;
            } else {
                pos->y = y;
            }
        }
        break;
    }
}
void func_8c073a08(float a, float b, float c, float d, float e)
{
}
extern unsigned int syTmrGetCount(void);
extern unsigned int syTmrDiffCount(unsigned int c1, unsigned int c2);
extern unsigned int syTmrCountToMicro(unsigned int count);
extern unsigned int B_8C6F383C;

void util_073a2a(void)
{
    B_8C6F383C = syTmrGetCount();
}
unsigned int util_073a3c(void)
{
    return syTmrCountToMicro(syTmrDiffCount(B_8C6F383C, syTmrGetCount()));
}
typedef struct SortItem {
    int id;
    float key;
} SortItem;

void util_073a74(unsigned short lo, unsigned short hi, SortItem *a)
{
    SortItem tmp;
    unsigned int i;
    unsigned int j;
    float key;

    for (i = lo + 1; (int)i < hi; i++) {
        tmp = a[i];
        key = a[i].key;
        for (j = i - 1; (int)j >= lo && a[j].key > key; j--) {
            a[j + 1] = a[j];
        }
        a[j + 1] = tmp;
    }
}
void func_8c073b3c(SortItem *a, SortItem *b)
{
    SortItem tmp;

    tmp = *a;
    *a = *b;
    *b = tmp;
}
void util_073b74(short lo, short n, SortItem *a)
{
    unsigned int i;
    unsigned int j;
    int sp;
    short stk_hi[32];
    short stk_lo[32];
    SortItem tmp;
    float pivot;
    short r;
    short l;

    l = lo;
    r = l + n - 1;
    sp = 0;
    for (;;) {
        if (r - l <= 10) {
            if (sp == 0) {
                break;
            }
            sp--;
            l = stk_lo[sp];
            r = stk_hi[sp];
        }
        pivot = a[(l + r) / 2].key;
        i = l - 1;
        j = r + 1;
        for (;;) {
            while (a[++i].key > pivot);
            while (a[--j].key < pivot);
            if (i >= j) {
                break;
            }
            tmp = a[i];
            a[i] = a[j];
            a[j] = tmp;
        }
        if (i - l > r - j) {
            if (i - l > 10) {
                stk_lo[sp] = l;
                stk_hi[sp] = i - 1;
                sp++;
            }
            l = j + 1;
        } else {
            if (r - j > 10) {
                stk_lo[sp] = j + 1;
                stk_hi[sp] = r;
                sp++;
            }
            r = i - 1;
        }
    }
    util_073a74(lo, n, a);
}
/* func_8c073db8 + util_073dfe: byte-identical; util_073dfe (0x8C073DFE, 110 bytes) is a hidden
 * function (tools/split.py). */
int func_8c073db8(int a, int b, float scale)
{
    int c;

    c = a + b / 2;
    b *= scale;
    return c - b / 2;
}
void util_073dfe(int *list, int n)
{
    int i;
    int k;
    int *v;

    v = list;
    k = 0;
    for (i = 0; i < n; i++) {
        if (list[i] >= 0) {
            v[k++] = list[i];
        }
    }
    for (i = k; i < n; i++) {
        v[i] = -1;
    }
}

