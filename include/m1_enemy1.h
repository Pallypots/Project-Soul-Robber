/* State block of the FIRST enemy type (M1EnemyAi.st for that type; its layout differs from M1Enemy2State). */
#ifndef M1_ENEMY1_H
#define M1_ENEMY1_H
#include <stdint.h>

typedef struct M1Enemy1State {
    uint32_t moveFlags;     /* +0x00  bits 0-1 set when knocked back (0x1518B0) */
    uint32_t aiFlags;       /* +0x04  bit 15 = forced attack, bit 28 = keep distance */
    union {                 /* +0x08  bit 0 = can counter, bit 7 = counter from the left */
        uint32_t reactFlags;
        int8_t   reactByte;
    };
    uint8_t  unk0C[0x20 - 0x0C];
    void    *buddy;         /* +0x20  spawned companion (Hypothesis: first type; seen in 0x142270) */
    uint8_t  unk24[0x40 - 0x24];
    float    knockPos[4];   /* +0x40  position when knocked back */
    uint32_t evFlags;       /* +0x50  queued reactions: 8, 0x10, 0x400000 (Hypothesis) */
    uint8_t  unk54[0x74 - 0x54];
    float    aimDist;       /* +0x74 */
    float    aimAngle;      /* +0x78 */
} M1Enemy1State;

#endif
