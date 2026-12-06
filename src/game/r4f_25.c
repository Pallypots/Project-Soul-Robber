/* Area r4f, file 25: driver group stop (0x001AB2A0). Names inferred. */
#include "r4f.h"

/* 0x001AB2A0: if group g's driver slot is connected, stop every active voice
   object of the group (clear its ids and flags, release it through 0x001AAD40,
   free the handle object) and then reset the slot (0x001AD150, tail call).
   Stack args (a g). */
void r4f_DrvGroupStop(int a, int g)
{
    R4eDrvSlot *s;
    R4fDrvVoice *v;
    int i;
    g--;
    s = &r4f_slots40E6B8[g];
    if (!sub_001ACF00(s))
        return;
    for (i = r4d_drvFirst27B6AC[g]; i < r4d_drvEnd27B6D4[g]; i++) {
        v = &r4f_voices40CF50[i];
        if (r4d_drvObjs40E518[i] != 0 && v->b28 != 0) {
            v->id00 = -1;
            v->f24 = -1;
            v->b29 = 0;
            v->b28 = 0;
            sub_001AAD40(a, 0, g + 1, i);
            v->h38 = 0;
            sub_00222790(r4d_drvObjs40E518[i]);
            r4d_drvObjs40E518[i] = 0;
        }
    }
    sub_001AD150(s);
}
