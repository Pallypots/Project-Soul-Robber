/* Area ac0: character/actor helpers (ac0_13). Names inferred. */
#include "ac0.h"

/* 0x000C93D0: reset the four effect slots (not live, no handler, both
   points at the origin with w = 1, scale 0.01, no node). The walk
   pointer sits at +8 of each slot like the original; the volatile copy
   keeps cl from rebasing it (as 0x000C87B0). */
void ac0_FxReset0C93D0(void)
{
    uint8_t *q;
    for (q = (uint8_t *)&g_ac0_fx[0] + 8; (int32_t)q < (int32_t)((uint8_t *)&g_ac0_fx[4] + 8); q += sizeof(Ac0Fx)) {
        uint8_t *volatile vq = q;
        Ac0Fx *e = (Ac0Fx *)(vq - 8);
        e->flags = 0; e->f04 = 0.0f; e->f08 = 0.0f;
        e->kind = 0; e->i10 = 0;
        e->v18[2] = 0.0f; e->v18[1] = 0.0f; e->v18[0] = 0.0f;
        e->v28[2] = 0.0f; e->v28[1] = 0.0f; e->v28[0] = 0.0f;
        e->scale38[3] = 0.01f; e->scale38[2] = 0.01f; e->scale38[1] = 0.01f; e->scale38[0] = 0.01f;
        e->v48[3] = 0.0f; e->v48[2] = 0.0f; e->v48[1] = 0.0f; e->v48[0] = 0.0f;
        e->v28[3] = 1.0f; e->v18[3] = 1.0f;
        e->node = 0;
    }
}
