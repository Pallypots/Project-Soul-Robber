/* Area r1e, file 17: timed message queue A with a progress bar (0x0002A460). Names inferred. */
#include "r1e.h"

extern uint32_t r1e_qDone37ED30;                 /* 0x0037ED30 parts done */
extern uint32_t r1e_qTotal37ED34;                /* 0x0037ED34 parts in all */
extern float    r1e_qBar37ED38;                  /* 0x0037ED38 bar fill 0..1 */

/* 0x2A460: start a 60-frame wait; while it runs, the bar shows the time
   left. When it runs out the queue shifts by one entry, and if the entry
   now in front is 4 the bar shows the share of parts still to go. */
void r1e_QueueStepA2A460(void)
{
    switch (r1e_qStateA37ED24) {
    case 0:
        r1e_qWaitA37ED28 = 60.0f;
        r1e_qStateA37ED24 = 1;
        break;
    case 1:
        sub_000720A0(&r1e_qWaitA37ED28, 0);
        r1e_qBar37ED38 = r1e_qWaitA37ED28 * 0.0166666675f;
        if (r1e_qWaitA37ED28 <= 0.0f) {
            r1e_qA37ED04[0] = r1e_qA37ED04[1];
            r1e_qA37ED04[1] = r1e_qA37ED04[2];
            r1e_qA37ED04[2] = r1e_qA37ED04[3];
            r1e_qA37ED04[3] = r1e_qA37ED04[4];
            r1e_qA37ED04[4] = r1e_qA37ED04[5];
            r1e_qA37ED04[5] = r1e_qA37ED04[6];
            r1e_qA37ED04[6] = r1e_qA37ED04[7];
            r1e_qA37ED04[7] = 0;
            r1e_qStateA37ED24 = 0;
            if (r1e_qA37ED04[0] == 4) {
                uint32_t tot = r1e_qTotal37ED34;
                uint32_t volatile v = tot - r1e_qDone37ED30;   /* both converted from the stack slot */
                float left = (float)v;
                v = tot;
                r1e_qBar37ED38 = left / (float)v;
            }
        }
        break;
    }
}
