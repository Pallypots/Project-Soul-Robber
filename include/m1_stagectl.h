/* Area m1: stage controller object and its kind-5 component (0x00107560). Names inferred. */
#ifndef M1_STAGECTL_H
#define M1_STAGECTL_H
#include <stdint.h>

typedef struct M1StageCam {
    uint8_t  unk000[0x998];
    int32_t  lock998;                 /* +0x998 */
    int32_t  busy99C;                 /* +0x99C */
} M1StageCam;

typedef struct M1StageComp {
    uint8_t  unk00[0x54];
    float    life54;                  /* +0x054 */
    uint8_t  unk58[0x64 - 0x58];
    M1StageCam *cam64;                /* +0x064 */
    uint8_t  unk68[0xA0 - 0x68];
    float    turnA0;                  /* +0x0A0 */
    float    turnA4;                  /* +0x0A4 */
    uint8_t  unkA8[0xD0 - 0xA8];
    float    shakeD0;                 /* +0x0D0 */
    float    shakeD4;                 /* +0x0D4 */
    uint8_t  unkD8[0xE0 - 0xD8];
    int32_t  stepE0;                  /* +0x0E0 */
    float    timeE4;                  /* +0x0E4 */
} M1StageComp;

typedef struct M1StageCtl {
    uint8_t  unk000[4];
    int32_t  model04;                 /* +0x004 */
    int32_t  part08;                  /* +0x008 */
    uint8_t  unk00C[0x50 - 0x0C];
    float    vel50[3];                /* +0x050 */
    uint8_t  unk05C[0x70 - 0x5C];
    float    scale70[3];              /* +0x070 */
    float    alpha7C;                 /* +0x07C */
    uint8_t  unk080[0x150 - 0x80];
    uint8_t  part150[4];              /* +0x150 second shown part */
} M1StageCtl;

#endif
