/* Area m1: timed effect owner (0x00094200). Names inferred. */
#ifndef M1_FXTIMER_H
#define M1_FXTIMER_H
#include <stdint.h>

typedef struct M1FxSub {
    uint8_t  unk000[4];
    int32_t  id264;           /* +0x264 within the owner (+4 here) */
    uint8_t  unk008[0x50 - 0x08];
    float    pos2B0[4];       /* +0x2B0 */
    float    rot2C0[4];       /* +0x2C0 */
} M1FxSub;

typedef struct M1FxTimer {
    uint8_t  unk000[4];
    int32_t  kind04;          /* +0x004 effect id */
    uint8_t  unk008[4];
    float    timer0C;         /* +0x00C seconds left */
    uint8_t  unk010[0x40 - 0x10];
    int32_t  busy40;          /* +0x040 */
    uint8_t  unk044[0x50 - 0x44];
    float    pos50[4];        /* +0x050 */
    float    rot60[4];        /* +0x060 */
    uint8_t  unk070[0x260 - 0x70];
    M1FxSub  sub260;          /* +0x260 second effect */
} M1FxTimer;

#endif
