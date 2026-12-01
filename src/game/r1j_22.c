/* Area r1j, group 22: combo display fade (0x0002AF80). Names inferred. */
#include "r1j.h"

extern float    r1j_comboScaleX37EFAC;          /* 0x0037EFAC */
extern float    r1j_comboScaleY37EFB0;          /* 0x0037EFB0 */
extern int32_t  r1j_seqWait37EE10;              /* 0x0037EE10 */
extern uint16_t r1j_comboMarks28090A[];         /* 0x0028090A 6 per page */
extern uint8_t  r1j_stepper37F02C[];            /* 0x0037F02C */
void r1_QueuePop8(int32_t *q);                  /* regargs: q=EAX */
void r1b_StepperSet(void *s, int n, int a, int b, int c);

/* 0x0002AF80: combo display phases. Phase 0 arms a 10-frame pop (scale and alpha 0) and,
   on every fifth combo that is not the page's marked count, steps the rank counter (to
   at most 5); phase 1 pops the display in (scale 1 + 0.1/0.2 of the timer, alpha rising)
   until the timer runs out, then holds it for 70 frames; phase 2 waits out the hold
   (unless a reset is pending) and pops the command queue, restarting at phase 0 and also
   popping the sequence queue when a rank is shown. */
void r1j_ComboFade2AF80(void)
{
    int16_t n;
    int s;
    int k;
    float v;
    volatile int five;
    switch (r1j_comboPhase) {
    case 2:
        sub_000720A0(&r1j_comboTimer, 0);
        if (r1j_g37EE18 && r1j_comboReset37EEC4 != 1)
            return;
        if (!(0.0f >= r1j_comboTimer))
            return;
        r1_QueuePop8(r1j_cmdQueue37EECC);
        r1j_comboPhase = 0;
        if (r1j_comboRankShown37EEC0 > 0) {
            r1_QueuePop8(&r1j_seqState37EDF0);
            r1j_seqWait37EE10 = 0;
        }
        return;
    case 1:
        sub_000720A0(&r1j_comboTimer, 0);
        k = (int)(unsigned int)(r1j_comboTimer * 12.8f);
        v = r1j_comboTimer;
        r1j_comboScaleX37EFAC = v * 0.1f + 1.0f;
        r1j_comboScaleY37EFB0 = v * 0.2f + 1.0f;
        r1j_comboByte = (uint8_t)(0x80 - k);
        if (!(0.0f >= v))
            return;
        r1j_comboByte = 0x80;
        r1j_comboScaleX37EFAC = 1.0f;
        r1j_comboScaleY37EFB0 = 1.0f;
        r1j_comboTimer = 70.0f;
        r1j_comboPhase++;
        return;
    case 0:
        n = r1j_comboRankShown37EEC0;
        r1j_comboTimer = 10.0f;
        r1j_comboScaleY37EFB0 = 0.0f;
        r1j_comboScaleX37EFAC = 0.0f;
        r1j_comboByte = 0;
        if (n > 0) {
            s = r1j_comboShown37EEC2;
            five = 5;
            if (s % five == 0 && r1j_comboMarks28090A[r1j_g37EE18 * 6 + n] != s) {
                k = n;
                if (r1j_comboRank37EEBC > 4)
                    k = 5;
                r1b_StepperSet(r1j_stepper37F02C, k, 0, 0, 0);
            }
        }
        r1j_comboPhase++;
        return;
    }
}
