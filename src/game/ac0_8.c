/* Area ac0: character/actor helpers (ac0_8). Names inferred. */
#include "ac0.h"

/* 0x000C87B0: reset the three companion slots to their defaults (not live,
   i04 = 1, scale 1, f18 = 0.5, three points at the origin with w = 1, no
   owner). The walk pointer sits at +8 of each slot like the original; the
   volatile copy keeps cl from rebasing it (precedent m3_35). */
void ac0_Slots_Reset0C87B0(void)
{
    uint8_t *q;
    for (q = (uint8_t *)&g_ac0_slots[0] + 8; (int32_t)q < (int32_t)((uint8_t *)&g_ac0_slots[3] + 8); q += sizeof(Ac0Slot)) {
        uint8_t *volatile vq = q;
        Ac0Slot *e = (Ac0Slot *)(vq - 8);
        e->flags = 0; e->i04 = 1; e->i08 = 0;
        e->f0C = 0.0f; e->f10 = 0.0f; e->scale14 = 1.0f;
        e->i20 = 0; e->i24 = 0;
        e->f18 = 0.5f; e->f1C = 0.0f;
        e->i28 = 0; e->i2C = 0;
        e->f30 = 0.0f;
        e->vec34[0][2] = 0.0f; e->vec34[0][1] = 0.0f; e->vec34[0][0] = 0.0f;
        e->vec34[1][2] = 0.0f; e->vec34[1][1] = 0.0f; e->vec34[1][0] = 0.0f;
        e->vec34[2][2] = 0.0f; e->vec34[2][1] = 0.0f; e->vec34[2][0] = 0.0f;
        e->vec34[2][3] = 1.0f; e->vec34[1][3] = 1.0f; e->vec34[0][3] = 1.0f;
        e->owner = 0;
    }
}
