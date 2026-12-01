/* Area m1: lever object that sets story bit 0x2E1 (0x000944E0). Names inferred. */
#ifndef M1_LEVER_H
#define M1_LEVER_H
#include <stdint.h>

typedef struct M1Lever {
    uint32_t flags00;                 /* +0x000 bit 7 shown, bit 9 pulled, bit 10 counting */
    uint8_t  unk004[0x0C - 0x04];
    float    hold0C;                  /* +0x00C */
    uint8_t  unk010[0x40 - 0x10];
    int32_t  state40;                 /* +0x040 */
    uint8_t  unk044[0x110 - 0x44];
    int32_t  wait110;                 /* +0x110 frames */
    uint8_t  unk114[0x120 - 0x114];
    void    *model120;                /* +0x120 */
} M1Lever;

#endif
