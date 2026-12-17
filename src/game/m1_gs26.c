/* Area m1, /GS file 26: textured screen sprite (0x00072420). Names inferred. */
#include <stdint.h>

typedef struct M1SprV26 { uint32_t col; int16_t u, v, x, y; } M1SprV26;      /* 12 bytes */
typedef struct M1SprQ26 {
    uint8_t  hdr[0x80];         /* filled by 0x00012160 */
    int32_t  z80[4];            /* +0x80 */
    M1SprV26 vtx[4];            /* +0x90 */
} M1SprQ26;
typedef struct M1Spr26 {
    float   u0, v0, u1, v1;     /* +0x00 texel rectangle */
    float   x10, y14;           /* +0x10 centre */
    float   w18, h1C;           /* +0x18 size */
    uint32_t col20[4];          /* +0x20 corner colours */
    int32_t tex30;              /* +0x30 */
    int32_t dz34;               /* +0x34 */
} M1Spr26;

void *sub_001B9CA0(void *pkt, int tex);
void  sub_00012160(M1SprQ26 *q, int tex);
void *sub_00012710(void *pkt, M1SprQ26 *q);
void *sub_00012B50(void *pkt, M1SprQ26 *q);

/* 0x00072420: appends sprite s to the packet: binds its texture, takes
   the quad template for it, fills the four corners (texels * 16, screen
   12.4 fixed point around the centre, corner colours, depth + dz) and
   emits it; returns the packet end. */
void *m1_Sprite072420(void *pkt, const M1Spr26 *s)
{
    M1SprQ26 q;
    float hw, hh;
    int16_t t;
    int32_t z;

    hw = s->w18 * 0.5f;
    hh = s->h1C * 0.5f;
    pkt = sub_001B9CA0(pkt, s->tex30);
    sub_00012160(&q, s->tex30);
    t = (int16_t)(int)(double)(s->u0 * 16.0f);
    q.vtx[0].u = t; q.vtx[2].u = t;
    t = (int16_t)(int)(double)(s->u1 * 16.0f);
    q.vtx[1].u = t; q.vtx[3].u = t;
    t = (int16_t)(int)(double)(s->v0 * 16.0f);
    q.vtx[0].v = t; q.vtx[1].v = t;
    t = (int16_t)(int)(double)(s->v1 * 16.0f);
    q.vtx[3].v = t; q.vtx[2].v = t;
    t = (int16_t)(int)(double)((s->x10 - hw) * 16.0f + 32768.0f);
    q.vtx[0].x = t; q.vtx[2].x = t;
    t = (int16_t)(int)(double)((hw + s->x10) * 16.0f + 32768.0f);
    q.vtx[1].x = t; q.vtx[3].x = t;
    t = (int16_t)(int)(double)((s->y14 - hh) * 8.0f + 32768.0f);
    q.vtx[0].y = t; q.vtx[1].y = t;
    t = (int16_t)(int)(double)((hh + s->y14) * 8.0f + 32768.0f);
    q.vtx[2].y = t; q.vtx[3].y = t;
    z = q.z80[0] + s->dz34;
    q.vtx[1].col = s->col20[1];
    q.z80[0] = z;
    q.z80[1] = z;
    q.z80[2] = z;
    q.z80[3] = z;
    q.vtx[0].col = s->col20[0];
    q.vtx[2].col = s->col20[2];
    q.vtx[3].col = s->col20[3];
    return sub_00012710(pkt, &q);
}

/* 0x00072600: as 0x00072420 but emitted through 0x00012B50. Appends sprite s to the packet: binds its texture, takes
   the quad template for it, fills the four corners (texels * 16, screen
   12.4 fixed point around the centre, corner colours, depth + dz) and
   emits it; returns the packet end. */
void *m1_Sprite072600(void *pkt, const M1Spr26 *s)
{
    M1SprQ26 q;
    float hw, hh;
    int16_t t;
    int32_t z;

    hw = s->w18 * 0.5f;
    hh = s->h1C * 0.5f;
    pkt = sub_001B9CA0(pkt, s->tex30);
    sub_00012160(&q, s->tex30);
    t = (int16_t)(int)(double)(s->u0 * 16.0f);
    q.vtx[0].u = t; q.vtx[2].u = t;
    t = (int16_t)(int)(double)(s->u1 * 16.0f);
    q.vtx[1].u = t; q.vtx[3].u = t;
    t = (int16_t)(int)(double)(s->v0 * 16.0f);
    q.vtx[0].v = t; q.vtx[1].v = t;
    t = (int16_t)(int)(double)(s->v1 * 16.0f);
    q.vtx[3].v = t; q.vtx[2].v = t;
    t = (int16_t)(int)(double)((s->x10 - hw) * 16.0f + 32768.0f);
    q.vtx[0].x = t; q.vtx[2].x = t;
    t = (int16_t)(int)(double)((hw + s->x10) * 16.0f + 32768.0f);
    q.vtx[1].x = t; q.vtx[3].x = t;
    t = (int16_t)(int)(double)((s->y14 - hh) * 8.0f + 32768.0f);
    q.vtx[0].y = t; q.vtx[1].y = t;
    t = (int16_t)(int)(double)((hh + s->y14) * 8.0f + 32768.0f);
    q.vtx[2].y = t; q.vtx[3].y = t;
    z = q.z80[0] + s->dz34;
    q.vtx[1].col = s->col20[1];
    q.z80[0] = z;
    q.z80[1] = z;
    q.z80[2] = z;
    q.z80[3] = z;
    q.vtx[0].col = s->col20[0];
    q.vtx[2].col = s->col20[2];
    q.vtx[3].col = s->col20[3];
    return sub_00012B50(pkt, &q);
}
