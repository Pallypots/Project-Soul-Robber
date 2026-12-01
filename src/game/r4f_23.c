/* Area r4f, file 23: particle emitter D frame update. Names inferred. */
#include "r4f.h"

void sub_001B4C80(R4fPartD *p);              /* update one particle */

/* 0x001B68A0: when the owner's emitter is active: if a catch-up is pending and dt is
   positive, age each live particle by dt and add its template rate * dt; clear the pending
   flag; update every particle; clear the active flag. An inactive emitter is marked idle. */
void r4f_EmitDFrame(R4fEmitOwnerD *o)
{
    R4fEmitterD *e = o->emB0;
    R4fPartD *p;
    uint32_t i;
    if (e == 0) return;
    if (!(e->flagsB8 & 0x40)) {
        e->flagsB8 |= 0x20;
    } else {
        if (e->flagsB8 & 0x200) {
            if (o->dtB4 > 0.0f) {
                for (i = 0; i < e->n0B0; i++) {
                    p = &e->parts0B4[i];
                    if (p->fB0 & 1) {
                        p->tCC += o->dtB4;
                        e->parts0B4[i].vD0 += e->parts0B4[i].src118->rate18 * o->dtB4;
                    }
                }
            }
            e->flagsB8 &= ~0x200u;
        }
        for (i = 0; i < e->n0B0; i++)
            sub_001B4C80(&e->parts0B4[i]);
    }
    e->flagsB8 &= ~0x40u;
}
