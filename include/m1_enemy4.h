#ifndef M1_ENEMY4_H
#define M1_ENEMY4_H
/* State block of a FOURTH enemy type (reached through M1EnemyAi.st; seen in 0x17E9B0). The
   layout differs from the other types (here +0x18 is a timer). Names inferred. */
#include <stdint.h>

struct M1Actor;
typedef struct M1Enemy4State {
    struct M1Actor *owner;  /* +0x00 */
    uint8_t  unk04[0x0C - 0x04];
    void    *fx;            /* +0x0C */
    uint8_t  unk10[0x14 - 0x10];
    int32_t  aim;           /* +0x14  index into the shot direction table */
    float    timer;         /* +0x18 */
    int32_t  stage;         /* +0x1C  0 = charging, 1 = released */
    int32_t  voice2;        /* +0x20  -1 = none */
    int32_t  voice;         /* +0x24  -1 = none */
    float    shotTimer;     /* +0x28  time since the last shot */
    int32_t  shotOn[6];     /* +0x2C */
    float    shotSize[6];   /* +0x44 */
    float    shotPos[6][4]; /* +0x5C */
} M1Enemy4State;   /* 0xBC bytes; two live in m1_e4Pool3FDED8 */

extern M1Enemy4State m1_e4Pool3FDED8[2];

#endif
