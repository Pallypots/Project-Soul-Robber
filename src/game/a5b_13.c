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
