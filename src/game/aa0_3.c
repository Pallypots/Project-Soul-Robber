/* Area aa0, file 3: slot 3 idle animation loop. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "aa0_idle.h"

extern float a50_framesPerSecond;           /* 0x0042C964 */
void sub_000A4340(int slot, int anim);       /* play animation on a slot */
int  sub_000A4370(int slot);                 /* nonzero once the slot animation is done */

/* 0x000AD370: command 0 resets, 1 starts the loop (step 10, 3 s wait), 3 stops (returns 0).
   Otherwise step the loop on slot 3: play 2; when done play 3 and wait 3 s; play 0; when
   done play 1 and wait 3 s; back to the start. Step 20 stops (returns 0). Returns 1 while
   active. */
int aa0_IdleLoop(int cmd, Aa0Idle *s)
{
    if (cmd == 0) {
        s->flags = 0;
        s->step = 0;
        return 1;
    }
    if (cmd == 1) {
        s->flags |= 1;
        s->step = 10;
        s->wait = _mm_cvtt_ss2si(_mm_set_ss(a50_framesPerSecond * 3.0f));
        return 1;
    }
    if (cmd == 3) {
        s->flags = 0;
        s->step = 0;
        return 0;
    }
    switch (s->step) {
    case 10:
        sub_000A4340(3, 2);
        s->step++;
        return 1;
    case 11:
        if (sub_000A4370(3)) {
            sub_000A4340(3, 3);
            s->wait = _mm_cvtt_ss2si(_mm_set_ss(a50_framesPerSecond * 3.0f));
            s->step++;
        }
        return 1;
    case 12:
        if (--s->wait > 0) return 1;
        s->step++;
        return 1;
    case 13:
        sub_000A4340(3, 0);
        s->step++;
        return 1;
    case 14:
        if (sub_000A4370(3)) {
            sub_000A4340(3, 1);
            s->wait = _mm_cvtt_ss2si(_mm_set_ss(a50_framesPerSecond * 3.0f));
            s->step++;
        }
        return 1;
    case 15:
        if (--s->wait > 0) return 1;
        s->step = 10;
        return 1;
    case 20:
        s->flags = 0;
        s->step = 0;
        return 0;
    }
    return 1;
}
