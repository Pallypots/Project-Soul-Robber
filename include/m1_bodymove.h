/* Falling/moving body with eight attached parts (0xA3AE0). Names inferred. */
#pragma once
#include <stdint.h>

typedef struct M1BodyOwner { uint8_t unk000[0x128]; uint32_t flags128; } M1BodyOwner;
typedef struct M1BodyMove {
    uint8_t       flags00;            /* +0x00: 0x10 moving, 0x20 no gravity */
    uint8_t       unk01[0x4C - 0x01];
    float         fallSpeed4C;        /* +0x4C */
    uint8_t       unk50[0x70 - 0x50];
    float         pos70[4];           /* +0x70 */
    uint8_t       unk80[0x90 - 0x80];
    float         step90[4];          /* +0x90 */
    float         velA0[4];           /* +0xA0 */
    uint8_t       unkB0[0x120 - 0xB0];
    M1BodyOwner *owner120;           /* +0x120 */
} M1BodyMove;
