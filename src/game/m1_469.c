/* Area m1, file 469: first enemy type state change. Names inferred. */
#include "m1_enemy.h"
#include "m1_enemy1.h"

void sub_001154A0(int k);                 /* regargs: k=ESI; stance change notice */

/* 0x117580: switch a first-type enemy to state k: reset the controller and knock-down flags,
   drop a pending item (except into state 0x1B), stop the voice and effect, announce entering
   or leaving state 13, and toggle the state-0x1E stance flag (0x800). Input e in EDI;
   written as an ordinary parameter. */
void sub_00117580(M1Actor *o, int k, M1EnemyAi *e) {
    M1Enemy1State *s = (M1Enemy1State *)e->st;
    uint32_t f;
    m1_AiReset1134B0(e);
    o->drawFlags |= 0xE0;
    o->bodyFlags &= 0xFFFFFEE8u;
    e->ctlFlags &= 0xFFFFFE8Fu;
    f = s->aiFlags & 0xFFFFBEFAu;
    s->aiFlags = f;
    if ((f & 0x400) && k != 0x1B) {
        sub_00113AA0(o, e);
        e->ctlFlags |= 0x200;
        s->aiFlags &= ~0x400u;
    }
    if (e->voice >= 0) {
        m1_SndStop048250(e->voice);
        e->voice = -1;
    }
    m1_ObjSnd05BE30(o->loopSnd);
    if (e->fx) {
        sub_00033A70(e->fx);
        e->fx = 0;
    }
    if (e->state != 13 && k == 13) {
        sub_001154A0(1);
    } else {
        if (e->state == 13 && k != 13)
            sub_001154A0(2);
        if (k == 0x1E) {
            if (!(s->aiFlags & 0x800)) {
                s->aiFlags |= 0x800;
                sub_001154A0(3);
            }
            goto go;
        }
    }
    if (s->aiFlags & 0x800) {
        s->aiFlags &= ~0x800u;
        sub_001154A0(4);
    }
go:
    m1_AiGoto113040(o, e, k);
}

M1Actor *sub_000EDC20(int kind, int id);          /* first object of kind (-1, -1: next) */
void     sub_0013DF90(M1Actor *o, int k);

/* 0x1154A0: tell every kind-2 object of group 1 about a stance change k (1 enter state 13,
   2 leave it, 3/4 stance flag set/cleared). Input k in ESI; written as an ordinary parameter. */
void sub_001154A0(int k) {
    M1Actor *o;
    for (o = sub_000EDC20(2, 1); o; o = sub_000EDC20(-1, -1))
        sub_0013DF90(o, k);
}
