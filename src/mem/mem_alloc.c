/* mem_alloc.c -- translation unit mem_alloc (mem), 0x8C06FFF8-0x8C0702F0, 6 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */

#include "types.h"

/* from src/mem/mem.c */
typedef struct MemBlock {
    struct MemBlock *prev;   /* 0x00 */
    struct MemBlock *next;   /* 0x04 */
    int used;                /* 0x08 */
    int size;                /* 0x0C */
    int pad[4];              /* 0x10, user data at 0x20 */
} MemBlock;

extern MemBlock *D_8C08C29C;   /* list head (sentinel) */

void mem_0700e4(MemBlock *blk, int size);
void mem_070144(MemBlock *blk);

/* NEAR 8: loop condition and the test after the loop get r1/r2/r3 in another order (orig
 * pool->r1 first). Same pattern in func_8c070184 and func_8c0701ea; tried for/while/goto,
 * operand order, global as void * / int. */
void *mem_alloc(int size, int flags)
{
    MemBlock *blk;

    if (size < 0) {
        return 0;
    }
    size = (size + 15) & ~15;
    for (blk = D_8C08C29C->next; blk != D_8C08C29C; blk = blk->next) {
        if (blk->used == 1) {
            continue;
        }
        if (blk->size >= size) {
            if (blk->size - size > 64) {
                mem_0700e4(blk, size);
            }
            break;
        }
    }
    if (blk == D_8C08C29C) {
        return 0;
    }
    blk->used = 1;
    return (char *)blk + 32;
}
void mem_free(void *p)
{
    MemBlock *blk;
    MemBlock *unused;

    if (p == 0) {
        return;
    }
    blk = (MemBlock *)((char *)p - 32);
    if (blk->used != 1) {
        return;
    }
    blk->used = 0;
    mem_070144(blk);
    mem_070144(blk->prev);
}
void mem_0700e4(MemBlock *blk, int size)
{
    MemBlock *nb;

    nb = (MemBlock *)((int)blk + size + 32);
    nb->prev = blk;
    nb->next = blk->next;
    nb->used = 0;
    nb->size = blk->size - size - 32;
    blk->next->prev = nb;
    blk->next = nb;
    blk->size = size;
    if (blk == D_8C08C29C->prev) {
        D_8C08C29C->prev = nb;
    }
}
void mem_070144(MemBlock *blk)
{
    if (blk->used == 0 && blk->next->used == 0) {
        blk->size += blk->next->size + 32;
        blk->next->next->prev = blk;
        blk->next = blk->next->next;
    }
}
/* NEAR: own code differs only in the loop condition registers (as mem_alloc); the symbol
 * extent also covers three unnamed functions below (proposal). */
int func_8c070184(void)
{
    MemBlock *blk;
    int run;
    int i;

    run = 0;
    i = 0;
    for (blk = D_8C08C29C->next; blk != D_8C08C29C; blk = blk->next, i++) {
        if (blk->used == 0) {
            run++;
        } else {
            run = 0;
        }
        if (run >= 2) {
            return 0;
        }
    }
    return 1;
}
/* not in symbols.txt: 0x8C0701EA, inside func_8c070184's extent (proposal) */
int func_8c0701ea(void)
{
    MemBlock *blk;
    int nfwd;
    int nback;

    nfwd = 0;
    blk = D_8C08C29C->next;
    while (blk != D_8C08C29C) {
        blk = blk->next;
        nfwd++;
    }
    nback = 0;
    blk = D_8C08C29C->prev;
    while (blk != D_8C08C29C) {
        blk = blk->prev;
        nback++;
    }
    if (nback == nfwd) {
        return 1;
    }
    return 0;
}
/* not in symbols.txt: 0x8C070260 and 0x8C07026A (proposal); globals 0x8C656068/0x8C65606C unnamed */
extern int D_8C656068;
extern int D_8C65606C[];
extern void lib_8c0ce31a(int *a, int *b);
void func_8c070260(void)
{
    D_8C656068 = 0;
}
void func_8c07026a(void)
{
    int a;
    int b;

    lib_8c0ce31a(&a, &b);
    D_8C65606C[D_8C656068++] = a;
    D_8C656068 &= 63;
}
extern int B_8C555CE8;
extern int sdSysServer(void);
extern int gdFsGetDrvStat(void);
extern int gdFsReqDrvStat(void);
void mem_0702a8(void)
{
    int stat;

    B_8C555CE8++;
    sdSysServer();
    stat = gdFsGetDrvStat();
    if (stat == 6 || stat == 0) {
        gdFsReqDrvStat();
    }
    return;
}
