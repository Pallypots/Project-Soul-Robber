#ifndef M1_LIFT_H
#define M1_LIFT_H
#include <stdint.h>
/* Rising, spinning platform actor driven by 0x0009EA70. */
typedef struct M1LiftObj { uint8_t unk00[0x24]; void *model24; } M1LiftObj;
typedef struct M1Lift {
    uint32_t flags00;          /* +0x000 */
    uint8_t  unk004[0x40 - 0x04];
    int32_t  state40;          /* +0x040 */
    uint8_t  unk044[0x74 - 0x44];
    float    height74;         /* +0x074 */
    uint8_t  unk078[0x84 - 0x78];
    float    angle84;          /* +0x084 */
    uint8_t  unk088[0x100 - 0x88];
    float    vel100;           /* +0x100 rise speed per frame */
    float    spin104;          /* +0x104 turn speed per frame */
    uint8_t  unk108[0x110 - 0x108];
    int32_t  prev110;          /* +0x110 state to return to */
    uint8_t  unk114[0x120 - 0x114];
    M1LiftObj *obj120;         /* +0x120 */
} M1Lift;
/* Tuning at 0x002E17A8: rise height and time, turn rate, spin-up and spin-down times. */
typedef struct M1LiftParam { float height, riseTime, turnRate, spinUp, spinDown; } M1LiftParam;
extern M1LiftParam m1_liftParam2E17A8;      /* 0x002E17A8 */
void m1_LiftStep09EA70(M1Lift *o);           /* 0x0009EA70 */
#endif
