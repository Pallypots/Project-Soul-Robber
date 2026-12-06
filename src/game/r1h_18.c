/* Area r1h, group 18: screen-filter base pass 0x00039440. Names inferred. */
#include "r1h.h"

/* sub_00012300 takes its two 64-bit operands as (low, high) 32-bit pairs. */
#define R1H_LO(q) ((int)(uint32_t)(q))
#define R1H_HI(q) ((int)(uint32_t)((q) >> 32))

void sub_00012010(R1hSpr *s, int k);    /* sprite template init */

/* volatile 16-bit store: keeps each word store (cl pairs them into dwords) */
#define W(s, k) (*(volatile uint16_t *)&(s)->w84[k])

/* 0x00039440: append channel ch's base pass to the GS packet p: frame,
   test and z registers, the channel texture, one full-screen sprite (screen
   offset 0xF000 minus the screen size, channel 0 size and grey), then the
   four state packets in channel 0's colour. Returns the new packet end.
   regargs: ch=EAX. */
uint32_t *r1h_FiltDrawBase(uint32_t *p, int ch)
{
    R1hFilt *f = &r1h_filt3DA500[ch];
    R1hFrame *fr;
    R1hTex *t;
    R1hSpr *s;
    uint32_t v, *q0;
    volatile uint32_t x, y, e;  /* keep the -2 and the shift by 3 as written */
    volatile uint32_t base;     /* keeps 0xF000 (cl folds it to -0x1000 under the mask) */
    uint64_t q;
    uint8_t c;
    int i;

    r1h_Nop102FA0(ch);
    fr = sub_001BB230();
    v = sub_001BB240(fr->c, fr->a, fr->b);
    q = v | ((uint64_t)(fr->c | 0x100) << 24);
    p = sub_00012300(p, 0x4E, 0, R1H_LO(q), R1H_HI(q));
    p = sub_00012300(p, 0x42, 0, 0x44, 0);
    q = ((uint64_t)r1h_zbuf3DCDA0 << 32) | 0x7000;
    p = sub_00012300(p, 0x18, 0, R1H_LO(q), R1H_HI(q));
    p = sub_00012300(p, 0x3F, 0, 0, 0);
    t = (R1hTex *)sub_001B9650(f->tex);
    q = (uint64_t)(((uint32_t)t->q28 & 0x3FE0) | 0x400000) >> 5;
    q0 = sub_00012300(p, 0x4C, 0, R1H_LO(q), R1H_HI(q));
    s = &f->s1000;
    sub_00012010(s, -1);
    W(s, 0) = 0;
    W(s, 1) = 0;
    W(s, 4) = 0x1FF0;
    base = 0xF000;
    x = (base - a3c_w3DA4A0) & 0xFFFE;
    W(s, 2) = (uint16_t)(x * 8);
    y = (base - a3c_h3DCDA4) & 0xFFFE;
    W(s, 3) = (uint16_t)(y * 8);
    e = x + r1e_chan3DA4A8[0].w * 2 - 2;
    W(s, 6) = (uint16_t)(e << 3);
    W(s, 7) = (uint16_t)((y + r1e_chan3DA4A8[0].h * 2) * 8 - 8);
    s->ent[2].hi = 0;
    s->ent[0].hi = 0;
    c = r1e_chan3DA4A8[0].col08;
    W(s, 5) = 0xFF0;
    s->ent[2].lo = 0x3000D;
    s->ent[0].lo = 0x44;
    s->b = c;
    s->g = c;
    s->r = c;
    s->a = 0x80;
    p = sub_00012360(q0, s);
    p = sub_00012300(p, 0x3F, 0, 0, 0);
    q = (uint64_t)(((uint32_t)t->q28 & 0x3FE0) | 0x400000) >> 5;
    p = sub_00012300(p, 0x4C, 0, R1H_LO(q), R1H_HI(q));
    for (i = 0; i < 4; i++) {
        c = r1e_chan3DA4A8[0].grey;
        f->st[i].r = c;
        f->st[i].g = c;
        f->st[i].b = c;
        f->st[i].a = 0x80;
        p = sub_000125A0(p, &f->st[i]);
    }
    return p;
}
