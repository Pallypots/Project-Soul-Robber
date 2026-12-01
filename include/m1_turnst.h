/* Area m1: turn state block (second argument of the turn helpers at 0xF1920/0xF1E80).
   m1_120.c (M1Obj120) still carries a per-file copy to merge. Names inferred. */
#ifndef M1_TURNST_H
#define M1_TURNST_H
#include <stdint.h>

typedef struct M1TurnState {
    uint8_t unk000[0xA4];
    float   startYawA4;       /* +0x0A4 */
    uint8_t unkA8[0xF0 - 0xA8];
    float   vF0[4];           /* +0x0F0 velocity */
    uint8_t unk100[0x110 - 0x100];
    union {                   /* +0x110 cleared as a pair, then +0x114 set to the target yaw */
        int32_t pair[2];
        struct { int32_t a110; float targetYaw; };
    };
} M1TurnState;

#endif
