/* Area m1, file 562: charge button reaction (0x000CC6E0). Names inferred. */
#include <stdint.h>
#include "m1_act150.h"

extern uint32_t r6g_keyMask41CD00[13];   /* 0x0041CD00 button mask per action */
void m1_SndStop048250(int h);
int  m1_FxDrop0D00A0(M1ActIn *a, int fx);
void sub_000BC5D0(void);
void abc_SetState(M1ActIn *a, int state);
int  m1_ActHp0CF1A0(M1ActIn *a);

/* 0x000CC6E0: button 1 handling, the twin of 0xCC510. While charging (bit 3),
   letting go either ends the charge (state 0x28, sound and held effect stopped
   if bits 0-1 were set; returns 1) or, while flag 0 is up, stops the sound and
   effect and runs 0xBC5D0. Not charging, a press starts the charge (or resumes
   it after flag 0x1000), entering state 7 when not alive. Returns 1 when the
   charge ended, else -1. regargs: a=ESI, held=EDX, pressed=EDI. */
int sub_000CC6E0(M1ActIn *a, uint32_t held, uint32_t pressed)
{
    uint32_t f = a->stateEC;
    uint32_t c;
    uint32_t fl;
    if (f & 8) {
        if (!(r6g_keyMask41CD00[1] & held)) {
            if (a->flags150 & 1) {
                if (a->voice5F0 >= 0) {
                    m1_SndStop048250(a->voice5F0);
                    a->voice5F0 = -1;
                }
                if (a->fx600)
                    a->fx600 = m1_FxDrop0D00A0(a, a->fx600);
                sub_000BC5D0();
            } else {
                a->flags150 |= 0x800;
                abc_SetState(a, 0x28);
                if (a->stateEC & 3) {
                    if (a->voice5F0 >= 0) {
                        m1_SndStop048250(a->voice5F0);
                        a->voice5F0 = -1;
                    }
                    if (a->fx600)
                        a->fx600 = m1_FxDrop0D00A0(a, a->fx600);
                }
                a->stateEC &= ~0x33;
                return 1;
            }
        }
        return -1;
    }
    c = r6g_keyMask41CD00[1];
    if (!(c & pressed) && !(held & c))
        return -1;
    fl = a->flags150;
    if (fl & 0x1000) {
        a->flags150 = fl & ~0x1000;
        a->holdF0 = 0.0f;
        a->stateEC = (f & ~3) | 0x48;
        return -1;
    }
    if (!f) {
        if (!(fl & 1) && m1_ActHp0CF1A0(a) < 0)
            abc_SetState(a, 7);
        a->holdF0 = 0.0f;
    }
    if (!(a->stateEC & 4))
        a->stateEC |= 0x20;
    a->stateEC |= 8;
    return -1;
}
