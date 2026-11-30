/* Shared types for area m1 effect/prop controllers (the second argument of prop state routines). */
#ifndef M1_FX_H
#define M1_FX_H
#include <stdint.h>

/* Prop / effect controller: a small state machine with a phase, a timer and a per-object state block. */
typedef struct M1PropCtl {
    uint8_t  unk00[0x50];
    int32_t  behaviour;     /* +0x50  index into a behaviour table */
    int32_t  phase;         /* +0x54 */
    float    timer;         /* +0x58 */
    float    timer2;        /* +0x5C */
    uint8_t  unk60[0x6C - 0x60];
    int32_t  variant;       /* +0x6C */
    uint8_t  unk70[0x74 - 0x70];
    void    *st;            /* +0x74  per-prop state block */
} M1PropCtl;

/* Running effect slot: 32 records of 0xE0 bytes at 0x0041E2A0 (older files still carry
   per-file copies of this table under other type names). */
typedef struct M1FxSlot {
    uint32_t flags;         /* +0x00  bit 1 = follows its owner */
    uint8_t  unk04[0x54 - 0x04];
    void    *owner;         /* +0x54 */
    uint8_t  unk58[0xE0 - 0x58];
} M1FxSlot;

#endif
