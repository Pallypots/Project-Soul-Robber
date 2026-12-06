/* Area a9c, file 7: whether a voice group is playing (0x0019A040). Names inferred. */
#include "a9c.h"

int sub_001AB0A0(int i);                 /* driver voice still starting */

/* 0x0019A040: for group g (0..10; -1 gives 0, anything else out of range
   hangs), whether any of its first b11 slots is in state 1 or 3 (state 7
   while the driver voice is starting). The original inlines the slot-state
   getter (0x00199E10 style) with its bounds check turned into a pointer
   range test on &slot.f10 (signed compares); a volatile pointer keeps both. */
int a9c_GroupBusy19A040(int g)
{
    int32_t *volatile sp;
    int j;
    volatile int gv;        /* keeps the two-sided range test */
    volatile int st;        /* keeps the 7 and the 1/3 equality tests */
    if (g == -1)
        return 0;
    gv = g;
    if (gv <= -1 || gv >= 11)
        for (;;)
            ;
    for (j = 0; j < a9c_g3316A0[g].b11; j++) {
        sp = &a9c_g401D70[j].f10;
        if ((intptr_t)sp >= (intptr_t)&a9c_g401D70[0].f10 && (intptr_t)sp < (intptr_t)&a9c_g401D70[45].f10
            && sp[-4] != 0 && *sp >= 0)
            st = sub_001AB0A0(j) ? 7 : *sp;
        else
            st = -1;
        switch (st) {
        case 1:
        case 3:
            return 1;
        }
    }
    return 0;
}
