/* Area m1, file 629: advance motion channel clocks (0x001AEDF0). Names inferred. */
#include <stdint.h>

typedef struct M1Chan629 { uint8_t unk000[0xE8]; float tE8; uint8_t unkEC[0x130 - 0xEC]; } M1Chan629;
typedef struct M1Mot629 {
    uint8_t    unk00[0xB0];
    int32_t    nB0;           /* +0xB0 channel count */
    M1Chan629 *chB4;          /* +0xB4 */
    uint8_t    unkB8[0xC4 - 0xB8];
    float      rateC4;        /* +0xC4 */
} M1Mot629;
float sub_001BBD80(void);

/* 0x001AEDF0: add frame time * rate * frames to every channel clock of m. */
void m1_AnimFrame1AEDF0(M1Mot629 *m, int frames)
{
    float d = sub_001BBD80() * m->rateC4 * frames;
    int i;

    for (i = 0; i < m->nB0; i++)
        m->chB4[i].tE8 += d;
}
