/* Area m1, file 444: guard button reaction (0x000CC510). Names inferred. */
#include <stdint.h>
#include "m1_act150.h"

extern uint32_t r6g_keyMask41CD00[13];   /* 0x0041CD00 button mask per action */
void m1_SndStop048250(int h);
int  m1_FxDrop0D00A0(M1ActIn *a, int fx);
void sub_000BC5D0(void);
void abc_SetState(M1ActIn *a, int state);
int  m1_ActHp0CF1A0(M1ActIn *a);

/* 0x000CC510: guard button handling. While guarding (bit 2), releasing the button either
   drops the guard (state 0x24 or 0x2C when armed; sound and held effect stopped if bits
   0-1 were set) or, while flag 0 is up, stops the sound and effect and runs 0xBC5D0. Not
   guarding, a press starts the guard (or resumes it after flag 0x1000), possibly entering
   state 7 when not alive, and an armed actor enters state 0x2C. Returns 1 when a state
   started, else -1. regargs: a=ESI, held=EDX, pressed=EDI. */
int m1_GuardButtonsCC510(M1ActIn *a, uint32_t held, uint32_t pressed)
{
    uint32_t f = a->stateEC;
    uint32_t c;
    uint32_t fl;
    if (f & 4) {
        if (!(r6g_keyMask41CD00[0] & held)) {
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
                abc_SetState(a, a->armed204 ? 0x2c : 0x24);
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
    c = r6g_keyMask41CD00[0];
    if (!(c & pressed) && !(held & c))
        return -1;
    fl = a->flags150;
    if (fl & 0x1000) {
        a->flags150 = fl & ~0x1000;
        f = (f & ~3) | 0x44;
        a->holdF0 = 0.0f;
    } else {
        if (!f) {
            a->holdF0 = 0.0f;
            if (!(fl & 1) && m1_ActHp0CF1A0(a) < 0)
                abc_SetState(a, 7);
        }
        if (!(a->stateEC & 8))
            a->stateEC |= 0x10;
        f = a->stateEC | 4;
    }
    a->stateEC = f;
    if (!a->armed204)
        return -1;
    abc_SetState(a, 0x2c);
    if (a->stateEC & 3) {
        if (a->voice5F0 >= 0) {
            m1_SndStop048250(a->voice5F0);
            a->voice5F0 = -1;
        }
        if (a->fx600)
            a->fx600 = m1_FxDrop0D00A0(a, a->fx600);
    }
    a->flags150 |= 0x800;
    return 1;
}
