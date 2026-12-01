/* Area m1, file 421: turn towards the player. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_enemy.h"

__m128 sub_0010A140(M1Actor *o, const float *p);  /* regargs: o=ESI p=EAX; signed yaw to p in XMM0 */
void  sub_0010FD50(M1Actor *o);                   /* regargs: o=EAX */
void  rbg_GroupAnim0F3DA0(M1Actor *o, int move, int a, int b);

/* 0x001108F0: once the hold time reaches 4 or the player is within 2 degrees of straight
   ahead, hand over to 0x10FD50; otherwise play the turn move (3 right, 4 left), turn by
   the angle clamped to +-3 degrees and wrap the yaw into [-pi, pi]. The callees take
   register inputs; written here as ordinary parameters. */
void m1_TurnToPlayer1108F0(M1Actor *o, M1EnemyAi *ai)
{
    float d, y;
    if (o == 0) for (;;) ;
    d = _mm_cvtss_f32(sub_0010A140(o, g_playerObj->pos));
    if (!(ai->holdTime >= 4.0f) && !(d > -0.034906585f && d < 0.034906585f)) {
        rbg_GroupAnim0F3DA0(o, d < 0.0f ? 4 : 3, 0, 0);
        if (d >= 0.05235988f) d = 0.05235988f;
        else if (!(-0.05235988f < d)) d = -0.05235988f;
        o->yaw += d;
        if (o->yaw > 3.1415927f) {
            y = o->yaw;
            do y -= 6.2831855f; while (y > 3.1415927f);
            o->yaw = y;
        }
        if (-3.1415927f > o->yaw) {
            y = o->yaw;
            do y += 6.2831855f; while (-3.1415927f > y);
            o->yaw = y;
        }
    } else {
        sub_0010FD50(o);
    }
}
