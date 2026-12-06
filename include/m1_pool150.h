/* 0x150-byte pooled scene objects (pools at 0x3ED52C / 0x3ED530). Names inferred. */
#pragma once
#include <stdint.h>

typedef struct M1PoolAnim { uint8_t unk00[8]; int32_t i08; } M1PoolAnim;
typedef struct M1PoolRig {
    uint8_t     unk00[0xBC];
    int32_t    *partsBC;              /* +0x0BC */
    uint8_t     unkC0[0xE0 - 0xC0];
    int32_t     modeE0[4];            /* +0x0E0 draw mode words */
} M1PoolRig;
typedef struct M1Pool150 {
    uint32_t    flags00;
    int32_t     kind04;               /* +0x004 */
    int32_t     sub08;                /* +0x008 */
    uint32_t    flags0C;              /* +0x00C bit 0 = in use */
    int32_t     i10;                  /* +0x010 */
    uint8_t     unk14[0x20 - 0x14];
    M1PoolRig  *rig20;                /* +0x020 */
    float      *m24;                  /* +0x024 world matrix */
    uint8_t     unk28[0x30 - 0x28];
    M1PoolAnim *anim30;               /* +0x030 */
    uint8_t     unk34[0x3C - 0x34];
    struct M1Pool150 *sub3C;          /* +0x03C attached object (0 = none) */
    uint8_t     unk40[0x50 - 0x40];
    float       rot50[4];             /* +0x050 */
    float       pos60[4];             /* +0x060 */
    uint8_t     unk70[0x128 - 0x70];
    uint8_t     b128;                 /* +0x128 contact bits */
    uint8_t     unk129[0x14C - 0x129];
    int32_t     i14C;                 /* +0x14C */
} M1Pool150;
