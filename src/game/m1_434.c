/* Area m1, file 434: timed effect expiry (0x00094200). Names inferred. */
#include <stdint.h>
#include "m1_fxtimer.h"

int  sub_000A57C0(int id, float *pos, float *rot);       /* spawn effect, -1 on failure */
void sub_000A51C0(void);
void sub_000A5440(void *o);
void sub_000A4950(int slot, int v);
void sub_000A2DA0(int slot, int v);
void sub_000A2CA0(int slot, uint32_t bits);
void sub_000A43C0(int slot, int v);
void sub_000A4410(int slot, int on);

/* 0x00094200: unless busy, count the timer down by one step; when it runs out spawn the
   end effect at the owner. Effect 0x22 gets the standard set-up with mode 0x18; effect
   0xFB gets mode 0x1B plus a second linked effect from the sub-owner, then spins until
   the two handles are adjacent (as the original does) and frees both owners. */
void m1_FxTimerExpire(M1FxTimer *t)
{
    float v;
    int h, h2;
    if (t->busy40)
        return;
    v = t->timer0C - 1.0f;
    t->timer0C = v;
    if (!(0.0f > v))
        return;
    if (t->kind04 != 0x22 && t->kind04 != 0xfb) {
        if (sub_000A57C0(t->kind04, t->pos50, t->rot60) == -1) {
            sub_000A5440(t);
            return;
        }
        sub_000A51C0();
        sub_000A5440(t);
    }
    if (t->kind04 == 0xfb) {
        h = sub_000A57C0(t->kind04, t->pos50, t->rot60);
        if (h == -1)
            return;
        sub_000A51C0();
        sub_000A4950(h, 0);
        sub_000A2DA0(h, 0xd);
        sub_000A2CA0(h, 0x2000000);
        sub_000A43C0(h, 0x1b);
        h2 = sub_000A57C0(t->sub260.id264, t->sub260.pos2B0, t->sub260.rot2C0);
        sub_000A51C0();
        if (h2 != -1) {
            sub_000A43C0(h2, -1);
            sub_000A4410(h2, 0);
        }
        if (h != h2 - 1)
            for (;;)
                ;
        sub_000A5440(t);
        sub_000A5440(&t->sub260);
        return;
    }
    {
        h = sub_000A57C0(t->kind04, t->pos50, t->rot60);
        if (h != -1) {
            sub_000A51C0();
            sub_000A4950(h, 0);
            sub_000A2DA0(h, 0xd);
            sub_000A2CA0(h, 0x2000000);
            sub_000A43C0(h, 0x18);
        }
        sub_000A5440(t);
        return;
    }
}
