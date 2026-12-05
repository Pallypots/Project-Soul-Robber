#ifndef M1_FLYER_H
#define M1_FLYER_H
/* State block of hovering enemies (reached through M1EnemyAi.st like the other enemy types;
   the block layout is per type). Names inferred. */
#include <stdint.h>

typedef struct M1FlyerState {
    void    *owner00;       /* +0x00  body (set by 0x0012D3D0) */
    uint32_t hoverFlags;    /* +0x04  bit 0 hold height, 1 bob, 2 turn toward look target, 3 snap to point,
                               bit 29 cleared every frame */
    uint8_t  unk08[0x30 - 0x08];
    float    point[4];      /* +0x30  current flight point */
    float    to[4];         /* +0x40 */
    float    from[4];       /* +0x50 */
    float    t;             /* +0x60  0..1 along from -> to */
    float    dt;            /* +0x64 */
    float    height;        /* +0x68  height above the target */
    float    maxClimb;      /* +0x6C  per frame */
    float    bobPhase;      /* +0x70  radians, 0..2pi */
    float    bobAmp;        /* +0x74 */
    float    bobRate;       /* +0x78 */
    float    range7C;       /* +0x7C */
    uint8_t  unk80[0x90 - 0x80];
    float    hurry;         /* +0x90  > 0 doubles the bob rate and the flight speed */
    int32_t  variant94;     /* +0x94  start mode - 2 for modes 2..4 */
    uint8_t  unk98[0xB8 - 0x98];
    float    look[4];       /* +0xB8 */
    uint8_t  unkC8[0xF8 - 0xC8];
    float    lookFrom[4];   /* +0xF8 */
    uint8_t  unk108[0x138 - 0x108];
    float    lookTo[4];     /* +0x138 */
    uint8_t  unk148[0x17C - 0x148];
    float    lookT;         /* +0x17C */
    float    lookDt;        /* +0x180 */
} M1FlyerState;

#endif
