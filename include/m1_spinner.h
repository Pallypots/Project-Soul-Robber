/* Area m1: spinning enemy driven by its clip progress (0x000F13B0). Names inferred. */
#ifndef M1_SPINNER_H
#define M1_SPINNER_H
#include <stdint.h>

typedef struct M1SpinClip {
    uint8_t  unk00[0xC4];
    float    lengthC4;                /* +0xC4 */
    uint8_t  unkC8[0xD8 - 0xC8];
    float    frameD8;                 /* +0xD8 */
} M1SpinClip;

typedef struct M1SpinAnim {
    uint8_t  unk00[0x14];
    M1SpinClip *clip14;               /* +0x14 */
} M1SpinAnim;

typedef struct M1SpinObj {
    uint8_t  unk000[0x20];
    void    *node20;                  /* +0x020 */
    uint8_t  unk024[0x30 - 0x24];
    M1SpinAnim *anim30;               /* +0x030 */
    uint8_t  unk034[0x54 - 0x34];
    float    yaw54;                   /* +0x054 */
    uint8_t  unk058[0x60 - 0x58];
    float    pos60[4];                /* +0x060 */
    uint8_t  unk070[0x14C - 0x70];
    int32_t  layer14C;                /* +0x14C */
} M1SpinObj;

typedef struct M1SpinState {
    uint8_t  unk00[0x8C];
    int32_t  attached8C;              /* +0x8C */
    uint8_t  unk90[0xA4 - 0x90];
    float    spinA4;                  /* +0xA4 */
} M1SpinState;

#endif
