/* Area m1, file 742: angle from a node's facing to a point (0x0003B420). Names inferred. */
#include <stdint.h>


void  sub_001AE060(float *dst, const float *m);                      /* matrix copy */
void  sub_001AD9F0(float *dst, const float *a, const float *b);      /* a - b */
void  m1_VecXform1AD9B0(float *dst, const float *m, const float *v);
void  sub_000F5D40(float *dst, const float *src);
void  sub_001AD7E0(float *dst, const float *v);                      /* normalise */
float sub_001AD9D0(const float *a, const float *b);                  /* dot */
float m1_Acosf1A3F20(float x);
void  sub_001ADA60(float *dst, const float *a, const float *b);      /* cross */

/* 0x0003B420: rotates (node position - pt) into node m's frame (rotation
   only) and returns the angle between it and its flat projection: acos
   of their dot (0 outside the cosine range), negated when the flat
   copy's height is above the vector's. m comes in EAX and the result
   goes back in XMM0; written as ordinary C. */
float m1_PitchTo03B420(const float *m, const float *pt)
{
    float a, d[4], e[4], x[4], r[16];

    sub_001AE060(r, m);
    r[12] = 0.0f;
    r[13] = 0.0f;
    r[14] = 0.0f;
    r[15] = 1.0f;
    sub_001AD9F0(d, m + 12, pt);
    d[3] = 1.0f;
    m1_VecXform1AD9B0(d, r, d);
    sub_000F5D40(e, d);
    e[1] = 0.0f;
    sub_001AD7E0(d, d);
    sub_001AD7E0(e, e);
    a = sub_001AD9D0(d, e);
    if (a > 0.99999f || -0.99999f > a)
        a = 0.0f;
    else
        a = m1_Acosf1A3F20(a);
    sub_001ADA60(x, d, e);
    if (e[1] > d[1])
        return 0.0f - a;
    return a;
}
