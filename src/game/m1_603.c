/* Area m1, file 603: stepper tick split by object sub-kind. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_enemy.h"
#include "m1_stepper.h"

typedef int (*M1StepFn)(M1Actor *o, M1Stepper *s);
extern M1StepFn m1_stepFnsLow31F50C[];           /* sub-kinds below 10 */
extern M1StepFn m1_stepFnsHigh31F52C[];          /* sub-kinds 10 and up */
extern float m1_frameRate42C85C;
M1Stepper *sub_0001D960(M1Actor *o, int link);
void sub_0016FCB0(M1Stepper *s, M1Actor *o);     /* regargs: s=EAX */

/* 0x001701A0: run the object's link-10 stepper handler from the table for
   its sub-kind (below 10 or not), advance the stepper's progress by the
   frame rate, then fall through the common stepper end (0x0016FCB0, which
   takes the stepper in EAX; written here as an ordinary parameter). */
void m1_StepperTick1701A0(M1Actor *o)
{
    M1Stepper *s = sub_0001D960(o, 0xA);
    int volatile r;             /* keeps the two table calls apart */
    if (s == 0) for (;;) ;
    if (o->subKind < 10)
        m1_stepFnsLow31F50C[s->kind](o, s);
    else
        r = m1_stepFnsHigh31F52C[s->kind](o, s);
    s->progress = _mm_cvtss_f32(_mm_add_ss(_mm_load_ss(&s->progress), _mm_load_ss(&m1_frameRate42C85C)));
    sub_0016FCB0(s, o);
}
