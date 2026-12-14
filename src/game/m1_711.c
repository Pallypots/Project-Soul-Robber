/* Area m1, file 711: segment against band mesh (0x0001BAD0). Names inferred. */
#include <stdint.h>

typedef struct M1Vx711 { float v[4]; } M1Vx711;
typedef struct M1Mb711 { uint8_t unk00[0x80]; float c80[4]; float r90; } M1Mb711;
typedef struct M1Hit711 { uint8_t unk00[0x40]; float pos40[4]; } M1Hit711;
float sub_001B2770(const float *a, const float *b);           /* distance */
float sub_00082D70(const float *v);                           /* length */
void  sub_001ADB60(float *d, const float *s, float k);        /* d = s * k */
void *sub_00080970(void);                                    /* new hit list */
void m1_BandTri1B8D0(int32_t n, M1Mb711 *base, M1Vx711 **b, M1Vx711 **c, M1Vx711 **a);
void r1d_SegAddB(M1Vx711 *a, M1Vx711 *b, const float *p, const float *q, M1Vx711 *c, void *lst);   /* regargs: q=EDX c=EBX lst=EDI */
M1Hit711 *sub_00080CB0(void *lst, const float *p, const float *q);
void sub_000F5D40(float *d, const float *s);

/* 0x0001BAD0: test segment p-q against band mesh m: skip when the segment's
   bounding sphere (midpoint, half length) misses m's bounding sphere;
   otherwise collect the segment's crossings of all 12 triangles and take
   the one nearest p. On a hit store its point (if asked) and return 1. */
int32_t m1_MeshSegHit1BAD0(M1Mb711 *m, const float *p, const float *q, float *hitPos)
{
    float d[4];
    float half;
    void *lst;
    int32_t i;
    M1Vx711 *a, *b, *c;
    M1Hit711 *h;

    d[0] = p[0] - q[0];
    d[1] = p[1] - q[1];
    d[2] = p[2] - q[2];
    d[3] = p[3];
    sub_001ADB60(d, d, 0.5f);
    half = sub_00082D70(d);
    d[0] = q[0] + d[0];
    d[1] = q[1] + d[1];
    d[2] = q[2] + d[2];
    d[3] = q[3];
    if (sub_001B2770(m->c80, d) > half + m->r90)
        return 0;
    lst = sub_00080970();
    for (i = 0; i < 12; i++) {
        m1_BandTri1B8D0(i, m, &b, &c, &a);
        r1d_SegAddB(a, b, p, q, c, lst);
    }
    h = sub_00080CB0(lst, p, q);
    if (!h)
        return 0;
    if (hitPos)
        sub_000F5D40(hitPos, h->pos40);
    return 1;
}
