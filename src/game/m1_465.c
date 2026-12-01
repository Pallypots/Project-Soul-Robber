/* Area m1, file 465: timed light sequence (0x00093870). Names inferred. */
#include <stdint.h>
#include "m1_lever.h"

extern float  aec_fps42C964;                     /* 0x0042C964 */
extern float *m1_lightTimes428EC0;               /* 0x00428EC0 16 step lengths (seconds) */
void sub_000A42F0(int a, int b);
void m1_LightPos0A4250(int i, float *pos);
void sub_000A4270(int i, float *rot);
int  m1_FxSpawn0A57C0(int id, float *pos, float *rot);
void sub_000A34B0(int h, int step, int v);
void r3_Request135EB0(int v);
void sub_000A4340(int a, int b);
int  sub_000A4370(int a);
void sub_000A43C0(int h, int v);
int  r2b_TestBit(int bit);
void sub_000A41D0(M1Lever *o, int v);

/* 0x00093870: light sequence. State 0 resets; state 1 walks the 16 step lengths and lights
   the effect for the first non-zero one; state 2 waits for the light, then fades it; state
   3 holds two seconds; state 4 holds the step's length, then moves to the next step and
   back to state 1. Story bit 0x14A retires it. */
void m1_LightSeq093870(M1Lever *o)
{
    float pos[4];
    float rot[4];
    float t = o->timer100 + 1.0f;
    int h;
    int n;
    o->timer100 = t;
    switch (o->state40) {
    case 0:
        o->timer100 = 0.0f;
        o->wait110 = 0;
        sub_000A42F0(1, 3);
        o->state40++;
        break;
    case 1:
        if (m1_lightTimes428EC0[o->wait110] != 0.0f) {
            m1_LightPos0A4250(1, pos);
            sub_000A4270(1, rot);
            h = m1_FxSpawn0A57C0(0x1f, pos, rot);
            if (h == -1)
                break;
            o->fx114 = h;
            sub_000A34B0(h, o->wait110, 0);
            r3_Request135EB0(0);
            sub_000A4340(1, 0);
            o->state40++;
            break;
        }
        n = o->wait110 + 1;
        o->wait110 = n;
        if (n >= 0x10)
            o->wait110 = 0;
        break;
    case 2:
        if (!sub_000A4370(1))
            break;
        sub_000A4340(1, 1);
        sub_000A43C0(o->fx114, 0);
        o->timer100 = 0.0f;
        o->state40++;
        break;
    case 3:
        if (t > aec_fps42C964 + aec_fps42C964) {
            sub_000A4340(1, 2);
            o->timer100 = 0.0f;
            o->state40++;
        }
        break;
    case 4:
        n = o->wait110;
        if (t > m1_lightTimes428EC0[n] * aec_fps42C964) {
            n++;
            o->wait110 = n;
            if (n >= 0x10)
                o->wait110 = 0;
            o->state40 = 1;
        }
        break;
    }
    if (r2b_TestBit(0x14a)) {
        r3_Request135EB0(2);
        sub_000A41D0(o, -1);
    }
}
