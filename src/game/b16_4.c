/* Area b16, group 4: hop-and-turn state (0x0016A2A0). Names inferred. */
#include "b16.h"

extern B16Model *b16_jackModel; /* 0x00420E98 (b16_player as a model) */
extern float b16_frameUnits;   /* 0x0042C858 */
extern float b16_frameDelta;   /* 0x0042C85C */
float r4_DistanceXZ(const float *a, const float *b);
float b1b_EnemyAim(B16Model *m, const float *target);
int   sub_000833E0(B16Anim *anim);          /* animation finished */
int   r3c_InFront169D30(B16Model *m);       /* regarg EDI */

/* 0x0016A2A0: play anims 1 and 2 (then wait 20 frames), turning toward the
   target point (or Jack) while waiting; anim 3 drops; afterwards pick the
   next state: 5 when close and facing (flag 0x40), 6 with flag 0x20,
   otherwise rest (40 frames when in front) or state 2 once f04 ran out. */
void b16_StateHop(B16Model *m, B16Act *a)
{
    B16Work *w = a->work;
    const float *target;
    float dist, aim;
    uint32_t fl;
    if (w->point < 0)
        target = b16_jackModel->pos60;
    else
        target = b16_points[w->point];
    dist = r4_DistanceXZ(m->pos60, target);
    aim = b1b_EnemyAim(m, target);
    switch (a->step) {
    case 0:
        b16_PlayAnim(m, a, 1);
        a->step++;
    case 1:
        if (sub_000833E0(m->anim)) {
            b16_PlayAnim(m, a, 2);
            a->timer = 20.0f / b16_frameUnits * b16_frameDelta;
            a->step++;
            break;
        }
        if (w->flags & 0x40) {
            if (aim > 0.139626339f) {
                m->yaw54 = b16_frameUnits * 0.0872664675f + m->yaw54;
                break;
            }
            if (-0.139626339f > aim)
                m->yaw54 = m->yaw54 - b16_frameUnits * 0.0872664675f;
            break;
        }
        if (aim > 0.0f && 2.79252696f > aim) {
            m->yaw54 = m->yaw54 - b16_frameUnits * 0.052359879f;
            break;
        }
        if (0.0f > aim && aim > 2.79252696f)
            m->yaw54 = b16_frameUnits * 0.052359879f + m->yaw54;
        break;
    case 2:
        m->vy88 = 0.0f - b16_frameDelta * 35.0f;
        if (sub_000833E0(m->anim)) {
            b16_PlayAnim(m, a, 3);
            a->step++;
        }
        break;
    case 3:
        if (!sub_000833E0(m->anim)) break;
        fl = w->flags;
        if (fl & 0x40) {
            if (12.0f > dist && 0.523598790f > aim && aim > -0.523598790f) {
                b16_SetState(m, a, 5);
                break;
            }
        } else if (fl & 0x20) {
            b16_SetState(m, a, 6);
            break;
        } else if (r3c_InFront169D30(m)) {
            w->f04 = 40.0f / b16_frameUnits + w->f04;
        } else if (0.0f > w->f04) {
            w->flags |= 8;
            b16_SetState(m, a, 2);
            break;
        }
        a->step = 0;
        break;
    }
}
