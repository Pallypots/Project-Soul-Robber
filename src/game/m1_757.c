/* Area m1, file 757: first enemy type, idle check (0x00121540). Names inferred.
   Types come from m1_enemy.h / m1_enemy1.h. */
#include <stdint.h>
#include "m1_enemy.h"
#include "m1_enemy1.h"

int   sub_0011EDE0(int idx, M1Actor *o);                    /* regargs: idx=EAX o=EBX */
void  sub_0011F2B0(M1Actor *o, int k, M1EnemyAi *e);        /* regargs: o=EDI k=EBX */
void  sub_0011F2B0b(M1Actor *o, int k, M1EnemyAi *e);       /* same; keeps the timer-out call apart */
int   rfl_FacingInRange(M1Actor *o, float x, float z, float lo, float hi);
float sub_001B2770(const float *a, const float *b);         /* distance */

/* 0x00121540: flag 0x8000, or (unless flag 0x10000000) condition lists 0-2, go to
   move 0x11; condition list 0x18 goes to move 0x14; timer run out goes to move 1; so
   does Jack facing away from the enemy (outside +-135 degrees) or being nearer than 20
   or 80 and more units away. */
void m1_IdleCheck121540(M1Actor *o, M1EnemyAi *e)
{
    M1Enemy1State *s = (M1Enemy1State *)e->st;
    uint32_t f = s->aiFlags;
    volatile float d;                     /* the original spills the distance and re-reads it */
    volatile int hit;

    hit = (int16_t)f < 0 ||
        (!(f & 0x10000000) &&
         (sub_0011EDE0(0, o) || sub_0011EDE0(1, o) || sub_0011EDE0(2, o)));
    if (hit) {                            /* volatile keeps the move-0x11 exit inline */
        sub_0011F2B0(o, 0x11, e);
        return;
    }
    if (sub_0011EDE0(0x18, o)) {
        sub_0011F2B0(o, 0x14, e);
        return;
    }
    if (0.0f >= e->timer) {
        sub_0011F2B0b(o, 1, e);
        return;
    }
    if (!rfl_FacingInRange(g_playerObj, o->pos[0], o->pos[2], 2.3561945f, -2.3561945f)) {
        d = sub_001B2770(g_playerObj->pos, o->pos);
        if (!(d >= 80.0f) && !(20.0f >= d))
            return;
    }
    sub_0011F2B0(o, 1, e);
}
