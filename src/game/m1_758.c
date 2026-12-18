/* Area m1, file 758: arc side test (0x001561F0). Names inferred. */
#include <stdint.h>

typedef struct M1Ob758 { uint8_t _0[0x60]; float pos[4]; } M1Ob758;
typedef struct M1Pick758 { int32_t a, b; } M1Pick758;

void   sub_001AD9F0(float *d, const float *a, const float *b);   /* vector difference */
void   sub_001AD7E0(float *d, const float *s);                   /* normalise */
void   sub_001ADBA0(float *d, const float *s, float k);          /* scale */
void   sub_00145C50(float *d, const float *s, float ang);        /* turn about y */
void   sub_001ADAF0(float *d, const float *a, const float *b);   /* add */
void   sub_000F5D40(float *d, const float *s);
void   sub_001ADA60(float *d, const float *a, const float *b);   /* cross */
float  rfl_PickDistance(const float *from, const float *to, int a, M1Pick758 *q, int b);
double rfl_FacingAngleXZd(M1Ob758 *o, float x, float z);         /* 0x145820; value used on x87 */

/* 0x001561F0: probe two points 40 units either side (+-90 degrees) of the line from o
   to p, 20 units lower. If exactly one side is clear the answer follows it (left clear
   -> 0, right clear -> 1); otherwise, with a target, 1 when the target is on the left of
   the o->p direction (cross product y >= 0), else 1 when p is behind o's facing. */
int m1_AiArc1561F0(M1Ob758 *o, int unused, float *p, float *target)
{
    float d[4], c[4], r[4], a1[4], a2[4];
    float u[4], v[4];
    M1Pick758 q;
    float r1, r2;

    sub_001AD9F0(d, o->pos, p);
    d[1] = 0.0f;
    sub_001AD7E0(d, d);
    sub_001ADBA0(d, d, 40.0f);
    sub_00145C50(r, d, 1.57079637f);
    sub_001ADAF0(a1, r, p);
    sub_00145C50(r, d, -1.57079637f);
    sub_001ADAF0(a2, r, p);
    sub_000F5D40(c, o->pos);
    c[1] -= 20.0f;
    a1[1] -= 20.0f;
    a2[1] -= 20.0f;
    q.a = 2;
    q.b = 2;
    r1 = rfl_PickDistance(c, a1, 0, &q, 0);
    r2 = rfl_PickDistance(c, a2, 0, &q, 0);
    if (r1 == -1.0) {                     /* double compare: x87 fucompi like the original */
        if (r2 != -1.0f)
            return 0;
    } else if (r2 == -1.0f) {
        return 1;
    }
    if (target) {
        sub_001AD9F0(u, p, o->pos);
        u[1] = 0.0f;
        sub_001AD7E0(u, u);
        sub_001AD9F0(v, target, o->pos);
        v[1] = 0.0f;
        sub_001AD7E0(v, v);
        sub_001ADA60(d, u, v);
        if (d[1] >= 0.0f)
            return 1;
        return 0;
    }
    if (!(rfl_FacingAngleXZd(o, p[0], p[2]) >= 0.0f))
        return 1;
    return 0;
}
