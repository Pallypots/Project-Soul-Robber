/* Area m1: lever object that sets story bit 0x2E1 (0x000944E0). Names inferred. */
#ifndef M1_LEVER_H
#define M1_LEVER_H
#include <stdint.h>

typedef struct M1LeverClip {
    uint8_t  unk00[0xB8];
    uint32_t flagsB8;                 /* +0xB8 bit 1: glow */
} M1LeverClip;

typedef struct M1LeverAnim {
    uint8_t  unk00[0x14];
    M1LeverClip *clip14;              /* +0x14 */
} M1LeverAnim;

typedef struct M1LeverModel {
    uint8_t  unk00[0x30];
    M1LeverAnim *anim30;              /* +0x30 */
} M1LeverModel;

typedef struct M1Lever {
    uint32_t flags00;                 /* +0x000 bit 7 shown, bit 9 pulled, bit 10 counting */
    uint8_t  unk004[0x0C - 0x04];
    float    hold0C;                  /* +0x00C */
    uint8_t  unk010[0x40 - 0x10];
    int32_t  state40;                 /* +0x040 */
    uint8_t  unk044[4];
    int32_t  near48;                  /* +0x048 player near (2 = touching) */
    uint8_t  unk04C[0x100 - 0x4C];
    float    timer100;                /* +0x100 frames */
    uint8_t  unk104[0x110 - 0x104];
    int32_t  wait110;                 /* +0x110 frames, or step index */
    int32_t  fx114;                   /* +0x114 effect handle */
    uint8_t  unk118[0x120 - 0x118];
    M1LeverModel *model120;           /* +0x120 */
} M1Lever;

#endif
