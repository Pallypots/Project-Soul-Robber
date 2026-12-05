/* Area m1, file 476: first-type enemy turn-and-wait phases (0x11CE20). Names inferred. */
#include <xmmintrin.h>
#include "m1_enemy.h"
#include "m1_enemy1.h"

typedef int (*M1HitTestFn)(M1Actor *o, M1EnemyAi *e, float *v);
extern M1HitTestFn r2_fn31B0C4[];          /* 0x31B0C4 hit tests */
extern float r2_vec279598[][4];             /* 0x279598 their parameters */
M1Spin *m1_Quest113430(M1EnemyAi *e, int k);
int  r2_GetHitKind(M1EnemyAi *e, int *out);                 /* regargs: e=ECX out=EDX */
int  r2_CallTbl31B0C4(int a, M1EnemyAi *e, M1Actor *o);     /* regargs: a=EAX e=EDX */

/* 0x11CE20: phase 0 (after 23 frames) turns towards the target side for a short spin;
   phase 1 (60 frames) starts channel 3; phase 2 (87 frames) clears the turn flags; phase 3,
   once the animation ends, picks the next state: 3 on a hit test, a reported hit, 5 when
   not engaged, 7/8 when flagged, 15 on a second hit test, 12 when the target is close,
   else 5 with a one-second timer. */
void m1_TurnWait11CE20(M1Actor *o, M1EnemyAi *e) {
    M1Spin *sp;
    int k;
    switch (e->phase) {
    case 0:
        if (!(e->holdTime >= 23.0f / m1_frameTime42C858 * m1_frameRate42C85C))
            return;
        o->bodyFlags |= 6;
        sp = m1_Quest113430(e, 3);
        if (e->targetSide > 0.0f) {
            sp->a = m1_frameTime42C858 * 0.052359879f;
            sp->c = 0.17453294f;
        } else {
            sp->b = _mm_cvtss_f32(_mm_sub_ss(_mm_setzero_ps(),
                        _mm_mul_ss(_mm_load_ss(&m1_frameTime42C858), _mm_set_ss(0.052359879f))));
            sp->d = -0.17453294f;
        }
        e->phase++;
        return;
    case 1:
        if (!(e->holdTime >= 60.0f / m1_frameTime42C858 * m1_frameRate42C85C))
            return;
        sub_00113480(e, 3);
        e->phase++;
        return;
    case 2:
        if (!(e->holdTime >= 87.0f / m1_frameTime42C858 * m1_frameRate42C85C))
            return;
        o->bodyFlags &= ~6u;
        e->phase++;
        return;
    case 3:
        if (!sub_000833E0(o->anim))
            return;
        if (r2_fn31B0C4[0](o, e, r2_vec279598[0])) {
            k = 3;
        } else if (r2_GetHitKind(e, &k)) {
        } else if (!(((M1Enemy1State *)e->st)->aiFlags & 8)) {
            e->timer = 0.0f;
            k = 5;
        } else if (e->ctlFlags & 0x100) {
            k = (e->aiFlagByte[2] & 1 ? 1 : 0) + 7;
        } else {
            if (e->aiFlagByte[2] & 1) {
                if (r2_CallTbl31B0C4(1, e, o)) {
                    k = 15;
                    goto go;
                }
            } else {
                k = 12;
                if (e->prevState != 12 && 40.0f > e->targetDist)
                    goto go;
            }
            e->timer = 60.0f / m1_frameTime42C858 * m1_frameRate42C85C;
            k = 5;
        }
    go:
        if (e->ctlFlags & 0x100)
            m1_gF3F7504 = 240.0f / m1_frameTime42C858 * m1_frameRate42C85C;
        e->ctlFlags = (e->ctlFlags & ~0x100u) | 0x10;
        sub_00113480(e, 2);
        m1_AiGoto113040(o, e, k);
        return;
    }
}
