/* Area r1h, group 28: screen-filter scaled pass 0x000390E0. Names inferred.
   Same packet layout as the base pass in r1h_18.c (0x00039440). */
#include "r1h.h"

/* sub_00012300 takes its two 64-bit operands as (low, high) 32-bit pairs. */
#define R1H_LO(q) ((int)(uint32_t)(q))
#define R1H_HI(q) ((int)(uint32_t)((q) >> 32))

void sub_00012010(R1hSpr *s, int k);        /* sprite template init */
void sub_001A4650(int ch, R1hChan *c);      /* channel update */

/* volatile 16-bit store: keeps each word store (cl pairs them into dwords) */
#define W(s, k) (*(volatile uint16_t *)&(s)->w84[k])

/* 0x000390E0: append channel ch's scaled pass to the GS packet p: frame, test and z
   registers, the channel texture, the rectangle packet (grey, alpha from the channel
   unless a one-shot full alpha is pending), then for channel flags 2 and 1 a sprite
   that maps the 512 x 256 work area down by the channel size (UV step 512/w and
   256/h). Returns the new packet end. regargs: ch=EAX. */
uint32_t *r1h_FiltDrawScaled(uint32_t *p, int ch)
{
    R1hChan *c = &r1e_chan3DA4A8[ch];
    R1hFilt *f = &r1h_filt3DA500[ch];
    R1hFrame *fr;
    R1hTex *t;
    R1hSpr *s;
    R1hStPkt *st;
    uint32_t v;
    volatile uint32_t x, y;     /* keep the 0xF000 - size masks as written */
    volatile uint32_t base;
    uint64_t q;
    uint8_t k;
    int u, w;

    sub_001A4650(ch, c);
    u = (int)(512.0f / (float)(uint32_t)c->w);
    w = (int)(256.0f / (float)(uint32_t)c->h);
    fr = sub_001BB230();
    v = sub_001BB240(fr->c, fr->a, fr->b);
    q = v | ((uint64_t)(fr->c | 0x100) << 24);
    p = sub_00012300(p, 0x4E, 0, R1H_LO(q), R1H_HI(q));
    p = sub_00012300(p, 0x42, 0, 0x42, 0);
    q = ((uint64_t)r1h_zbuf3DCDA0 << 32) | 0x7000;
    p = sub_00012300(p, 0x18, 0, R1H_LO(q), R1H_HI(q));
    p = sub_00012300(p, 0x3F, 0, 0, 0);
    t = (R1hTex *)sub_001B9650(f->tex);
    q = (uint64_t)(((uint32_t)t->q28 & 0x3FE0) | 0x400000) >> 5;
    p = sub_00012300(p, 0x4C, 0, R1H_LO(q), R1H_HI(q));
    st = (R1hStPkt *)f->u1400;
    *(volatile uint8_t *)&st->r = 0x80;     /* separate byte stores like the original */
    *(volatile uint8_t *)&st->g = 0x80;
    *(volatile uint8_t *)&st->b = 0x80;
    if (f->u1444) {
        st->a = 0x80;
        f->u1444 = 0;
    } else {
        st->a = c->u11[3];
    }
    p = sub_000125A0(p, st);
    if (c->u11[7] & 2) {
        s = &f->s1000;
        sub_00012010(s, -1);
        W(s, 1) = (uint16_t)(w << 4);
        W(s, 0) = (uint16_t)(u << 4);
        base = 0xF000;
        x = (base - a3c_w3DA4A0) & 0xFFFE;
        W(s, 2) = (uint16_t)(x * 8);
        W(s, 5) = (uint16_t)((u - w + 0xFF) << 4);
        y = (base - a3c_h3DCDA4) & 0xFFFE;
        W(s, 3) = (uint16_t)(y * 8);
        W(s, 4) = 0x1FF0;
        s->ent[2].lo = 0x3080D;
        s->ent[0].lo = 0x44;
        s->a = 0x80;
        W(s, 6) = (uint16_t)((x + (uint16_t)(c->w - 2) * 2) << 3);
        W(s, 7) = (uint16_t)((y + (uint16_t)(c->h - 1) * 2) * 8 - 8);
        s->ent[2].hi = 0;
        s->ent[0].hi = 0;
        k = c->col08;
        s->b = k;
        s->g = k;
        s->r = k;
        p = sub_00012360(p, s);
    }
    if (c->u11[7] & 1) {
        s = (R1hSpr *)f->u10A0;         /* +0x10A0 */
        sub_00012010(s, -1);
        W(s, 0) = (uint16_t)(u << 4);
        W(s, 1) = (uint16_t)(w << 4);
        base = 0xF000;
        x = (base - a3c_w3DA4A0) & 0xFFFE;
        W(s, 2) = (uint16_t)(x * 8);
        y = (base - a3c_h3DCDA4) & 0xFFFE;
        W(s, 3) = (uint16_t)(y * 8);
        W(s, 4) = 0x1FF0;
        W(s, 5) = (uint16_t)((u - w + 0xFF) << 4);
        s->ent[2].lo = 0x30805;
        W(s, 6) = (uint16_t)((x + (uint16_t)(c->w - 2) * 2) << 3);
        s->ent[0].lo = 0x44;
        s->a = 0x80;
        W(s, 7) = (uint16_t)((y + (uint16_t)(c->h - 1) * 2) * 8 - 8);
        s->ent[2].hi = 0;
        s->ent[0].hi = 0;
        k = c->col08;
        s->b = k;
        s->g = k;
        s->r = k;
        p = sub_00012360(p, s);
    }
    return p;
}
