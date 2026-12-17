/* Area r1d: draw one 2D animation element (0x00015E10, r1d_22). Names inferred. */
#include <stdint.h>

typedef struct R1dKey22 {       /* 0x54-byte key frame */
    int32_t  tex00;             /* +0x00 texture slot */
    int32_t  i04;
    float    u0, v0, u1, v1;    /* +0x08 texel rectangle */
    float    px, py;            /* +0x18 pivot */
    float    w, h;              /* +0x20 half size */
    float    sx, sy;            /* +0x28 scale */
    float    rot;               /* +0x30 degrees */
    float    ox, oy;            /* +0x34 offset */
    float    sx2, sy2;          /* +0x3C second scale */
    float    rot2;              /* +0x44 */
    int32_t  blend48;           /* +0x48 */
    uint8_t  unk4C[4];
    uint8_t  col50[4];          /* +0x50 RGBA */
} R1dKey22;
typedef struct R1dBank22 { uint8_t unk00[0x1C]; R1dKey22 *keys; int32_t **tab; } R1dBank22;
typedef struct R1dTrack22 {
    float      x, y;            /* +0x00 */
    uint8_t    unk08[8];
    float      time10;          /* +0x10 */
    float      rot14;           /* +0x14 degrees */
    int32_t    z18;             /* +0x18 */
    float      sx1C, sy20;      /* +0x1C */
    uint8_t    flags24;         /* +0x24 0x10 flip x, 0x20 flip y, 0x40 bind texture */
    uint8_t    unk25[3];
    int32_t    tween28;         /* +0x28 */
    int32_t    seq2C, frame30;  /* +0x2C */
    float      len34, rate38;   /* +0x34 */
    R1dBank22 *bank3C;          /* +0x3C */
    int32_t    tex40[0x10];     /* +0x40 */
    int32_t    blend80;         /* +0x80 */
    int32_t    ease84;          /* +0x84 0 linear, 1 ease out, 2 ease in */
    uint8_t    unk88[4];
    uint32_t   col8C[4];        /* +0x8C RGBA scale per corner */
} R1dTrack22;
typedef struct R1dVtx22 { uint8_t col[4]; int16_t u, v, x, y; } R1dVtx22;
typedef struct R1dQuad22 {      /* GS packet 0x00404D10 */
    uint8_t  u00[2]; uint16_t w02; uint8_t u04[4]; uint32_t d08, d0C;
    uint8_t  u10[2]; uint16_t w12; uint8_t u14[4]; uint32_t d18, d1C;
    uint8_t  u20[2]; uint16_t w22; uint8_t u24[4]; uint32_t d28, d2C;
    uint8_t  u30[2]; uint16_t w32; uint8_t u34[4]; uint32_t d38, d3C;
    uint8_t  u40[2]; uint16_t w42; uint8_t u44[4]; uint32_t d48, d4C;
    uint8_t  u50[2]; uint16_t w52; uint8_t u54[4]; uint32_t d58, d5C;
    uint8_t  u60[2]; uint16_t w62; uint8_t u64[4]; uint32_t d68, d6C;
    uint8_t  u70[8]; uint32_t d78, d7C;
    int32_t  z80[4];
    R1dVtx22 vtx[4];
} R1dQuad22;
typedef struct R1dTexInfo22 { uint8_t unk00[0x28]; uint32_t r[10]; } R1dTexInfo22;

typedef union R1dScr22 {        /* 0x800-byte scratch slots at 0x00404D10 */
    R1dQuad22 q;
    R1dKey22  k;
    float     m[16];
    float     v[4][4];
    uint8_t   raw[0x800];
} R1dScr22;
extern R1dScr22 r1d_scr404D10[6];   /* quad, current key, matrix, scale, points, corners */
extern const float r1d_ident2804A0[16];
extern int32_t   r1d_g37B554;

