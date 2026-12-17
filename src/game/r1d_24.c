/* Area r1d: draw a plain 2D element (0x00017650, r1d_24). Names inferred. */
#include <stdint.h>

typedef struct R1dKey24 {       /* 0x54-byte key frame */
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
} R1dKey24;
typedef struct R1dBank24 { uint8_t unk00[0x1C]; R1dKey24 *keys; int32_t **tab; } R1dBank24;
typedef struct R1dTrack24 {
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
    R1dBank24 *bank3C;          /* +0x3C */
    int32_t    tex40[0x10];     /* +0x40 */
    int32_t    blend80;         /* +0x80 */
    int32_t    ease84;          /* +0x84 0 linear, 1 ease out, 2 ease in */
    uint8_t    unk88[4];
    uint32_t   col8C;           /* +0x8C RGBA scale */
} R1dTrack24;
typedef struct R1dVtx24 { uint8_t col[4]; int16_t u, v, x, y; } R1dVtx24;
typedef struct R1dQuad24 {      /* GS packet 0x00404D10 */
    uint8_t  u00[2]; uint16_t w02; uint8_t u04[4]; uint32_t d08, d0C;
    uint8_t  u10[2]; uint16_t w12; uint8_t u14[4]; uint32_t d18, d1C;
    uint8_t  u20[2]; uint16_t w22; uint8_t u24[4]; uint32_t d28, d2C;
    uint8_t  u30[2]; uint16_t w32; uint8_t u34[4]; uint32_t d38, d3C;
    uint8_t  u40[2]; uint16_t w42; uint8_t u44[4]; uint32_t d48, d4C;
    uint8_t  u50[2]; uint16_t w52; uint8_t u54[4]; uint32_t d58, d5C;
    uint8_t  u60[2]; uint16_t w62; uint8_t u64[4]; uint32_t d68, d6C;
    uint8_t  u70[8]; uint32_t d78, d7C;
    int32_t  z80[4];
    R1dVtx24 vtx[4];
} R1dQuad24;
typedef struct R1dTexInfo24 { uint8_t unk00[0x28]; uint32_t r[10]; } R1dTexInfo24;

typedef union R1dScr24 {        /* 0x800-byte scratch slots at 0x00404D10 */
    R1dQuad24 q;
    R1dKey24  k;
    float     m[16];
    float     v[4][4];
    uint8_t   raw[0x800];
} R1dScr24;
extern R1dScr24 r1d_scr404D10[6];   /* quad, current key, matrix, scale, points, corners */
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
R1dTexInfo24 *sub_001B9650(int tex);
void *sub_00012710(void *pkt, R1dQuad24 *q);

#define Q r1d_scr404D10[0].q
#define P r1d_scr404D10[4].m
#define FTOL(e) ((int)(double)(e))

/* 0x00017650: emits key frame k of track t as a plain axis-aligned quad:
   texels (swapped for the flip flags), corners from the pivot and half
   size (negated when flipped) placed at the track position, colour scaled
   by the track, blend and texture as in 0x00015150. t comes in ESI and k
   in EDI; written as ordinary parameters. Returns the packet end. */
