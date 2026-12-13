/* Area ac0: character/actor helpers (ac0_9). Names inferred. */
#include "ac0.h"

void m1_JointRootApply0C7DC0(Ac0Fx *e);   /* regargs: e=ESI; written as an ordinary parameter */
void m1_SwirlStepC7E70(Ac0Fx *e);

/* 0x000C9980: step every live effect record: rebuild its root (0xC7DC0) and
   run its handler from a local four-entry table (all 0xC7E70); when the
   record asks for release, disable and detach its node and reset the record
   (points at the origin with w = 1, scale 0.01). The walk pointer sits at
   +0xC of each record like the original; the volatile copy keeps cl from
   rebasing it (precedent m3_35). */
void ac0_FxStep0C9980(void)
{
    void (*volatile tbl[4])(Ac0Fx *);
    uint8_t *q;
    for (q = (uint8_t *)&g_ac0_fx[0] + 0xC; (int32_t)q < (int32_t)((uint8_t *)&g_ac0_fx[4] + 0xC); q += sizeof(Ac0Fx)) {
        uint8_t *volatile vq = q;
        Ac0Fx *e = (Ac0Fx *)(vq - 0xC);
        if (!(e->flags & 1))
            continue;
        m1_JointRootApply0C7DC0(e);
        tbl[0] = m1_SwirlStepC7E70;
        tbl[1] = m1_SwirlStepC7E70;
        tbl[2] = m1_SwirlStepC7E70;
        tbl[3] = m1_SwirlStepC7E70;
        tbl[e->kind](e);
        if (!(e->flags & 2))
            continue;
        e->node->flags0C &= ~1u;
        sub_0001EB80(e->node);
        e->f04 = 0.0f; e->f08 = 0.0f;
        e->v18[2] = 0.0f; e->v18[1] = 0.0f; e->v18[0] = 0.0f;
        e->v28[2] = 0.0f; e->v28[1] = 0.0f; e->v28[0] = 0.0f;
        e->v48[3] = 0.0f; e->v48[2] = 0.0f; e->v48[1] = 0.0f; e->v48[0] = 0.0f;
        e->flags = 0; e->kind = 0; e->i10 = 0;
        e->scale38[3] = 0.01f; e->scale38[2] = 0.01f; e->scale38[1] = 0.01f; e->scale38[0] = 0.01f;
        e->v28[3] = 1.0f;
        e->v18[3] = 1.0f;
        e->node = 0;
    }
}
