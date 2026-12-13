/* Area a50: record queue step (0x00053CA0). Names inferred. */
#include "a50.h"
#include <intrin.h>

int  sub_0004F4D0(void);                          /* busy */
void sub_0004F580(const char *name, int value);   /* send */

/* 0x00053CA0: run the record queue: run 0 resets it (state 0, returns 0).
   State 0 sends the front record and moves to 1; state 1 waits until the
   sender is idle, shifts the queue down one (inline rep movsd), clears the
   old last slot and goes back to 0, or to 2 when the queue is empty.
   Returns the record count. Also known as sub_00053CA0. */
#pragma optimize("s", on)   /* size mode keeps n*0x44 as imul */
int a50_QueueStep053CA0(int run)
{
    int n;

    if (!run) {
        a50_recDirty = 0;
        return 0;
    }
    if (a50_recCount == 0)
        return a50_recCount;
    switch (a50_recDirty) {
    case 0:
        sub_0004F580(a50_recs[0].name, a50_recs[0].value);
        a50_recDirty++;
        return a50_recCount;
    case 1:
        if (sub_0004F4D0() != 0)
            return a50_recCount;
        n = a50_recCount;
        if (n > 0)
            __movsd((unsigned long *)&a50_recs[0], (unsigned long *)&a50_recs[1], (uint32_t)(n * sizeof(A50Rec44)) >> 2);
        else
            n = 0;
        a50_recs[n].name[0] = 0;
        a50_recs[n].value = 0;
        a50_recCount = --n;
        a50_recDirty = (n != 0) ? 0 : 2;
        return n;
    }
    return a50_recCount;
}
#pragma optimize("", on)
