/* Area a3c, file 5: packet emit at 0x00038AD0. Names inferred. */
#include "a3c.h"

/* 0x00038AD0: write a header quad (count+1 | 0x1000000000008000, tag 0xE), a tag quad, then the
   queued quads of s; empty the queue and return the next free quad.
   regargs: p=ECX s=ESI */
A3cQuad *a3c_PktEmit(A3cQuad *p, A3cPktSrc *s)
{
    int i;
    int64_t h;
    p->f08 = 0xE;
    p->f0C = 0;
    h = (int64_t)(s->count70 + 1);
    p->f00 = (int32_t)h | 0x8000;
    p->f04 = (int32_t)(h >> 32) | 0x10000000;
    p++;
    p->f08 = 0;
    p->f0C = 0;
    p->f00 = s->tag10;
    p->f04 = 0;
    p++;
    for (i = 0; i < s->count70; i++, p++) {
        p->f0C = s->q78[i].f0C;
        p->f08 = s->q78[i].f08;
        p->f04 = s->q78[i].f04;
        p->f00 = s->q78[i].f00;
    }
    s->count70 = 0;
    return p;
}
