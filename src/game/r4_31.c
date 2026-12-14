/* Area r4: second block heap init (0x001BB780), kept apart from its callee 0x001BB660. Names inferred. */
#include "r4.h"
#include <intrin.h>

extern void *r4_heap2Mem40F770;   /* 0x0040F770 */

/* 0x001BB780: set up the second block heap in mem (size bytes, cleared):
   header with the record count (size-0x10)/0x20, start a, span b and
   a+b-c, records right after it; reset the records and make record 0 one
   used block covering [a, a+b). A null mem just clears the pointer. */
void r4_Heap2Init1BB780(uint8_t *mem, uint32_t size, uint16_t a, uint16_t b, uint16_t c)
{
    R4Heap2 *h;
    R4Blk2 *r;

    if (mem == 0) {
        r4_heap2Mem40F770 = mem;
        return;
    }
    __stosd((unsigned long *)mem, 0, size >> 2);
    __stosb(mem + (size >> 2) * 4, 0, size & 3);
    h = (R4Heap2 *)mem;
    h->unk0 = size;
    h->w8 = a;
    h->count = (size - 0x10) >> 5;
    h->wA = b;
    h->wC = (uint16_t)(a - c + b);
    r = (R4Blk2 *)(mem + 0x10);
    r4_heap2Mem40F770 = mem;
    r4_g40F768 = h;
    r4_g40F76C = r;
    r4_Heap2Reset();
    r->used = 1;
    r->next = 0;
    r->b5 = 0;
    r->w1C = h->w8;
    r->w1E = h->wA;
}
