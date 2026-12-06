/* Area m1, file 628: stick quadrant change (0x000CCCE0). Names inferred. */
#include <stdint.h>

typedef struct M1Quad628 { uint8_t unk00[0xC]; int32_t quad0C; uint8_t unk10[0x8C - 0x10]; } M1Quad628;
typedef struct M1Pads628 { uint8_t unk000[0x200]; M1Quad628 q200[4]; } M1Pads628;
extern uint8_t m1_stickX42CA5E;        /* 0x0042CA5E */
extern uint8_t m1_stickY42CA5F;        /* 0x0042CA5F */

/* 0x000CCCE0: work out which diagonal quadrant (0..3, -1 on an axis) the
   left stick is in for pad i; returns 1 and stores it when it changed. */
int m1_StickQuadChg0CCCE0(M1Pads628 *p, int i)
{
    M1Quad628 *volatile sv = &p->q200[i];
    M1Quad628 *s = sv;
    volatile int x = m1_stickX42CA5E - 0x7F;   /* volatile keeps the signed tests */
    volatile int y = m1_stickY42CA5F - 0x7F;
    int q;

    if (x == 0 || y == 0)
        q = -1;
    else if (x > 0 && y < 0)
        q = 0;
    else if (x > 0 && y > 0)
        q = 1;
    else if (x < 0 && y > 0)
        q = 2;
    else if (x < 0 && y < 0)
        q = 3;
    else
        q = -1;
    if (q == s->quad0C)
        return 0;
    s->quad0C = q;
    return 1;
}
