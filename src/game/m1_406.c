/* Area m1, file 406: repeat the last packet loops. Names inferred. */
#include <intrin.h>
#include "m1_packet.h"

/* 0x38BF0: repeat the last `repeat` loops of stream s: emit a new tag at the write position
   and copy the previous repeat * n 16-byte entries after it; the left count grows and the
   total shrinks by repeat. Stream in EBX; written as an ordinary parameter. */
void m1_PackRepeat038BF0(M1PackStream *s)
{
    uint32_t bytes = s->n * s->repeat * 16;
    const uint8_t *src = s->cur - bytes;
    uint8_t *dst;
    uint32_t volatile nb;   /* volatile: cl knows bytes is a multiple of 16 and would drop the byte tail */
    s->left += s->repeat;
    dst = (uint8_t *)m1_PackTag38B50(s, s->cur);
    s->cur = dst;
    nb = bytes;
    __movsd((unsigned long *)dst, (const unsigned long *)src, nb >> 2);
    __movsb(dst + (nb - (nb & 3)), src + (nb - (nb & 3)), nb & 3);   /* continue after the dword copy */
    s->cur += bytes;
    s->total -= s->repeat;
}
