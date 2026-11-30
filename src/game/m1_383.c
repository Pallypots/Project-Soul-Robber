/* Area m1, file 383: third enemy type taking a hit. Names inferred. */
#include "m1_enemy3.h"

int  sub_00185680(void);                                     /* regargs: pick hit reaction */
void m1_React3_186470(M1Actor *o, M1EnemyAi *e, int k);      /* regargs: o=EBX e=EDI */

/* 0x186600: take a hit: a dead body ignores it; store the hit and subtract the damage
   (death flags the body and the state); react with the state 0x185680 picks unless it is
   0xB. Returns 1 for kind-1 hits, else -1. */
int m1_TakeHit3_186600(M1Actor *o, M1EnemyAi *e, M1Hit *hit) {
    M1Enemy3State *s = (M1Enemy3State *)e->st;
    float v;
    int k, r;
    if (o->bodyFlags & 8)
        return 0;
    s->lastHit = *hit;
    v = e->hp - s->lastHit.damage;
    e->hp = v;
    if (0.0f >= v) {
        e->hp = 0.0f;
        o->bodyFlags |= 8;
        s->flags |= 0x80;
    }
    k = sub_00185680();
    r = sub_00146030(s->lastHit.kind) == 1 ? 1 : -1;
    if (k != 0xB)
        m1_React3_186470(o, e, k);
    return r;
}
