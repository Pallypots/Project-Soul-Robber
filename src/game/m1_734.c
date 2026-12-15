/* Area m1, file 734: draw one font glyph (0x00038380). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Glyph734 { uint16_t page; uint16_t u, v, w, h; } M1Glyph734;   /* 10 bytes */
typedef struct M1Font734 {
    M1Glyph734  *first;         /* +0x00 glyphs below count */
    M1Glyph734 **pages;         /* +0x04 256-glyph pages above */
    uint16_t     count;         /* +0x08 */
} M1Font734;
typedef struct M1Blit734 {      /* as R4gBlitRect (r4g_16.c) */
    float color00[3];
    float alpha0C;
    float dst10[2];
    float src18[2];
    float dstEnd20[2];
    float srcEnd28[2];
    float z30;
} M1Blit734;

extern M1Font734 *a3c_paged3DA314;
extern int32_t    r1d_tex3DA2EC[];
extern uint32_t   a3c_g2C4464;      /* packed text colour */

void sub_001B9CA0(void *pkt, int tex);
void sub_001A69C0(int32_t a, int32_t b);
void r4g_BlitRect1A5990(M1Blit734 *r);

/* 0x00038380: draws glyph code at (x, y, depth z) scaled by (sx, sy)
   in the current text colour; with centre set, x is first moved back
   by half the glyph (around a 24-unit cell). Stores the advance (the
   scaled width, or 24 * sx when centred) in *adv; returns pkt. */
void *m1_DrawGlyph038380(void *pkt, int16_t x, int16_t y, int16_t z, int16_t *adv,
                         int unused, float sx, float sy, uint16_t code, int centre)
{
    M1Font734 *f = a3c_paged3DA314;
    M1Glyph734 *tbl, *g;
    volatile int c = code;      /* keeps the signed glyph-range compare */
    float u0, v0, w, h, a;
    int16_t ws, hs;
    M1Blit734 r;

    if (c < f->count)
        tbl = f->first;
    else {
        tbl = f->pages[(c >> 8) - f->count];
        c &= 0xFF;
    }
    g = &tbl[c];
    u0 = (float)g->u;
    v0 = (float)g->v;
    w = (float)g->w;
    h = (float)g->h;
    ws = (int16_t)_mm_cvtt_ss2si(_mm_set_ss(w * sx));      /* cvttss2si, not _ftol */
    hs = (int16_t)_mm_cvtt_ss2si(_mm_set_ss(h * sy));
    if (centre)
        x = (int16_t)(int)(((double)(sx * 24.0f) - (double)ws) * 0.5 + (double)x);
    sub_001B9CA0(pkt, r1d_tex3DA2EC[g->page]);
    sub_001A69C0(0x44, 0);
    r.color00[0] = (float)(int)(a3c_g2C4464 >> 26);
    r.color00[1] = (float)(int)((a3c_g2C4464 >> 18) & 0x3F);
    r.color00[2] = (float)(int)((a3c_g2C4464 >> 10) & 0x3F);
    r.alpha0C = (float)(int)((a3c_g2C4464 >> 1) & 0x7F);
    r.dst10[0] = (float)x * 1.25f;
    r.dst10[1] = (float)(y + 0x10);
    r.z30 = (float)z;
    r.src18[0] = u0 * 16.0f;
    r.src18[1] = v0 * 16.0f;
    r.dstEnd20[0] = (float)(x + ws) * 1.25f;
    r.dstEnd20[1] = (float)(hs + y + 0x10);
    r.srcEnd28[0] = (u0 + w) * 16.0f;
    r.srcEnd28[1] = (v0 + h) * 16.0f;
    r4g_BlitRect1A5990(&r);
    if (centre)
        a = sx * 24.0f;
    else
        a = sx * 0.0f + (float)ws;
    if (adv)
        *adv = (int16_t)_mm_cvtt_ss2si(_mm_set_ss(a));
    return pkt;
}

/* 0x000380A0: as 0x00038380 with colour col (7-bit fields, tinted by the
   text colour unless it is -1; RGB halved). Draws glyph code at (x, y, depth z) scaled by (sx, sy)
   in the current text colour; with centre set, x is first moved back
   by half the glyph (around a 24-unit cell). Stores the advance (the
   scaled width, or 24 * sx when centred) in *adv; returns pkt. */
void *m1_DrawGlyphC0380A0(void *pkt, int16_t x, int16_t y, int16_t z, int16_t *adv,
                         uint32_t col, float sx, float sy, uint16_t code, int centre)
{
    M1Font734 *f = a3c_paged3DA314;
    M1Glyph734 *tbl, *g;
    volatile int c = code;      /* keeps the signed glyph-range compare */
    float u0, v0, w, h, a;
    int16_t ws, hs;
    M1Blit734 r;
    int cr, cg, cb, ca, t;
    volatile int ta;            /* unknown sign for the fix-up test */
    double d;

    if (c < f->count)
        tbl = f->first;
    else {
        tbl = f->pages[(c >> 8) - f->count];
        c &= 0xFF;
    }
    g = &tbl[c];
    u0 = (float)g->u;
    v0 = (float)g->v;
    w = (float)g->w;
    h = (float)g->h;
    ws = (int16_t)_mm_cvtt_ss2si(_mm_set_ss(w * sx));      /* cvttss2si, not _ftol */
    hs = (int16_t)_mm_cvtt_ss2si(_mm_set_ss(h * sy));
    if (centre)
        x = (int16_t)(int)(((double)(sx * 24.0f) - (double)ws) * 0.5 + (double)x);
    sub_001B9CA0(pkt, r1d_tex3DA2EC[g->page]);
    sub_001A69C0(0x44, 0);
    cr = (int)(col >> 25);
    cg = (int)((col >> 17) & 0x7F);
    cb = (int)((col >> 9) & 0x7F);
    ca = (int)((col >> 1) & 0x7F);
    t = (int32_t)a3c_g2C4464;
    if (t != -1) {
        cr = _mm_cvtt_ss2si(_mm_set_ss((float)((const volatile uint8_t *)&a3c_g2C4464)[3] * (float)cr * 0.003921569f));
        cg = _mm_cvtt_ss2si(_mm_set_ss((float)((const volatile uint8_t *)&a3c_g2C4464)[2] * (float)cg * 0.003921569f));
        cb = _mm_cvtt_ss2si(_mm_set_ss((float)((t >> 8) & 0xFF) * (float)cb * 0.003921569f));
        ta = t & 0xFF;
        d = (double)ta;
        if (ta < 0)
            d += 4294967296.0f;     /* unsigned fix-up, spelled out like the original */
        ca = (int)(d * ca * 0.003921569f);
    }
    r.color00[0] = (float)(cr / 2);
    r.color00[1] = (float)(cg / 2);
    r.color00[2] = (float)(cb / 2);
    r.alpha0C = (float)ca;
    r.dst10[0] = (float)x * 1.25f;
    r.dst10[1] = (float)(y + 0x10);
    r.z30 = (float)z;
    r.src18[0] = u0 * 16.0f;
    r.src18[1] = v0 * 16.0f;
    r.dstEnd20[0] = (float)(x + ws) * 1.25f;
    r.dstEnd20[1] = (float)(hs + y + 0x10);
    r.srcEnd28[0] = (u0 + w) * 16.0f;
    r.srcEnd28[1] = (v0 + h) * 16.0f;
    r4g_BlitRect1A5990(&r);
    if (centre)
        a = sx * 24.0f;
    else
        a = sx * 0.0f + (float)ws;
    if (adv)
        *adv = (int16_t)_mm_cvtt_ss2si(_mm_set_ss(a));
    return pkt;
}
