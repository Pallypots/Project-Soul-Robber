/* Area a1a, file 7: copy records out of the aligned pool (0x001A2020). Names inferred. */
#include <stdint.h>
#include <intrin.h>

typedef struct A1aPoolOwner { uint8_t unk00[0x80]; uint8_t *rec80; } A1aPoolOwner;

extern A1aPoolOwner a1a_poolOwner404BF0;
/* 0x00406D0F: the operand the original rounds down to 8 KB to find the pool
   (Hypothesis: a pool at 0x00404D10 rounded up as (p + 0x1FFF) & ~0x1FFF). */
extern uint8_t a1a_poolRound406D0F[];

/* 0x001A2020: copies n 16-byte records from owner->rec80 to dst when the
   owner is the pool owner, n*16 fits 0x4000 and the source lies inside
   the 16 KB pool. */
void a1a_PoolCopy1A2020(A1aPoolOwner *o, void *dst, int n)
{
    int bytes = n << 4;
    uintptr_t base;
    uint8_t *src;

    if (bytes > 0x4000 || o != &a1a_poolOwner404BF0)
        return;
    base = (uintptr_t)a1a_poolRound406D0F & 0xFFFFE000;
    src = o->rec80;
    if ((uintptr_t)src < base || (uintptr_t)src >= base + 0x4000 || !src)
        return;
    if (dst && n > 0) {
        volatile unsigned vb = bytes;   /* the original's inline memcpy does not know bytes % 4 == 0 */
        unsigned c = vb, w = c >> 2;
        __movsd((unsigned long *)dst, (unsigned long *)src, w);
        __movsb((unsigned char *)((unsigned long *)dst + w), (unsigned char *)((unsigned long *)src + w), c & 3);
    }
}
