/* Area m1: the minion controller at *0x3F6120 (intro sequence, handles). m1_302.c (M1Mh302)
   still carries a per-file copy to merge. Names inferred. */
#ifndef M1_MINION_H
#define M1_MINION_H
#include <stdint.h>

typedef struct M1Minion {
    uint8_t unk00[0x8C];
    void   *anim8C;           /* +0x08C */
    uint8_t unk90[4];
    void   *node94;           /* +0x094 */
    uint8_t unk98[4];
    int32_t step9C;           /* +0x09C intro step 0..3 */
    float   tA0;              /* +0x0A0 step timer */
    uint8_t unkA4[0x1A8 - 0xA4];
    void   *h1A8;             /* +0x1A8 */
    uint8_t unk1AC[2];
    int16_t started1AE;       /* +0x1AE */
} M1Minion;

extern M1Minion *m1_minion3F6120;

#endif
