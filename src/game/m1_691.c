/* Area m1, file 691: two-panel gate step. Names inferred. */
#include <stdint.h>

typedef struct M1Gate691 { uint32_t flags; int32_t phase; int32_t ticks; } M1Gate691;
int  sub_000D9A70(int bit);                     /* story bit set */
void sub_000A2D40(int panel, int v);
void sub_000A2D10(int panel, int v);
void sub_000A2CC0(int panel, int v);
void sub_000A2CA0(int panel, int v);
int  sub_000A42F0(int panel, int v);

/* 0x000B0E60: gate script step. Message 0 clears the state; message 1
   arms it (flag 1, phase 10). Message 3 jumps to phase 20. Every other
   call counts a tick; in phase 10 both panels are set up, opened (bit
   0x2CA set) or with panel 2 in its closed form, and the step moves to
   phase 20; phase 20 clears the state and returns 0. Returns 1
   otherwise. */
int m1_GateStepB0E60(int msg, M1Gate691 *g)
{
    int v;
    int volatile r;             /* keeps the branch calls apart */
    if (msg == 0) {
        g->flags = 0;
        g->phase = 0;
        g->ticks = 0;
        return 1;
    }
    if (msg == 1) {
        g->ticks = 0;
        g->flags |= 1;
        g->phase = 10;
        return 1;
    }
    if (msg == 3) {
        g->flags = 0;
        g->phase = 20;
    }
    g->ticks++;
    if (g->phase == 10) {
        if (sub_000D9A70(0x2CA)) {
            sub_000A2D40(2, 0x20);
            sub_000A2D40(3, 0x20);
            sub_000A2CC0(2, 0x10000000);
            sub_000A2CC0(3, 0x10000000);
            r = sub_000A42F0(2, 0);
            v = 0;
        } else {
            sub_000A2D10(2, 0x20);
            sub_000A2D40(3, 0x20);
            sub_000A2CA0(2, 0x10000000);
            sub_000A2CC0(3, 0x10000000);
            sub_000A42F0(2, 2);
            v = 2;
        }
        sub_000A42F0(3, v);
        g->phase = 20;
        return 1;
    }
    if (g->phase == 20) {
        g->flags = 0;
        g->phase = 0;
        return 0;
    }
    return 1;
}
