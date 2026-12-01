/* Area m1, file 410: fade an animation in over one second, then change state. Names inferred. */
#include "m1_enemy.h"
#include "m1_stepper.h"

extern float m1_frameTime42C858;
extern float m1_frameRate42C85C;
void m1_AnimScale0EE6D0(M1Actor *o, float t);
/* 0x16C820 takes the stepper in EAX and the actor in EDI; written as ordinary parameters. */
void r3_SetState16C820(M1Stepper *s, M1Actor *o, int state);

/* 0x16D5E0: phase 0 scales o's animation by the elapsed share of one second (60 frame-rate
   units) while the timer counts down; when it runs out, full speed, timer reset to one
   second and phase 1. Phase 1 switches to state 10 once the timer runs out. */
void m1_AnimRamp16D5E0(M1Actor *o, M1Stepper *s)
{
    switch (s->phase) {
    case 0: {
        float span = m1_frameRate42C85C * 60.0f;
        m1_AnimScale0EE6D0(o, (span - s->timer) / span);
        if (0.0f > s->timer) {
            m1_AnimScale0EE6D0(o, 1.0f);
            s->timer = 60.0f / m1_frameTime42C858 * m1_frameRate42C85C;
            s->phase++;
        }
        break;
    }
    case 1:
        if (0.0f > s->timer)
            r3_SetState16C820(s, o, 10);
        break;
    }
}

/* Register-input callees (actor in EAX) written as ordinary parameters. */
void r3e_Restart170400(M1Actor *o);      /* 0x00170400 regargs o=EAX */
void m1_BurstApart16FF30(M1Actor *o);
void a3b_Fwd130(M1Actor *o, int k);      /* 0x00036750 */
void m1_BoneStep1700C0(M1Actor *o);      /* 0x001700C0 regargs o=EAX */
void r2d_ObjDestroy(M1Actor *o);         /* 0x000ED780 */

/* 0x170750: phase 0 restarts the actor (draw flag 0x20 off, body flags 0xD on) and resets the
   vector to (0, 0, 0, 1); phase 1 bursts it apart and forwards 0; phase 2 steps its bones and
   destroys it once progress passes 1. */
void m1_BurstStep170750(M1Actor *o, M1Stepper *s)
{
    switch (s->phase) {
    case 0:
        r3e_Restart170400(o);
        o->drawFlags &= ~0x20u;
        o->bodyFlags |= 0xD;
        s->vec[0] = 0.0f;
        s->vec[1] = 0.0f;
        s->vec[2] = 0.0f;
        s->vec[3] = 1.0f;
        s->phase++;
        break;
    case 1:
        m1_BurstApart16FF30(o);
        a3b_Fwd130(o, 0);
        s->phase++;
        break;
    case 2:
        m1_BoneStep1700C0(o);
        if (s->progress > 1.0f)
            r2d_ObjDestroy(o);
        break;
    }
}
