/* Area m1, file 495: banner sprite row draw at 0x6DC00. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Spr495 { float x0, y4; uint8_t unk08[0x14]; float sx1C, sy20; uint8_t unk24[0x68]; uint32_t col8C; uint8_t unk90[0xC]; } M1Spr495;   /* 0x9C */
extern uint8_t r6i_alpha42AC84;
extern M1Spr495 m1_banner42AE5C[5];
void *m1_TextDraw017C00(void *dl, void *spr);
void  r1i_SeqPlayUpdate(void *spr);

/* 0x6DC00: if the global alpha is non-zero, place all five banner sprites at (x, y), tint them and draw them.
   regargs: dl=EAX */
void *m1_BannerDraw06DC00(void *dl, float x, float y)
{
    M1Spr495 *s;
    if (r6i_alpha42AC84 == 0)
        return dl;
    s = m1_banner42AE5C;
    do {
        s->x0 = x;
        s->y4 = y;
        s->col8C = ((uint32_t)r6i_alpha42AC84 << 24) + 0x808080;
        dl = m1_TextDraw017C00(dl, s);
        r1i_SeqPlayUpdate(s);
        s++;
    } while ((intptr_t)s < (intptr_t)(m1_banner42AE5C + 5));   /* signed pointer compare (jl) */
    return dl;
}

typedef struct M1Gauge495 {
    uint8_t  flags00;                 /* 0x3F4B18: bit 0 = shown */
    uint8_t  unk01[3];
    int32_t  queue04[4];              /* 0x3F4B1C: pending gauge events */
    int32_t  state14;                 /* 0x3F4B2C */
    float    t18;                     /* 0x3F4B30 drop timer */
    uint8_t  alpha1C;                 /* 0x3F4B34 */
    uint8_t  unk1D[0x20 - 0x1D];
    float    spread20;                /* 0x3F4B38 */
    M1Spr495 spr24[3];                /* 0x3F4B3C: centre, right, left */
} M1Gauge495;
extern M1Gauge495 m1_gauge3F4B18;
void sub_000150B0(void *spr, int frame);

/* 0xE8110: draw the gauge: centre sprite (frame 4) at (0, 12), the two side sprites at (+/-spread*-4.48, 88),
   all tinted by the gauge alpha.  regargs: dl=EAX */
__declspec(noinline) void *m1_GaugeDraw0E8110(void *dl)
{
    M1Gauge495 *g = &m1_gauge3F4B18;
    if (!(g->flags00 & 1))
        return dl;
    g->spr24[0].x0 = 0.0f;
    g->spr24[0].y4 = 12.0f;
    g->spr24[0].col8C = ((uint32_t)g->alpha1C << 24) + 0x808080;
    sub_000150B0(&g->spr24[0], 4);
    dl = m1_TextDraw017C00(dl, &g->spr24[0]);
    g->spr24[1].x0 = g->spread20 * -4.48f;
    g->spr24[1].y4 = 88.0f;
    g->spr24[1].col8C = ((uint32_t)g->alpha1C << 24) + 0x808080;
    dl = m1_TextDraw017C00(dl, &g->spr24[1]);
    g->spr24[2].x0 = 0.0f - g->spread20 * -4.48f;
    g->spr24[2].y4 = 88.0f;
    g->spr24[2].col8C = ((uint32_t)g->alpha1C << 24) + 0x808080;
    dl = m1_TextDraw017C00(dl, &g->spr24[2]);
    r1i_SeqPlayUpdate(&g->spr24[1]);
    r1i_SeqPlayUpdate(&g->spr24[2]);
    return dl;
}

extern int32_t m1_state3F57BC;
int   sub_00023BF0(void);
void *sub_000E7640(void *dl);
void *sub_000E7990(void *dl);
void *sub_000E7A20(void *dl);
void *m1_ItemCounterE7F50(void *dl);          /* regargs: dl=EAX */

void *m1_CaptionDraw0E7EB0(void *dl);
void *m1_MarksDraw0E8080(void *dl);           /* 0xE8080 r2_ApplyFades, regargs: dl=EAX */

/* 0xE99A0: in state 10000, when 0x23BF0 allows it, draw the gauge and the other HUD parts in order. */
void *m1_HudDraw0E99A0(void *dl)
{
    if (m1_state3F57BC != 10000)
        return dl;
    if (!sub_00023BF0())
        return dl;
    dl = m1_GaugeDraw0E8110(dl);
    dl = sub_000E7A20(sub_000E7990(sub_000E7640(dl)));
    dl = m1_CaptionDraw0E7EB0(dl);
    dl = m1_MarksDraw0E8080(dl);
    return m1_ItemCounterE7F50(dl);
}

typedef struct M1Pulse495 {
    uint8_t  flags00;                 /* 0x3F47B4: bit 0 = shown */
    uint8_t  unk01[0x1C - 0x01];
    uint8_t  alpha1C;                 /* 0x3F47D0 */
    uint8_t  unk1D[0x20 - 0x1D];
    M1Spr495 spr20;                   /* 0x3F47D4 */
} M1Pulse495;
extern M1Pulse495 m1_capFlags3F47B4;

/* 0xE7EB0: draw the caption sprite (frame 2) at (0, -133), growing as it fades in: scale = 1 + (128 - alpha) * 0.0234375.
   regargs: dl=EAX */
__declspec(noinline) void *m1_CaptionDraw0E7EB0(void *dl)
{
    M1Pulse495 *c = &m1_capFlags3F47B4;
    float k;
    if (!(c->flags00 & 1))
        return dl;
    c->spr20.x0 = 0.0f;
    c->spr20.y4 = -133.0f;
    k = (float)(0x80 - c->alpha1C) * 0.0234375f + 1.0f;
    c->spr20.sy20 = k;
    c->spr20.sx1C = k;
    c->spr20.col8C = ((uint32_t)c->alpha1C << 24) + 0x808080;
    sub_000150B0(&c->spr20, 2);
    dl = m1_TextDraw017C00(dl, &c->spr20);
    r1i_SeqPlayUpdate(&c->spr20);
    return dl;
}


extern float m1_dropCurve317E70[];
void sub_000720A0(float *t, int k);

/* 0xE9830: gauge drop animation: state 0 starts the timer at 6; state 1 counts it down, sets the centre
   sprite height from the curve, and at zero resets the height, pops the event queue and goes back to 0. */
void m1_GaugeDrop0E9830(void)
{
    M1Gauge495 *g = &m1_gauge3F4B18;
    float t;
    switch (g->state14) {
    case 0:
        g->t18 = 6.0f;
        g->state14 = 1;
        return;
    case 1:
        sub_000720A0(&g->t18, 0);
        t = g->t18;
        g->spr24[0].y4 = 0.0f - m1_dropCurve317E70[_mm_cvtt_ss2si(_mm_set_ss(t))];
        if (t <= 0.0f) {
            g->spr24[0].y4 = 0.0f;
            g->queue04[0] = g->queue04[1];
            g->queue04[1] = g->queue04[2];
            g->queue04[2] = g->queue04[3];
            g->queue04[3] = 0;
            g->state14 = 0;
        }
        return;
    }
}
