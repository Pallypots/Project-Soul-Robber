/* Area m1, file 418: signed flat angle to a point. Names inferred. */
#include <stdint.h>

extern const float m1_axisZ2C45E8[4];            /* (0, 0, 1, 0) */
void r4e_VecSub4(float *d, const float *a, const float *b);
void r4e_VecNormalize3(float *out, const float *in);
void m1_VecXform1AD9B0(float *out, const float *m, const float *v);
float sub_001AD9D0(const float *a, const float *b);          /* dot */
float m1_Acosf1A3F20(float x);
void r4e_VecCross3(float *d, const float *a, const float *b);

/* 0x0003B350: flat angle between the matrix's forward axis (z rotated by m) and the
   direction from p to the matrix position, signed by the cross product's y; 0 when the
   cosine falls outside +-0.99999. m arrives in ESI and p in EAX; written here as ordinary
   parameters. */
float m1_FlatAngleTo3B350(const float *m, const float *p)
{
    float c, fwd[4], d[4], cr[4];
    r4e_VecSub4(d, m + 12, p);
    d[1] = 0.0f;
    r4e_VecNormalize3(d, d);
    m1_VecXform1AD9B0(fwd, m, m1_axisZ2C45E8);
    fwd[1] = 0.0f;
    r4e_VecNormalize3(fwd, fwd);
    c = sub_001AD9D0(d, fwd);
    if (c > 0.99999f || -0.99999f > c)
        c = 0.0f;
    else
        c = m1_Acosf1A3F20(c);
    r4e_VecCross3(cr, d, fwd);
    if (0.0f > cr[1]) return 0.0f - c;
    return c;
}
