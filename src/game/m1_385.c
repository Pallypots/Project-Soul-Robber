/* Area m1, file 385: third enemy type waking up. Names inferred. */
#include "m1_enemy3.h"

int   m1_AiGoto113040b(M1Actor *o, M1EnemyAi *e, int st);
void  m1_React3_186470(M1Actor *o, M1EnemyAi *e, int k);       /* regargs: o=EBX e=EDI */
void  m1_React3_186470b(M1Actor *o, M1EnemyAi *e, int k);      /* same function; keeps the two calls apart */
float sub_001B2770(const void *a, const void *b);              /* distance */
void  m1_LockMark0C56B0(M1Actor *o);
void  m1_PlShot0C62A0(M1Actor *o);
void  sub_00025D50(int a, int b);

/* 0x188120: wake-up. Phase 0: while the body is idle near home (under 60 units, under 3
   seconds in the state, not touching anything and allowed) just show the lock-on mark;
   otherwise launch: face forward, play sound 0x77 and the shot effect, shake the camera.
   Phase 1 waits for a contact; phase 2 reacts with state 2 or 1 by the AI's flag 1. */
void m1_AiWake3_188120(M1Actor *o, M1EnemyAi *e) {
    M1Enemy3State *s = (M1Enemy3State *)e->st;
    M1Enemy3State *t;
    float d;
    switch (e->phase) {
    case 0:
        d = sub_001B2770(o->pos, s->home);
        if (!(o->contact & 0x1E || e->stateTime >= 3.0f || d >= 60.0f || s->flags & 0x200)) {
            m1_LockMark0C56B0(o);
            return;
        }
        t = (M1Enemy3State *)e->st;
        t->dir[2] = 0.0f;
        t->dir[1] = 0.0f;
        t->dir[0] = 0.0f;
        t->dir[3] = 1.0f;
        s->flags &= ~0x10u;
        sub_00036750(o, 1);
        sub_000494D0(0x77, o->pos, 0);
        m1_PlShot0C62A0(o);
        sub_00025D50(1, 1);
        e->phase++;
        return;
    case 1:
        if (o->contact & 0x1E)
            e->phase = 2;
        return;
    case 2:
        if (e->aiFlagByte[0] & 1) {
            m1_React3_186470(o, e, 2);
            return;
        }
        m1_React3_186470b(o, e, 1);
        return;
    }
}
