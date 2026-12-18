/* Area m1, file 760: first enemy type, hit reaction check (0x00126890). Names inferred.
   Types come from m1_enemy.h / m1_enemy1.h. */
#include <stdint.h>
#include "m1_enemy.h"
#include "m1_enemy1.h"

int   sub_0011EDE0(int idx, M1Actor *o);                    /* regargs: idx=EAX o=EBX */
void  sub_0011F2B0(M1Actor *o, int k, M1EnemyAi *e);        /* regargs: o=EDI k=EBX */
float sub_001B2770(const float *a, const float *b);         /* distance */

/* 0x00126890: flag 0x8000, or (unless flag 0x10000000) condition lists 0-2, go to
   move 0x11. Flag 0x1000 goes to move 1 (0x15 when the target is a held throwable
   body), then the distance to the target picks move 0x17 (AI bit 1 set, within 10)
   or 0x16 (within 20). */
void m1_HitCheck126890(M1Actor *o, M1EnemyAi *e)
{
    M1Enemy1State *s = (M1Enemy1State *)e->st;
    uint32_t f = s->aiFlags;
    volatile float d;
    volatile int hit;
    int k;

    hit = (int16_t)f < 0 ||
        (!(f & 0x10000000) &&
         (sub_0011EDE0(0, o) || sub_0011EDE0(1, o) || sub_0011EDE0(2, o)));
    if (hit) {                            /* volatile keeps the move-0x11 exit inline */
        sub_0011F2B0(o, 0x11, e);
        return;
    }
    if (s->aiFlags & 0x1000) {
        k = 1;
        if (e->targetKind == k && (e->target->drawFlags & k) && e->target->kind == 0xD)
            k = 0x15;
        sub_0011F2B0(o, k, e);
    }
    d = sub_001B2770(o->pos, e->target->pos);
    if (e->aiFlags & 1) {
        if (10.0f >= d) {
            sub_0011F2B0(o, 0x17, e);
            return;
        }
    } else if (20.0f >= d) {
        sub_0011F2B0(o, 0x16, e);
    }
}
