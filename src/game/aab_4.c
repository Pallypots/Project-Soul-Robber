/* Area aab, group 4: swinging floater update (0x000A71F0). Names inferred. */
#include "aab.h"

/* Floating actor driven by 0x000A71F0 (fields used here only). */
typedef struct AabFloater {
    uint32_t flags00;        /* +0x00 */
    int32_t  kind04;         /* +0x04 */
    uint8_t  unk08[8];
    float    f10;            /* +0x10 grows by 0.1 to 1.5 */
    uint8_t  unk14[0x0C];
    int32_t  state20;        /* +0x20 0 start, 4 swinging, -1 done */
    uint8_t  unk24[8];
    float    f2C;            /* +0x2C */
    uint8_t  unk30[0x10];
    float    v40[4];         /* +0x40 anchor */
    uint8_t  unk50[4];
    float    heading54;      /* +0x54 */
    uint8_t  unk58[8];
    float    pos60[4];       /* +0x60 */
    uint8_t  unk70[0x20];
    float    life90;         /* +0x90 */
    float    spin94;         /* +0x94 heading speed */
    float    speed98;        /* +0x98 */
    float    dist9C;         /* +0x9C */
    float    targetA0[3];    /* +0xA0 */
    float    timeAC;         /* +0xAC */
    float    swingB0;        /* +0xB0 */
    float    swingB4;        /* +0xB4 swing speed */
} AabFloater;

void  aab_SfxAttach(void *o, int a);                         /* 0x000A7AF0 */
void  aab_SfxFree(void *o);                                  /* 0x000A7B30 */
void  sub_001AD7E0(float *dst, const float *src);            /* normalise */
void  sub_001ADBA0(float *dst, const float *a, float k);     /* scale */
void  sub_001ADAF0(float *dst, const float *a, const float *b);
void  sub_00082A30(float *dst, const float *rot, const float *src); /* rotate */

/* 0x000A71F0: state 0 picks a random heading speed, the distance to the target
   point, a speed covering 1.414 x that distance over the lifetime and a random
   swing direction, then attaches sound kind-0x3D and goes to state 4.  State 4
   swings +0xB0 between -pi/2 and pi/2, moves the actor along the target
   direction turned by the swing and ends after +0x90 frames.  Every frame the
   heading advances by +0x94 and wraps into -pi..pi. */
void aab_FloaterStep(AabFloater *o)
{
    float d[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float t[4];
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float lim;

    t[0] = o->targetA0[0];
    t[1] = o->targetA0[1];
    t[2] = o->targetA0[2];
    t[3] = 1.0f;

    if (o->state20 != 0) {
        if (o->state20 == 4) {
            o->swingB0 += o->swingB4;
            if (0.0f > o->swingB4) {
                lim = -1.5707964f;
                if (!(lim > o->swingB0))
                    goto moved;
            } else {
                lim = 1.5707964f;
                if (!(o->swingB0 > lim))
                    goto moved;
            }
            o->swingB0 = lim;
            o->swingB4 = o->swingB4 * -1.0f;
        moved:
            rot[1] = o->swingB0;
            aab_Vec1AD9F0(d, t, o->v40);
            sub_001AD7E0(d, d);
            sub_001ADBA0(d, d, o->dist9C);
            sub_00082A30(d, rot, d);
            sub_001ADAF0(d, d, t);
            aab_Vec1AD9F0(d, d, o->v40);
            sub_001AD7E0(d, d);
            sub_001ADBA0(o->pos60, d, o->speed98);
            o->f10 += 0.1f;
            if (o->f10 >= 1.5f)
                o->f10 = 1.5f;
            o->timeAC += aab_frameUnits;
            if (o->timeAC >= o->life90) {
                aab_SfxFree(o);
                o->flags00 |= 0x40000000;
                o->state20 = -1;
                return;
            }
        }
    } else {
        o->flags00 |= 0x10;
        o->spin94 = (float)(aab_Rand() & 0x7F) * 0.0031415930f + 0.12566371f;
        if (!(aab_Rand() & 1))
            o->spin94 = o->spin94 * -1.0f;
        aab_Vec1AD9F0(d, t, o->v40);
        o->dist9C = aab_Use82D70(d);
        o->timeAC = 0.0f;
        o->speed98 = o->dist9C * 1.4142f / o->life90;
        o->swingB0 = 1.5707964f;
        o->swingB4 = 0.5f / (o->life90 * 0.25f) * 3.1415927f * -1.0f;
        if (aab_Rand() & 1) {
            o->swingB0 = o->swingB0 * -1.0f;
            o->swingB4 = o->swingB4 * -1.0f;
        }
        o->f2C = 0.0f;
        o->f10 = 0.01f;
        o->state20 = 4;
        aab_SfxAttach(o, o->kind04 - 0x3D);
    }
    o->heading54 += o->spin94 * aab_frameUnits;
    if (o->heading54 > 3.1415927f)
        o->heading54 -= 6.2831855f;
    if (-3.1415927f > o->heading54)
        o->heading54 += 6.2831855f;
    o->f2C = 0.0f;
}