void *r1d_DrawPlain017650(R1dTrack24 *t, const R1dKey24 *k, void *pkt)
{
    float w, h;
    uint32_t rr, gg, bb, aa;
    R1dTexInfo24 *ti;

    if (!(t->flags24 & 0x10)) {
        Q.vtx[0].u = Q.vtx[2].u = (int16_t)FTOL(k->u0 * 16.0f);
        Q.vtx[1].u = Q.vtx[3].u = (int16_t)FTOL(k->u1 * 16.0f);
        w = k->w;
    } else {
        Q.vtx[0].u = Q.vtx[2].u = (int16_t)FTOL(k->u1 * 16.0f);
        Q.vtx[1].u = Q.vtx[3].u = (int16_t)FTOL(k->u0 * 16.0f);
        w = 0.0f - k->w;
    }
    if (!(t->flags24 & 0x20)) {
        Q.vtx[0].v = Q.vtx[1].v = (int16_t)FTOL(k->v0 * 16.0f);
        Q.vtx[2].v = Q.vtx[3].v = (int16_t)FTOL(k->v1 * 16.0f);
        h = k->h;
    } else {
        Q.vtx[0].v = Q.vtx[1].v = (int16_t)FTOL(k->v1 * 16.0f);
        Q.vtx[2].v = Q.vtx[3].v = (int16_t)FTOL(k->v0 * 16.0f);
        h = 0.0f - k->h;
    }
    P[0] = (float)((double)k->px - w);
    P[4] = (float)((double)w + k->px);
    P[1] = (float)(-(double)k->py - h);
    P[5] = (float)((double)h - k->py);
    Q.vtx[0].x = (int16_t)FTOL(((double)P[0] + t->x) * 16.0f + 32768.0f);
    Q.vtx[1].x = (int16_t)FTOL(((double)P[4] + t->x) * 16.0f + 32768.0f);
    Q.vtx[2].x = (int16_t)FTOL(((double)P[0] + t->x) * 16.0f + 32768.0f);
    Q.vtx[3].x = (int16_t)FTOL(((double)P[4] + t->x) * 16.0f + 32768.0f);
    Q.vtx[0].y = (int16_t)FTOL(((double)P[1] + t->y) * 8.0f + 32768.0f);
    Q.vtx[1].y = (int16_t)FTOL(((double)P[1] + t->y) * 8.0f + 32768.0f);
    Q.vtx[2].y = (int16_t)FTOL(((double)P[5] + t->y) * 8.0f + 32768.0f);
    Q.vtx[3].y = (int16_t)FTOL(((double)P[5] + t->y) * 8.0f + 32768.0f);
    Q.z80[0] = Q.z80[1] = Q.z80[2] = Q.z80[3] = t->z18 + 0xFFFFF0;
    rr = ((*(const uint32_t *)k->col50 >> 1) & 0x7F) * (t->col8C & 0xFF) >> 7;
    Q.vtx[0].col[0] = (uint8_t)rr;
    gg = ((*(const uint32_t *)k->col50 >> 9) & 0x7F) * ((const volatile uint8_t *)&t->col8C)[1] >> 7;
    Q.vtx[0].col[1] = (uint8_t)gg;
    bb = ((*(const uint32_t *)k->col50 >> 17) & 0x7F) * ((const volatile uint8_t *)&t->col8C)[2] >> 7;
    Q.vtx[0].col[2] = (uint8_t)bb;
    aa = ((const volatile uint8_t *)&t->col8C)[3] * (*(const uint32_t *)k->col50 >> 25) >> 7;
    Q.vtx[0].col[3] = (uint8_t)aa;
    Q.vtx[1].col[3] = Q.vtx[2].col[3] = Q.vtx[3].col[3] = (uint8_t)aa;
    Q.vtx[1].col[0] = Q.vtx[2].col[0] = Q.vtx[3].col[0] = (uint8_t)rr;
    Q.vtx[1].col[1] = Q.vtx[2].col[1] = Q.vtx[3].col[1] = (uint8_t)gg;
    Q.vtx[1].col[2] = Q.vtx[2].col[2] = Q.vtx[3].col[2] = (uint8_t)bb;
    switch (t->blend80) {
    case 0: Q.d08 = 0xA; Q.d0C = 0; break;
    case 1: Q.d08 = 0x44; Q.d0C = 0; break;
    case 2: Q.d08 = 0x48; Q.d0C = 0; break;
    case 3: Q.d08 = 0x42; Q.d0C = 0; break;
    case 4:
        switch (k->blend48) {
        case 0: Q.d08 = 0xA; Q.d0C = 0; break;
        case 1: Q.d08 = 0x44; Q.d0C = 0; break;
        case 2: Q.d08 = 0x48; Q.d0C = 0; break;
        }
        break;
    }
    if ((t->flags24 & 0x40) && r1d_g37B554 != t->tex40[k->tex00]) {
        pkt = sub_001B9CA0(pkt, t->tex40[k->tex00]);
        r1d_g37B554 = t->tex40[k->tex00];
    }
    ti = sub_001B9650(t->tex40[k->tex00]);
    Q.w02 = 0x42;
    Q.w12 = 0x3B;
    Q.d18 = 0x8080;
    Q.d1C = 0x40;
    Q.w22 = 0x47;
    Q.d28 = 0x5000D;
    Q.d2C = 0;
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
