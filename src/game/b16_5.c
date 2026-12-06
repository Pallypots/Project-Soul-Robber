/* Area b16, file 5: turn toward the target, then start the attack (0x0016D940). Names inferred. */
#include "b16.h"

/* view of the work block (B16Work) for this handler */
typedef struct B16WorkYaw5 {
    uint32_t flags;            /* +0x00 */
    uint8_t  unk04[8];
    float    target0C[4];      /* +0x0C point to turn toward */
    uint8_t  unk1C[0x3C - 0x1C];
    float    yaw3C;            /* +0x3C saved yaw */
} B16WorkYaw5;

int32_t sub_000833E0(void *m);
float   b1b_EnemyAim(B16Model *m, const void *target);   /* angle to the target */

static __forceinline void b16_ArmTurn5(B16Model *m, B16Act *a, int state)
{
    B16WorkYaw5 *w = (B16WorkYaw5 *)a->work;

    w->flags &= ~0xC00;
    b16_SetState(m, a, state);
    if (w->flags & 0xC00) {
        w->flags &= ~0x2000;
        return;
    }
    w->flags |= 0x2000;
    w->yaw3C = m->yaw54;
}

/* 0x0016D940: while the animation is still running, turn one degree per call
   toward the target when it is more than 20 degrees off. When it ends: with
   work flag 0x8000 play animation 0, set actor flag 1 and go to state 8,
   otherwise state 9; then, unless flags 0xC00 came back set, set flag 0x2000
   and save the yaw at +0x3C (else clear 0x2000). */
void b16_TurnThenAttack16D940(B16Model *m, B16Act *a)
{
    B16WorkYaw5 *w = (B16WorkYaw5 *)a->work;
    float d;

    if (sub_000833E0(m->anim)) {
        if ((int16_t)w->flags < 0) {
            b16_PlayAnim(m, a, 0);
            a->flags4C |= 1;
            b16_ArmTurn5(m, a, 8);
            return;
        }
        b16_ArmTurn5(m, a, 9);
        return;
    }
    d = b1b_EnemyAim(m, w->target0C);
    if (d > 0.34906587f)
        m->yaw54 += 0.017453292f;
    else if (-0.34906587f > d)
        m->yaw54 -= 0.017453292f;
}
