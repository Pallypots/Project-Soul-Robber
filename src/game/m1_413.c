/* Area m1, file 413: body contact push. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_body.h"

extern float m1_frameTime42C858;
extern float m1_pushMax2807A0;              /* 0.8 */
float m1_BodyGap1BDC0(M1Body *a, M1Body *b, float *ca, float *dir, float *cb);
void r4e_VecNormalize3(float *out, const float *in);
void sub_001ADBA0(float *out, const float *in, float s);  /* out = in * s */
void r4e_VecAdd4(float *d, const float *a, const float *b);

/* 0x0001C160: when bodies a and b overlap, push b out along the flat direction by the overlap,
   capped at 0.8 * frame time (doubled when a's kind is 2), unless either body has flag 0x400;
   then mark both touched and call each one's hit callback. m1_BodyGap1BDC0 takes register
   arguments; written here as ordinary parameters. */
void m1_BodyPush1C160(M1Body *a, M1Body *b)
{
    float dir[4], ca[4], cb[4];
    float gap, cap;
    int pushed;
    volatile float zero = 0.0f;
    gap = m1_BodyGap1BDC0(a, b, ca, dir, cb);
    if (zero >= gap) return;
    {
        __m128 c = _mm_mul_ss(_mm_load_ss(&m1_frameTime42C858), _mm_load_ss(&m1_pushMax2807A0));
        if (a->kindD0 == 2) c = _mm_mul_ss(c, _mm_set_ss(2.0f));
        cap = _mm_cvtss_f32(c);
    }
    if (gap > cap) gap = cap;
    pushed = 0;
    if (!(a->flagsC & 0x400) && !(b->flagsC & 0x400)) {
        r4e_VecNormalize3(dir, dir);
        sub_001ADBA0(dir, dir, gap);
        r4e_VecAdd4(b->pos60, b->pos60, dir);
        b->pos60[3] = 1.0f;
        pushed = 1;
    }
    a->flags128 |= 1;
    b->flags128 |= 1;
    a->onHitD4(a, b, 0);
    b->onHitD4(b, a, pushed);
}
