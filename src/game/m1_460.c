/* Area m1, file 460: flying enemy aim points (0x00114E90). Names inferred. */
#include <stdint.h>
#include "m1_aisetup.h"

void rbj_VecSub(float *out, const float *a, const float *b);
void b13_Lookup145F40(M1AiBody *o, int joint, float *m);

/* 0x00114E90: aim the flying enemy from its joints: the flat offset from its body to joint
   3 sets four aim points (heights 0, -8, -5 and 0), joint 10's height above the body
   less 5 sets the lift, and the reach (5.5) and sense (6) ranges are set.
   regargs: o=ESI. */
void m1_FlyPlace114E90(M1AiBody *o)
{
    float d[4];
    float m[16];
    b13_Lookup145F40(o, 3, m);
    rbj_VecSub(d, m + 12, o->pos60);
    b13_Lookup145F40(o, 10, m);
    o->aimA0[0] = 0.0f;
    o->aimA0[1] = 0.0f;
    o->aimA0[2] = 0.0f;
    o->aimA0[3] = 1.0f;
    o->liftB4 = m[13] - o->pos60[1] - 5.0f;
    o->aimA0[0] = d[0];
    o->aimA0[2] = d[2];
    o->reachB0 = 5.5f;
    o->lookD8[0] = 0.0f;
    o->lookD8[1] = 0.0f;
    o->lookD8[2] = 0.0f;
    o->lookD8[3] = 1.0f;
    o->lookD8[1] = -8.0f;
    o->lookD8[0] = d[0];
    o->lookD8[2] = d[2];
    o->senseE8 = 6.0f;
    o->ptF8[0] = 0.0f;
    o->ptF8[1] = 0.0f;
    o->ptF8[2] = 0.0f;
    o->ptF8[3] = 1.0f;
    o->pt108[0] = 0.0f;
    o->pt108[1] = 0.0f;
    o->pt108[2] = 0.0f;
    o->pt108[3] = 1.0f;
    o->pt108[0] = d[0];
    o->ptF8[0] = d[0];
    o->pt108[2] = d[2];
    o->ptF8[2] = d[2];
    o->ptF8[1] = -5.0f;
}
