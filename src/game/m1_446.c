/* Area m1, file 446: waiting enemy message handler (0x001784E0). Names inferred. */
#include <stdint.h>
#include "m1_aiwait.h"

extern float m1_frameRate42C85C;                      /* 0x0042C85C */
void m1_AiGoto113040(M1AiWaitObj *o, M1AiWait *h, int state);
void sub_000F5D40(float *dst, const float *src);
int  aab_Rand(void);
void m1_AnimScale0EE6D0(M1AiWaitObj *o, float s);

/* 0x001784E0: react to message m. Alerted: kind 12 goes to state 3, kind 26 to state 2
   (timer cleared) and kind 42 to state 5 toward the message point, the last two dropping
   the object's 0xE0 flags. Otherwise (not in states 3 or 6): kind 5 while busy (states 9,
   10) alerts and goes to 7; kinds 1-11 when idle set the wait (count down in state 1, else
   3 to 7 seconds at random) and go to 6; kinds 14/24/25/28 alert, restore the flags and
   animation speed and go to 8; kinds 32/34/35 go to 3. Returns 1 or -1 when handled. */
int m1_AiWaitMsg1784E0(M1AiWaitObj *o, M1AiWait *h, M1AiWaitMsg *m)
{
    int st = h->state50;
    int ret = 0;
    int busy = 0;
    int code;
    if (st == 3)
        return 0;
    if (st == 9 || st == 10)
        busy = 1;
    if (h->alert278 & 1) {
        switch (m->kind00) {
        case 0xc:
            m1_AiGoto113040(o, h, 3);
            return 0;
        case 0x1a:
            o->flags0C |= 0xe0;
            h->at78[1] = 0.0f;
            m1_AiGoto113040(o, h, 2);
            return 0;
        case 0x2a:
            o->flags0C |= 0xe0;
            sub_000F5D40(h->at78, m->pos20);
            m1_AiGoto113040(o, h, 5);
            return 0;
        }
        return 0;
    }
    if (st == 6)
        return 0;
    switch (m->kind00) {
    case 5:
        if (busy) {
            h->alert278 = 1;
            ret = 1;
            m1_AiGoto113040(o, h, 7);
            return ret;
        }
        goto wait;
    case 1: case 2: case 3: case 6: case 7: case 8: case 9: case 10: case 11:
        if (busy)
            break;
    wait:
        if (st != 1) {
            ret = 1;
            h->wait74 = ((float)(aab_Rand() % 240) + 180.0f) * m1_frameRate42C85C;
            m1_AiGoto113040(o, h, 6);
            return ret;
        }
        h->wait74 -= m1_frameRate42C85C * 60.0f;
        ret = 1;
        m1_AiGoto113040(o, h, 6);
        return ret;
    case 14: case 24: case 25: case 28:
        o->flags0C &= ~0xe0;
        h->alert278 = 1;
        m1_AnimScale0EE6D0(o, 1.0f);
        code = 8;
        goto go;
    case 32: case 34: case 35:
        code = 3;
    go:
        ret = -1;
        m1_AiGoto113040(o, h, code);
        break;
    }
    return ret;
}
