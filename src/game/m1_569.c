/* Area m1, file 569: boss gap to the player (0x00102E30). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Boss569 { uint8_t unk00[0x60]; float pos60[4]; uint8_t unk70[0x40]; float radiusB0; } M1Boss569;
typedef struct M1Scr569 { uint8_t unk00[0x8C]; M1Boss569 *boss8C; } M1Scr569;
typedef struct M1Pl569 { uint8_t unk00[0x60]; float pos60[4]; } M1Pl569;

extern M1Scr569 *m1_scr3F6130;
extern M1Pl569 *g_playerObj;
float sub_001B2770(const float *a, const float *b);      /* flat distance */

/* 0x00102E30: distance from the boss's edge (its centre distance minus its
   radius) to the player, never below 0. Returns the value in XMM0. */
__m128 sub_00102E30(void)
{
    M1Boss569 *b = m1_scr3F6130->boss8C;
    float d;

    d = (float)((double)sub_001B2770(b->pos60, g_playerObj->pos60) - b->radiusB0);
    if (0.0 > d)
        return _mm_setzero_ps();
    return _mm_load_ss(&d);
}
