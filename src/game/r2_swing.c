/* Area r2: swing component step (0x00109740). Names inferred. */
#include "r2.h"

#define R2_PI 3.1415927f

/* 0x00109740: state 0 waits for a hit (fBC > 0 and flag 0x18), then starts a random
   1.4..2.9 s swing from angle pi with its effect and sound; state 1 drives the swing
   rate toward the far side (twice as fast in the first 1.4 s) and when the time runs
   out and f54 > 0 stops the effects and switches the actor to mode 0x19. */
void r2_SwingStep(R2Actor *a, R2Swing *s)
{
    float k;
    switch (s->state0A8) {
    case 1:
        if (s->t68 >= s->periodF8) {
            if (!(s->f54 > 0.0f))
                return;
            if (s->h94) {
                sub_00033A70(s->h94);
                s->h94 = 0;
            }
            if (s->eff98 >= 0) {
                sub_00048250(s->eff98);
                s->eff98 = -1;
            }
            r2_SetComp5Mode(a, 0x19);
            return;
        }
        k = (1.23f - s->t68) * 0.63853508f;
        if (1.4f > s->t68) {
            if (a->f50 > 0.0f && R2_PI - k > a->f50) {
                k *= 2.0f;
            } else {
                if (!(a->f50 > k - R2_PI))
                    return;
                if (0.0f < a->f50)
                    return;
                k *= -2.0f;
            }
            s->rateCC = k / (s->periodF8 * 0.25f * a50_framesPerSecond);
            return;
        }
        s->fC4 = 0.0f;
        if (a->f50 >= 0.0f)
            s->rateCC = (s->periodF8 - s->t68) * (R2_PI - a->f50);
        else
            s->rateCC = (s->periodF8 - s->t68) * (-R2_PI - a->f50);
        break;
    case 0:
        if (!(s->fBC > 0.0f))
            return;
        if (!(a->flags128 & 0x18))
            return;
        s->periodF8 = (float)aab_Rand() * 3.0518509e-05f * 1.5f + 1.4f;
        a->f50 = R2_PI;
        s->fB8 = 0.0f;
        s->fB4 = 0.0f;
        s->fC0 = 0.0f;
        s->fBC = 0.0f;
        s->rateCC = 1.5707964f / (s->periodF8 * 0.25f * a50_framesPerSecond);
        s->fC4 = 0.0f;
        if (s->h94)
            aab_Free33A40(s->h94);
        s->h94 = r2c_PushEffect(a, 1);
        if (s->eff98 < 0)
            s->eff98 = sub_000494D0(0x1BF, a->pos60, 1);
        s->t68 = 0.0f;
        s->state0A8 = 1;
        break;
    }
}

/* 0x0010BD80: state 0 starts a random hop (time 0.4..0.8 s, sideways and upward
   speeds, gravity from the frame time); state 1 flips the D0 rate while the swing angle
   is on the far side, counts hits (fBC > 0 with flag 0x18; back to state 0 below three,
   else mode 2 or 0x1A by f54) and drops the effect after the third hit. */
void r2_HopStep(R2Actor *a, R2Swing *s)
{
    float t, side, up, inv, k;
    switch (s->state0A8) {
    case 1:
        k = (1.23f - s->t68) * 0.63853508f + 2.3561945f;
        if ((a->f54 > 0.0f && k > a->f54) || (a->f54 > 0.0f - k && a->f54 <= 0.0f))
            s->fD0 *= -1.0f;
        if (s->fBC > 0.0f && (a->flags128 & 0x18)) {
            if (++s->countF8 < 3)
                s->state0A8 = 0;
            else
                r2_SetComp5Mode(a, s->f54 > 0.0f ? 2 : 0x1A);
        }
        if (s->countF8 == 3 && s->fBC > 0.0f && s->h94) {
            aab_Free33A40(s->h94);
            s->h94 = 0;
        }
        break;
    case 0:
        s->fB4 = a50_frameSeconds * 98.0f;
        s->fC0 = 0.0f;
        s->fBC = 0.0f;
        s->fB8 = 0.0f;
        s->fD0 = 0.0f;
        s->rateCC = 0.0f;
        s->fC8 = 0.0f;
        s->fC4 = 0.0f;
        t = (((float)aab_Rand() * 6.1037019e-05f - 1.0f) * 0.2f + 0.6f) * a50_framesPerSecond;
        side = ((float)aab_Rand() * 6.1037019e-05f - 1.0f) * 2.0f - 10.0f;
        up = ((float)aab_Rand() * 6.1037019e-05f - 1.0f) * 3.0f - 11.0f;
        inv = 1.0f / t;
        s->fB4 = up * -8.0f / (t * t);
        s->fC0 = inv * side;
        s->fB8 = a50_frameSeconds * 0.0f;
        s->fBC = inv * up * 4.0f;
        s->fC4 = 0.0f;
        s->fC8 = a50_frameSeconds * 7.8539820f;
        s->rateCC = inv * 50.265484f;
        s->fD0 = 0.0f;
        s->state0A8 = 1;
        break;
    }
}
