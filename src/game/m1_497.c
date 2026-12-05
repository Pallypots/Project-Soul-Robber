/* Area m1, file 497: three-state sequencer step at 0xB4010. Names inferred. */
#include <stdint.h>

typedef struct M1Seq497 { uint32_t flags00; int32_t state04; int32_t timer08; } M1Seq497;
int  r2b_TestBit(int bit);
void sub_000A4410(void *o, int on);

/* 0xB4010: command 0 resets, 1 arms (state 10), 3 finishes (state 20). In state 10 switch o on or off by
   the bit; state 20 resets and returns 0.  regargs: s=EAX cmd=ECX o=EDI */
int m1_SeqStep0B4010(M1Seq497 *s, int cmd, void *o, int bit)
{
    if (cmd == 0) {
        s->flags00 = 0;
        s->state04 = 0;
        s->timer08 = 0;
        return 1;
    }
    if (cmd == 1) {
        s->flags00 |= 1;
        s->timer08 = 0;
        s->state04 = 10;
        return 1;
    }
    if (cmd == 3) {
        s->flags00 = 0;
        s->state04 = 20;
    }
    if (s->state04 == 10) {
        if (r2b_TestBit(bit)) {
            sub_000A4410(o, 1);
            return 1;
        }
        sub_000A4410(o, 0);
        return 1;
    }
    if (s->state04 == 20) {
        s->flags00 = 0;
        s->state04 = 0;
        return 0;
    }
    return 1;
}
