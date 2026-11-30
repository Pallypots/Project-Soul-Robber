#ifndef M1_ENEMY3_H
#define M1_ENEMY3_H
/* State block of a THIRD enemy type (reached through M1EnemyAi.st; layout differs from the
   first and second types and from hovering enemies). Names inferred. */
#include <stdint.h>
#include "m1_enemy.h"

typedef struct M1Enemy3State {
    uint8_t  unk00[0x08];
    float    home[4];       /* +0x08 */
    uint32_t flags;         /* +0x18  bit 1 facing (copied from the AI's flag 1), bit 4 ?, bit 7 dead,
                               bit 9 never locks on */
    uint8_t  unk1C[4];
    float    dir[4];        /* +0x20 */
    uint8_t  unk30[0x40 - 0x30];
    M1Hit    lastHit;       /* +0x40 */
    uint8_t  unk70[0x94 - 0x70];
    float    vel[3];        /* +0x94 */
} M1Enemy3State;

#endif
