/* Area m1, file 453: story lever state machine (0x000944E0). Names inferred. */
#include <stdint.h>
#include "m1_lever.h"

extern float aec_fps42C964;                     /* 0x0042C964 frames per second */
int  r2b_TestBit(int bit);
void r2b_SetBit(int bit);
void sub_000A4010(M1Lever *o, int pose);
void sub_000A41D0(M1Lever *o, int v);
int  aab_Attach36750(void *m, int motion);
int  aab_Rand(void);

/* 0x000944E0: story lever. While counting, the frame wait runs down. State 0 shows the
   lever (already pulled when story bit 0x2E1 is set: pose 3 and done); state 1 waits for a
   pull and starts a random 25-35 second wait; state 2 waits for it and for the hold time,
   then hides the lever and sets the story bit; state 3 waits for another pull; state 4
   plays the done pose; state 5 idles. */
void m1_Lever0944E0(M1Lever *o)
{
    uint32_t f = o->flags00;
    float v;
    int lo;
    volatile int hi;
    if (f & 0x400) {
        if (--o->wait110 < 0)
            o->wait110 = 0;
    }
    switch (o->state40) {
    case 0:
        if (r2b_TestBit(0x2e1)) {
            sub_000A4010(o, 3);
            aab_Attach36750(o->model120, 1);
            o->state40 = 5;
            o->flags00 &= ~0x80;
            return;
        }
        sub_000A4010(o, 0);
        o->flags00 = (o->flags00 & ~0x400) | 0x80;
        o->hold0C = 9.0f;
        o->state40 = 1;
        return;
    case 1:
        if (!(f & 0x200))
            return;
        o->flags00 = (f & ~0x200) | 0x400;
        lo = (int)(unsigned int)(aec_fps42C964 * 25.0);
        hi = (int)(unsigned int)(aec_fps42C964 * 35.0);
        o->state40 = 2;
        o->wait110 = aab_Rand() % (hi - lo) + lo;
        return;
    case 2:
        o->state40 = 3;
        if (o->wait110)
            return;
        v = o->hold0C - 1.0f;
        o->hold0C = v;
        if (!(0.0f >= v))
            return;
        o->state40 = 4;
        o->flags00 = f & ~0x80;
        r2b_SetBit(0x2e1);
        return;
    case 3:
        if (!(f & 0x200))
            return;
        o->flags00 = f & ~0x200;
        o->state40 = 2;
        return;
    case 4:
        sub_000A4010(o, 2);
        aab_Attach36750(o->model120, 1);
        o->state40 = 5;
        return;
    case 5:
        sub_000A41D0(o, -1);
        return;
    }
}
