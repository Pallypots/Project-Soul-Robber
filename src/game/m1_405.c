/* Area m1, file 405: clamped Y rotation of a vector. Names inferred. */
void sub_001AD940(float *m);                               /* identity */
void sub_001AD8E0(float *d, const float *s, float a);      /* d = s rotated about Y by a */
void m1_VecXform1AD9B0(float *d, const float *m, const float *v);

/* 0x18E540: clamp angle a to [-lim, lim] and turn vector v about Y by it in place. lim comes
   in XMM2 and v in ESI; written as ordinary parameters. */
void m1_TurnVecClamped18E540(float a, float lim, float *v)
{
    float m[16];
    if (a > lim)
        a = lim;
    if (-lim > a)
        a = -lim;
    sub_001AD940(m);
    sub_001AD8E0(m, m, a);
    m1_VecXform1AD9B0(v, m, v);
}
