/* Area m1, file 439: quarter-turn enemy gun aim (0x00180EF0). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_quarter.h"

extern float m1_quarterYaw27A89C[];                      /* 0x0027A89C base yaw per quarter */
float *sub_0001D0F0(M1QuarterBody *o, int joint);        /* joint matrix block */
void  rbj_VecSub(float *out, const float *a, const float *b);
float sub_001A3EC0(float y, float x);                    /* atan2 */
float rbj_Sqrt(float x);
void  rbj_MatIdentity(float *m);
void  rbj_MatRotX(float *out, const float *m, float a);
void  rbj_MatMul(float *out, const float *a, const void *b);

/* 0x00180EF0: aim the gun of q at its aim point: the body yaw is the direction to the point
   plus the quarter's base yaw plus pi, wrapped to [-pi, pi]; the pitch is the elevation less
   0.244, wrapped the same way. The gun matrix becomes joint 2's matrix times the gun, then
   times a pitch rotation; the result's row 1 y is kept as the gun pitch. regargs: q=EDI. */
void m1_QuarterAim180EF0(M1QuarterState *q)
{
    float m[16];
    float d[4];
    float a;
    float x;
    M1QuarterBody *o = q->body0;
    float *j = sub_0001D0F0(o, 2);
    M1QuarterModel *g = q->gun34;
    rbj_VecSub(d, q->vel24, g->pos70);
    if ((o->yaw54 = sub_001A3EC0(d[0], d[2]) + m1_quarterYaw27A89C[q->quad8] + 3.14159274f) > 3.14159274f) {
        x = o->yaw54;
        do {
            x -= 6.28318548f;
        } while (x > 3.14159274f);
        o->yaw54 = x;
    }
    if (-3.14159274f > o->yaw54) {
        x = o->yaw54;
        do {
            x += 6.28318548f;
        } while (-3.14159274f > x);
        o->yaw54 = x;
    }
    a = rbj_Sqrt(d[0] * d[0] + d[2] * d[2]);
    a = sub_001A3EC0(d[1], a) - 0.244346097f;
    if (a > 3.14159274f) {
        do {
            a -= 6.28318548f;
        } while (a > 3.14159274f);
    }
    if (-3.14159274f > a) {
        do {
            a += 6.28318548f;
        } while (-3.14159274f > a);
    }
    rbj_MatIdentity(m);
    rbj_MatRotX(m, m, a);
    rbj_MatMul(g->mat40, j + 16, g);
    rbj_MatMul(g->mat40, g->mat40, m);
    q->pitch38 = m[5];
}
