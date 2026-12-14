/* Area r4, file 33: vertex stream DMA chain (0x001B2B20). Names inferred. */
#include "r4.h"

void r4_GifTagSet(void *tag, uint32_t prim, uint32_t n);

/* 0x001B2B20: append to the DMA chain at *pp the packet for n vertices of
   primitive prim (EAX input): a header (CNT tag with two GIF tags, the second
   for the same primitive with bit 1 cleared and bits 0/2 set), then one REF
   tag per vertex stream reading from *addr: positions always, plus streams
   1-3 when flags bits 0-2 are set, each unpacked to VU address 2..5. Streams
   are stride*16 bytes apart (stride EDX input); ends with an END tag and
   advances *addr by n quadwords. */
void r4_VtxChain1B2B20(uint32_t **pp, uint32_t *addr, uint32_t n, uint8_t flags,
                       uint32_t prim, int stride)
{
    uint32_t *p = *pp;
    uint32_t a = *addr;
    uint32_t tag = n | 0x30000000;
    uint32_t unpack = n << 16;
    int step = stride * 4;

    p[0] = 0x10000002;
    p[1] = 0;
    p[2] = 0x1000101;
    p[3] = 0x6C028000;
    r4_GifTagSet(p + 4, prim, n);
    r4_GifTagSet(p + 8, (prim & ~2u) | 5, 0);
    p += 12;
    p[0] = tag;
    p[1] = a;
    p[3] = unpack | 0x6C008002;
    step <<= 2;
    a += step;
    p[2] = 0x1000104;
    p += 4;
    if (flags & 1) {
        p[0] = tag;
        p[3] = unpack | 0x6C008003;
        p[1] = a;
        p[2] = 0;
        p += 4;
        a += step;
    }
    if (flags & 2) {
        p[0] = tag;
        p[3] = unpack | 0x6C008004;
        p[1] = a;
        p[2] = 0;
        p += 4;
        a += step;
    }
    if (flags & 4) {
        p[0] = tag;
        p[1] = a;
        p[2] = 0;
        p[3] = unpack | 0x6C008005;
        p += 4;
    }
    p[1] = 0;
    p[2] = 0;
    p[0] = 0x10000000;
    p[3] = 0x17000000;
    *pp = p + 4;
    *addr += n << 4;
}
