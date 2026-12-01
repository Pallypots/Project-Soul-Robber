/* Area m1, file 417: timed stepper tick with a speed pulse. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_enemy.h"
#include "m1_stepper.h"

typedef void (*M1StepFn)(M1Actor *o, M1Stepper *s);
extern M1StepFn m1_stepFns31F540[];
extern int32_t m1_pulseCount31F55C;
extern float m1_frameRate42C85C;
M1Stepper *sub_0001D960(M1Actor *o, int link);
float m1_Fmodf1A3F00(float a, float b);
float sub_001A3ED0(float a);                     /* sinf */
void sub_0016FCB0(M1Stepper *s, M1Actor *o);     /* regargs: s=EAX */

/* 0x00170C70: run the stepper's handler, advance its progress; when timed, count the time
   down and, while the motion is 9 and at most 3 left, pulse the play speed as
   base * (1 + sin(fmod(t, 3/n) * pi / (3/n))) (1 once the time is out); then fall.
   0x16FCB0 takes the stepper in EAX; written here as an ordinary parameter. */
void m1_StepperTick170C70(M1Actor *o)
{
    M1Stepper *s = sub_0001D960(o, 0xB);
    __m128 t, k;
    float tf, kf, m;
    if (s == 0) for (;;) ;
    m1_stepFns31F540[s->kind](o, s);
    s->progress = _mm_cvtss_f32(_mm_add_ss(_mm_load_ss(&m1_frameRate42C85C), _mm_load_ss(&s->progress)));
    if (s->flags4C & 1) {
        t = _mm_sub_ss(_mm_load_ss(&s->timeLeft), _mm_load_ss(&m1_frameRate42C85C));
        _mm_store_ss(&s->timeLeft, t);
        _mm_store_ss(&tf, t);
        if (o->rig->motion == 9 && _mm_comige_ss(_mm_set_ss(3.0f), t)) {
            k = _mm_div_ss(_mm_set_ss(3.0f), _mm_cvtsi32_ss(t, m1_pulseCount31F55C));
            _mm_store_ss(&kf, k);
            if (tf > 0.0f)
                m = sub_001A3ED0(m1_Fmodf1A3F00(tf, kf) * (3.1415927f / kf)) + 1.0f;
            else
                m = 1.0f;
            _mm_store_ss(&o->rig->playSpeed, _mm_mul_ss(_mm_load_ss(&o->baseSpeed), _mm_set_ss(m)));
        }
    }
    sub_0016FCB0(s, o);
}
