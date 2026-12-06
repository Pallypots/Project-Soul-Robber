/* Area m1, file 600: sphere against triangle contact (0x0007FDC0). Names inferred. */
#include <stdint.h>

void  sub_001AD9F0(float *d, const float *a, const float *b);  /* d = a - b */
void  sub_001ADA60(float *d, const float *a, const float *b);  /* d = a x b */
float sub_001AD9D0(const float *a, const float *b);            /* a . b */
void  sub_001AD7E0(float *d, const float *s);                  /* normalize */
void  sub_001ADBA0(float *d, const float *s, float k);         /* d = s * k */
void  sub_001ADAF0(float *d, const float *a, const float *b);  /* d = a + b */
void  sub_000F5D40(float *d, const float *s);                  /* copy vec4 */
/* aliases of 0x000F5D40: one per exit so cl keeps the exits apart */
void  sub_000F5D40b(float *d, const float *s);
void  sub_000F5D40c(float *d, const float *s);
void  sub_000F5D40d(float *d, const float *s);
void  aab_Vec4Copy(float *d, const float *s);
void  b4c_VecCopy(float *d, const float *s);
void  rbi_VecCopy(float *d, const float *s);

/* 0x0007FDC0: does the sphere (c, r) touch triangle a0 a1 a2? Tests the
   plane (front side within r), then each edge's slab, then the three
   corners. On a hit stores the triangle normal in nrm and the closest
   point (w = 1) in hit and returns 1; otherwise returns 0. */
int sub_0007FDC0(const float *a0, const float *a1, const float *a2, const float *c, float r,
                 float *nrm, float *hit)
{
    float dist, s1;
    float t1, t2;
    float r2;
    float tmp[4];
    float n[4];
    float s2, s3;
    float p[4];
    float ca0[4], ca1[4], ca2[4];
    float u2[4], u1[4], u3[4];
    float e1[4], e2[4], e3[4];

    r2 = r * r;
    sub_001AD9F0(e1, a1, a0);
    sub_001AD9F0(e2, a2, a1);
    e1[3] = 1.0f;
    e2[3] = 1.0f;
    sub_001ADA60(n, e1, e2);
    if (!(sub_001AD9D0(n, n) > 0.0f))
        return 0;
    sub_001AD7E0(n, n);
    sub_001AD9F0(tmp, c, a0);
    dist = sub_001AD9D0(tmp, n);
    if (!(r > dist))
        return 0;
    if (!(dist > 0.0f - r))
        return 0;
    sub_001AD9F0(e3, a2, a0);
    sub_001AD7E0(u1, e1);
    sub_001AD7E0(u2, e2);
    sub_001AD7E0(u3, e3);
    sub_001AD9F0(ca0, c, a0);
    sub_001AD9F0(ca1, c, a1);
    sub_001AD9F0(ca2, c, a2);
    sub_001ADA60(tmp, u1, n);
    s1 = sub_001AD9D0(tmp, ca0);
    if (!(r > s1))
        return 0;
    sub_001ADA60(tmp, u2, n);
    s2 = sub_001AD9D0(tmp, ca1);
    if (!(r > s2))
        return 0;
    sub_001ADA60(tmp, u3, n);
    s3 = sub_001AD9D0(tmp, ca2);
    if (!(r > s3))
        return 0;
    if (0.0f >= s1 && 0.0f >= s2 && 0.0f >= s3) {
        /* over the face: drop the centre onto the plane */
        sub_000F5D40(nrm, n);
        sub_001ADBA0(tmp, n, 0.0f - dist);
        sub_001ADAF0(hit, c, tmp);
        goto done;
    }
    if (s1 > 0.0f) {
        t1 = sub_001AD9D0(ca0, u1);
        t2 = sub_001AD9D0(ca1, u1);
        if (t1 >= 0.0f && 0.0f >= t2) {
            sub_001ADBA0(tmp, u1, t1);
            sub_001ADAF0(p, tmp, a0);
            sub_001AD9F0(tmp, p, c);
            if (r2 > sub_001AD9D0(tmp, tmp)) {
                sub_000F5D40b(nrm, n);
                sub_000F5D40b(hit, p);
                hit[3] = 1.0f;
                return 1;
            }
        }
    }
    if (s2 > 0.0f) {
        t1 = sub_001AD9D0(ca1, u2);
        t2 = sub_001AD9D0(ca2, u2);
        if (t1 >= 0.0f && 0.0f >= t2) {
            sub_001ADBA0(tmp, u2, t1);
            sub_001ADAF0(p, tmp, a1);
            sub_001AD9F0(tmp, p, c);
            if (r2 > sub_001AD9D0(tmp, tmp)) {
                sub_000F5D40c(nrm, n);
                sub_000F5D40c(hit, p);
                hit[3] = 1.0f;
                return 1;
            }
        }
    }
    if (s3 > 0.0f) {
        t1 = sub_001AD9D0(ca2, u3);
        t2 = sub_001AD9D0(ca0, u3);
        if (t1 >= 0.0f && 0.0f >= t2) {
            sub_001ADBA0(tmp, u3, t1);
            sub_001ADAF0(p, tmp, a2);
            sub_001AD9F0(tmp, p, c);
            if (r2 > sub_001AD9D0(tmp, tmp)) {
                sub_000F5D40d(nrm, n);
                sub_000F5D40d(hit, p);
                hit[3] = 1.0f;
                return 1;
            }
        }
    }
    if (r2 > sub_001AD9D0(ca0, ca0)) {
        aab_Vec4Copy(nrm, n);
        aab_Vec4Copy(hit, a0);
        hit[3] = 1.0f;
        return 1;
    }
    if (r2 > sub_001AD9D0(ca1, ca1)) {
        b4c_VecCopy(nrm, n);
        b4c_VecCopy(hit, a1);
        hit[3] = 1.0f;
        return 1;
    }
    if (!(r2 > sub_001AD9D0(ca2, ca2)))
        return 0;
    rbi_VecCopy(nrm, n);
    rbi_VecCopy(hit, a2);
done:
    hit[3] = 1.0f;
    return 1;
}
