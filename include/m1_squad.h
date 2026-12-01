/* Area m1: link 4 of an object (0x1D960) and its AI block, as used by the group signal
   routines. Names inferred. */
#ifndef M1_SQUAD_H
#define M1_SQUAD_H
#include <stdint.h>
#include "m1_enemy.h"

typedef struct M1SquadAi {
    uint8_t unk00[4];
    uint32_t flags4;          /* +0x04 0x4000 alerted, 0x400000 waiting, 0x800000 released, 0x1000000 fleeing */
    uint8_t unk08[0x80 - 0x08];
    float f80;                /* +0x80 */
    uint8_t unk84[0x98 - 0x84];
    int32_t arg98;            /* +0x98 */
} M1SquadAi;

typedef struct M1SquadLink {
    uint8_t unk00[0x20];
    uint8_t flags20;          /* +0x20 bit 0: facing variant */
    uint8_t unk21[0x278 - 0x21];
    M1SquadAi *ai;            /* +0x278 */
} M1SquadLink;

M1SquadLink *sub_0001D960(M1Actor *o, int link);
void sub_0011F2B0(int move, M1SquadLink *l);   /* regargs: move=EBX */

#endif
