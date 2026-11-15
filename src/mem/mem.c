/* mem: block allocator (0x8C06FFF8-). */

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

void mem_0700e4(MemBlock *blk, int size)   /* placeholder: rest of the translation unit, not yet decompiled */
{
}

void mem_070144(MemBlock *blk)   /* placeholder: rest of the translation unit, not yet decompiled */
{
}
