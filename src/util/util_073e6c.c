/* util_073e6c.c -- translation unit util_073e6c (util), 0x8C073E6C-0x8C074D34, 46 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

#include "types.h"

/* item record (g_itemdata, 0x50 bytes) */
typedef struct ItemData {
    short f00;                  /* 0x00 */
    char name[18];              /* 0x02 */
    short type;                 /* 0x14 */
    char desc[34];              /* 0x16 */
    int f38;                    /* 0x38 */
    unsigned short f3c;         /* 0x3C */
    short f3e;                  /* 0x3E */
    short abi;                  /* 0x40: ability record, -1 = none */
    u8 pad42[0x0E];
} ItemData;

/* ability / effect record (g_abidata, 0x58 bytes) */
typedef struct AbiData {
    short f00;                  /* 0x00 */
    char name[20];              /* 0x02 */
    short f16;                  /* 0x16 */
    char desc[34];              /* 0x18 */
    short f3a;                  /* 0x3A */
    short f3c;                  /* 0x3C */
    short f3e;                  /* 0x3E */
    short f40;                  /* 0x40 */
    short f42;                  /* 0x42 */
    u8 pad44[0x10];
    short f54;                  /* 0x54 */
    short f56;                  /* 0x56 */
} AbiData;

extern ItemData *g_itemdata;
extern AbiData *g_abidata;

extern char D_8C07B25C[];        /* "00/07/28A" (build date) */
extern char D_8C07B266[];        /* "FIN" */

void njPrint(unsigned int loc, const char *fmt, ...);
short util_074312(int i);
short util_074338(int i);
short util_0742c8(int i);

void util_073e6c(void) { } /* STUB 0x8C073E6C 50 bytes */
void util_073e9e(void) { } /* STUB 0x8C073E9E 6 bytes */
s32 pos_parse(void) { return 0; } /* STUB 0x8C073EA4 352 bytes */
void func_8c074004(int x, int y)
{
    njPrint(((x) << 16) | (y), "VER %s %s", D_8C07B25C, D_8C07B266);
}
int util_074040(int i)
{
    int type = g_itemdata[i].type;

    if (type == 10 || type == 11 || type == 12 || type == 13) {
        return 1;
    }
    return 0;
}
char *util_074088(int i)
{
    return g_itemdata[i].name;
}
char *util_0740ac(int i)
{
    return g_itemdata[i].desc;
}
short util_0740d6(int i)
{
    return g_itemdata[i].type;
}
int util_074100(int i)
{
    int abi = g_itemdata[i].abi;

    if (abi < 0) {
        return -1;
    }
    return util_074338(abi);
}
short util_074148(int i)
{
    int abi = g_itemdata[i].abi;

    if (abi < 0) {
        return -1;
    }
    return util_074312(abi);
}
int util_074190(int i)
{
    int abi = g_itemdata[i].abi;

    if (abi < 0) {
        return -1;
    }
    return util_0742c8(abi);
}
int util_0741d8(int i)
{
    return g_itemdata[i].f38;
}
int util_0741fc(int i)
{
    return g_itemdata[i].f3c;
}
short util_07422a(int i)
{
    return g_itemdata[i].f3e;
}
short util_074254(int i)
{
    return g_itemdata[i].abi;
}
char *util_07427a(int i)
{
    return g_abidata[i].name;
}
char *util_0742a2(int i)
{
    return g_abidata[i].desc;
}
short util_0742c8(int i)
{
    return g_abidata[i].f3a;
}
short util_0742ea(int i)
{
    return g_abidata[i].f3e;
}
short util_074312(int i)
{
    return g_abidata[i].f16;
}
short util_074338(int i)
{
    return g_abidata[i].f42;
}
short util_07435a(int i)
{
    return g_abidata[i].f54;
}
void util_074382(void) { } /* STUB 0x8C074382 72 bytes */
void util_0743ca(void) { } /* STUB 0x8C0743CA 58 bytes */
void util_074404(void) { } /* STUB 0x8C074404 72 bytes */
void util_07444c(void) { } /* STUB 0x8C07444C 76 bytes */
void util_074498(void) { } /* STUB 0x8C074498 96 bytes */
void util_0744f8(void) { } /* STUB 0x8C0744F8 128 bytes */
void util_074578(void) { } /* STUB 0x8C074578 86 bytes */
void util_0745ce(void) { } /* STUB 0x8C0745CE 42 bytes */
void util_0745f8(void) { } /* STUB 0x8C0745F8 104 bytes */
void util_074660(void) { } /* STUB 0x8C074660 116 bytes */
void util_0746d4(void) { } /* STUB 0x8C0746D4 52 bytes */
void util_074708(void) { } /* STUB 0x8C074708 48 bytes */
void util_074738(void) { } /* STUB 0x8C074738 48 bytes */
void func_8c074768(void) { } /* STUB 0x8C074768 538 bytes */
void func_8c074982(void) { } /* STUB 0x8C074982 32 bytes */
void util_0749a2(void) { } /* STUB 0x8C0749A2 24 bytes */
void util_0749ba(void) { } /* STUB 0x8C0749BA 200 bytes */
void util_074a82(void) { } /* STUB 0x8C074A82 92 bytes */
void util_074ade(void) { } /* STUB 0x8C074ADE 100 bytes */
void util_074b42(void) { } /* STUB 0x8C074B42 180 bytes */
void util_074bf6(void) { } /* STUB 0x8C074BF6 180 bytes */
void crt_074caa(void) { } /* STUB 0x8C074CAA 78 bytes */
void crt_074cf8(void) { } /* STUB 0x8C074CF8 24 bytes */
void crt_074d10(void) { } /* STUB 0x8C074D10 36 bytes */
