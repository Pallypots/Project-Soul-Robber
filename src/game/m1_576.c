/* Area m1, file 576: place the boss at the spawn point farthest from the player (0x00110230). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Vec576 { float v[4]; } M1Vec576;
typedef struct M1Part576 { uint8_t unk00[0x18]; float s18, s1C; } M1Part576;
typedef struct M1Body576 {
    uint8_t unk00[0x54];
    float   rotY54;            /* +0x54 */
    uint8_t unk58[8];
    float   pos60[4];          /* +0x60 */
    float   f70, f74, f78;     /* +0x70 */
    uint8_t unk7C[0xA4 - 0x7C];
    float   fA4;               /* +0xA4 */
    uint8_t unkA8[8];
    float   fB0, fB4;          /* +0xB0 */
    uint8_t unkB8[0xDC - 0xB8];
    float   fDC;               /* +0xDC */
    uint8_t unkE0[8];
    float   fE8;               /* +0xE8 */
    uint8_t unkEC[0xFC - 0xEC];
    float   fFC;               /* +0xFC */
} M1Body576;
typedef struct M1BossCtl576 {
    uint8_t    unk000[0x54];
    float      hp54, hpMax58;  /* +0x54 */
    uint8_t    unk05C[0xC8 - 0x5C];
    M1Body576 *bodyC8;        /* +0xC8 second body */
    uint8_t    unk0CC[4];
    int32_t    fixedD0;        /* +0xD0 */
    int32_t    setD4;          /* +0xD4 spawn point set */
    float      baseD8;         /* +0xD8 */
    float      scaleDC;        /* +0xDC */
    uint8_t    unk0E0[0x15C - 0xE0];
    float      spin15C[4];     /* +0x15C */
} M1BossCtl576;
typedef struct M1ScaleStep576 { float hpFrac, scale; } M1ScaleStep576;

extern M1Body576 *g_playerObj;
extern float a50_frameSeconds;                  /* 0x0042C85C */
extern M1Vec576 m1_spawnPts319D98[];             /* 4 per set */
extern M1ScaleStep576 m1_scaleSteps31A0D4[];     /* ends with a negative fraction */
extern M1Vec576 m1_fxOfs319F58;
extern uint8_t m1_fx319EF8[];
extern void *m1_hold3F6158;
float sub_001B2770(const float *a, const float *b);              /* flat distance */
void  sub_000F5D40(float *d, const M1Vec576 *s);                 /* vec4 copy */
__m128 m1_AngleToPoint10A140(M1Body576 *o, const float *p);      /* regargs o=ESI p=EAX; result in XMM0 */
M1Part576 *sub_0001D960(M1Body576 *o, int part);
void  sub_000F3B00(M1Body576 *o, int f);
void  sub_000F3BB0(M1Body576 *o, int a, int b);
void  sub_000F3DA0(M1Body576 *o, int anim, int a, int b);
void  sub_001ADBA0(M1Vec576 *d, const M1Vec576 *s, float k);    /* d = s * k */
void *sub_001890F0(int kind, void *fx, M1Vec576 *ofs, float size);
void  r3d_Hold188C00(void *h, float *pos);

/* 0x00110230 (stack args o c): stop the spin, move body o to the spawn point
   of set c->setD4 farthest from the player and turn it toward the player,
   pick the size from the hit-point steps (fixed 0.2 when c->fixedD0 is 1),
   scale both bodies, start their animations and attach the aura effect. */
void m1_BossPlace110230(M1Body576 *o, M1BossCtl576 *c)
{
    float best, d, s;
    int i, far;
    M1ScaleStep576 *p;
    M1Part576 *m;
    M1Body576 *b;
    M1Vec576 v;

    c->spin15C[0] = a50_frameSeconds * 0.0f;
    c->spin15C[1] = a50_frameSeconds * 0.0f;
    c->spin15C[2] = a50_frameSeconds * 0.0f;
    c->spin15C[3] = a50_frameSeconds * 0.0f;
    far = 0;
    best = 0.0f;
    for (i = 0; i < 4; i++) {
        d = sub_001B2770(m1_spawnPts319D98[c->setD4 * 4 + i].v, g_playerObj->pos60);
        if (d > best) {
            best = d;
            far = i;
        }
    }
    sub_000F5D40(o->pos60, &m1_spawnPts319D98[c->setD4 * 4 + far]);
    o->rotY54 = _mm_cvtss_f32(m1_AngleToPoint10A140(o, g_playerObj->pos60)) + o->rotY54;
    if (c->fixedD0 == 1) {
        c->baseD8 = 0.2f;
        c->scaleDC = 0.2f;
    } else {
        for (i = 0, p = m1_scaleSteps31A0D4; p->hpFrac >= 0.0f; p++, i++)
            if (c->hp54 >= p->hpFrac * c->hpMax58) {
                c->scaleDC = m1_scaleSteps31A0D4[i].scale * c->baseD8;
                break;
            }
    }
    s = c->scaleDC;
    m = sub_0001D960(o, 0xD);
    o->fB0 = s * 23.900002f;
    o->fB4 = s * -30.0f;
    o->fA4 = s * 0.0f;
    o->fE8 = s * 27.9f;
    o->fDC = s * -32.0f;
    o->fFC = s * -15.0f;
    o->f78 = s;
    o->f74 = s;
    o->f70 = s;
    m->s18 = s * -20.0f;
    m->s1C = s * -33.0f;
    s = c->scaleDC;
    b = c->bodyC8;
    if (!b)
        for (;;) ;
    m = sub_0001D960(b, 0xD);
    b->fB0 = s * 6.5f;
    b->f78 = s;
    b->f74 = s;
    b->f70 = s;
    b->fB4 = s * -50.0f;
    b->fA4 = s * 0.0f;
    m->s18 = s * 0.0f;
    sub_000F3B00(o, 4);
    sub_000F3B00(c->bodyC8, 4);
    sub_000F3BB0(o, 0, 0);
    sub_000F3DA0(o, 0x13, 0, 0);
    sub_001ADBA0(&v, &m1_fxOfs319F58, c->scaleDC);
    m1_hold3F6158 = sub_001890F0(1, m1_fx319EF8, &v, 118.0f);
    r3d_Hold188C00(m1_hold3F6158, o->pos60);
}
