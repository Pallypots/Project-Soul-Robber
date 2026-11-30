/* Area r1g, group 12: scaled position for a chain of character units (0x000D0480). Names inferred. */
#include "r1g.h"

/* 0x000D0480: for u and each child unit flagged 1, store v * k (w copied as is) as its model
   position (+0xD0). The model test reads the first unit's model each time, as the original
   does. Inputs u in ESI, v in EDX and k in XMM0; written as ordinary parameters. */
void r1g_CharUnitSetPos(R1gCharUnit *u, const float *v, float k)
{
    R1gCharUnit *c = u;
    if (!u)
        return;
    do {
        if ((c->flags & 1) && u->model) {
            R1gModel *m = (R1gModel *)c->model;
            m->at.t9.pos[0] = v[0] * k;
            m->at.t9.pos[1] = v[1] * k;
            m->at.t9.pos[2] = v[2] * k;
            m->at.t9.pos[3] = v[3];
        }
        c = c->child;
    } while (c);
}
