#ifndef M1_PAD_H
#define M1_PAD_H
/* Controller state for area m1: two pads of 0x4C bytes at 0x0042CA20. Names inferred. */
#include <stdint.h>

typedef struct M1Pad {
    int32_t  buttons;       /* +0x00 */
    int32_t  held;          /* +0x04 */
    uint8_t  unk08[0x10 - 0x08];
    uint8_t  deadZone[4];   /* +0x10  per stick axis, 40 by default */
    int32_t  f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38;   /* +0x14..+0x38, cleared on reset */
    uint8_t  analog[16];    /* +0x3C  analog values, 0x7F = centre */
} M1Pad;

extern uint8_t m1_padPair3E05F0[2][2];     /* per pad, cleared on reset */

extern M1Pad m1_pads42CA20[2];

#endif
