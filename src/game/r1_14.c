/* Area r1, group 14: heap set-up 0x000471B0. Names inferred. */
#include "r1.h"

/* Lock creation parameters passed to 0x001AA240 (only these fields set). */
typedef struct R1LockArgs {
    int32_t unk00;
    int32_t count04;            /* +0x04 */
    int32_t max08;              /* +0x08 */
    int32_t unk0C, unk10;
    int32_t opt14;              /* +0x14 */
} R1LockArgs;
int  sub_001AA240(R1LockArgs *a);              /* create a lock, -1 on failure */
void r1_HeapReset(R1Heap *h);                  /* regargs: h=ECX */

/* 0x000471B0: set up a heap in the size bytes at h: returns 1 when size is
   0x80 or less; otherwise aligns the first block to 64 bytes past the
   header, clears both lists, records the 64-aligned usable size, creates
   the heap's lock (hangs if that fails), resets the heap to one free block
   (0x00047160 takes h in ECX; written as an ordinary parameter) and
   returns 0. */
int r1_HeapSetup471B0(R1Heap *h, uint32_t size)
{
    R1LockArgs a;
    R1Blk *b;
    int id;
    if (size <= 0x80)
        return 1;
    b = (R1Blk *)(((uintptr_t)h + 0x7F) & ~0x3F);
    h->first = b;
    h->cur = b;
    h->unk00 = 0;
    sub_0003D860(h->list0C);
    sub_0003D860(h->list1C);
    a.max08 = 1;
    a.count04 = 1;
    h->size = ((uintptr_t)h - (uintptr_t)h->first + size) & ~0x3F;
    a.opt14 = 0;
    id = sub_001AA240(&a);
    h->lock30 = id;
    if (id == -1) for (;;) ;
    r1_HeapReset(h);
    return 0;
}
