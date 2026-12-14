/* Area r1h, group 22: screen-filter channel setup 0x00039B50. Names inferred. */
#include "r1h.h"

void sub_00012010(R1hSpr *s, int k);        /* sprite template init */
void r1b_StateDefaults(R1hStPkt *s);         /* 0x00012110 */
int  m1_OverlayMake1A4220(int n);
void sub_000397A0(int ch);                   /* regargs: ch=ECX */
void m1_FadeColour39660(int ch);             /* regargs: ch=EAX */
void r6d_TexHeaderInit(R1hFilt *f, void *src, int w, int h);
extern void *r1h_texSrc2C452C;               /* 0x002C452C channel 0 source */
extern void *r1h_texSrc2C4534;               /* 0x002C4534 channel 1 source */

typedef struct R1hTex22 { uint8_t u00[0x28]; uint64_t q28; uint8_t u30[0x18]; uint64_t q48; } R1hTex22;

/* Screen corner offset (0xF000 minus the size, even) and the packet origin
   (-0x7FF9 minus eight times the size, rounded to 16). */
#define R1H_OFS(v)  ((f000 - (v)) & 0xFFFE)
/* the two sprites of a pair, addressed from the walk pointer each time */
#define S1 ((volatile R1hSpr *)(w1 - 0x84))
#define S2 ((volatile R1hSpr *)(w1 + 0x47C))
#define R1H_ORG(v)  ((0xFFFF8007u - (v) * 8) & 0xFFFFFFF0u)

/* 0x00039B50: set up screen-filter channel ch: overlay textures, the
   channel texture (from the per-channel source for channels 0/1), the
   texture register (colour component off, mode 5), its size, the blend
   sprite (alpha 0x48 for channel 0, 0x42 for 1), four state packets with
   the channel grey level, the final state packet, and eight pairs of
   one-texel-offset sprites at alpha 0x40. */
