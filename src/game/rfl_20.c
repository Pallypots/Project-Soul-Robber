/* Area rfl, file 20: enemy steering around obstacles. Names inferred. */
#include "rfl.h"

typedef struct RflTarget20 { uint8_t unk00[0x68]; float f68; } RflTarget20;

void afc_WrapAngle(float *a);                               /* 0x000F5ED0 */
int  m3_ProbeDirF6510(RflActor *o, float a, float d);       /* 0x000F6510 */

/* 0x0F9DB0: turn o towards the player (faster within 30), and when a probe 40 ahead
   at 50 degrees to either side hits, start steering around on the side being turned
   to (st +0xEE = 1 or 2). While steering, keep the heading offset 50 degrees and
   turn by 3 degrees per frame unit; stop when the probe is clear; close to the player
   (under 8) and facing it within 15 degrees, reverse the yaw and switch sides. Then
   step at the boss speed and set st +0xBC when t's +0x68 is over 1.5 and either the
   player is over 80 away or it exceeds st +0xB8. Stack args (o t). */
void rfl_SteerAround0F9DB0(RflActor *o, RflTarget20 *t)
{
    RflAiState *st;
    float dist, d, step, a1, a2;
    st = sub_000F5F80(o);
    dist = r4_DistanceXZ(o->pos60, rfl_playerObj->pos60);
    if (st->sideEE == 0) {
        d = rfl_TurnDelta(o, rfl_playerObj->pos60);
        if (30.0f > dist) step = a50_frameUnits * 0.1134464f;
        else              step = a50_frameUnits * 0.06981317f;
        if (!(d > 0.0f)) step = 0.0f - step;
        o->yaw54 -= step;
        afc_WrapAngle(&o->yaw54);
        a1 = rfl_ActorHeading(o) - 0.87266463f;
        a2 = rfl_ActorHeading(o) + 0.87266463f;
        afc_WrapAngle(&a1);
        afc_WrapAngle(&a2);
        if (m3_ProbeDirF6510(o, a1, 40.0f) || m3_ProbeDirF6510(o, a2, 40.0f)) {
            if (step >= 0.0f) st->sideEE = 1;
            else              st->sideEE = 2;
        }
    } else {
        a1 = rfl_ActorHeading(o);
        if (st->sideEE == 1) {
            step = a50_frameUnits * 0.05235988f;
            a1 = a1 + 0.87266463f;
        } else {
            step = 0.0f - a50_frameUnits * 0.05235988f;
            a1 = a1 - 0.87266463f;
        }
        afc_WrapAngle(&a1);
        o->yaw54 = step + o->yaw54;
        afc_WrapAngle(&o->yaw54);
        if (!m3_ProbeDirF6510(o, a1, 40.0f)) st->sideEE = 0;
        if (8.0f > dist) {
            d = rfl_TurnDelta(o, rfl_playerObj->pos60);
            if (0.2617994f > d && d > -0.2617994f) {
                o->yaw54 = o->yaw54 * -1.0f;
                st->sideEE = (st->sideEE == 1) + 1;
            }
        }
    }
    rfl_ActorStep(o, r2c_BossStepSpeed(o));
    if (t->f68 > 1.5f && (dist > 80.0f || t->f68 > st->waitB8))
        st->doneBC = 1;
}
