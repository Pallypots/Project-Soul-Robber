/* Area r4, file 36: heap-2 range release (0x001BB710). Names inferred. */
#include "r4.h"

void r4_Heap2Merge(void);

/* 0x001BB710: marks every heap-2 record that overlaps [start, start+len)
   free (len 0: up to the heap end), then merges free neighbours
   (tail call to 0x001BB6A0). */
void r4_Heap2Release(uint16_t start, uint16_t len)
{
    R4Blk2 *b;
    uint16_t end, c;
    volatile int top;           /* keeps the signed start < c + size compare */

    if (len == 0)
        end = r4_g40F768->wA + r4_g40F768->w8;
    else
        end = start + len;
    for (b = r4_g40F76C; b; b = b->next) {
        c = b->w1C;
        if (c >= start) {
            if (c < end)
                goto mark;
            if (c > start)
                continue;
        }
        top = c + b->w1E;
        if ((int)start < top)
        mark:
            b->b5 = 0;
    }
    r4_Heap2Merge();
}
