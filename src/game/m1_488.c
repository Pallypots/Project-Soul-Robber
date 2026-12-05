/* Area m1, file 488: node colour tint (0x001B6310). Names inferred. */
#include "m1_nodemgr.h"

#define M1_TINT(k) { \
    float v = (float)src->col84[k] * m->tint[(k) & 3]; \
    float t; \
    if (0.0f > v) t = 0.0f; \
    else if (v > 255.0f) t = 255.0f; \
    else t = v; \
    n->col110[k] = (uint8_t)(int32_t)(double)t; }

/* 0x001B6310: store the colour scale and multiply both RGBA colour sets of every
   node's material by it, clamped to 0..255. */
void m1_NodesTint1B6310(M1NodeMgr *m, float r, float g, float b, float a)
{
    uint32_t i;
    m->tint[0] = r;
    m->tint[1] = g;
    m->tint[2] = b;
    m->tint[3] = a;
    for (i = 0; i < m->nB0; i++) {
        M1Node *n = &m->nodesB4[i];
        M1NodeMat *src = n->mat118;
        if (!src)
            continue;
        M1_TINT(0) M1_TINT(1) M1_TINT(2) M1_TINT(3)
        M1_TINT(4) M1_TINT(5) M1_TINT(6) M1_TINT(7)
    }
}
