#ifndef M1_ENEMY5_H
#define M1_ENEMY5_H
/* State block of a FIFTH enemy type, a thrower (reached through M1EnemyAi.st; seen in
   0x13D3F0 and its caller in m1_344.c). It holds a shot and keeps up to two released shots.
   Names inferred. m1_344.c still carries a per-file copy (M1St344) to merge. */
#include <stdint.h>

typedef struct M1Enemy5State {
    uint8_t  unk00[4];
    uint32_t flags;         /* +0x04 */
    uint8_t  unk08[0x1C - 0x08];
    float    charge;        /* +0x1C */
    uint8_t  unk20[0x34 - 0x20];
    void    *shot[3];       /* +0x34  [0] = held, [1..2] = released */
} M1Enemy5State;

#endif