void r1h_FiltSetup39B50(int ch)
{
    R1hFilt *f;
    R1hChan *c;
    R1hTex22 *t;
    R1hSpr *s;
    R1hStPkt *st;
    uint8_t *volatile wp;
    uint32_t x, y;
    int k;
    uint32_t volatile org = 0xFFFF8007u;   /* packet origin base, kept 32-bit */
    int volatile eight = 8;                /* keeps the sprite loop rolled */
    uint32_t volatile f000 = 0xF000;       /* screen offset base, not folded into the *8 */
    uint32_t volatile vi;
    uint32_t volatile t32;                 /* corner kept as a 32-bit value */                  /* state index, shifted each time */

    m1_OverlayMake1A4220(ch);
    sub_000397A0(ch);
    m1_FadeColour39660(ch);
    f = &r1h_filt3DA500[ch];
    c = &r1e_chan3DA4A8[ch];
    if (ch == 0)
        r6d_TexHeaderInit(f, r1h_texSrc2C452C, 0x80, 0x80);
    else if (ch == 1)
        r6d_TexHeaderInit(f, r1h_texSrc2C4534, 0x80, 0x80);
    f->tex = 0;
    t = (R1hTex22 *)sub_001B9650(0);
    t->q48 = 5;
    t->q28 &= ~0x400000000ull;
    t = (R1hTex22 *)sub_001B9650(0);
    f->texW = (uint32_t)(t->q28 >> 5) & 0x1FF;
    f->texH = (uint32_t)(t->q28 >> 5) & 0x1FF;
    f->u1444 = 1;
    if (ch == 0)
        f->mode = 0;
    else if (ch == 1)
        f->mode = 1;

    s = &f->s1280;
    sub_00012010(s, 0);
    {
    volatile R1hSpr *volatile vs = s;
    if (*(volatile int *)&ch == 0) {   /* re-read: no threading across the call */
        vs->ent[0].lo = 0x48;
        vs->ent[0].hi = 0;
    } else if (*(volatile int *)&ch == 1) {
        vs->ent[0].lo = 0x42;
        vs->ent[0].hi = 0;
    }
    vs->ent[2].lo = 0x31001;
    vs->ent[2].hi = 0;
    vs->w84[0] = 0;
    vs->w84[1] = 0;
    vs->w84[4] = (uint16_t)(((uint16_t)c->w - 1) << 4);
    x = R1H_OFS(a3c_w3DA4A0);
    vs->b = 0x80;
    vs->w84[5] = (uint16_t)(((uint16_t)c->h - 1) << 4);
    vs->w84[2] = (uint16_t)(x * 8);
    y = R1H_OFS(a3c_h3DCDA4);
    vs->w84[3] = (uint16_t)(y * 8);
    vs->w84[6] = (uint16_t)(x * 8 + 0x1FF0);
    vs->w84[7] = (uint16_t)(y * 8 + 0xFF8);
    vs->g = 0x80;
    vs->r = 0x80;
    vs->a = 0x80;
    }

    /* walk pointers biased like the original (+0x32 into each state packet,
       +0x84 into each sprite) */
    wp = (uint8_t *)f + 0x1352;
    for (vi = 0; vi < 4; vi++) {
        uint8_t *w0 = wp;
        r1b_StateDefaults((R1hStPkt *)(w0 - 0x32));
        *(volatile uint16_t *)(w0 - 2) = (uint16_t)((org - a3c_w3DA4A0 * 8 & 0xFFFFFFF0u) + (vi << 9));
        *(volatile uint16_t *)w0 = (uint16_t)(org - a3c_h3DCDA4 * 8 & 0xFFFFFFF0u);
        *(volatile uint16_t *)(w0 + 2) = 0x200;
        *(volatile uint16_t *)(w0 + 4) = (uint16_t)((uint16_t)c->h << 5);
        *(volatile uint32_t *)(w0 - 0x2A) = 0x42;
        *(volatile uint32_t *)(w0 - 0x26) = 0;
        *(volatile uint8_t *)(w0 - 0x11) = c->grey;
        *(volatile uint8_t *)(w0 - 0x10) = c->grey;
        *(volatile uint8_t *)(w0 - 0xF) = c->grey;
        *(volatile uint8_t *)(w0 - 0xE) = 0x80;
        wp = w0 + sizeof(R1hStPkt);
    }
    st = (R1hStPkt *)f->u1400;
    r1b_StateDefaults(st);
    {
        volatile uint8_t *volatile v = (volatile uint8_t *)st;
        *(volatile uint16_t *)(v + 0x30) = (uint16_t)(org - a3c_w3DA4A0 * 8 & 0xFFFFFFF0u);
        *(volatile uint16_t *)(v + 0x32) = (uint16_t)(org - a3c_h3DCDA4 * 8 & 0xFFFFFFF0u);
        *(volatile uint16_t *)(v + 0x34) = (uint16_t)((uint16_t)c->w << 4);
        *(volatile uint16_t *)(v + 0x36) = (uint16_t)((uint16_t)c->h << 5);
        *(volatile uint32_t *)(v + 8) = 0x42;
        *(volatile uint32_t *)(v + 0xC) = 0;
        v[0x21] = 0x80;
        v[0x22] = 0x80;
        v[0x23] = 0x80;
        v[0x24] = 0x18;
    }
    wp = (uint8_t *)f + 0x184;
    for (k = eight; k != 0; k--) {
        uint8_t *w1 = wp;
        sub_00012010((R1hSpr *)(w1 - 0x84), 0);
        S1->ent[0].hi = 0;
        S1->w84[1] = 0;
        S1->b = 0x80;
        S1->w84[4] = (uint16_t)(((uint16_t)c->w - 1) << 4);
        S1->g = 0x80;
        S1->r = 0x80;
        S1->ent[0].lo = 0x44;
        S1->w84[5] = (uint16_t)(((uint16_t)c->h - 1) << 4);
        x = R1H_OFS(a3c_w3DA4A0);
        S1->w84[2] = (uint16_t)(x * 8);
        y = R1H_OFS(a3c_h3DCDA4);
        S1->w84[3] = (uint16_t)(y * 8);
        S1->w84[0] = 0x10;
        t32 = (y + (uint16_t)((uint16_t)c->h - 1) * 2) * 8 - 8;
        S1->w84[7] = (uint16_t)t32;
        S1->a = 0x40;
        t32 = x + (uint16_t)c->w * 2 - 4;
        S1->w84[6] = (uint16_t)(t32 * 8);

        sub_00012010((R1hSpr *)(w1 + 0x47C), 0);
        S2->ent[0].hi = 0;
        S2->w84[0] = 0;
        S2->w84[4] = (uint16_t)(((uint16_t)c->w - 2) << 4);
        S2->ent[0].lo = 0x44;
        S2->w84[1] = 0x10;
        S2->w84[5] = (uint16_t)(((uint16_t)c->h - 1) << 4);
        x = R1H_OFS(a3c_w3DA4A0);
        S2->w84[2] = (uint16_t)(x * 8);
        y = R1H_OFS(a3c_h3DCDA4);
        S2->w84[3] = (uint16_t)(y * 8);
        S2->w84[6] = (uint16_t)((x + (uint16_t)((uint16_t)c->w - 2) * 2) * 8);
        t32 = (y + (uint16_t)((uint16_t)c->h - 1) * 2) * 8 - 8;
        S2->w84[7] = (uint16_t)t32;
        S2->b = 0x80;
        S2->g = 0x80;
        S2->r = 0x80;
        S2->a = 0x40;
        wp = w1 + sizeof(R1hSpr);
    }
}
