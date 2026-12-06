/* Area r4, file 13: particle spawn from an emitter (register inputs per docs/verification.md). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
int  sub_001C7EE1(void);   /* rand */

typedef struct R4EmDef13 { uint8_t unk00[0x5C]; float life5C, lifeVar60; uint8_t unk64[0x2C]; float spin90;
    float spinRate94; uint8_t unk98[0x50]; int32_t framesE8, stepEC; } R4EmDef13;
typedef struct R4EmTex13 { uint8_t unkC8[0xCC]; uint8_t flagsCC; } R4EmTex13;
typedef struct R4Emitter13 { uint8_t unk00[0x40]; float m40[16]; uint8_t unk80[0x30]; uint32_t flagsB0; R4EmTex13 *texB4;
    uint8_t unkB8[0x40]; float speedF8, speedVarFC; int32_t colour100; float w104, h108, scaleVar10C; uint8_t unk110[8]; R4EmDef13 *def118;
    uint8_t unk11C[4]; uint32_t frames120, frameDiv124; } R4Emitter13;
typedef struct R4Particle13 { float m00[16]; float m40[16]; uint8_t unk80[0x10]; float v90[4]; R4Emitter13 *emA0;
    float wA4, hA8, fAC; uint8_t unkB0[4]; float fB4; float lifeB8, speedBC; int32_t colourC0; uint8_t unkC4[0x14]; int32_t frameD8,
    framesDC; float fE0; uint8_t unkE4[4]; float spinE8, spinRateEC, fF0; float mF4[16]; } R4Particle13;

void r4_EmitterPrep(R4Emitter13 *e);                                /* 0x1B3840 regargs: e=EAX */
void sub_001ADA40(float *d, const float *m);
void r4_VecTransform13(float *d, const float *m, const float *v);  /* 0x1AD9B0 */
void r4_MatMul13(float *d, const float *a, const float *b);        /* 0x1AD7C0 */
void r4_MatIdentity13(float *m);                                   /* 0x1AD940 */

static __forceinline float r4_RandRange(float lo, float hi)
{
    float t;
    if (lo > hi) {
        t = lo;
        lo = hi;
        hi = t;
    }
    return (float)sub_001C7EE1() * (1.0f / 32767.0f) * (hi - lo) + lo;
}

/* 0x001B4140: start particle p from emitter e: random life (def life +- variance, not below 0), random speed
   (+- variance), the emitter colour, a random size scale (0..variance, applied to w/h when both are non-zero), the
   frame count (flag 0x20000: cached frames*step, else frames/divisor cached with step 1), the emitter matrix, a
   random spin (flag 0x100000) and spin rate (flag 0x200000); then place it by the emitter matrix (or identity when
   the texture has flag 1). */
void r4_ParticleSpawn(R4Particle13 *p, R4Emitter13 *e)
{
    R4EmDef13 *d = e->def118;
    float s;
    p->emA0 = e;
    r4_EmitterPrep(e);
    p->fB4 = 0.0f;
    p->lifeB8 = r4_RandRange(d->life5C - d->lifeVar60, d->life5C + d->lifeVar60);
    if (0.0f > p->lifeB8)
        p->lifeB8 = 0.0f;
    p->fF0 = 0.0f;
    p->speedBC = r4_RandRange(e->speedF8 - e->speedVarFC, e->speedF8 + e->speedVarFC);
    p->colourC0 = e->colour100;
    p->fAC = 0.0f;
    s = r4_RandRange(0.0f, e->scaleVar10C);
    if (e->scaleVar10C != 0.0f && s != 0.0f) {
        p->wA4 = e->w104 * (s + 1.0f);
        p->hA8 = e->h108 * (s + 1.0f);
    } else {
        p->wA4 = e->w104;
        p->hA8 = e->h108;
    }
    p->frameD8 = -1;
    p->fE0 = 0.0f;
    p->framesDC = 1;
    if (p->emA0->flagsB0 & 0x20000) {
        R4EmDef13 *d2 = p->emA0->def118;
        if (d2->framesE8 != 0 && d2->stepEC != 0) {
            p->framesDC = d2->stepEC * d2->framesE8;
        } else {
            p->framesDC = p->emA0->frames120 / p->emA0->frameDiv124;
            p->emA0->def118->framesE8 = p->framesDC;
            p->emA0->def118->stepEC = 1;
        }
    }
    p->spinE8 = 0.0f;
    p->spinRateEC = 0.0f;
    sub_001ADA40(p->mF4, e->m40);
    if (e->flagsB0 & 0x100000)
        p->spinE8 = r4_RandRange(0.0f - d->spin90, d->spin90);
    if (e->flagsB0 & 0x200000)
        p->spinRateEC = d->spinRate94;
    if (!(e->texB4->flagsCC & 1)) {
        r4_VecTransform13(p->v90, e->m40, p->v90);
        r4_MatMul13(p->m00, e->m40, p->m00);
        p->m00[15] = 1.0f;
        return;
    }
    r4_MatIdentity13(p->m40);
    p->m00[15] = 1.0f;
}
