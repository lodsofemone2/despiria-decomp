/* mem_alloc.c -- translation unit mem_alloc (mem), 0x8C06FFF8-0x8C0702F0, 9 functions.
 * Every function of the TU, in original order: real C, or a one-line stub marked STUB.
 * Workflow: docs/WORKFLOW.md. */
/* link: all */

#include "types.h"

/* from src/mem/mem.c */
typedef struct MemBlock {
    struct MemBlock *prev;   /* 0x00 */
    struct MemBlock *next;   /* 0x04 */
    int used;                /* 0x08 */
    int size;                /* 0x0C */
    int pad[4];              /* 0x10, user data at 0x20 */
} MemBlock;

/* The heap header starts with the list's sentinel block. The loops end at its ADDRESS
 * (`blk != &D_8C08C29C->top`): a plain `blk != head` pointer compare allocates the loop
 * condition r3/r2/r1 where the ROM has r1/r2/r3 (docs/compiler.md open problem 1). */
typedef struct MemHeap {
    MemBlock top;
} MemHeap;

extern MemHeap *D_8C08C29C;

void mem_split(MemBlock *blk, int size);
void mem_merge_next(MemBlock *blk);

void *mem_alloc(int size, int flags)
{
    MemBlock *blk;

    if (size < 0) {
        return 0;
    }
    size = (size + 15) & ~15;
    for (blk = D_8C08C29C->top.next; blk != &D_8C08C29C->top; blk = blk->next) {
        if (blk->used == 1) {
            continue;
        }
        if (blk->size >= size) {
            if (blk->size - size > 64) {
                mem_split(blk, size);
            }
            break;
        }
    }
    if (blk == &D_8C08C29C->top) {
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
    mem_merge_next(blk);
    mem_merge_next(blk->prev);
}
void mem_split(MemBlock *blk, int size)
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
    if (blk == D_8C08C29C->top.prev) {
        D_8C08C29C->top.prev = nb;
    }
}
void mem_merge_next(MemBlock *blk)
{
    if (blk->used == 0 && blk->next->used == 0) {
        blk->size += blk->next->size + 32;
        blk->next->next->prev = blk;
        blk->next = blk->next->next;
    }
}
int mem_check_coalesced(void)
{
    MemBlock *blk;
    int run;
    int i;

    run = 0;
    i = 0;
    for (blk = D_8C08C29C->top.next; blk != &D_8C08C29C->top; blk = blk->next, i++) {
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
/* 0x8C0701EA: hidden function (tools/split.py find_hidden) */
int mem_check_links(void)
{
    MemBlock *blk;
    int nfwd;
    int nback;

    nfwd = 0;
    blk = D_8C08C29C->top.next;
    while (blk != &D_8C08C29C->top) {
        blk = blk->next;
        nfwd++;
    }
    nback = 0;
    blk = D_8C08C29C->top.prev;
    while (blk != &D_8C08C29C->top) {
        blk = blk->prev;
        nback++;
    }
    if (nfwd == nback) {
        return 1;
    }
    return 0;
}
/* 0x8C070260, 0x8C07026A: hidden functions; B_8C656068 = ring index, B_8C65606C = int[64] ring */
extern int B_8C656068;
extern int B_8C65606C[];
extern void lib_8c0ce31a(int *a, int *b);
void mem_sample_reset(void)
{
    B_8C656068 = 0;
}
void mem_sample_record(void)
{
    int a;
    int b;

    lib_8c0ce31a(&a, &b);
    B_8C65606C[B_8C656068++] = a;
    B_8C656068 &= 63;
}
extern int B_8C555CE8;
extern int sdSysServer(void);
extern int gdFsGetDrvStat(void);
extern int gdFsReqDrvStat(void);
void sys_vsync_callback(void)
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
