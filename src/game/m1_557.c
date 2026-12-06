/* Area m1, file 557: segment projection helper (0x00018F60). Names inferred. */
#include <stdint.h>

void  sub_001AD9F0(float *dst, const float *a, const float *b);   /* dst = a - b */
void  sub_001AD7E0(float *dst, const float *src);                 /* dst = normalize(src) */
float sub_001AD9D0(const float *a, const float *b);               /* dot3 */

/* 0x00018F60: how far point p lies along the segment from s to e, as a
   fraction clamped to [0, 1] (0 when the segment has no length).
   regargs: p=EAX s=ESI e=stack; float result in XMM0. */
float m1_SegFraction018F60(const float *p, const float *s, const float *e)
{
    float d[4], n[4], v[4];
    float num, den, t;

    sub_001AD9F0(v, p, s);
    sub_001AD9F0(d, e, s);
    sub_001AD7E0(n, d);
    num = sub_001AD9D0(v, n);
    den = sub_001AD9D0(d, n);
    if (den > 0.0f) {
        t = num / den;
        if (0.0f > t)
            return 0.0f;
        if (t > 1.0f)
            return 1.0f;
        return t;
    }
    return 0.0f;
}
