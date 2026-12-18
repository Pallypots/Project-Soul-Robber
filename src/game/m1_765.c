/* Area m1, file 765: progress gauge commands (0x000253D0). Names inferred.
   One entry point drives the loading/progress gauge: reset it, mark parts
   done or undone, set the total or the done count. Each command picks the
   next screen-queue states (q[0..4]) from the state at the front. The fill
   is the share of parts still to go; the second bar holds the step size. */
#include <stdint.h>

extern int32_t  m1_gaugeQ37ED04[8];       /* screen-queue states, front first */
extern int32_t  m1_gaugeState37ED24;
extern float    m1_gaugeWait37ED28;
extern uint32_t m1_gaugeDone37ED30;
extern uint32_t m1_gaugeTotal37ED34;
extern float    m1_gaugeFill37ED38;
extern float    m1_gaugeStep37ED3C;
void r1b_QueueSet32140(int a, int b, int c);

#define Q m1_gaugeQ37ED04
/* fill = parts left / total; t keeps the total for the step size */
#define M1_FILL765(t) (v = m1_gaugeTotal37ED34, t = (float)v, \
                       v = m1_gaugeTotal37ED34 - m1_gaugeDone37ED30, \
                       m1_gaugeFill37ED38 = (float)v / t)

void m1_GaugeCmd0253D0(int op, uint32_t n)
{
    volatile uint32_t v;                  /* unsigned converts keep test+jge */
    float t;

    r1b_QueueSet32140(1, 0, 0);
    switch (op) {
    case 0:                               /* reset */
        switch (Q[0]) {
        case 1:
            Q[1] = 0;
            Q[0] = 2;
            return;
        case 3:
            Q[1] = 0;
            m1_gaugeState37ED24 = 0;
            Q[0] = 2;
            return;
        case 4:
        case 5:
            Q[0] = 2;
            Q[1] = 0;
            m1_gaugeState37ED24 = 0;
            m1_gaugeStep37ED3C = 0.0f;
            return;
        }
        return;
    case 1:
        Q[3] = 0;
        m1_gaugeState37ED24 = 0;
        Q[0] = 1;
        Q[1] = 3;
        Q[2] = 2;
        return;
    case 2:                               /* n parts done */
        if (n > m1_gaugeDone37ED30)
            n = m1_gaugeDone37ED30;
        switch (Q[0]) {
        case 0:
            m1_gaugeDone37ED30 -= n;
            M1_FILL765(t);
            m1_gaugeState37ED24 = 0;
            m1_gaugeStep37ED3C = (float)(int32_t)n / t;
            Q[0] = 1;
            Q[4] = 0;
            Q[1] = 4;
            Q[2] = 3;
            Q[3] = 2;
            return;
        case 1:
            m1_gaugeDone37ED30 -= n;
            M1_FILL765(t);
            m1_gaugeStep37ED3C = (float)(int32_t)n / t + m1_gaugeStep37ED3C;
            Q[0] = 1;
            Q[4] = 0;
            Q[1] = 4;
            Q[2] = 3;
            Q[3] = 2;
            return;
        case 2:
            m1_gaugeDone37ED30 -= n;
            M1_FILL765(t);
            m1_gaugeWait37ED28 = 20.0f - m1_gaugeWait37ED28;
            Q[4] = 0;
            Q[0] = 1;
            Q[1] = 4;
            Q[2] = 3;
            Q[3] = 2;
            m1_gaugeStep37ED3C = (float)(int32_t)n / t;
            return;
        case 3:
            m1_gaugeDone37ED30 -= n;
            M1_FILL765(t);
            m1_gaugeState37ED24 = 0;
            Q[3] = 0;
            Q[0] = 4;
            Q[1] = 3;
            Q[2] = 2;
            m1_gaugeStep37ED3C = (float)(int32_t)n / t;
            return;
        case 4:
            m1_gaugeDone37ED30 -= n;
            M1_FILL765(t);
            Q[3] = 0;
            Q[0] = 4;
            Q[1] = 3;
            Q[2] = 2;
            m1_gaugeStep37ED3C = (float)(int32_t)n / t + m1_gaugeStep37ED3C;
            return;
        case 5:
            m1_gaugeDone37ED30 -= n;
            M1_FILL765(t);
            m1_gaugeStep37ED3C = m1_gaugeStep37ED3C - (float)(int32_t)n / t;
            if (0.0f > m1_gaugeStep37ED3C) {
                m1_gaugeStep37ED3C = m1_gaugeStep37ED3C * -1.0f;
                Q[3] = 0;
                Q[0] = 4;
                Q[1] = 3;
                Q[2] = 2;
            }
            return;
        case 6:
            m1_gaugeDone37ED30 -= n;
            M1_FILL765(t);
            Q[0] = 6;
            m1_gaugeStep37ED3C = (float)(int32_t)n / t;
            Q[4] = 0;
            Q[1] = 4;
            Q[2] = 3;
            Q[3] = 2;
            return;
        }
        return;
    case 3:                               /* n parts undone */
        if (m1_gaugeDone37ED30 + n > m1_gaugeTotal37ED34)
            n = m1_gaugeTotal37ED34 - m1_gaugeDone37ED30;
        switch (Q[0]) {
        case 0:
            m1_gaugeDone37ED30 += n;
            M1_FILL765(t);
            m1_gaugeState37ED24 = 0;
            m1_gaugeStep37ED3C = (float)(int32_t)n / t;
            Q[0] = 1;
            Q[1] = 5;
            Q[2] = 3;
            Q[3] = 2;
            Q[4] = 0;
            return;
        case 1:
            m1_gaugeDone37ED30 += n;
            M1_FILL765(t);
            m1_gaugeStep37ED3C = (float)(int32_t)n / t + m1_gaugeStep37ED3C;
            Q[0] = 1;
            Q[1] = 5;
            Q[2] = 3;
            Q[3] = 2;
            Q[4] = 0;
            return;
        case 2:
            m1_gaugeDone37ED30 += n;
            M1_FILL765(t);
            m1_gaugeWait37ED28 = 20.0f - m1_gaugeWait37ED28;
            Q[1] = 5;
            Q[4] = 0;
            Q[0] = 1;
            Q[2] = 3;
            Q[3] = 2;
            m1_gaugeStep37ED3C = (float)(int32_t)n / t;
            return;
        case 3:
            m1_gaugeDone37ED30 += n;
            M1_FILL765(t);
            m1_gaugeState37ED24 = 0;
            m1_gaugeStep37ED3C = (float)(int32_t)n / t;
            Q[0] = 5;
            Q[3] = 0;
            Q[1] = 3;
            Q[2] = 2;
            return;
        case 4:
            m1_gaugeDone37ED30 += n;
            M1_FILL765(t);
            m1_gaugeStep37ED3C = m1_gaugeStep37ED3C - (float)(int32_t)n / t;
            if (0.0f > m1_gaugeStep37ED3C) {
                m1_gaugeStep37ED3C = m1_gaugeStep37ED3C * -1.0f;
                Q[0] = 5;
                Q[3] = 0;
                Q[1] = 3;
                Q[2] = 2;
            }
            return;
        case 5:
            m1_gaugeDone37ED30 += n;
            M1_FILL765(t);
            m1_gaugeStep37ED3C = (float)(int32_t)n / t + m1_gaugeStep37ED3C;
            Q[0] = 5;
            Q[3] = 0;
            Q[1] = 3;
            Q[2] = 2;
            return;
        }
        m1_gaugeDone37ED30 += n;
        v = m1_gaugeTotal37ED34 - m1_gaugeDone37ED30;
        t = (float)v;
        v = m1_gaugeTotal37ED34;
        m1_gaugeFill37ED38 = t / (float)v;
        m1_gaugeStep37ED3C = 0.0f;
        return;
    case 4:
        if (n == 0) {
            Q[0] = 1;
            Q[1] = 6;
            Q[2] = 3;
            Q[3] = 2;
            Q[4] = 0;
        } else {
            Q[0] = 6;
            Q[1] = 3;
            Q[2] = 2;
            Q[3] = 0;
        }
        m1_gaugeState37ED24 = 0;
        m1_gaugeFill37ED38 = 1.0f;
        m1_gaugeStep37ED3C = 0.0f;
        return;
    case 5:                               /* set the total */
        m1_gaugeTotal37ED34 = n;
        return;
    case 6:                               /* set the done count */
        m1_gaugeDone37ED30 = n;
        v = m1_gaugeTotal37ED34 - n;
        t = (float)v;
        v = m1_gaugeTotal37ED34;
        m1_gaugeFill37ED38 = t / (float)v;
        m1_gaugeStep37ED3C = 0.0f;
        return;
    }
}
