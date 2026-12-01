/* Area m1, file 414: step towards a point beyond the player. Names inferred. */
#include <stdint.h>
#include "m1_enemy.h"

extern float m1_camAt318DC8[4];
void r4e_VecSub4(float *d, const float *a, const float *b);
void sub_001ADB60(float *d, const float *a, float s);
float afc_VecLengthXZ(const float *v);
void r4e_VecNormalize3(float *out, const float *in);

/* 0x0017DAB0: target = (player position - 0x318DC8) * 1.1; moves v towards the target on
   x/z by up to step, snapping to the target's x/z when closer. v arrives in ESI; written
   here as an ordinary parameter. */
void m1_StepPastPlayer17DAB0(float *v, float step)
{
    float d[4], t[4];
    r4e_VecSub4(t, g_playerObj->pos, m1_camAt318DC8);
    sub_001ADB60(t, t, 1.1f);
    r4e_VecSub4(d, t, v);
    if (afc_VecLengthXZ(d) > step) {
        d[1] = 0.0f;
        d[3] = 0.0f;
        r4e_VecNormalize3(d, d);
        v[0] += d[0] * step;
        v[2] += d[2] * step;
    } else {
        v[0] = t[0];
        v[2] = t[2];
    }
}
