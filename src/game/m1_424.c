/* Area m1, file 424: turn to a random slot. Names inferred. */
#include <stdint.h>
#include "m1_enemy.h"
#include "m1_turnst.h"

extern float m1_frameRate42C85C;
extern const float m1_slotYaw278428[];
extern float m1_yawBias318C10;
extern uint8_t m1_snd3E1270[];
int   r2_PickRandomSlot(M1Actor *o);           /* regargs: o=EAX */
void  sub_000A4270(int k, float *out);
void *sub_0001D960(M1Actor *o, int link);
int   sub_000E3380(void);
void  sub_00019000(void *mgr, int mode);
void  sub_000BCA50(int v);

/* 0x000F1920: stop (zero velocity and the +0x110 pair), pick a random slot and aim at its
   yaw plus the bias and the current camera value, kept within pi above the actor's yaw
   (else the actor's own yaw); remember the start yaw; unless the game mode is 4 or 5, set
   the sound manager mode 1 and value 3. r2_PickRandomSlot takes the actor in EAX; written
   here as an ordinary parameter. */
void m1_TurnToSlot0F1920(M1Actor *o, M1TurnState *s)
{
    int k, m;
    int32_t *p;
    float t, a;
    if (s == 0) for (;;) ;
    s->vF0[0] = m1_frameRate42C85C * 0.0f;
    s->vF0[1] = m1_frameRate42C85C * 0.0f;
    s->vF0[2] = m1_frameRate42C85C * 0.0f;
    s->vF0[3] = m1_frameRate42C85C * 0.0f;
    p = s->pair;
    p[0] = 0;
    p[1] = 0;
    k = r2_PickRandomSlot(o);
    if (k >= 0) {
        sub_000A4270(0, &t);
        a = m1_slotYaw278428[k] + m1_yawBias318C10 + t;
        s->targetYaw = a;
        if (a - o->yaw >= 3.1415927f)
            s->targetYaw = a - 6.2831855f;
    } else {
        s->targetYaw = o->yaw;
    }
    s->startYawA4 = o->yaw;
    sub_0001D960(o, 5);
    m = sub_000E3380();
    if (m != 4 && m != 5) {
        sub_00019000(m1_snd3E1270, 1);
        sub_000BCA50(3);
    }
}
