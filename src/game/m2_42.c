/* Area m2, file 42: sphere against a triangle strip (0x00083D20). Names inferred. */
#include <stdint.h>

typedef struct M2V4_42 {
    float x, y, z;
    union { float w; int32_t flags; };  /* strip vertices keep flags in w */
} M2V4_42;

/* One contact: the triangle, its normal and the touch point. */
typedef struct M2Hit42 {
    M2V4_42 a;              /* +0x00 */
    M2V4_42 b;              /* +0x10 */
    M2V4_42 c;              /* +0x20 */
    M2V4_42 n;              /* +0x30 */
    M2V4_42 p;              /* +0x40 */
    uint8_t pad50[0x10];
} M2Hit42;                  /* 0x60 bytes */

typedef struct M2HitList42 {
    int32_t  cap;           /* +0x00 */
    int32_t  count;         /* +0x04 */
    uint8_t  pad08[4];
    M2Hit42 *hits;          /* +0x0C */
} M2HitList42;

typedef struct M2Strip42 {
    int32_t n;              /* +0x00 vertex count */
    uint8_t pad04[0x0C];
    M2V4_42 v[1];           /* +0x10 */
} M2Strip42;

void  sub_000F5D40(M2V4_42 *d, const M2V4_42 *s);                   /* copy */
void  sub_000F5D40b(M2V4_42 *d, const M2V4_42 *s);                  /* same; keeps edge 2 apart */
void  sub_000F5D40c(M2V4_42 *d, const M2V4_42 *s);                  /* same; keeps edge 3 apart */
void  sub_001AD9F0(M2V4_42 *d, const M2V4_42 *a, const M2V4_42 *b); /* d = a - b */
void  sub_001ADAF0(M2V4_42 *d, const M2V4_42 *a, const M2V4_42 *b); /* d = a + b */
void  sub_001ADA60(M2V4_42 *d, const M2V4_42 *a, const M2V4_42 *b); /* cross */
void  sub_001AD7E0(M2V4_42 *d, const M2V4_42 *a);                   /* normalize */
void  sub_001ADBA0(M2V4_42 *d, const M2V4_42 *a, float s);          /* scale */
float sub_001AD9D0(const M2V4_42 *a, const M2V4_42 *b);             /* dot */

/* Record the triangle in the current contact. */
#define HIT_TRI(copy)                                           \
    copy(&e->a, &a);                                            \
    copy(&e->b, &b);                                            \
    copy(&e->c, &c);                                            \
    copy(&e->n, &nrm)

/* Edge from corner v along unit edge en: closest point q of the sphere
   centre's projection when it falls inside the edge, hit if within r. */
#define EDGE(en, pv, pw, v, copy)                               \
    t = sub_001AD9D0(&pv, &en);                                 \
    u = sub_001AD9D0(&pw, &en);                                 \
    if (t >= 0.0f && 0.0f >= u) {                               \
        sub_001ADBA0(&d, &en, t);                               \
        sub_001ADAF0(&q, &d, &v);                               \
        sub_001AD9F0(&d, &q, p);                                \
        if (r2 > sub_001AD9D0(&d, &d)) {                        \
            HIT_TRI(copy);                                      \
            copy(&e->p, &q);                                    \
            (*(M2Hit42 *volatile *)&e)->p.w = 1.0f;                                      \
            goto next;                                          \
        }                                                       \
    }

/* 0x83D20: test a sphere (centre p, radius r) against the flagged
   triangles (flag 0x8000 in the third vertex's w) of strip st, adding a
   contact to hl for each touch (face, then edges, then corners) until it
   is full. Returns the number of contacts added. */
int m2_SphereStrip083D20(M2HitList42 *hl, M2Strip42 *st, M2V4_42 *p, float r)
{
    int cnt = hl->count;
    M2Hit42 *e = &hl->hits[cnt];
    M2V4_42 *vp = st->v;
    float r2 = r * r;
    int i = 0;
    int par;
    float dist, s1, s2, s3, t, u;
    M2V4_42 a, b, c, nrm, d, q;
    M2V4_42 e1, e2, e3, n1, n2, n3, pa, pb, pc;

    if (st->n - 2 > 0) {
        do {
            if (cnt >= hl->cap)
                break;
            if ((int16_t)vp[2].flags >= 0)
                goto skip;
            sub_000F5D40(&a, &vp[0]);
            par = i & 1;
            sub_000F5D40(&b, &vp[par + 1]);
            sub_000F5D40(&c, &vp[2 - par]);
            c.w = 1.0f;
            b.w = 1.0f;
            a.w = 1.0f;
            sub_001AD9F0(&e1, &b, &a);
            sub_001AD9F0(&e2, &c, &b);
            e2.w = 1.0f;
            e1.w = 1.0f;
            sub_001ADA60(&nrm, &e1, &e2);
            if (!(sub_001AD9D0(&nrm, &nrm) > 0.0f))
                goto skip;
            sub_001AD7E0(&nrm, &nrm);
            sub_001AD9F0(&d, p, &a);
            dist = sub_001AD9D0(&d, &nrm);
            if (!(r > dist))
                goto skip;
            if (!(dist > 0.0f - r))
                goto skip;
            sub_001AD9F0(&e3, &a, &c);
            sub_001AD7E0(&n1, &e1);
            sub_001AD7E0(&n2, &e2);
            sub_001AD7E0(&n3, &e3);
            sub_001AD9F0(&pa, p, &a);
            sub_001AD9F0(&pb, p, &b);
            sub_001AD9F0(&pc, p, &c);
            sub_001ADA60(&d, &n1, &nrm);
            s1 = sub_001AD9D0(&d, &pa);
            if (!(r > s1))
                goto skip;
            sub_001ADA60(&d, &n2, &nrm);
            s2 = sub_001AD9D0(&d, &pb);
            if (!(r > s2))
                goto skip;
            sub_001ADA60(&d, &n3, &nrm);
            s3 = sub_001AD9D0(&d, &pc);
            if (!(r > s3))
                goto skip;
            if (0.0f >= s1 && 0.0f >= s2 && 0.0f >= s3) {
                HIT_TRI(sub_000F5D40);
                sub_001ADBA0(&d, &nrm, 0.0f - dist);
                sub_001ADAF0(&e->p, p, &d);
                (*(M2Hit42 *volatile *)&e)->p.w = 1.0f;
                goto next;
            }
            if (s1 > 0.0f) {
                EDGE(n1, pa, pb, a, sub_000F5D40);
            }
            if (s2 > 0.0f) {
                EDGE(n2, pb, pc, b, sub_000F5D40b);
            }
            if (s3 > 0.0f) {
                EDGE(n3, pc, pa, c, sub_000F5D40c);
            }
            if (r2 > sub_001AD9D0(&pa, &pa)) {
                HIT_TRI(sub_000F5D40);
                sub_000F5D40(&e->p, &a);
            } else if (r2 > sub_001AD9D0(&pb, &pb)) {
                HIT_TRI(sub_000F5D40);
                sub_000F5D40(&e->p, &b);
            } else if (r2 > sub_001AD9D0(&pc, &pc)) {
                HIT_TRI(sub_000F5D40);
                sub_000F5D40(&e->p, &c);
            } else {
                goto skip;
            }
        next:
            e++;
            cnt++;
        skip:
            i++;
            vp++;
        } while (i < st->n - 2);
    }
    return cnt - hl->count;
}
