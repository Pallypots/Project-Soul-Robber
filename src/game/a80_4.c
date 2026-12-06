/* Area a80, file 4: segment against triangle (0x00080470). Names inferred. */
#include <stdint.h>

void  sub_001AD9F0(float *d, const float *a, const float *b);   /* d = a - b */
void  sub_001ADAF0(float *d, const float *a, const float *b);   /* d = a + b */
void  sub_001ADA60(float *d, const float *a, const float *b);   /* cross */
float sub_001AD9D0(const float *a, const float *b);             /* dot */
float sub_001A3F50(float x);                                    /* sqrt */
void  sub_001ADB60(float *d, const float *s, float k);          /* scale */
void  sub_001ADB40(float *d, const float *s);                   /* copy */

/* 0x00080470: does the segment c -> q cross triangle (p0, a, b)? Writes the unit face
   normal to nOut once the triangle is not degenerate, and the crossing point to hitOut
   once c and q lie on opposite sides; returns 1 when the point is inside all three
   edges. The first edge test compares against a cleared vector (always passes), the
   next two against the previous edge's cross product. The b - p0 difference is
   computed but unused. Stack args (p0 a b c q nOut hitOut). */
int sub_00080470(const float *p0, const float *a, const float *b, const float *c,
                 const float *q, float *nOut, float *hitOut)
{
    float cur[4], prev[4], n[4];
    float hp[4], ha[4], hit[4], cp[4], qp[4], qc[4], e2[4], s[4], e1[4], bp[4];
    float len, d1, d2;

    cur[0] = 0.0f;
    cur[1] = 0.0f;
    cur[2] = 0.0f;
    cur[3] = 0.0f;
    prev[0] = 0.0f;
    prev[1] = 0.0f;
    prev[2] = 0.0f;
    prev[3] = 0.0f;
    sub_001AD9F0(e1, a, p0);
    sub_001AD9F0(e2, b, a);
    sub_001ADA60(n, e1, e2);
    len = sub_001A3F50(sub_001AD9D0(n, n));
    if (0.0f >= len)
        return 0;
    sub_001AD9F0(bp, b, p0);
    sub_001AD9F0(cp, c, p0);
    sub_001AD9F0(qp, q, p0);
    sub_001ADB60(n, n, 1.0f / len);
    d1 = sub_001AD9D0(cp, n);
    d2 = sub_001AD9D0(qp, n);
    sub_001ADB40(nOut, n);
    if (d1 * d2 >= 0.0f)
        return 0;
    sub_001AD9F0(qc, q, c);
    sub_001ADB60(s, qc, d1 / (d1 - d2));
    sub_001ADAF0(hit, c, s);
    sub_001ADB40(hitOut, hit);
    sub_001ADB40(prev, cur);
    sub_001AD9F0(hp, p0, hit);
    sub_001AD9F0(ha, a, hit);
    sub_001ADA60(cur, hp, ha);
    if (0.0f > sub_001AD9D0(prev, cur))
        return 0;
    sub_001ADB40(prev, cur);
    sub_001AD9F0(hp, a, hit);
    sub_001AD9F0(ha, b, hit);
    sub_001ADA60(cur, hp, ha);
    if (0.0f > sub_001AD9D0(prev, cur))
        return 0;
    sub_001ADB40(prev, cur);
    sub_001AD9F0(hp, b, hit);
    sub_001AD9F0(ha, p0, hit);
    sub_001ADA60(cur, hp, ha);
    if (0.0f > sub_001AD9D0(prev, cur))
        return 0;
    return 1;
}
