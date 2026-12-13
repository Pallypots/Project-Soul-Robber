/* Area m1, file 606: controller state reset. Names inferred. */
#include "m1_pad.h"

#define PAD m1_pads42CA20[n]
#define AN(k) (*(volatile uint8_t *)&PAD.analog[k] = 0x7F)   /* byte by byte like the original */

/* 0x0004ED90: reset pad n (0 or 1; others ignored): clear its frame,
   state, button, direction and auxiliary words and its byte pair, and
   centre all 16 analog bytes (0x7F). The pad index comes in EDX (written
   as an ordinary parameter). */
void m1_PadReset04ED90(unsigned n)
{
    if (n > 1)
        return;
    PAD.state04 = 0;
    m1_padPair3E05F0[n][1] = 0;
    m1_padPair3E05F0[n][0] = 0;
    PAD.frame00 = 0;
    PAD.f20 = 0;
    PAD.f24 = 0;
    PAD.f34 = 0;
    PAD.f38 = 0;
    PAD.btnNew18 = 0;
    PAD.f1C = 0;
    PAD.btn14 = 0;
    PAD.dirsNew2C = 0;
    PAD.f30 = 0;
    PAD.dirs28 = 0;
    AN(0); AN(1); AN(2); AN(3); AN(4); AN(5); AN(6); AN(7);
    AN(8); AN(9); AN(10); AN(11); AN(12); AN(13); AN(14); AN(15);
}
