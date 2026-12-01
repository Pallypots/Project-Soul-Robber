/* Area m1: knock-back reaction blocks used by 0x0018EE50. Names inferred. */
#ifndef M1_KNOCK_H
#define M1_KNOCK_H
#include <stdint.h>

typedef struct M1KnockSrc {
    uint8_t  unk00[0x70];
    float    pos70[4];                /* +0x70 */
} M1KnockSrc;

typedef struct M1KnockObj {
    uint8_t  unk00[0x20];
    M1KnockSrc *hitter20;             /* +0x20 */
    uint8_t  unk24[0x60 - 0x24];
    float    pos60[4];                /* +0x60 */
} M1KnockObj;

typedef struct M1KnockState {
    int16_t  kind00;                  /* +0x00 */
    uint8_t  unk02[2];
    int32_t  busy04;                  /* +0x04 */
    uint8_t  unk08[4];
    float    push0C[4];               /* +0x0C */
    float    spin1C[4];               /* +0x1C */
} M1KnockState;

typedef struct M1KnockSelf {
    uint8_t  unk00[0x20];
    uint32_t flags20;                 /* +0x20 bit 0: grounded */
    uint8_t  unk24[0x60 - 0x24];
    int32_t  state60;                 /* +0x60 */
    uint8_t  unk64[0x74 - 0x64];
    M1KnockState *knock74;            /* +0x74 */
} M1KnockSelf;

typedef struct M1KnockMsg {
    int32_t  kind00;                  /* +0x00 */
    uint8_t  unk04[0x20 - 0x04];
    float    dir20[4];                /* +0x20 */
} M1KnockMsg;

#endif
