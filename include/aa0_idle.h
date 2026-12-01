/* Area aa0: idle animation loop state (second argument of 0xAD370). Names inferred. */
#ifndef AA0_IDLE_H
#define AA0_IDLE_H
#include <stdint.h>

typedef struct Aa0Idle {
    uint32_t flags;           /* +0x00 bit 0: running */
    int32_t  step;            /* +0x04 10..15 loop, 20 stop */
    int32_t  wait;            /* +0x08 frames left */
} Aa0Idle;

#endif
