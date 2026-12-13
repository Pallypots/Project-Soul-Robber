/* Area m1, file 693: HUD record set-up step. Names inferred. */
#include <stdint.h>

typedef struct M1Step693 { uint32_t flags; int32_t phase; int32_t ticks; } M1Step693;
extern int32_t m1_worldB413170;          /* current world, 0..7 = first set */
void m1_HudLayout0A9EB0(void);
int  aab_Rec34Trigger(int rec);
void aa0_Mark3ED764(void);

/* 0x000B24D0: HUD set-up script step. Message 0 clears the state, 1 arms
   it (flag 1, phase 10), 3 jumps to phase 20. Every other call counts a
   tick; phase 0 goes to 1; phase 10 lays out the HUD, triggers records
   0-4 for worlds 0..7 or 5-9 otherwise, marks it and advances; phase 11
   goes to 20; phase 20 clears and returns 0. */
int m1_HudStepB24D0(int msg, M1Step693 *g)
{
    int k;
    int volatile r;             /* keeps the two record blocks apart */
    int32_t volatile w;         /* keeps both range tests */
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
    switch (g->phase) {
    case 0:
        g->phase = 1;
        return 1;
    case 10:
        m1_HudLayout0A9EB0();
        w = m1_worldB413170;
        if (w >= 0 && w <= 7) {
            aab_Rec34Trigger(0);
            aab_Rec34Trigger(1);
            aab_Rec34Trigger(2);
            r = aab_Rec34Trigger(3);
            k = 4;
        } else {
            aab_Rec34Trigger(5);
            aab_Rec34Trigger(6);
            aab_Rec34Trigger(7);
            aab_Rec34Trigger(8);
            k = 9;
        }
        aab_Rec34Trigger(k);
        aa0_Mark3ED764();
        g->ticks = 0;
        g->phase++;
        return 1;
    case 11:
        g->phase = 20;
        return 1;
    case 20:
        g->flags = 0;
        g->phase = 0;
        return 0;
    }
    return 1;
}
