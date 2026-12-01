/* Area m1, file 458: timed switch state machine (0x00092F50). Names inferred. */
#include <stdint.h>
#include "m1_lever.h"

extern float aec_fps42C964;                     /* 0x0042C964 frames per second */
extern uint8_t g_stats[];                       /* 0x0041FEC0 */
int  r2b_TestBit(int bit);
void sub_000A4010(M1Lever *o, int pose);
void sub_000A41D0(M1Lever *o, int v);
void m1_PowerAdd0CAE20(void *p, float add);

/* 0x00092F50: timed switch. State 0 shows it (or retires it when story bit 0x2B2 is set);
   state 1 glows while the player is near, and a hit (bit 11) arms a 0.4 s count; state 2
   counts down while still held (bit 12), else resets; state 3 drains the power, marks the
   switch used, stops the glow, poses it pressed and waits 0.8 s; state 4 then resets to
   state 1. State 10 retires it. */
void m1_TimedSwitch092F50(M1Lever *o)
{
    uint32_t f;
    float v;
    M1LeverAnim *a;
    switch (o->state40) {
    case 0:
        if (r2b_TestBit(0x2b2)) {
            o->flags00 &= ~0x80;
            sub_000A41D0(o, -1);
            return;
        }
        sub_000A4010(o, 0);
        o->state40++;
        return;
    case 1:
        f = o->flags00;
        if (f & 0x800) {
            o->flags00 = f & ~0x800;
            o->state40 = 2;
            o->hold0C = (float)(aec_fps42C964 * 0.4);
            return;
        }
        if (f & 0x1000) {
            if (!o->near48)
                return;
            a = o->model120->anim30;
            if (!a || !a->clip14)
                return;
            a->clip14->flagsB8 |= 2;
            return;
        }
        if (f & 0x400) {
            if (o->near48 == 2)
                return;
            a = o->model120->anim30;
            if (a && a->clip14)
                a->clip14->flagsB8 &= ~2;
            sub_000A4010(o, 2);
            return;
        }
        if (!o->near48)
            return;
        a = o->model120->anim30;
        if (!a || !a->clip14)
            return;
        a->clip14->flagsB8 |= 2;
        return;
    case 2:
        f = o->flags00;
        if (!(f & 0x1000))
            goto reset;
        v = o->hold0C - 1.0f;
        o->hold0C = v;
        if (!(0.0f >= v))
            return;
        o->state40 = 3;
        return;
    case 3:
        m1_PowerAdd0CAE20(g_stats, -10000.0f);
        o->flags00 = (o->flags00 & ~0x1000) | 0x200;
        a = o->model120->anim30;
        if (a && a->clip14)
            a->clip14->flagsB8 &= ~2;
        sub_000A4010(o, 1);
        o->hold0C = (float)(aec_fps42C964 * 0.8);
        o->state40++;
        return;
    case 4:
        v = o->hold0C - 1.0f;
        o->hold0C = v;
        if (!(0.0f >= v))
            return;
        f = o->flags00;
    reset:
        o->flags00 = f | 0x80;
        o->state40 = 1;
        return;
    case 10:
        sub_000A41D0(o, -1);
        return;
    }
}
