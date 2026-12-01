#ifndef M1_SHAKE_H
#define M1_SHAKE_H
/* Shaking enemy state block (M1EnemyAi.st for the type driven by 0x1806E0; 0x17F990 runs
   the shake). Names inferred. m1_295.c (M1Sh295) still carries a per-file copy to merge. */
#include <stdint.h>

struct M1Actor;
typedef struct M1ShakeState {
    struct M1Actor *owner;  /* +0x00 */
    uint8_t  unk04[4];
    int32_t  fx;            /* +0x08  effect handle, 0 none */
    int32_t  kind;          /* +0x0C  index into the part table at 0x27A78C */
    uint8_t  unk10[8];
    int32_t  marking;       /* +0x18  nonzero: add the ground mark */
    float    fxTime;        /* +0x1C  counts down; the effect is released at 0 */
    float    t20;           /* +0x20  counts down */
    float    off[3];        /* +0x24  shake offset */
    float    f30;
    float    ampX, ampZ;     /* +0x34 */
    float    shakeTime;     /* +0x3C  counts down */
} M1ShakeState;

#endif
