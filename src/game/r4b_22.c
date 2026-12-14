/* Area r4b, file 22: shadow quads for line segments (0x001B7580). Names inferred. */
#include <stdint.h>

typedef struct R4bSeg22 { float a00[4]; float b10[4]; float n20[4]; float n30[4]; } R4bSeg22;   /* 0x40 */
typedef struct R4bSegList22 { int32_t count; R4bSeg22 *segs; } R4bSegList22;

void  sub_001AD7E0(float *d, const float *s);                 /* normalise */
void  sub_001ADBA0(float *d, const float *s, float k);        /* d = s * k */
void  sub_000F5D40(float *d, const float *s);                 /* copy */
void  sub_001ADA40(void *d, const void *s);                   /* copy 16 floats */
void  sub_001AD9A0(float *d, const float *m);                 /* inverse rotation */
void  sub_001AD9B0(float *d, const float *m, const float *v); /* d = m * v */
void  sub_001ADAF0(float *d, const float *a, const float *b); /* d = a + b */
void  sub_001AD7C0(float *d, const float *a, const float *b); /* d = a * b */
float sub_001AD9D0(const float *a, const float *b);           /* dot */
void  r4c_VecAdd(float *d, const float *a, const float *b);  /* 0x1ADAF0 again (alias keeps the branches apart) */
void  sub_000F5D40b(float *d, const float *s);                /* 0xF5D40 again */
void  sub_000F5D40c(float *d, const float *s);                /* 0xF5D40 again */
void  sub_001ADE90(float *d, const float *s, const float *k); /* d = s * k per component */

#define R4B_W8000(v) (*(int32_t *)&(v)[3] = 0x8000)

/* 0x1B7580: for every segment whose two side normals face opposite ways
   from the light, project its end points onto the ground plane along the
   light direction (keep = 0 takes a new direction, 50 units long) and
   write a quad, plus a bridging quad to the first one after the first
   segment. Returns the next free output slot; *nOut gets the vertex count.
   regargs: keep=EAX m=ECX out=EDX */
float *r4b_ShadowQuads1B7580(int keep, const float *m, float *out,
                             R4bSegList22 *lst, const float *scale, const float *dir, int32_t *nOut)
{
    int32_t i;
    int32_t nv;
    R4bSeg22 *sg;
    float *q0;
    float a[4], d[4];
    float dA;
    float p0[4], p1[4];
    float r[16];
    float b[4], c[4];
    float qd[4][4];
    float t0[4], t1[4];
    float pl[4];
    float e0[4], e1[4];
    float m1[16];
    float mp[16];
    float mi[16];
    float dot, s11;

    if (!keep) {
        sub_001AD7E0(a, dir);
        sub_001ADBA0(b, a, 50.0f);
        b[3] = 0.0f;
        sub_000F5D40(c, b);
    }
    sub_001ADA40(m1, m);
    m1[12] = 0.0f;
    m1[13] = 0.0f;
    m1[14] = 0.0f;
    sub_001AD9A0(mi, m1);
    sub_001AD9B0(pl, mi, a);
    sub_000F5D40(d, a);
    s11 = a[1] * d[1];
    dot = a[0] * d[0] + s11 + a[2] * d[2] + a[3] * d[3];
    r[0]  = dot - a[0] * d[0];
    r[1]  = 0.0f - d[1] * a[0];
    r[2]  = 0.0f - d[2] * a[0];
    r[3]  = 0.0f - d[3] * a[0];
    r[4]  = 0.0f - a[1] * d[0];
    r[5]  = dot - s11;
    r[6]  = 0.0f - d[2] * a[1];
    r[7]  = 0.0f - d[3] * a[1];
    r[8]  = 0.0f - a[2] * d[0];
    r[9]  = 0.0f - a[2] * d[1];
    r[10] = dot - a[2] * d[2];
    r[11] = 0.0f - d[3] * a[2];
    r[12] = 0.0f - a[3] * d[0];
    r[13] = 0.0f - a[3] * d[1];
    r[14] = 0.0f - a[3] * d[2];
    r[15] = dot - a[3] * d[3];
    sub_001ADAF0(&r[12], &r[12], m + 12);
    r[15] = 1.0f;
    sub_001AD7C0(mp, r, m1);

    nv = 0;
    sg = lst->segs;
    for (i = 0; i < lst->count; i++, sg++) {
        dA = sub_001AD9D0(pl, sg->n20);
        if (0.0f > sub_001AD9D0(pl, sg->n30) * dA) {
            sub_001ADE90(p0, sg->a00, scale);
            sub_001ADE90(p1, sg->b10, scale);
            sub_001AD9B0(t0, mp, p0);
            sub_001AD9B0(t1, mp, p1);
            t1[3] = 0.0f;
            t0[3] = 0.0f;
            q0 = out;
            if (0.0f > dA) {
                sub_001ADAF0(p0, t0, b);
                sub_001ADAF0(p1, t1, c);
                R4B_W8000(p0);
                R4B_W8000(p1);
                sub_000F5D40(qd[0], t1);
                sub_000F5D40(qd[1], t0);
                sub_000F5D40(qd[2], p1);
                sub_000F5D40(qd[3], p0);
            } else {
                r4c_VecAdd(p0, t0, b);
                r4c_VecAdd(p1, t1, c);
                R4B_W8000(p0);
                R4B_W8000(p1);
                sub_000F5D40b(qd[0], t0);
                sub_000F5D40b(qd[1], t1);
                sub_000F5D40b(qd[2], p0);
                sub_000F5D40(qd[3], p1);
            }
            out += 16;
            if (nv == 0) {
                sub_000F5D40c(e0, qd[0]);
                sub_000F5D40c(e1, qd[1]);
            } else {
                e0[3] = 0.0f;
                e1[3] = 0.0f;
                R4B_W8000(qd[0]);
                R4B_W8000(qd[1]);
                sub_000F5D40(out, e1);
                sub_000F5D40(out + 4, e0);
                sub_000F5D40(out + 8, qd[0]);
                sub_000F5D40(out + 12, qd[1]);
                out += 16;
                nv += 4;
            }
            nv += 4;
            sub_001ADA40(q0, qd);
        }
    }
    *nOut = nv;
    return out;
}
