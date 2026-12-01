/* Area m1, file 416: group signal. Names inferred. */
#include <stdint.h>
#include "m1_squad.h"

M1Actor *sub_000EDC20(int kind, int id);

/* 0x0011FBC0: send signal ev to every other kind-2 object from id: 4 releases a waiting
   one (and stops); 6 makes an alerted or waiting one react (flee move 0x1C, or move 0xF);
   anything else makes an alerted one play move a or b (by its facing flag) and store
   arg pa or pb. id arrives in EAX and the move in EBX for 0x11F2B0; both written here as
   ordinary parameters. */
void m1_Signal11FBC0(int id, M1Actor *self, int ev, int a, int b, int pa, int pb)
{
    M1Actor *o;
    M1SquadLink *l;
    M1SquadAi *s;
    uint32_t f;
    for (o = sub_000EDC20(2, id); o != 0; o = sub_000EDC20(-1, -1)) {
        if (o == self) continue;
        l = sub_0001D960(o, 4);
        s = l->ai;
        if (ev == 4) {
            f = s->flags4;
            if (f & 0x400000) {
                s->flags4 = (f & ~0x400000u) | 0x800000;
                return;
            }
        } else if (ev == 6) {
            f = s->flags4;
            if (f & 0x604000) {
                if (f & 0x4000) {
                    s->flags4 = f | 0x1000000;
                    sub_0011F2B0(0x1C, l);
                } else {
                    s->f80 = 0.0f;
                    sub_0011F2B0(0xF, l);
                }
            }
        } else if (s->flags4 & 0x4000) {
            if (l->flags20 & 1) {
                sub_0011F2B0(b, l);
                s->arg98 = pb;
            } else {
                sub_0011F2B0(a, l);
                s->arg98 = pa;
            }
        }
    }
}
