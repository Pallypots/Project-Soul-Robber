/* Area a8c, group 4: demo character slot pick (0x000865F0). Names inferred. */
#include "a8c.h"

/* 0x000865F0: fill the three demo character slots from the pair table t: slot 0 is 10 when
   the table has kind 6, kind 7 or the pair (4, 7). Each remaining slot takes the first
   unused character the table mentions: kind 2 ids 0/1/14 give 5, 2/3/4/16 give 8, 5/15
   give 9, 6/7 give 6; kind 4 id 2 gives 6, id 5 gives 11, ids 26/29/30/31 give 12.
   regargs: t=EDI. */
void a8c_PickDemoSlots(A8cPairTab *t)
{
    int i;
    volatile int start;
    int k;
    const A8cPair *p;
    uint32_t used;
    int32_t *slot;
    a8c_handles3ED1DC[0] = -1;
    a8c_handles3ED1DC[1] = -1;
    a8c_handles3ED1DC[2] = -1;
    for (i = 0; i < t->count04; i++)
        if (t->pairs08[i].a == 6)
            goto found;
    for (i = 0; i < t->count04; i++)
        if (t->pairs08[i].a == 7)
            goto found;
    p = t->pairs08;
    for (i = 0; i < t->count04; i++, p++)
        if (p->a == 4 && p->b == 7)
            goto found;
    start = 0;
    goto pick;
found:
    a8c_handles3ED1DC[0] = 10;
    start = 1;
pick:
    used = 0;
    for (k = start; k < 3; k++) {
        slot = &a8c_handles3ED1DC[k];
        for (i = 0; i < t->count04; i++) {
            switch (t->pairs08[i].a) {
            case 4:
                switch (t->pairs08[i].b) {
                case 5:
                    if (!(used & 0x800) && *slot == -1) {
                        *slot = 0xb;
                        used |= 0x800;
                        i = t->count04;
                    }
                    break;
                case 26: case 29: case 30: case 31:
                    if (!(used & 0x1000) && *slot == -1) {
                        *slot = 0xc;
                        used |= 0x1000;
                        i = t->count04;
                    }
                    break;
                case 2:
                    if (!(used & 0x40) && *slot == -1) {
                        *slot = 6;
                        used |= 0x40;
                        i = t->count04;
                    }
                    break;
                }
                break;
            case 2:
                switch (t->pairs08[i].b) {
                case 0: case 1: case 14:
                    if (!(used & 0x20) && *slot == -1) {
                        *slot = 5;
                        used |= 0x20;
                        i = t->count04;
                    }
                    break;
                case 2: case 3: case 4: case 16:
                    if (!(used & 0x100) && *slot == -1) {
                        *slot = 8;
                        used |= 0x100;
                        i = t->count04;
                    }
                    break;
                case 5: case 15:
                    if (!(used & 0x200) && *slot == -1) {
                        *slot = 9;
                        used |= 0x200;
                        i = t->count04;
                    }
                    break;
                case 6: case 7:
                    if (!(used & 0x40) && *slot == -1) {
                        *slot = 6;
                        used |= 0x40;
                        i = t->count04;
                    }
                    break;
                }
                break;
            }
        }
    }
}
