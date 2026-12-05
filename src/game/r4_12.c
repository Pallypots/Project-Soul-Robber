/* Area r4, file 12: rotation matrix about an axis (0x001B2890). Names inferred. */
#include "r4.h"
#include <math.h>

#pragma intrinsic(sin, cos)
#pragma float_control(precise, off)   /* lets cl emit fsin/fcos inline like the original */

void sub_001ADB60(float *d, const float *s, float k);   /* d = s * k */

/* 0x001B2890: m = rotation by angle about axis (normalised first): each row is
   n * (n_i * (1 - cos)) plus the cos / +-sin(n) cross terms; translation row (0,0,0,1). */
void r4_MatRotAxis(float *m, const float *axis, float angle)
{
    float c;
    float s[4];
    float n[4];
    float t[4];
    c = (float)cos((double)angle);
    sub_001AD7E0(n, axis);
    sub_001ADB60(s, n, (float)sin((double)angle));
    sub_001ADB60(t, n, 1.0f - c);
    sub_001ADB60(m, n, t[0]);
    m[0] = c + m[0];
    m[1] = m[1] - s[2];
    m[2] = m[2] + s[1];
    m[3] = 0.0f;
    sub_001ADB60(m + 4, n, t[1]);
    m[4] = m[4] + s[2];
    m[5] = m[5] + c;
    m[6] = m[6] - s[0];
    m[7] = 0.0f;
    sub_001ADB60(m + 8, n, t[2]);
    m[8] = m[8] - s[1];
    m[9] = m[9] + s[0];
    m[10] = m[10] + c;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
}
