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
    int32_t  bone;          /* +0x0C  bone whose height sets the hit zones (0x13AD50) */
    float    boneOfs;       /* +0x10  added to that bone height */
    float    alert;         /* +0x14  rises to 255 over time; 15 and 150 are action thresholds (0x11C160) */
    float    hitSum;        /* +0x18  damage taken since the last stagger (0x11B2F0) */
    uint8_t  unk1C[0x20 - 0x1C];
    void    *buddy;         /* +0x20  spawned companion (Hypothesis: first type; seen in 0x142270) */
    int32_t  combo;         /* +0x24  cleared when a new state is entered after a hit */
    int32_t  nextMove;      /* +0x28  follow-up move picked with flag 4 (0xA, 0xB, 0xD) */
    uint8_t  unk2C[0x30 - 0x2C];
    float    rageWait;      /* +0x30  set to 12 when low health turns on flag 0x80 */
    uint8_t  unk34[0x40 - 0x34];
    float    knockPos[4];   /* +0x40  position when knocked back */
    uint32_t evFlags;       /* +0x50  queued reactions: 8, 0x10, 0x400000 (Hypothesis) */
    uint8_t  unk54[0x68 - 0x54];
    float    moveSpeed;     /* +0x68  set to -10 when a move starts */
    float    turnSpeed;     /* +0x6C  frame rate x 10 when a move starts */
    uint8_t  unk70[0x74 - 0x70];
    float    aimDist;       /* +0x74 */
    float    aimAngle;      /* +0x78 */
    uint8_t  unk7C[0x90 - 0x7C];
    float    waitTime;      /* +0x90  random 1..2 s pause (0x127470) */
    uint8_t  unk94[0x1D8 - 0x94];
    float    dropT;         /* +0x1D8 progress 0..1 of the drop onto the target (0x126EF0) */
    float    dropRate;      /* +0x1DC progress per frame */
} M1Enemy1State;

#endif
