/* Area m1, file 737: how far the player is behind a heading (0x00107330). Names inferred. */
#include <stdint.h>

extern uint8_t *g_playerObj;                /* 0x00420E98 */

void  sub_001AD9F0(float *dst, const float *a, const float *b);   /* a - b */
void  sub_001AD7E0(float *dst, const float *v);                    /* normalise */
float m1_Sinf1A3ED0(float x);
float m1_Cosf1A3EE0(float x);
float m1_Acosf1A3F20(float x);

/* 0x00107330: for an object at pos facing yaw, the angle (0..pi, signed
   by side then clamped: below -pi/2 gives pi, below 0 gives 0) between
   the flat direction to the player and the object's back direction.
   The result goes back in XMM0; written as an ordinary function. */
float m1_BehindAngle107330(const float *pos, float yaw)
{
    float d[4];
    float a, s, c, k, side, r;

    a = 4.712389f - yaw;
    while (a > 3.1415927f)
        a -= 6.2831855f;
    while (-3.1415927f > a)
        a += 6.2831855f;
    sub_001AD9F0(d, (float *)(g_playerObj + 0x60), pos);
    sub_001AD7E0(d, d);
    a = -a;
    s = m1_Sinf1A3ED0(a);
    c = m1_Cosf1A3EE0(a);
    side = (float)((double)d[2] * c + (double)d[0] * s);
    k = d[0] * c - d[2] * s;
    if (k > 1.0f)
        k = 1.0f;
    else if (-1.0f > k)
        k = -1.0f;
    r = m1_Acosf1A3F20(k);
    if (side > 0.0f)
        r = 0.0f - r;
    if (-1.5707964f > r)
        return 3.1415927f;
    if (0.0f > r)
        r = 0.0f;
    return r;
}
