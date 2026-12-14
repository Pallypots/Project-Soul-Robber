/* Area r4, file 14: screen-space billboard sprite. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

#define CVT(x) _mm_cvttss_si32(_mm_set_ss(x))

typedef struct R4View14 { uint8_t unk00[0x1F0]; float viewProj1F0[16]; } R4View14;
typedef struct R4Owner14 { uint8_t unk00[0x40]; float mtx40[16]; uint8_t unk80[0x30]; R4View14 *viewB0; } R4Owner14;
typedef struct R4Sprite14 {
    uint8_t unk00[4];
    uint32_t rgba04[4];
    float pos14[4];
    float tex24;
    float size28;
    float depth2C;
    float blend30;
} R4Sprite14;

extern uint32_t r4_blendTab377F38[];   /* 0x00377F38 */

void      sub_001AD7C0(float *dst, const void *a, const void *b);
void      sub_001AE140(int32_t *out, const float *m, const float *p, int z);
uint32_t *r4b_TexBindCmd(uint32_t *cmd, int idx);

/* 0x1B1AF0: project the sprite through owner's matrix and append a textured screen
   quad (half width size*16/(w/256), half height half that) to cmd; cmd unchanged
   when the depth is outside 1..0x1FFFD. Register args (EAX=o ECX=s EDX=cmd), written
   as ordinary parameters. */
uint32_t *r4_SpriteQuad1B1AF0(R4Owner14 *o, R4Sprite14 *s, uint32_t *cmd)
{
    float m[16];
    int32_t sc[4];
    float r;
    sub_001AD7C0(m, o->viewB0->viewProj1F0, o->mtx40);
    sub_001AE140(sc, m, s->pos14, 0);
    r = (float)(uint32_t)((int)(__int64)s->size28 << 4) / ((float)sc[3] * 0.00390625f);
    if (sc[2] <= 0 || ((int32_t volatile *)sc)[2] >= 0x1FFFE) return cmd;
    sc[2] += (int)s->depth2C;
    cmd = r4b_TexBindCmd(cmd, (int)s->tex24);
    cmd[0] = 0x1000000D; cmd[1] = 0; cmd[2] = 0; cmd[3] = 0x5000000D;
    cmd[4] = 0x10000000; cmd[5] = 0; cmd[6] = 0; cmd[7] = 0x11000000;
    cmd[8] = 0x8002; cmd[9] = 0x10000000; cmd[10] = 0xE; cmd[11] = 0;
    cmd[12] = r4_blendTab377F38[(int)s->blend30]; cmd[13] = 0; cmd[14] = 0x42; cmd[15] = 0;
    cmd[16] = 0x73001; cmd[17] = 0; cmd[18] = 0x47; cmd[19] = 0;
    cmd[20] = 0x8001; cmd[21] = 0x502B4000; cmd[22] = 0x52521; cmd[23] = 0;
    cmd[24] = s->rgba04[0]; cmd[25] = s->rgba04[1]; cmd[26] = s->rgba04[2]; cmd[27] = s->rgba04[3];
    ((float *)cmd)[28] = 0.0f; ((float *)cmd)[29] = 0.0f; ((float *)cmd)[30] = 1.0f; ((float *)cmd)[31] = 1.0f;
    cmd[32] = CVT((float)sc[0] - r);
    cmd[33] = CVT((float)sc[1] - r * 0.5f);
    cmd[34] = sc[2] >> 4;
    cmd[35] = 0;
    ((float *)cmd)[36] = 1.0f; ((float *)cmd)[37] = 1.0f; ((float *)cmd)[38] = 1.0f; ((float *)cmd)[39] = 1.0f;
    cmd[40] = CVT((float)sc[0] + r);
    cmd[41] = CVT((float)sc[1] + r * 0.5f);
    cmd[42] = sc[2] >> 4;
    cmd[43] = 0;
    cmd[44] = 0x8002; cmd[45] = 0x10000000; cmd[46] = 0xE; cmd[47] = 0;
    cmd[48] = 0x5140D; cmd[49] = 0; cmd[50] = 0x47; cmd[51] = 0;
    cmd[52] = 0x44; cmd[53] = 0; cmd[54] = 0x42; cmd[55] = 0;
    return cmd + 56;
}

#define V(i, X, Y) (cmd[(i)] = (X), cmd[(i) + 1] = (Y), cmd[(i) + 2] = 0xFFFFFFFF, cmd[(i) + 3] = 0)

