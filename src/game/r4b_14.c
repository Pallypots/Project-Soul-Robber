/* Area r4b, file 14: texture table free-list init (0x001B93E0). Names inferred. */
#include "r4b.h"

/* 0x001B93E0: empty the used and free lists, then clear every entry's flags
   and user and append it to the free list. The original walks the entries
   with a pointer biased to user50 (+0x50); a volatile walk pointer keeps
   that bias, so the fields are reached at fixed offsets from it. */
void r4b_TexListInit(void)
{
    R4bTexTable *t = r4_g40F390;
    uint8_t *volatile w;
    uint8_t *p;
    R4bTexEnt *e;
    uint32_t i;
    t->last = 0;
    t->first = 0;
    t->freeLast = 0;
    t->freeFirst = 0;
    w = (uint8_t *)&r4b_g40F750->user50;
    for (i = 0; i < t->count; i++, w += sizeof(R4bTexEnt)) {
        p = w;
        *(uint16_t *)(p - 0x40) = 0;            /* flags + unk11 */
        *(void **)p = 0;                        /* user50 */
        *(int32_t *)(p + 4) = 0;                /* unk54 */
        e = (R4bTexEnt *)(p - 0x50);
        if (t->freeLast == 0) {
            t->freeFirst = e;
            t->freeLast = e;
            *(R4bTexEnt **)(p - 0x30) = 0;      /* next20 */
            *(R4bTexEnt **)(p - 0x2C) = 0;      /* prev24 */
        } else {
            *(R4bTexEnt **)(p - 0x30) = 0;      /* next20 */
            *(R4bTexEnt **)(p - 0x2C) = t->freeLast;
            t->freeLast->next20 = e;
            t->freeLast = e;
        }
    }
}
