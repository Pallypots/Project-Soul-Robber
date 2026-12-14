/* Area r4, file 35: billboard draw packet with blend state (0x001B5C70). Names inferred. */
#include "r4.h"

typedef struct R4Frame35 { uint8_t unk00[0x18]; uint32_t a, b, c; } R4Frame35;   /* +0x18 */
typedef struct R4Mat35 { uint8_t unk00[0x9C]; uint32_t blend9C; } R4Mat35;
typedef struct R4Src35 { uint8_t unk00[0xD8]; int32_t kindD8; } R4Src35;
typedef struct R4Bb35 {
    uint8_t  unk000[0x70];
    uint8_t  pos70[0x40];       /* +0x70 */
    uint32_t flagsB0;           /* +0xB0 */
    R4Src35 *srcB4;             /* +0xB4 */
    uint8_t  unkB8[4];
    void    *texBC;             /* +0xBC */
    uint32_t countC0;           /* +0xC0 */
    uint8_t  unkC4[0x118 - 0xC4];
    R4Mat35 *mat118;            /* +0x118 */
    int32_t  clip11C;           /* +0x11C */
} R4Bb35;

extern uint32_t r4_g40F334;
R4Frame35 *sub_001BB230(void);
uint32_t   sub_001BB240(uint32_t c, uint32_t a, uint32_t b);
uint32_t  *r4_Set40F324(uint32_t *p, void *tex);
void       r4_BillboardEmit(float *uv, uint32_t *p, void *pos, int kind);
uint32_t  *sub_001B5400(uint32_t *p, R4Bb35 *o);
void       a1a_Enable_1A6E40(int on);
void       sub_001A6E80(int on);
void       sub_001A69C0(int alpha, int fix);
void       sub_001A6EE0(const float *c);
uint32_t  *r4_CamEmit(uint32_t *p, uint32_t cam);

/* 0x1B5C70: append billboard o to packet p: texture and clip setup, frame /
   test / alpha registers (alpha from the material's blend mode 0-3), the
   billboard vertices (corner UVs -0.5/0.5) from 0x1B5400, a call back into
   the chain, then the frame and blend state restored. Returns the packet end
   (p unchanged when the billboard has no quads). */
uint32_t *r4_BillboardDraw1B5C70(uint32_t *p, R4Bb35 *o)
{
    float uv[16];
    float zero[4];
    R4Frame35 *fr;
    uint32_t *hdr, *q, *r;
    uint32_t x;
    int k;

    uv[0] = -0.5f;  uv[1] = 0.0f;
    uv[2] = -0.5f;  uv[3] = 0.0f;
    uv[4] = 0.5f;   uv[5] = 0.0f;
    uv[6] = -0.5f;  uv[7] = 0.0f;
    uv[8] = -0.5f;  uv[9] = 0.0f;
    uv[10] = 0.5f;  uv[11] = 0.0f;
    uv[12] = 0.5f;  uv[13] = 0.0f;
    uv[14] = 0.5f;  uv[15] = 0.0f;
    if (o->countC0 == 0)
        return p;
    if (o->texBC && r4_g40F324 != o->texBC)
        p = r4_Set40F324(p, o->texBC);
    if (o->flagsB0 & 0x20000)
        p = (uint32_t *)sub_001B9CA0(p, o->clip11C);
    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x11000000;
    hdr = p + 4;
    q = p + 8;
    fr = sub_001BB230();
    q[2] = 0xE;
    q[3] = 0;
    q[0] = 0x8003;
    q[1] = 0x10000000;
    q += 4;
    q[3] = 0;
    q[2] = 0x4E;
    if (o->flagsB0 & 0x30) {
        *(uint64_t *)q = sub_001BB240(fr->c, fr->a, fr->b) | ((uint64_t)(fr->c | 0x100) << 24);
        q += 4;
        q[0] = 0x50000;
        k = 1;
    } else {
        *(uint64_t *)q = sub_001BB240(fr->c, fr->a, fr->b) | ((uint64_t)(fr->c | 0x100) << 24);
        q += 4;
        q[0] = 0x30000;
        k = 0;
    }
    q[1] = 0;
    q[3] = 0;
    q[2] = 0x47;
    q += 4;
    a1a_Enable_1A6E40(k);
    sub_001A6E80(0);
    switch (o->mat118->blend9C) {
    case 0:
        q[0] = 0x88;
        q[1] = 0;
        q[3] = 0;
        q[2] = 0x42;
        sub_001A69C0(0x88, 0);
        q += 4;
        break;
    case 1:
        q[0] = 0x44;
        q[1] = 0;
        q[3] = 0;
        q[2] = 0x42;
        sub_001A69C0(0x44, 0);
        q += 4;
        break;
    case 2:
        q[0] = 0x48;
        q[1] = 0;
        q[3] = 0;
        q[2] = 0x42;
        sub_001A69C0(0x48, 0);
        q += 4;
        break;
    case 3:
        q[0] = 0x42;
        q[1] = 0;
        q[3] = 0;
        q[2] = 0x42;
        sub_001A69C0(0x42, 0);
        q += 4;
        break;
    }
    x = (uint32_t)((uint8_t *)q - (uint8_t *)hdr) / 16 - 1;
    hdr[1] = 0;
    hdr[2] = 0;
    hdr[3] = x | 0x50000000;
    hdr[0] = x | 0x10000000;
    q[0] = 0x60000000;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    hdr = q;
    r4_BillboardEmit(uv, q, o->pos70, o->srcB4->kindD8);
    r = sub_001B5400(hdr + 4, o);
    hdr[2] = 0;
    hdr[3] = 0;
    hdr[1] = (uint32_t)r & 0xFFFFFFF;
    hdr[0] = 0x20000000;
    r[0] = 0x10000000;
    r[1] = 0;
    r[2] = 0;
    r[3] = 0x11000000;
    r[6] = 0;
    r[7] = 0;
    r[4] = 0x50000000;
    r[5] = (uint32_t)(hdr + 4) & 0xFFFFFFF;
    r[8] = 0x10000000;
    r[9] = 0;
    r[10] = 0;
    r[11] = 0x11000000;
    hdr = r + 12;
    q = r + 16;
    fr = sub_001BB230();
    sub_001B9650(-1);
    q[2] = 0xE;
    q[3] = 0;
    q[0] = 0x8002;
    q[1] = 0x10000000;
    q += 4;
    q[2] = 0x4E;
    q[3] = 0;
    *(uint64_t *)q = sub_001BB240(fr->c, fr->a, fr->b) | ((uint64_t)fr->c << 24);
    q += 4;
    sub_001A6E80(1);
    a1a_Enable_1A6E40(1);
    q[2] = 0x42;
    q[3] = 0;
    q[0] = 0x44;
    q[1] = 0;
    q += 4;
    sub_001A69C0(0x44, 0);
    x = (uint32_t)((uint8_t *)q - (uint8_t *)hdr) / 16 - 1;
    hdr[1] = 0;
    hdr[2] = 0;
    hdr[0] = x | 0x10000000;
    hdr[3] = x | 0x50000000;
    q[0] = 0x60000000;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    zero[3] = 0.0f;
    sub_001A6EE0(zero);
    return r4_CamEmit(q, r4_g40F334);
}
