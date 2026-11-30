/* Area m1, file 384: third enemy type reaction entry. Names inferred. */
#include "m1_enemy3.h"

int m1_AiGoto113040b(M1Actor *o, M1EnemyAi *e, int st);

/* 0x186470: start reaction state k: reset the controller, clear the knock-down flags, stop
   moving, copy the AI's facing flag into the state and go to k.
   Inputs o in EBX, e in EDI; written as ordinary parameters. */
void m1_React3_186470(M1Actor *o, M1EnemyAi *e, int k) {
    M1Enemy3State *s = (M1Enemy3State *)e->st;
    uint32_t f;
    m1_AiReset1134B0(e);
    o->drawFlags |= 0x20;
    o->bodyFlags &= 0xFFFFFFD8u;
    e->ctlFlags &= ~0x100u;
    f = s->flags & 0xFFFFE7EFu;
    s->flags = f;
    s->vel[0] = 0.0f;
    s->vel[1] = 0.0f;
    s->vel[2] = 0.0f;
    if (e->aiFlagByte[0] & 1) {
        s->flags = f | 2;
        m1_AiGoto113040(o, e, k);
    } else {
        s->flags = f & ~2u;
        m1_AiGoto113040b(o, e, k);   /* second name for the same function: our cl would merge the two calls */
    }
}
