/* sys_0709bc.c -- translation unit sys_0709bc (sys), 0x8C0709BC-0x8C071D6C, 17 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. Asm: asm/<module>/<function>.s. Ghidra C: the old decomp's
 * game/<module>.c. Add a link directive (e.g. link: all) only when tools/match.py says
 * MATCH for every function it covers. */

#include "types.h"
#include "globals.h"

#include <string.h>

typedef struct { s16 item[8]; } DialogDef;
extern DialogDef D_8C07AEE8[];
extern char *D_8C08C2A8[];
extern int B_8C6F35C0;

/* NEAR 11: first p[i] test loads i before p (orig p first, r3/r2); `*ph -= lh` loads lh first
 * in the original. Tried != 0 / bare / 0 !=, *ph = *ph - lh, five table forms. */
void sys_0709bc(int n, int *pw, int *ph)
{
    s16 *p;
    int maxw;
    int w;
    int i;
    int cw;
    int lh;

    p = (s16 *)&D_8C07AEE8[n];
    maxw = 0;
    cw = 20;
    lh = 22;
    for (i = 0; i < 8; i++) {
        if (p[i] != 0) {
            w = (int)strlen(D_8C08C2A8[p[i]]) / 2 * cw;
            if (w > maxw) {
                maxw = w;
            }
        }
    }
    *pw = maxw + 160;
    *ph = lh * 7;
    if (p[7] == 0) {
        *ph -= lh;
    }
}
void sys_070a74(void)
{
    B_8C6F35C0 = 0;
}
void draw_dialog_box(s32 p0, s32 p1, s32 p2, s32 p3) { } /* STUB 0x8C070A7E 1066 bytes */
void sys_070ea8(void) { } /* STUB 0x8C070EA8 144 bytes */
s32 task_run_all(s32 p0, s32 p1) { return 0; } /* STUB 0x8C070F38 1536 bytes */
void task_kill(s32 p0) { } /* STUB 0x8C071538 22 bytes */
s32 task_create(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7) { return 0; } /* STUB 0x8C07154E 914 bytes */
void func_8c0718e0(void) { } /* STUB 0x8C0718E0 168 bytes */
void sys_071988(void) { } /* STUB 0x8C071988 120 bytes */
void sys_071a00(void) { } /* STUB 0x8C071A00 22 bytes */
void func_8c071a16(void) { } /* STUB 0x8C071A16 30 bytes */
void sys_071a34(void) { } /* STUB 0x8C071A34 104 bytes */
void sys_071a9c(void) { } /* STUB 0x8C071A9C 148 bytes */
void sys_071b30(void) { } /* STUB 0x8C071B30 124 bytes */
void sys_071bac(void) { } /* STUB 0x8C071BAC 48 bytes */
void sys_071bdc(void) { } /* STUB 0x8C071BDC 58 bytes */
void sys_071c16(void) { } /* STUB 0x8C071C16 342 bytes */
