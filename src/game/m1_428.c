/* Area m1, file 428: minion intro sequence. Names inferred. */
#include <stdint.h>
#include "m1_enemy.h"
#include "m1_minion.h"

extern float m1_frameRate42C85C;
void r1_NodeShow(void *node);
int  sub_000F5D00(M1Actor *o);              /* nonzero once the actor's node is active */
void sub_000FE330(int id);
void sub_00194CA0(void *h, void *anim);
void sub_0001D7A0(void *h);
void sub_0001D720(void *h);
void sub_00194D30(void *h, int k);
void sub_000F3D10(M1Actor *o, void *s, int st);

/* 0x000FF0D0: step the minion intro: 0 waits 0.15 then shows the node; 1 waits for the actor's
   node; 2 waits again, plays cue 0x26 and restarts the timer; 3 waits 0.0666, then starts the
   entrance animation, plays sound 0x147 at the actor, makes it solid and enters state 0x23.
   Each wait counts up by the frame rate. */
void m1_MinionIntro0FF0D0(M1Actor *o, void *st)
{
    M1Minion *m = m1_minion3F6120;
    switch (m->step9C) {
    case 0:
        if (m->tA0 > 0.15f) {
            r1_NodeShow(m->node94);
            m->step9C++;
            return;
        }
        break;
    case 1:
        if (sub_000F5D00(o))
            m->step9C++;
        return;
    case 2:
        if (sub_000F5D00(o)) {
            sub_000FE330(0x26);
            m->tA0 = 0.0f;
            m->step9C++;
        }
        return;
    case 3:
        if (m->tA0 > 0.0666f) {
            m->started1AE = 1;
            sub_00194CA0(m->h1A8, m->anim8C);
            sub_0001D7A0(m1_minion3F6120->anim8C);
            sub_0001D720(m1_minion3F6120->h1A8);
            sub_00194D30(m->h1A8, 7);
            sub_000494D0(0x147, o->pos, 1);
            o->bodyFlags = (o->bodyFlags & ~0x220u) | 0x41;
            sub_000F3D10(o, st, 0x23);
            return;
        }
        break;
    default:
        return;
    }
    m->tA0 += m1_frameRate42C85C;
}
