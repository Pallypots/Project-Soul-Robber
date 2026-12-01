/* Area m1: slide-in panel animation block (0xE83A0, ESI input). Names inferred. */
#ifndef M1_SLIDE_H
#define M1_SLIDE_H
#include <stdint.h>

typedef struct M1Slide {
    uint32_t flags0;          /* +0x00 bit 0: running */
    int32_t  f4;              /* +0x04 */
    uint8_t  unk08[4];
    int32_t  phase;           /* +0x0C 0 start, 1 sliding */
    float    t;               /* +0x10 frames, stepped by 0x720A0 */
    uint8_t  unk14[8];
    float    bounce;          /* +0x1C bounce window half-width (0 = none) */
    float    vy;              /* +0x20 */
    uint8_t  unk24[8];
    float    x;               /* +0x2C */
    float    y;               /* +0x30 */
    float    scale;           /* +0x34 */
    uint8_t  unk38[0xA8 - 0x38];
    float    edgeA8;          /* +0xA8 finished once >= 544 */
    float    fAC;             /* +0xAC */
} M1Slide;

#endif
