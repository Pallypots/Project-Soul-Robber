/* Area m1, file 482: actor 0 entrance sequence (0x000AACC0). Names inferred. */
#include "m1_seq.h"

extern float m1_fps42C964;          /* 0x0042C964 frames per second */


/* 0x000AACC0: step 10 waits for event 0xC7 (then hides actor 0 and restyles slots 0
   and 7, step 0x14) or counts; step 11 waits for 0xC7 (step 15); step 12 waits one
   second, step 13 four seconds and step 15 two seconds before hiding actor 0. */
int m1_Actor0SeqAACC0(int cmd, int t, M1Seq *s)
{
    if (cmd == 0) {
        s->flags00 = 0;
        s->step04 = 0;
        return 1;
    }
    if (cmd == 1) {
        s->flags00 |= 1;
        s->ticks08 = 0;
        s->step04 = 10;
        return 1;
    }
    if (cmd == 3) {
        s->flags00 = 0;
        s->step04 = 0;
        return 0;
    }
    t = ++s->ticks08;
    switch (s->step04) {
    case 10:
        if (sub_000D9A70(0xC7)) {
            sub_000A42F0(0, 2);
            aab_Hide1B3F0(m1_actors4242C0[0].id120);
            m1_actors4242C0[0].flags00 |= 0x40;
            sub_000A2CC0(0, 0x10000000);
            sub_000A42F0(7, 2);
            sub_000A2CC0(7, 0x80);
            s->step04 = 0x14;
        } else {
            sub_000A2CA0(0, 0x10000000);
            s->step04++;
        }
        break;
    case 11:
        if (sub_000D9A70(0xC7)) {
            sub_000A42F0(0, 1);
            s->ticks08 = 0;
            s->step04 = 0xF;
        }
        break;
    case 12:
        if (m1_fps42C964 > (float)t)
            break;
        sub_000A42F0(0, 1);
        s->ticks08 = 0;
        s->step04++;
        break;
    case 13:
        if (m1_fps42C964 * 4.0f > (float)t)
            break;
        a80_SetFlag10000();
        goto hide;
    case 15:
        if (m1_fps42C964 + (double)m1_fps42C964 > t)
            break;
    hide:
        aab_Hide1B3F0(m1_actors4242C0[0].id120);
        m1_actors4242C0[0].flags00 |= 0x40;
        sub_000A2CC0(0, 0x10000000);
        s->step04 = 0x14;
        break;
    case 20:
        s->flags00 = 0;
        s->step04 = 0;
        return 0;
    }
    return 1;
}