float m1_Fmodf1A3F00(float x, float y);
float m1_Sinf1A3ED0(float x);
float m1_Cosf1A3EE0(float x);
void  sub_001ADA40(float *dst, const float *src);                       /* matrix copy */
void  sub_001AD7C0(float *dst, const float *a, const float *b);        /* matrix multiply */
void  sub_001AD910(float *dst, const float *m, float a);               /* rotate z */
void  sub_001AE010(float *dst, const float *m, const float *v);        /* translate */
void  m1_VecXform1AD9B0(float *dst, const float *m, const float *v);
void *sub_001B9CA0(void *pkt, int tex);
R1dTexInfo22 *sub_001B9650(int tex);
void *sub_00012710(void *pkt, R1dQuad22 *q);

#define Q r1d_scr404D10[0].q
#define G r1d_scr404D10[1].k
#define r1d_m405D10 r1d_scr404D10[2].m
#define r1d_m406510 r1d_scr404D10[3].m
#define r1d_m406D10 r1d_scr404D10[4].m
#define r1d_v407510 r1d_scr404D10[5].v
#define FTOL(e) ((int)(double)(e))

/* 0x00015E10: as 0x00015150 but with a colour scale per corner. Builds and emits the textured quad for key frame k of track
   t: tweens k toward the track's current key by the eased time (colour
   included), builds the pivot/scale/rotate/offset matrix, flips, places
   the four corners rotated about the track position, sets texel and
   colour, picks the blend mode and texture, and sends the packet. k comes
   in EAX; written as an ordinary parameter. */
