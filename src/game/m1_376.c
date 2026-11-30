/* Area m1, file 376: hovering enemy flight. Names inferred. */
#include "m1_enemy.h"
#include "m1_flyer.h"

void m1_HoverHeight11F520(M1Actor *o, M1EnemyAi *e);           /* regargs: o=EBX e=EDI */
void sub_000F5D40(void *dst, const void *src);                  /* copy vec3 */
void sub_001ADCD0(float *d, const float *a, const float *b, float t);   /* lerp */
void sub_00145A50(float *d, const float *a, const float *b, float t);   /* curve blend */
void sub_00145C90(float *d, M1Basis *m, const float *p);       /* direction to p in body space */
void sub_00145CD0(float *d, const float *a, float len);        /* clamp length */
void sub_001ADBA0(float *d, const float *a, float k);          /* d = a * k */

/* 0x120C80: fly a hovering enemy: advance along its flight segment (or snap to the point),
   steer toward the point (twice as fast when hurrying), hold height, blend the look target,
   and cap the move at 95% of the body's reach. */
void m1_HoverFly120C80(M1Actor *o, M1EnemyAi *e) {
    M1FlyerState *s = (M1FlyerState *)e->st;
    M1FlyerState *s2;
    if (s->hoverFlags & 8) {
        sub_000F5D40(s->point, s->from);
    } else {
        sub_001ADCD0(s->point, s->from, s->to, s->t);
        s->t = s->dt + s->t;
        if (s->t > 1.0f)
            s->t = 1.0f;
    }
    sub_00145C90(e->move, o->basis, s->point);
    if (s->hurry > 0.0f)
        sub_001ADBA0(e->move, e->move, 2.0f);
    m1_HoverHeight11F520(o, e);
    s2 = (M1FlyerState *)e->st;
    if (s2->hoverFlags & 4) {
        sub_00145A50(s2->look, s2->lookTo, s2->lookFrom, s2->lookT);
        s2->lookT = s2->lookDt + s2->lookT;
        if (s2->lookT > 1.0f)
            s2->lookT = 1.0f;
    }
    sub_00145CD0(e->move, e->move, o->colReach * 0.95f);
    s->hoverFlags &= ~0x20000000u;
}
