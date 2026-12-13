/* Area ac0: character/actor helpers (ac0_10). Names inferred. */
#include "ac0.h"

/* 0x000CB540: unless the actor is locked (flag 0x10000000) or targeting is
   off (0x413144), sort the cycle entries by key (+0x4A8, ascending) with a
   selection sort over a local key copy, carrying the order indices
   (+0x528, first set to 0..n-1). The fill walks the order array and reads
   the key 0x80 bytes below it, like the original. */
void ac0_CycSort0CB540(Ac0Actor *a)
{
    int32_t key[32];
    int32_t *p;
    int32_t *volatile q;        /* keeps the store before the pointer bump */
    int32_t *pk;
    int32_t cur, min, t, u;
    int i, j, m;

    if (a->flags150 & 0x10000000)
        return;
    if (!g_ac0_413144)
        return;
    if (a->cycCount < 2)
        return;
    for (i = 0, q = a->cycOrder; i < a->cycCount; i++, q++) {
        t = q[-32];
        *q = i;
        key[i] = t;
    }
    p = a->cycOrder;
    for (i = 0; i < a->cycCount - 1; p++) {
        cur = key[i];
        min = cur;
        pk = &key[i];
        m = i;
        i++;
        for (j = i; j < a->cycCount; j++) {
            if (min > key[j]) {
                min = key[j];
                m = j;
            }
        }
        t = key[m];
        u = a->cycOrder[m];
        *pk = t;
        key[m] = cur;
        t = *p;
        *p = u;
        a->cycOrder[m] = t;
    }
}