/* 0x1B1850: project the sprite like 0x1B1AF0 and append an untextured 12-sided disc
   (radius size*8000/w, fan of 13 vertices) to cmd. Same register args. */
uint32_t *r4_SpriteDisc1B1850(R4Owner14 *o, R4Sprite14 *s, uint32_t *cmd)
{
    float m[16];
    int32_t sc[4];
    float r;
    uint32_t a, b, c;
    int x, y;
    sub_001AD7C0(m, o->viewB0->viewProj1F0, o->mtx40);
    sub_001AE140(sc, m, s->pos14, 0);
    r = s->tex24 * (8000.0f / (float)sc[3]);
    a = (uint32_t)(int)(__int64)(r * 16.0f);
    b = (uint32_t)(int)(__int64)(r * 0.8660254f * 16.0f);
    c = (uint32_t)(int)(__int64)(r * 0.5f * 16.0f);
    if (sc[2] <= 0 || ((int32_t volatile *)sc)[2] >= 0x1FFFE) return cmd;
    x = sc[0];
    y = sc[1];
    cmd[0] = 0x10000010; cmd[1] = 0; cmd[2] = 0; cmd[3] = 0x50000010;
    cmd[4] = 0x10000000; cmd[5] = 0; cmd[6] = 0; cmd[7] = 0x11000000;
    cmd[8] = 0x8001; cmd[9] = 0xE0014000; cmd[10] = 0x55555551; cmd[11] = 0x555555;
    cmd[12] = s->rgba04[0]; cmd[13] = s->rgba04[1]; cmd[14] = s->rgba04[2]; cmd[15] = s->rgba04[3];
    V(16, x, y + (a >> 1));
    V(20, x + c, y + (b >> 1));
    V(24, x + b, y + (c >> 1));
    V(28, x + a, y);
    V(32, x + b, y - (c >> 1));
    V(36, x + c, y - (b >> 1));
    V(40, x, y - (a >> 1));
    V(44, x - c, y - (b >> 1));
    V(48, x - b, y - (c >> 1));
    V(52, x - a, y);
    V(56, x - b, y + (c >> 1));
    V(60, x - c, y + (b >> 1));
    V(64, x, y + (a >> 1));
    return cmd + 68;
}

typedef struct R4Line14 {
    uint8_t  unk00[4];
    uint32_t rgba04[4];        /* +0x04 */
    float    a14[4];           /* +0x14 first end */
    float    b24[4];           /* +0x24 second end */
} R4Line14;

/* 0x1B1730: project both ends of the line through owner's matrix and append
   an untextured screen line to cmd. Like the original, the first range test
   reads the int at +0x14 of the combined matrix (the second end's depth is
   tested properly); cmd unchanged when either is outside 1..0x1FFFD. Register
   args (EAX=o ESI=l EDI=cmd), written as ordinary parameters. */
uint32_t *r4_SpriteLine1B1730(R4Owner14 *o, R4Line14 *l, uint32_t *cmd)
{
    struct { int32_t a[4]; int32_t b[4]; float m[16]; } v;
    uint32_t *q, *volatile vq;
    sub_001AD7C0(v.m, o->viewB0->viewProj1F0, o->mtx40);
    sub_001AE140(v.a, v.m, l->a14, 0);
    sub_001AE140(v.b, v.m, l->b24, 0);
    if (((int32_t *)v.m)[5] <= 0 || ((int32_t volatile *)v.m)[5] >= 0x1FFFE) return cmd;
    if (v.b[2] <= 0 || ((int32_t volatile *)v.b)[2] >= 0x1FFFE) return cmd;
    cmd[1] = 0; cmd[2] = 0; cmd[0] = 0x10000005; cmd[3] = 0x50000005;
    cmd[5] = 0; cmd[6] = 0; cmd[4] = 0x10000000; cmd[7] = 0x11000000;
    vq = cmd + 4; q = vq;                /* the original walks 16 bytes at a time */
    q[7] = 0; q[6] = 0x551; q[4] = 0x8001; q[5] = 0x3000C000;
    vq = q + 4; q = vq;
    q[7] = l->rgba04[3]; q[6] = l->rgba04[2];
    vq = q + 4; q = vq;
    q[1] = l->rgba04[1]; q[0] = l->rgba04[0];
    vq = q + 4; q = vq;
    q[1] = v.a[1]; q[3] = 0; q[0] = v.a[0]; q[2] = 0xFFFFFFFF;
    vq = q + 4; q = vq;
    q[2] = 0xFFFFFFFF; q[3] = 0; q[1] = v.b[1]; q[0] = v.b[0];
    return q + 4;
}
