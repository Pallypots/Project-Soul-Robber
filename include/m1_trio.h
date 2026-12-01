/* Area m1: the three stage helpers reset by 0x000F8940 and their models. Names inferred. */
#ifndef M1_TRIO_H
#define M1_TRIO_H
#include <stdint.h>

typedef struct M1TrioVec { float v[4]; } M1TrioVec;

typedef struct M1TrioAnim {
    uint8_t  unk00[8];
    int32_t  id08;                    /* +0x08 current clip */
} M1TrioAnim;

typedef struct M1TrioModel {
    uint8_t  unk00[8];
    int32_t  kind08;                  /* +0x08 */
    uint8_t  unk0C[4];
    uint32_t flags10;                 /* +0x10 */
    uint8_t  unk14[0x30 - 0x14];
    M1TrioAnim *anim30;               /* +0x30 */
    uint8_t  unk34[0x60 - 0x34];
    M1TrioVec pos60;                  /* +0x60 */
} M1TrioModel;

typedef struct M1Trio {
    uint8_t  unk000[0x6C];
    int32_t  state6C;                 /* +0x06C */
    uint8_t  unk070[0x8C - 0x70];
    M1TrioModel *model8C;             /* +0x08C */
    M1TrioModel *shadow90;            /* +0x090 */
    int32_t  part94;                  /* +0x094 */
    int32_t  part98;                  /* +0x098 */
    uint8_t  unk09C[0xA4 - 0x9C];
    int16_t  visibleA4;               /* +0x0A4 */
    uint8_t  unkA6[0xBC - 0xA6];
    int16_t  modeBC;                  /* +0x0BC */
    uint8_t  unkBE[0xE4 - 0xBE];
    int32_t  modeE4;                  /* +0x0E4 restart mode */
    int32_t  readyE8;                 /* +0x0E8 */
    uint8_t  unkEC[0xF8 - 0xEC];
    int32_t  holdF8;                  /* +0x0F8 */
    uint8_t  unkFC[0x12C - 0xFC];
    int32_t  wait12C;                 /* +0x12C */
} M1Trio;

typedef struct M1TrioFlag {
    uint8_t  unk00[0x0C];
    uint32_t state0C;                 /* +0x0C */
    uint32_t flags10;                 /* +0x10 */
} M1TrioFlag;

typedef struct M1TrioHelper {
    uint8_t  unk00[0xB4];
    M1TrioFlag *marks[3];             /* +0xB4 */
} M1TrioHelper;

typedef struct M1TrioPlayer {
    uint8_t  unk00[0x60];
    float    pos60[4];                /* +0x60 */
} M1TrioPlayer;

#endif
