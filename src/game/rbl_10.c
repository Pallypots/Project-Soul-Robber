/* Area rbl, file 10: small enemy flying to its target (0x0017CFE0). Names inferred. */
#include "rbl.h"

extern const float rbl_vec27A544[4];    /* 0x0027A544 */
extern const float rbl_vec27A558[4];    /* 0x0027A558 */
extern const float rbl_vec27A568[4];    /* 0x0027A568 */
extern const float rbl_vec27A578[4];    /* 0x0027A578 */
extern const uint8_t rbl_spin32B698[];  /* 0x0032B698 */
extern float a50_framesPerSecond;       /* 0x0042C964 */
void  sub_000F5DD0(void *o, float a, float b, const void *v);
int   sub_0017CF40(RblRec54 *r);        /* regargs: r=ESI */
void  sub_001AD9F0(float *d, const float *a, const float *b);   /* d = a - b */
float sub_000F5F50(const float *v);                             /* flat (XZ) length */
void *sub_000A4290(int slot);
void  sub_000A22C0(void *slot, void *o);
void  sub_000F6450(void *o, const void *p);

/* 0x0017CFE0: fly toward joint 0xC of actor (3, 7). Before launch the speed rises to
   120 per second and 0x0017CF40 decides the launch: then the speed is set to cover the
   flat distance in 0.17 s. After launch, 0.17 s later the record is released, o is
   removed and actor (3, 7) takes 1.0 damage. Each frame o moves by the speed along the
   flat direction to the joint, spins, and shrinks (to 0.425 before launch, 0.15 after),
   applying the size to its launch, collision and mover values and its scale; state 8
   once it has travelled 110 or touched something (flags 0xA). Stack args (o a). */
void rbl_FlyTo17CFE0(RblBody *o, RblBossAct *a)
{
    RblRec54 *r = (RblRec54 *)a->work278;
    float *tp;
    float d[4];
    float k, lo, num, div;

    tp = ((float *)sub_0001D0F0(sub_000E23F0(3, 7), 0xC)) + 0x1C;   /* joint position +0x70 */
    if (r->phase14 == 0) {
        k = 1.0f / a50_framesPerSecond;
        if (k * 120.0f > r->speed48) {
            r->speed48 += k * 30.0f;
            if (r->speed48 > 120.0f / a50_framesPerSecond)
                r->speed48 = 120.0f / a50_framesPerSecond;
        }
        if (sub_0017CF40(r)) {
            sub_001AD9F0(d, tp, o->pos60);
            k = sub_000F5F50(d);
            r->phase14 = 1;
            r->speed48 = 1.0f / (a50_framesPerSecond * 0.17f) * k;
            r->t10 = 0.0f;
        }
    } else {
        if (r->t10 > 0.17f) {
            sub_000A22C0(sub_000A4290(r->i18), o);
            sub_000ED780((void *)o);
            sub_000F3BF0(sub_000E23F0(3, 7), 1.0f, 4);
            return;
        }
        r->t10 += a50_frameSeconds;
    }
    sub_001AD9F0(d, tp, o->pos60);
    d[3] = 0.0f;
    sub_001AD7E0(d, d);
    sub_001ADB60(d, d, r->speed48);
    sub_001ADAF0(o->pos60, o->pos60, d);
    o->pos60[3] = 1.0f;
    sub_000F6450(o, rbl_spin32B698);
    r->dist44 += r->speed48;
    if (r->phase14 == 0) {
        lo = 0.425000012f;
        if (!(r->size20 > lo))
            goto set;
        div = 40.0f / a50_frameUnits;
        num = 0.0749999881f;
    } else {
        lo = 0.150000006f;
        if (!(r->size20 > lo))
            goto set;
        div = a50_framesPerSecond * 0.300000012f;
        num = 0.349999994f;
    }
    r->size20 -= num / div;
    if (lo > r->size20)
        r->size20 = lo;
set:
    sub_000F5D60(o, r->size20, -10.0f, 6.0f, rbl_vec27A544);
    sub_000F5DD0(o, r->size20, 6.66f, rbl_vec27A558);
    sub_000F5E30(o, r->size20, rbl_vec27A568, rbl_vec27A578);
    o->scale70[2] = r->size20;
    o->scale70[1] = r->size20;
    o->scale70[0] = r->size20;
    if (r->dist44 >= 110.0f || (o->flags128 & 0xA))
        sub_00113040(o, a, 8);
}
