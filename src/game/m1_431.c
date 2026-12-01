/* Area m1, file 431: stun shake and flash. Names inferred. */
#include <stdint.h>
#include "m1_mob.h"

extern float m1_frameRate42C85C;
extern const float m1_flashCol319668[4];
int   sub_001C7EE1(void);                    /* rand */
float sub_001A3ED0(float a);                 /* sinf */
float sub_001A3EE0(float a);                 /* cosf */
float m1_Fmodf1A3F00(float a, float b);

/* 0x001069B0: while stunned (mode 2 with time left) shake the mob in a random direction
   (+-180 degrees, decaying 2% per frame) and blink: during the second half of each 30-frame
   period set the model colour from 0x319668 and stop; otherwise clear the shake. The model
   colour is reset to 128 grey. o arrives in EAX; written here as an ordinary parameter. */
void m1_StunShake1069B0(M1Mob *o)
{
    M1MobState *s = (M1MobState *)sub_0001D960(o, 5);
    M1MobModel *m = o->model170;
    float a, sn;
    if (s->mode80 == 2 && s->stun88 > 0.0f) {
        a = (float)(sub_001C7EE1() % 3600 - 1800) * 0.0017453294f;
        sn = sub_001A3ED0(a);
        s->shakeC0[0] = sub_001A3EE0(a) * s->shakeD0;
        s->shakeC0[1] = 0.0f;
        s->shakeC0[2] = sn * s->shakeD4;
        s->shakeC0[3] = 1.0f;
        s->shakeD0 *= 0.98f;
        s->shakeD4 *= 0.98f;
        if (m1_Fmodf1A3F00(s->stun88, m1_frameRate42C85C * 30.0f) > m1_frameRate42C85C * 30.0f * 0.5f) {
            sub_000F5D40(m->colour, m1_flashCol319668);
            return;
        }
    } else {
        s->shakeD4 = 0.0f;
        s->shakeD0 = 0.0f;
        s->shakeC0[0] = 0.0f;
        s->shakeC0[1] = 0.0f;
        s->shakeC0[2] = 0.0f;
        s->shakeC0[3] = 1.0f;
    }
    m->colour[3] = 128.0f;
    m->colour[2] = 128.0f;
    m->colour[1] = 128.0f;
    m->colour[0] = 128.0f;
}
