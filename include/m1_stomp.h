/* Area m1: stomping enemy and its timer block (0x00111110). Names inferred. */
#ifndef M1_STOMP_H
#define M1_STOMP_H
#include <stdint.h>

typedef struct M1StompAnim {
    uint8_t  unk00[8];
    int32_t  id08;                    /* +0x08 current clip */
    uint8_t  unk0C[8];
    int32_t  parts14;                 /* +0x14 */
} M1StompAnim;

typedef struct M1StompObj {
    uint8_t  unk00[0x30];
    M1StompAnim *anim30;              /* +0x30 */
    uint8_t  unk34[0x50 - 0x34];
    float    rot50[4];                /* +0x50 */
} M1StompObj;

typedef struct M1StompState {
    uint8_t  unk000[0x68];
    float    time68;                  /* +0x068 */
    uint8_t  unk06C[0xDC - 0x6C];
    float    speedDC;                 /* +0x0DC */
    uint8_t  unk0E0[0x188 - 0xE0];
    float    next188;                 /* +0x188 next shock time */
} M1StompState;

#endif
