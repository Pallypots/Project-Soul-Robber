/* Area m1, file 672: boss body motion step (0x108CF0). Names inferred. */
#include <stdint.h>

typedef struct M1Mv672 {
    uint8_t unk00[0xB4];
    float   accB4, accB8;   /* +0xB4 height / depth acceleration */
    float   velBC, velC0;   /* +0xBC height / depth speed */
    float   spinC4, spinC8; /* +0xC4 pitch / yaw acceleration */
    float   rotCC, rotD0;   /* +0xCC pitch / yaw speed */
} M1Mv672;
typedef struct M1Ref672 { uint8_t unk00[0x70]; float off70[4]; } M1Ref672;
typedef struct M1Ob672 {
    uint8_t   unk00[0x20];
    float    *mat20;        /* +0x20 world matrix */
    uint8_t   unk24[0x34 - 0x24];
    M1Ref672 *ref34;        /* +0x34 */
    uint8_t   unk38[0x50 - 0x38];
    float     pitch50, yaw54;
    uint8_t   unk58[0x60 - 0x58];
    float     pos60[4];
    uint8_t   unk70[0x80 - 0x70];
    float     vel80[4];
    uint8_t   unk90[0x128 - 0x90];
    uint8_t   b128;         /* +0x128 ground contact bits */
} M1Ob672;
extern int   m1_bossLock3F6154;    /* 0x003F6154 */
extern float m1_bossDepth31990C;   /* 0x0031990C */
void *sub_0001D960(void *o, int k);
void  r4e_MatIdentity(float *m);                          /* 0x001AD940 */
void  sub_001AD8B0(float *d, const float *m, float a);    /* rotate about X */
void  sub_001AD8E0(float *d, const float *m, float a);    /* rotate about Y */
void  sub_001ADA40(float *dst, const float *src);         /* matrix copy */
void  sub_001AD9B0(float *d, const float *m, const float *v);
void  sub_001ADAF0(float *d, const float *a, const float *b);

/* 0x108CF0: move the boss body one frame. Its height speed stops on the ground, the
   offset (0, height, depth, 1) is taken before the speeds and spins are advanced, pitch
   and yaw wrap to +-pi, the world matrix becomes pitch then yaw, and the position moves
   by the yaw-rotated offset (plus the reference offset +0x70) and by the velocity, which
   is then cleared. regargs: o=ESI. */
void sub_00108CF0(M1Ob672 *o)
{
    M1Mv672 *s;
    float v[4];
    float m[16];
    float x;

    s = (M1Mv672 *)sub_0001D960(o, 5);
    if (m1_bossLock3F6154 != 0)
        s->velC0 = m1_bossDepth31990C;
    if (s->velBC > 0.0f && (o->b128 & 0x18))
        s->velBC = 0.0f;
    v[0] = 0.0f;
    v[1] = s->velBC;
    v[2] = s->velC0;
    v[3] = 1.0f;
    s->velBC += s->accB4;
    s->velC0 += s->accB8;
    o->pitch50 += s->rotCC;
    o->yaw54 += s->rotD0;
    s->rotCC += s->spinC4;
    s->rotD0 += s->spinC8;
    if (o->pitch50 > 3.14159274f) {
        x = o->pitch50;
        do
            x -= 6.28318548f;
        while (x > 3.14159274f);
        o->pitch50 = x;
    }
    if (-3.14159274f > o->pitch50) {
        x = o->pitch50;
        do
            x += 6.28318548f;
        while (-3.14159274f > x);
        o->pitch50 = x;
    }
    if (o->yaw54 > 3.14159274f) {
        x = o->yaw54;
        do
            x -= 6.28318548f;
        while (x > 3.14159274f);
        o->yaw54 = x;
    }
    if (-3.14159274f > o->yaw54) {
        x = o->yaw54;
        do
            x += 6.28318548f;
        while (-3.14159274f > x);
        o->yaw54 = x;
    }
    r4e_MatIdentity(m);
    sub_001AD8B0(m, m, o->pitch50);
    sub_001AD8E0(m, m, o->yaw54);
    sub_001ADA40(o->mat20, m);
    r4e_MatIdentity(m);
    sub_001AD8E0(m, m, o->yaw54);
    v[0] += o->ref34->off70[0];
    v[1] += o->ref34->off70[1];
    v[2] += o->ref34->off70[2];
    v[3] += o->ref34->off70[3];
    sub_001AD9B0(v, m, v);
    o->pos60[0] += v[0];
    o->pos60[1] += v[1];
    o->pos60[2] += v[2];
    o->pos60[3] = o->pos60[3];
    sub_001ADAF0(o->pos60, o->pos60, o->vel80);
    o->vel80[0] = 0.0f;
    o->vel80[1] = 0.0f;
    o->vel80[2] = 0.0f;
    o->vel80[3] = 1.0f;
    o->pos60[3] = 1.0f;
}
