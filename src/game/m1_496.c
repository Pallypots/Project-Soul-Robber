/* Area m1, file 496: joint reset loop at 0xC9280. Names inferred. */
#include "m1_joint.h"

extern float m1_frameTime42C858;
void m1_JointStep0C7A10(M1JP249 *p, M1JM249 *m);

/* 0x000C9280: clear the rotation, reset the scale, step the four joints into bones 1-4 and add 0.3 * frame units
   to each joint's vertical speed (regargs: o=EAX). */
void m1_JointsStep0C9280(M1JO249 *o)
{
    M1JS249 *s = o->hostE8->skel20;
    int i;
    o->rot24[2] = 0.0f;
    o->rot24[1] = 0.0f;
    o->rot24[0] = 0.0f;
    o->scale30 = 1.0f;
    for (i = 1; i < 5; i++) {
        m1_JointStep0C7A10(&o->joints58[i - 1], &s->bonesC4[i].m);
        o->joints58[i - 1].f20 += m1_frameTime42C858 * 0.3f;
    }
}
