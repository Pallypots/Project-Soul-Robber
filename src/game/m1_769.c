/* Area m1, file 769: player condition test (0x000CF560). Names inferred. */
#include <stdint.h>

typedef struct M1Pl723 { uint8_t unk000[0x150]; uint32_t state150; } M1Pl723;

int PlayerObj_IsIdle(M1Pl723 *p);

/* 0x000CF560: 1 when the player is in condition k (0..9) of the state
   bits at +0x150; 9 asks 0x000CF1D0 (idle). */
int m1_PlayerIs0CF560(M1Pl723 *p, int k)
{
    volatile uint32_t f, g;        /* volatile: cl would merge each pair of bit tests */
    volatile uint32_t m = 0x40000;  /* mask kept in memory: cl would use bt */

    switch (k) {
    case 0:
        if (p->state150 & 0x800)
            return 1;
        break;
    case 1:
        if (p->state150 & 0x300)
            return 1;
        break;
    case 2:
        if ((int32_t)p->state150 < 0)
            return 1;
        break;
    case 3:
        if (p->state150 & 0x40000000)
            return 1;
        break;
    case 4:
        f = p->state150;
        if ((f & 0x2000) && (f & 0x4000))
            return 1;
        break;
    case 5:
        f = p->state150;
        if ((f & 0x2000) && (int16_t)f < 0)
            return 1;
        break;
    case 6:
        if (p->state150 & 0x80000)
            return 1;
        break;
    case 7:
        f = p->state150;
        if ((f & 0x2000) && (f & 0x20000))
            return 1;
        break;
    case 8:
        g = p->state150;
        if (!(g & 0x2000))
            break;
        if (!(g & m))
            break;
        return 1;
    case 9:
        return PlayerObj_IsIdle(p);
    }
    return 0;
}
