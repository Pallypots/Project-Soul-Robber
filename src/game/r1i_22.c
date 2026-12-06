/* Area r1i, group 22: life gauge command (0x00023D80). Names inferred. */
#include "r1i.h"

extern int32_t  r1i_lifeQ37C544[8];          /* 0x0037C544 state queue, [0] current */
extern float    r1i_popT37C568;              /* 0x0037C568 frames */
extern uint8_t  r1i_popA37C56C;              /* 0x0037C56C */
extern int32_t  r1i_popLeft37C57C;           /* 0x0037C57C */
extern int32_t  r1i_lifeAdd37C578;           /* 0x0037C578 amount still to show */
void sub_00032140(int a, int b, int c);
int  sub_00048AF0(int id);

/* 0x00023D80: tell the life gauge what happened. cmd 0: hide it (120 frames;
   a gauge still opening turns round); 1: show it for n frames (n = 0 means
   for good), reading life and maximum; 2: n life gained (queues the fill-up,
   capped at the maximum, sound 0x5D when full); 3: n life lost (queues the
   drain, never below 0); 4: one more gain popup; 5: reset. The next states
   are queued in r1i_lifeQ37C544[1..4]. */
void r1i_LifeCmd23D80(int cmd, int n)
{
    sub_00032140(1, 0, 0);
    switch (cmd) {
    case 0:
        r1i_lifeF37C584 = 120.0f;
        switch (r1i_lifeQ37C544[0]) {
        case 1:
            r1i_popT37C568 = 20.0f - r1i_popT37C568;
            r1i_lifeQ37C544[1] = 0;
            r1i_lifeQ37C544[0] = 2;
            return;
        case 2:
            return;
        case 3:
            r1i_lifeT37C564 = 0;
            r1i_lifeQ37C544[1] = 0;
            r1i_lifeQ37C544[0] = 2;
            return;
        case 4:
            r1i_lifeQ37C544[2] = 0;
            r1i_lifeQ37C544[0] = 4;
            r1i_lifeQ37C544[1] = 2;
            return;
        case 5:
            r1i_lifeQ37C544[2] = 0;
            r1i_lifeQ37C544[0] = 5;
            r1i_lifeQ37C544[1] = 2;
            return;
        case 6:
            r1i_lifeQ37C544[2] = 0;
            r1i_lifeQ37C544[0] = 6;
            r1i_lifeQ37C544[1] = 2;
            return;
        }
        return;
    case 1:
        while (*(volatile int *)&n < 0)
            ;
        if (n == 0)
            n = -1;
        switch (r1i_lifeQ37C544[0]) {
        case 0:
            r1i_lifeQ37C544[0] = 1;
            r1i_lifeQ37C544[1] = 3;
            r1i_lifeQ37C544[2] = 2;
            r1i_lifeQ37C544[3] = 0;
            r1i_life37C570 = Stats_Get(&g_stats, 0);
            r1i_lifeMax37C574 = Stats_Get(&g_stats, 1);
            r1i_lifeT37C564 = 0;
            break;
        case 1:
            r1i_lifeF37C584 = (float)n;
            return;
        case 2:
            r1i_popT37C568 = 20.0f - r1i_popT37C568;
            r1i_lifeQ37C544[0] = 1;
            r1i_lifeQ37C544[1] = 3;
            r1i_lifeQ37C544[2] = 2;
            r1i_lifeQ37C544[3] = 0;
            break;
        case 3:
            r1i_popT37C568 = (float)n;
            break;
        }
        r1i_lifeF37C584 = (float)n;
        return;
    case 2:
        switch (r1i_lifeQ37C544[0]) {
        case 0:
            r1i_lifeQ37C544[0] = 1;
            r1i_lifeT37C564 = 0;
            goto fill;
        case 1:
            r1i_lifeQ37C544[0] = 1;
            goto fill;
        case 2:
            r1i_popT37C568 = 20.0f - r1i_popT37C568;
            r1i_lifeQ37C544[0] = 1;
            goto fill;
        case 3:
            r1i_lifeQ37C544[0] = 4;
            r1i_lifeQ37C544[1] = 3;
            r1i_lifeQ37C544[2] = 2;
            r1i_lifeQ37C544[3] = 0;
            r1i_lifeT37C564 = 0;
            break;
        case 4:
            break;
        case 5:
            if (r1i_lifeAdd37C578 >= n) {
                r1i_lifeAdd37C578 -= n;
                return;
            }
            n -= r1i_lifeAdd37C578;
            r1i_lifeQ37C544[0] = 4;
            r1i_lifeQ37C544[1] = 3;
            r1i_lifeQ37C544[2] = 2;
            r1i_lifeQ37C544[3] = 0;
            r1i_lifeT37C564 = 0;
            break;
        case 6:
            r1i_lifeQ37C544[0] = 6;
        fill:
            r1i_lifeQ37C544[1] = 4;
            r1i_lifeQ37C544[2] = 3;
            r1i_lifeQ37C544[3] = 2;
            r1i_lifeQ37C544[4] = 0;
            break;
        }
        if (r1i_lifeMax37C574 + r1i_lifeAdd37C578 + n > Stats_Get(&g_stats, 0))
            r1i_lifeAdd37C578 = Stats_Get(&g_stats, 0) - r1i_lifeMax37C574;
        else
            r1i_lifeAdd37C578 += n;
        if (r1i_lifeMax37C574 == Stats_Get(&g_stats, 0))
            sub_00048AF0(0x5D);
        return;
    case 3:
        switch (r1i_lifeQ37C544[0]) {
        case 0:
        case 1:
            r1i_lifeQ37C544[0] = 1;
            goto drain;
        case 2:
            r1i_popT37C568 = 20.0f - r1i_popT37C568;
            r1i_lifeQ37C544[0] = 1;
            goto drain;
        case 3:
            r1i_lifeQ37C544[0] = 5;
            r1i_lifeQ37C544[1] = 3;
            r1i_lifeQ37C544[2] = 2;
            r1i_lifeQ37C544[3] = 0;
            break;
        case 4:
            if (r1i_lifeAdd37C578 >= n) {
                r1i_lifeAdd37C578 -= n;
                return;
            }
            n -= r1i_lifeAdd37C578;
            r1i_lifeQ37C544[0] = 5;
            r1i_lifeQ37C544[1] = 3;
            r1i_lifeQ37C544[2] = 2;
            r1i_lifeQ37C544[3] = 0;
            break;
        case 5:
            break;
        case 6:
            r1i_lifeQ37C544[0] = 6;
        drain:
            r1i_lifeQ37C544[1] = 5;
            r1i_lifeQ37C544[2] = 3;
            r1i_lifeQ37C544[3] = 2;
            r1i_lifeQ37C544[4] = 0;
            break;
        }
        if (r1i_lifeMax37C574 - r1i_lifeAdd37C578 - n < 0)
            r1i_lifeAdd37C578 = r1i_lifeMax37C574;
        else
            r1i_lifeAdd37C578 += n;
        r1i_lifeT37C564 = 0;
        return;
    case 4:
        r1i_popLeft37C57C++;
        switch (r1i_lifeQ37C544[0]) {
        case 0:
            r1i_lifeQ37C544[0] = 1;
            r1i_lifeQ37C544[4] = 0;
            r1i_popA37C56C = 0;
            r1i_lifeT37C564 = 0;
            r1i_lifeQ37C544[1] = 6;
            r1i_lifeQ37C544[2] = 3;
            r1i_lifeQ37C544[3] = 2;
            return;
        case 1:
            r1i_lifeQ37C544[0] = 1;
            r1i_lifeQ37C544[4] = 0;
            r1i_popA37C56C = 0;
            r1i_lifeQ37C544[1] = 6;
            r1i_lifeQ37C544[2] = 3;
            r1i_lifeQ37C544[3] = 2;
            return;
        case 2:
            r1i_popT37C568 = 20.0f - r1i_popT37C568;
            r1i_lifeQ37C544[0] = 1;
            r1i_lifeQ37C544[4] = 0;
            r1i_popA37C56C = 0;
            r1i_lifeQ37C544[1] = 6;
            r1i_lifeQ37C544[2] = 3;
            r1i_lifeQ37C544[3] = 2;
            return;
        case 3:
            r1i_lifeQ37C544[3] = 0;
            r1i_lifeT37C564 = 0;
            r1i_popA37C56C = 0;
            r1i_lifeQ37C544[0] = 6;
            r1i_lifeQ37C544[1] = 3;
            r1i_lifeQ37C544[2] = 2;
            return;
        case 4:
            r1i_lifeQ37C544[0] = 4;
            r1i_lifeQ37C544[4] = 0;
            r1i_popA37C56C = 0;
            r1i_lifeQ37C544[1] = 6;
            r1i_lifeQ37C544[2] = 3;
            r1i_lifeQ37C544[3] = 2;
            return;
        case 5:
            r1i_lifeQ37C544[0] = 5;
            r1i_lifeQ37C544[4] = 0;
            r1i_popA37C56C = 0;
            r1i_lifeQ37C544[1] = 6;
            r1i_lifeQ37C544[2] = 3;
            r1i_lifeQ37C544[3] = 2;
            return;
        case 6:
            r1i_lifeQ37C544[3] = 0;
            r1i_lifeQ37C544[0] = 6;
            r1i_lifeQ37C544[1] = 3;
            r1i_lifeQ37C544[2] = 2;
            return;
        }
        return;
    case 5:
        r1i_lifeQ37C544[0] = 0;
        r1i_lifeQ37C544[2] = 0;
        r1i_lifeQ37C544[3] = 0;
        r1i_lifeX37C56E = 0x130;
        r1i_lifeT37C564 = 0;
        r1i_lifeQ37C544[1] = 0;
        return;
    }
}
