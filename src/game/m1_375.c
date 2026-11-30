/* Area m1, file 375: hovering enemy height. Names inferred. */
#include "m1_enemy.h"
#include "m1_flyer.h"
#include <xmmintrin.h>

float sub_001A3ED0(float a);                                  /* sin */

/* 0x11F520: keep a hovering enemy at its height above its target (a held type-0xD body it
   is carrying, else the player), optionally bobbing; the climb per frame is clamped to
   +-maxClimb. Inputs o in EBX, e in EDI; written as ordinary parameters. */
void m1_HoverHeight11F520(M1Actor *o, M1EnemyAi *e) {
    M1FlyerState *s = (M1FlyerState *)e->st;
    M1Actor *t;
    float dy, h, rate, lo;
    if (!(s->hoverFlags & 1))
        return;
    if (e->targetKind == 1 && (e->target->drawFlags & 1) && e->target->kind == 0xD)
        t = e->target;
    else
        t = g_playerObj;
    dy = t->pos[1] - o->pos[1];
    h = s->height;
    if (s->hoverFlags & 2) {
        h = sub_001A3ED0(s->bobPhase) * s->bobAmp + h;
        rate = s->bobRate;
        if (s->hurry > 0.0f)
            rate = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(rate), _mm_set_ss(2.0f)));   /* keeps mulss by 2.0 */
        s->bobPhase += rate;
        if (s->bobPhase > 6.2831855f)
            s->bobPhase -= 6.2831855f;
    }
    h += dy;
    if (h > s->maxClimb) {
        e->move[1] += s->maxClimb;
        return;
    }
    lo = 0.0f - s->maxClimb;
    if (lo > h)
        h = lo;
    e->move[1] += h;
}
