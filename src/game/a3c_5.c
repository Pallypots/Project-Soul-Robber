/* Area a3c, file 5: packet emit at 0x00038AD0. Names inferred. */
#include "a3c.h"

/* 0x00038AD0: write a header quad (count+1 | 0x1000000000008000, tag 0xE), a tag quad, then the
   queued quads of s; empty the queue and return the next free quad.
   regargs: p=ECX s=ESI */
__declspec(noinline) A3cQuad *a3c_PktEmit(A3cQuad *p, A3cPktSrc *s)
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

A3cQuad *sub_00038B50(A3cPktSrc *s, A3cQuad *out);  /* regarg ECX = s */

/* 0x00038C50: start a packet in buf: an open quad, the cursor after it, then
   pick the loop chunk and register mode for primitive kind (mode & 7), set
   the kind into tag10, emit the header and the first tag. */
void a3c_PktBegin(A3cQuad *buf, uint32_t mode, int32_t arg)
{
    A3cPktSrc *s;
    buf->f00 = 0x10000000;
    buf->f04 = 0;
    buf->f08 = 0;
    buf->f0C = 0x11000000;
    buf++;
    a3c_pkt3DA320.cur00 = buf;
    buf++;
    mode &= 7;
    switch (mode) {
    case 0: a3c_pkt3DA320.chunk178 = 1; a3c_pkt3DA320.i17C = 0; break;
    case 1: case 6: a3c_pkt3DA320.chunk178 = 2; a3c_pkt3DA320.i17C = 0; break;
    case 2: case 5: a3c_pkt3DA320.chunk178 = 1; a3c_pkt3DA320.i17C = 1; break;
    case 3: a3c_pkt3DA320.chunk178 = 3; a3c_pkt3DA320.i17C = 0; break;
    case 4: a3c_pkt3DA320.chunk178 = 1; a3c_pkt3DA320.i17C = 2; break;
    }
    s = &a3c_pkt3DA320;
    s->tag10 = (s->tag10 & ~7) | mode;
    s->i0C = arg;
    s->end04 = sub_00038B50(s, a3c_PktEmit(buf, s));
}
