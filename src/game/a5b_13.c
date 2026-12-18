/* Area a5b, file 13: pool block allocator (0x00047560). Names inferred. */
#include <stdint.h>

typedef struct A5bLink13 { struct A5bLink13 *next; uint8_t _4[8]; struct A5bBlk13 *blk; } A5bLink13;
typedef struct A5bBlk13 {
    int32_t used; uint8_t _4[0xC]; uint8_t link[0x10]; int32_t size; int32_t avail;
    uint8_t _28[0x3C - 0x28]; int32_t f3c; uint8_t data[1];
} A5bBlk13;
typedef struct A5bHdr13 { int32_t used; void *pool; } A5bHdr13;
typedef struct A5bPool13 {
    int32_t single; A5bHdr13 *one; uint8_t _8[8]; A5bLink13 *free; uint8_t _14[8];
    uint8_t used1c[0x14]; int32_t sem;
} A5bPool13;

void sub_001AA460(int sem);                /* wait */
int  sub_001AA520(int sem);                /* release; -1 while busy */
void sub_0003D8C0(void *link);             /* unlink */
void sub_0003D880(void *list, void *link); /* append */

/* 0x00047560: take a block from the pool. A single-block pool just marks its one block
   (64-byte aligned data after the header). Otherwise, under the pool's lock, pick the
   largest free block of at least 64 bytes, move it to the used list, and return its
   data (0 when none). */
void *a5b_PoolTake47560(A5bPool13 *p)
{
    A5bBlk13 *b = 0;
    A5bLink13 *n;
    A5bHdr13 *h;
    uint8_t *d;
    volatile int none;

    if (p->single) {
        h = p->one;
        d = (uint8_t *)(((uintptr_t)h + 0x7F) & ~0x3Fu);
        h->pool = p;
        h->used = 1;
        ((int32_t *)d)[-1] = 1;
        return d;
    }
    if (p->sem != -1)
        sub_001AA460(p->sem);
    for (n = p->free; n; n = n->next) {
        A5bBlk13 *c = n->blk;
        if ((uint32_t)c->size >= 0x40 && (!b || c->size > b->size))
            b = c;
    }
    none = b == 0;                        /* volatile keeps the not-found exit inline */
    if (none) {
        if (p->sem != -1)
            while (sub_001AA520(p->sem) == -1) ;
        return 0;
    }
    sub_0003D8C0(b->link);
    sub_0003D880(p->used1c, b->link);
    b->avail = b->size - 0x44;
    b->used = 1;
    b->f3c = 0;
    if (p->sem != -1)
        while (sub_001AA520(p->sem) == -1) ;
    return b->data;
}

typedef struct A5bNode13 { void *_0; struct A5bNode13 *next; void *_8; struct A5bFree13 *blk; } A5bNode13;
typedef struct A5bFree13 { uint32_t used; void *heap; struct A5bFree13 *next, *prev; uint8_t _10[0x10]; uint32_t size; } A5bFree13;
typedef struct A5bHeap13 {
    int32_t topDown; uint8_t *low; uint8_t *high; int32_t freeCount; void *_10; A5bNode13 *freeHead;
    uint8_t _18[4]; int32_t limit; uint8_t _20[0x10]; int32_t sem;
} A5bHeap13;

uint8_t *sub_00047240(int low, A5bFree13 *b, uint32_t size);   /* regargs: low=EAX b=ECX size=EBX */

/* 0x00047450: allocate size bytes from the top of the heap. A top-down heap carves a
   64-byte aligned block just below `high` (fails when that would reach `low`). Otherwise,
   under the heap lock: while the free list is short, take the highest free block that
   fits; else walk the block chain down from the last block for the first free one that
   fits. The block is split by 0x47240 and its data returned (0 when none). */
void *a5b_HeapAllocTop47450(A5bHeap13 *h, uint32_t size)
{
    A5bFree13 *b = 0;
    A5bFree13 *c;
    A5bNode13 *n;
    uint8_t *a, *d, *p;
    volatile int none;                    /* keeps the not-found exit inline */

    if (h->topDown) {
        a = (uint8_t *)(((((uintptr_t)h->high - 4) & ~0x3Fu) - size - 0x40) & ~0x3Fu);
        d = (uint8_t *)(((uintptr_t)a + 0x7F) & ~0x3Fu);
        if (h->low >= a)
            return 0;
        ((A5bFree13 *)a)->heap = h;
        ((A5bFree13 *)a)->used = 1;
        ((int32_t *)d)[-1] = 1;
        return d;
    }
    if (h->sem != -1)
        sub_001AA460(h->sem);
    if (h->freeCount < h->limit) {
        for (n = h->freeHead; n; n = n->next) {
            c = n->blk;
            if (c->size >= ((size + 0x7F) & ~0x3Fu) && (!b || c > b))
                b = c;
        }
    } else {
        for (c = (A5bFree13 *)h->high; c; c = c->prev) {
            if (!(c->used & 1) && c->size >= ((size + 0x7F) & ~0x3Fu)) {
                b = c;
                break;
            }
        }
    }
    none = b == 0;
    if (none) {
        if (h->sem != -1)
            while (sub_001AA520(h->sem) == -1) ;
        return 0;
    }
    p = sub_00047240(0, b, size);
    if (h->sem != -1)
        while (sub_001AA520(h->sem) == -1) ;
    return p + 0x40;
}