void *r1d_DrawElemC015E10(R1dKey22 *k, void *pkt, R1dTrack22 *t)
{
    R1dKey22 *b;
    volatile int ta;
    double d;
    float f, r, sn, cs, w, h, csx, sny, ssx, csy;
    uint32_t c, rr, gg, bb, aa;
    int i, alpha;
    R1dTexInfo22 *ti;

    if (t->tween28) {
        switch (t->ease84) {
        case 2:
            ta = FTOL(t->time10 / t->rate38);
            d = (double)ta;
            if (ta < 0)
                d += 4294967296.0f;
            f = m1_Sinf1A3ED0((float)((d / t->len34 * 90.0f + 270.0f) * 0.017453292f)) + 1.0f;
            break;
        case 1:
            ta = FTOL(t->time10 / t->rate38);
            d = (double)ta;
            if (ta < 0)
                d += 4294967296.0f;
            f = m1_Sinf1A3ED0((float)(d / t->len34 * 90.0f * 0.017453292f));
            break;
        case 0:
            ta = FTOL(t->time10 / t->rate38);
            d = (double)ta;
            if (ta < 0)
                d += 4294967296.0f;
            f = (float)(d / t->len34);
            break;
        }
        b = &t->bank3C->keys[t->bank3C->tab[t->seq2C][t->frame30]];
        G.tex00 = k->tex00;
        G.i04 = k->i04;
        G.blend48 = k->blend48;
        G.u0 = (k->u0 - b->u0) * f + b->u0;
        G.v0 = (k->v0 - b->v0) * f + b->v0;
        G.u1 = (k->u1 - b->u1) * f + b->u1;
        G.v1 = (k->v1 - b->v1) * f + b->v1;
        G.px = (k->px - b->px) * f + b->px;
        G.py = (k->py - b->py) * f + b->py;
        G.w = (k->w - b->w) * f + b->w;
        G.h = (k->h - b->h) * f + b->h;
        G.sx = (k->sx - b->sx) * f + b->sx;
        G.sy = (k->sy - b->sy) * f + b->sy;
        G.rot = (k->rot - b->rot) * f + b->rot;
        G.ox = (k->ox - b->ox) * f + b->ox;
        G.oy = (k->oy - b->oy) * f + b->oy;
        G.sx2 = (k->sx2 - b->sx2) * f + b->sx2;
        G.sy2 = (k->sy2 - b->sy2) * f + b->sy2;
        G.rot2 = (k->rot2 - b->rot2) * f + b->rot2;
        c = FTOL((double)(int)(k->col50[3] - b->col50[3]) * f + (double)(int)b->col50[3]) << 8;
        c = (c | FTOL((double)(int)(k->col50[2] - b->col50[2]) * f + (double)(int)b->col50[2])) << 8;
        c = (c | FTOL((double)(int)(k->col50[1] - b->col50[1]) * f + (double)(int)b->col50[1])) << 8;
        *(uint32_t *)G.col50 = c | FTOL((double)(int)(k->col50[0] - b->col50[0]) * f + (double)(int)b->col50[0]);
    } else {
        G = *k;
    }
    G.ox -= G.px;
    G.oy -= G.py;
    sub_001ADA40(r1d_m405D10, r1d_ident2804A0);
    sub_001ADA40(r1d_m406510, r1d_m405D10);
    r1d_m406510[0] = G.sx;
    r1d_m406510[5] = G.sy;
    r1d_m406510[10] = 0.0f;
    r1d_m406510[15] = 0.0f;
    sub_001AD7C0(r1d_m405D10, r1d_m406510, r1d_m405D10);
    r = m1_Fmodf1A3F00(G.rot * 0.017453292f + 3.1415927f, 6.2831855f) - 3.1415927f;
    sub_001AD910(r1d_m405D10, r1d_m405D10, r);
    r1d_m406D10[0] = 0.0f - G.ox;
    r1d_m406D10[1] = G.oy;
    r1d_m406D10[2] = 0.0f;
    r1d_m406D10[3] = 0.0f;
    sub_001AE010(r1d_m405D10, r1d_m405D10, r1d_m406D10);
    r1d_m406510[0] = G.sx2;
    r1d_m406510[5] = G.sy2;
    r1d_m406510[10] = 0.0f;
    r1d_m406510[15] = 0.0f;
    sub_001AD7C0(r1d_m405D10, r1d_m406510, r1d_m405D10);
    r = m1_Fmodf1A3F00(G.rot2 * 0.017453292f + 3.1415927f, 6.2831855f) - 3.1415927f;
    sub_001AD910(r1d_m405D10, r1d_m405D10, r);
    r1d_m406D10[0] = G.ox;
    r1d_m406D10[1] = 0.0f - G.oy;
    r1d_m406D10[2] = 0.0f;
    r1d_m406D10[3] = 0.0f;
    sub_001AE010(r1d_m405D10, r1d_m405D10, r1d_m406D10);
    r1d_m406D10[0] = G.px;
    r1d_m406D10[1] = 0.0f - G.py;
    r1d_m406D10[2] = 0.0f;
    r1d_m406D10[3] = 1.0f;
    sub_001AE010(r1d_m405D10, r1d_m405D10, r1d_m406D10);
    if (t->flags24 & 0x10) {
        sub_001ADA40(r1d_m406D10, r1d_ident2804A0);
        r1d_m406D10[0] = -1.0f;
        sub_001AD7C0(r1d_m405D10, r1d_m406D10, r1d_m405D10);
        w = 0.0f - G.w;
    } else {
        w = G.w;
    }
    if (t->flags24 & 0x20) {
        sub_001ADA40(r1d_m406D10, r1d_ident2804A0);
        r1d_m406D10[5] = -1.0f;
        sub_001AD7C0(r1d_m405D10, r1d_m406D10, r1d_m405D10);
        h = 0.0f - G.h;
    } else {
        h = G.h;
    }
    r1d_m406D10[0] = 0.0f - w;
    r1d_m406D10[1] = 0.0f - h;
    r1d_m406D10[2] = 0.0f;
    r1d_m406D10[3] = 1.0f;
    r1d_m406D10[4] = w;
    r1d_m406D10[5] = 0.0f - h;
    r1d_m406D10[6] = 0.0f;
    r1d_m406D10[7] = 1.0f;
    r1d_m406D10[8] = 0.0f - w;
    r1d_m406D10[9] = h;
    r1d_m406D10[10] = 0.0f;
    r1d_m406D10[11] = 1.0f;
    r1d_m406D10[12] = w;
    r1d_m406D10[13] = h;
    r1d_m406D10[14] = 0.0f;
    r1d_m406D10[15] = 1.0f;
    for (i = 0; i < 4; i++)
        m1_VecXform1AD9B0(r1d_v407510[i], r1d_m405D10, r1d_scr404D10[4].v[i]);
    r = m1_Fmodf1A3F00(t->rot14 * 0.017453292f + 3.1415927f, 6.2831855f) - 3.1415927f;
    cs = m1_Cosf1A3EE0(r);
    sn = m1_Sinf1A3ED0(r);
    if (!(t->flags24 & 0x10)) {
        Q.vtx[2].u = Q.vtx[0].u = (int16_t)FTOL(G.u0 * 16.0f);
        Q.vtx[1].u = Q.vtx[3].u = (int16_t)FTOL(G.u1 * 16.0f);
    } else {
        Q.vtx[2].u = Q.vtx[0].u = (int16_t)FTOL(G.u1 * 16.0f);
        Q.vtx[1].u = Q.vtx[3].u = (int16_t)FTOL(G.u0 * 16.0f);
    }
    if (!(t->flags24 & 0x20)) {
        Q.vtx[1].v = Q.vtx[0].v = (int16_t)FTOL(G.v0 * 16.0f);
        Q.vtx[2].v = Q.vtx[3].v = (int16_t)FTOL(G.v1 * 16.0f);
    } else {
        Q.vtx[1].v = Q.vtx[0].v = (int16_t)FTOL(G.v1 * 16.0f);
        Q.vtx[2].v = Q.vtx[3].v = (int16_t)FTOL(G.v0 * 16.0f);
    }
    csx = cs * t->sx1C;
    ssx = sn * t->sx1C;
    csy = cs * t->sy20;
    sny = sn * t->sy20;
    Q.vtx[0].x = (int16_t)FTOL(((double)csx * r1d_v407510[0][0] - (double)sny * r1d_v407510[0][1] + t->x) * 16.0f + 32768.0f);
    Q.vtx[0].y = (int16_t)FTOL(((double)csy * r1d_v407510[0][1] + (double)ssx * r1d_v407510[0][0] + t->y) * 8.0f + 32768.0f);
    Q.vtx[1].x = (int16_t)FTOL(((double)csx * r1d_v407510[1][0] - (double)sny * r1d_v407510[1][1] + t->x) * 16.0f + 32768.0f);
    Q.vtx[1].y = (int16_t)FTOL(((double)csy * r1d_v407510[1][1] + (double)ssx * r1d_v407510[1][0] + t->y) * 8.0f + 32768.0f);
    Q.vtx[2].x = (int16_t)FTOL(((double)csx * r1d_v407510[2][0] - (double)sny * r1d_v407510[2][1] + t->x) * 16.0f + 32768.0f);
    Q.vtx[2].y = (int16_t)FTOL(((double)csy * r1d_v407510[2][1] + (double)ssx * r1d_v407510[2][0] + t->y) * 8.0f + 32768.0f);
    Q.vtx[3].x = (int16_t)FTOL(((double)csx * r1d_v407510[3][0] - (double)sny * r1d_v407510[3][1] + t->x) * 16.0f + 32768.0f);
    Q.vtx[3].y = (int16_t)FTOL(((double)csy * r1d_v407510[3][1] + (double)ssx * r1d_v407510[3][0] + t->y) * 8.0f + 32768.0f);
    c = *(uint32_t *)G.col50;
    Q.z80[0] = Q.z80[1] = Q.z80[2] = Q.z80[3] = t->z18 + 0xFFFFF0;
    rr = (c >> 1) & 0x7F;
    gg = (c >> 9) & 0x7F;
    bb = (c >> 17) & 0x7F;
    aa = c >> 25;
    Q.vtx[0].col[0] = (uint8_t)(rr * (t->col8C[0] & 0xFF) >> 7);
    Q.vtx[0].col[1] = (uint8_t)(gg * ((const volatile uint8_t *)&t->col8C[0])[1] >> 7);
    Q.vtx[0].col[2] = (uint8_t)(bb * ((const volatile uint8_t *)&t->col8C[0])[2] >> 7);
    Q.vtx[0].col[3] = (uint8_t)(aa * ((const volatile uint8_t *)&t->col8C[0])[3] >> 7);
    Q.vtx[1].col[0] = (uint8_t)(rr * (t->col8C[1] & 0xFF) >> 7);
    Q.vtx[1].col[1] = (uint8_t)(gg * ((const volatile uint8_t *)&t->col8C[1])[1] >> 7);
    Q.vtx[1].col[2] = (uint8_t)(bb * ((const volatile uint8_t *)&t->col8C[1])[2] >> 7);
    Q.vtx[1].col[3] = (uint8_t)(aa * ((const volatile uint8_t *)&t->col8C[1])[3] >> 7);
    Q.vtx[2].col[0] = (uint8_t)(rr * (t->col8C[2] & 0xFF) >> 7);
    Q.vtx[2].col[1] = (uint8_t)(gg * ((const volatile uint8_t *)&t->col8C[2])[1] >> 7);
    Q.vtx[2].col[2] = (uint8_t)(bb * ((const volatile uint8_t *)&t->col8C[2])[2] >> 7);
    Q.vtx[2].col[3] = (uint8_t)(aa * ((const volatile uint8_t *)&t->col8C[2])[3] >> 7);
    Q.vtx[3].col[0] = (uint8_t)(rr * (t->col8C[3] & 0xFF) >> 7);
    Q.vtx[3].col[1] = (uint8_t)(gg * ((const volatile uint8_t *)&t->col8C[3])[1] >> 7);
    Q.vtx[3].col[2] = (uint8_t)(bb * ((const volatile uint8_t *)&t->col8C[3])[2] >> 7);
    Q.vtx[3].col[3] = (uint8_t)(aa * ((const volatile uint8_t *)&t->col8C[3])[3] >> 7);
    alpha = 0x42;
    switch (t->blend80) {
    case 0: Q.d08 = 0xA; Q.d0C = 0; break;
    case 1: Q.d08 = 0x44; Q.d0C = 0; break;
    case 2: Q.d08 = 0x48; Q.d0C = 0; break;
    case 3: Q.d08 = alpha; Q.d0C = 0; break;
    case 4:
        switch (G.blend48) {
        case 0: Q.d08 = 0xA; Q.d0C = 0; break;
        case 1: Q.d08 = 0x44; Q.d0C = 0; break;
        case 2: Q.d08 = 0x48; Q.d0C = 0; break;
        }
        break;
    }
    if ((t->flags24 & 0x40) && r1d_g37B554 != t->tex40[G.tex00]) {
        pkt = sub_001B9CA0(pkt, t->tex40[G.tex00]);
        r1d_g37B554 = t->tex40[G.tex00];
    }
    ti = sub_001B9650(t->tex40[G.tex00]);
    Q.w02 = (uint16_t)alpha;
    Q.d1C = 0x40;
    Q.d2C = 0;
    Q.w12 = 0x3B;
    Q.d18 = 0x8080;
    Q.w22 = 0x47;
    Q.d28 = 0x5000D;
    Q.d78 = ti->r[0];
    Q.d7C = ti->r[1];
    Q.w32 = 0x14;
    Q.d38 = ti->r[2];
    Q.d3C = ti->r[3];
    Q.w42 = 0x34;
    Q.d48 = ti->r[4];
    Q.d4C = ti->r[5];
    Q.w52 = 0x36;
    Q.d58 = ti->r[6];
    Q.d5C = ti->r[7];
    Q.w62 = 8;
    Q.d68 = ti->r[8];
    Q.d6C = ti->r[9];
    return sub_00012710(pkt, &Q);
}
