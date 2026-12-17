/* Area m1, file 738: turn needed to aim tangent past a circle (0x0018E390). Names inferred. */
#include <stdint.h>

void  sub_001AD9F0(float *dst, const float *a, const float *b);    /* a - b */
float sub_00082D70(const float *v);                                 /* length */
void  sub_001AD7E0(float *dst, const float *v);                     /* normalise */
float m1_Asinf1A3F10(float x);
float m1_Acosf1A3F20(float x);
float sub_001A3F50(float x);                                        /* sqrtf */
void  sub_000F5D40(float *dst, const float *src);
float sub_001AD9D0(const float *a, const float *b);                 /* dot */
void  sub_001ADA60(float *dst, const float *a, const float *b);    /* cross */

/* 0x0018E390: on the flat plane, the signed angle (wrapped to +-pi) to
   turn heading dir so that it passes from `from` at distance r off
   `to` (0 when r is 0 or `to` lies within r). from comes in ECX and the
   result goes back in XMM0; written as an ordinary function. */
float m1_TangentTurn18E390(const float *from, const float *to, const float *dir, float r)
{
    float d[4], v[4];
    float len, a, b, n, dot, t;

    if (r == 0.0f)
        return 0.0f;
    sub_001AD9F0(d, from, to);
    d[1] = 0.0f;
    len = sub_00082D70(d);
    if (r > len)
        return 0.0f;
    sub_001AD7E0(d, d);
    a = m1_Asinf1A3F10(r / len);
    sub_000F5D40(v, dir);
    n = sub_001A3F50((float)((double)v[0] * v[0] + (double)v[2] * v[2]));
    n = 1.0f / n;
    v[0] = n * v[0];
    v[1] = 0.0f;
    v[2] = n * v[2];
    v[3] = 0.0f;
    dot = sub_001AD9D0(v, d);
    if (dot > 1.0f)
        dot = 1.0f;
    else if (-1.0f > dot)
        dot = -1.0f;
    b = m1_Acosf1A3F20(dot);
    sub_001ADA60(d, d, v);
    if (0.0f > d[1]) {
        b = 0.0f - b;
        a = 0.0f - a;
    }
    t = a - b;
    if (t > 3.1415927f)
        t -= 6.2831855f;
    if (-3.1415927f > t)
        t += 6.2831855f;
    return t;
}
