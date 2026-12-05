/* Area m1, file 500: joint root to actor basis at 0xC7DC0. Names inferred. */
#include "m1_enemy.h"
#include "m1_joint.h"

void sub_000F5D40(float *dst, const float *src);
void sub_001AD940(float *m);
void sub_001AD8E0(float *out, const float *in, float a);
void sub_001ADBA0(float *out, const float *in, float k);
void sub_001ADA40(M1Basis *dst, const float *m);

/* 0xC7DC0: copy the root position to the actor, then rebuild the actor's basis: identity turned by the yaw,
   rows scaled by the three scales, translation = actor position.  regargs: r=ESI */
void m1_JointRootApply0C7DC0(M1JR249 *r)
{
    float m[16];
    M1Basis *b = r->actor58->basis;
    sub_000F5D40(r->actor58->pos, r->pos18);
    r->posW24 = 1.0f;
    r->actor58->posW = 1.0f;
    sub_001AD940(m);
    sub_001AD8E0(m, m, r->yaw2C);
    sub_001ADBA0(m, m, r->scale38[0]);
    sub_001ADBA0(m + 4, m + 4, r->scale38[1]);
    sub_001ADBA0(m + 8, m + 8, r->scale38[2]);
    sub_000F5D40(m + 12, r->actor58->pos);
    sub_001ADA40(b, m);
}
