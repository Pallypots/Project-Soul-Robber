/* Area r2, file 12: aim/up probes against the event attributes (0x000D9180). Names inferred. */
#include <stdint.h>
#include "r2.h"

/* Views shared with r2_10.c (0x0D97B0). */
typedef struct R2EvQuad12 { float a[3]; float b[3]; float c[3]; float d[3]; int32_t id30; } R2EvQuad12;
typedef struct R2EvAtr12 { uint8_t unk00[4]; int32_t count04; } R2EvAtr12;
typedef struct R2EvHits12 { int32_t count; int32_t id04[255]; float pt400[255][4]; } R2EvHits12;
typedef struct R2Pair12 { int32_t a, b; } R2Pair12;

extern R2Pair12    r2b_pairs3EDC14[];       /* 0x003EDC14, per attribute set */
extern R2EvAtr12  *r2_atrSets3EDC24[];      /* 0x003EDC24: event, rubber */
extern R2EvQuad12 *r2_atrBodies3EDC2C[];    /* 0x003EDC2C */

void sub_000F5D40(void *dst, const void *src);
void sub_001AD940(float *m);                                 /* identity */
void sub_001AD8E0(float *d, const float *s, float a);        /* rotate about Y */
void sub_001AD9B0(float *out, const float *m, const float *v);
void sub_001AD7E0(float *d, const float *s);                 /* normalise */
void sub_001ADBA0(float *d, const float *s, float k);        /* scale */
void sub_001ADAF0(float *out, const float *a, const float *b);
int  sub_00080470(const float *a, const float *b, const float *c, const float *from,
                  const float *to, float *t, float *out);

#define R2_QUAD12(q)                                                        \
    p0[0] = (q)->a[0]; p0[1] = (q)->a[1]; p0[2] = (q)->a[2]; p0[3] = 1.0f; \
    p1[0] = (q)->b[0]; p1[1] = (q)->b[1]; p1[2] = (q)->b[2]; p1[3] = 1.0f; \
    p2[0] = (q)->c[0]; p2[1] = (q)->c[1]; p2[2] = (q)->c[2]; p2[3] = 1.0f; \
    p3[0] = (q)->d[0]; p3[1] = (q)->d[1]; p3[2] = (q)->d[2]; p3[3] = 1.0f

#define R2_HIT12()                                  \
    h.id04[h.count] = i;                            \
    sub_000F5D40(h.pt400[h.count], out);            \
    h.count++

/* 0x0D9180: for attribute set n (input in ECX): cast two rays 10 units from pos
   (2.5 lower) along yaw, spread 3 degrees each side, and one ray 10 units up;
   store the id of the nearest quad hit by the aim rays in pairs[n].a and by the
   up ray in pairs[n].b (-1 when none). */
void r2_ProbePick0D9180(int n, const float *pos, float yaw)
{
    R2EvHits12 h;
    float m[16];
    float fwd[4], from[4], up[4], d[4], e[4], to1[4], to2[4], out[4], t[4];
    float p0[4], p1[4], p2[4], p3[4];
    int32_t *volatile pa = &r2b_pairs3EDC14[n].a;   /* kept in stack slots like the original */
    int32_t *volatile pb = &r2b_pairs3EDC14[n].b;
    R2EvQuad12 **volatile body;
    R2EvAtr12 *atr;
    R2EvQuad12 *q;
    int cnt, i, r, r2;

    *pa = -1;
    *pb = -1;
    fwd[0] = 0.0f; fwd[1] = 0.0f; fwd[2] = 1.0f; fwd[3] = 1.0f;
    sub_000F5D40(from, pos);
    from[1] -= 2.5f;
    sub_000F5D40(up, from);
    up[1] += 10.0f;
    sub_001AD940(m);
    sub_001AD8E0(m, m, yaw);
    sub_001AD9B0(d, m, fwd);
    sub_001AD7E0(d, d);
    sub_001ADBA0(d, d, -10.0f);
    sub_001AD940(m);
    sub_001AD8E0(m, m, 0.052359879f);
    sub_001AD9B0(e, m, d);
    sub_001ADAF0(to1, from, e);
    sub_001AD940(m);
    sub_001AD8E0(m, m, -0.052359879f);
    sub_001AD9B0(e, m, d);
    sub_001ADAF0(to2, from, e);

    atr = r2_atrSets3EDC24[n];
    if (atr == 0)
        return;
    cnt = atr->count04;
    body = &r2_atrBodies3EDC2C[n];
    h.count = 0;
    for (i = 0, q = *body; i < cnt; i++, q++) {
        R2_QUAD12(q);
        r = sub_00080470(p0, p1, p2, from, to1, t, out);
        r2 = sub_00080470(p0, p1, p2, from, to2, t, out);
        if (r || r2) {
            R2_HIT12();
        }
        r = sub_00080470(p1, p2, p3, from, to1, t, out);
        r2 = sub_00080470(p1, p2, p3, from, to2, t, out);
        if (r || r2) {
            R2_HIT12();
        }
    }
    r = r2_NearestPoint((const R2PtTable *)&h, from);
    if (r >= 0)
        *pa = (*body)[r].id30;

    h.count = 0;
    for (i = 0, q = *body; i < cnt; i++, q++) {
        R2_QUAD12(q);
        if (sub_00080470(p0, p1, p2, from, up, t, out)) {
            R2_HIT12();
        }
        if (sub_00080470(p1, p2, p3, from, up, t, out)) {
            R2_HIT12();
        }
    }
    r = r2_NearestPoint((const R2PtTable *)&h, from);
    if (r >= 0)
        *pb = (*body)[r].id30;
}
