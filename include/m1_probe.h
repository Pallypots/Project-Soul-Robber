/* Area m1: shot probe set up by 0x00167A90 for the hit test 0x00113870. Names inferred. */
#ifndef M1_PROBE_H
#define M1_PROBE_H
#include <stdint.h>

typedef struct M1ProbeTarget {
    uint8_t  unk00[4];
    int32_t  kind04;                  /* +0x04 */
    uint8_t  unk08[4];
    uint32_t flags0C;                 /* +0x0C bit 0: alive */
    uint8_t  unk10[0x54 - 0x10];
    float    yaw54;                   /* +0x54 */
    uint8_t  unk58[0x60 - 0x58];
    float    pos60[4];                /* +0x60 */
    uint8_t  unk70[0x80 - 0x70];
    float    vel80[4];                /* +0x80 */
} M1ProbeTarget;

typedef struct M1ProbeState {
    uint32_t flags0;                  /* +0x00 bit 26: locked on a target */
    float    radius04;                /* +0x04 circling radius */
    uint8_t  unk08[0x1C - 0x08];
    float    spot1C[4];               /* +0x1C circling centre without a lock */
    uint8_t  unk2C[0x40 - 0x2C];
    M1ProbeTarget *lock40;            /* +0x40 */
} M1ProbeState;

typedef struct M1ProbeOwner {
    uint8_t  unk00[0x30];
    void    *shots30;                 /* +0x30 shot list */
    uint8_t  unk34[0x74 - 0x34];
    M1ProbeState *state74;            /* +0x74 */
} M1ProbeOwner;

typedef struct M1ProbeRig {
    uint8_t  unk00[0x18];
    uint32_t flags18;                 /* +0x18 */
    uint8_t  unk1C[0x50 - 0x1C];
    int8_t   mode50;                  /* +0x50 bit 7: return to state 4 */
    uint8_t  unk51[0x68 - 0x51];
    float    idle68;                  /* +0x68 idle time */
} M1ProbeRig;

typedef struct M1ProbeCmd {
    uint8_t  unk00[0x10];
    float    shot10;                  /* +0x10 shot index */
    uint8_t  unk14[4];
    float    tryPlayer18;             /* +0x18 nonzero: try the player */
    float    tryLock1C;               /* +0x1C nonzero: try the locked target */
} M1ProbeCmd;

typedef struct M1Probe {              /* 0x340 bytes on the stack */
    uint8_t  unk000[0x30];
    void    *shots30;                 /* +0x030 */
    uint8_t  unk034[0x4C - 0x34];
    uint32_t flags04C;                /* +0x04C */
    uint8_t  unk050[0xF8 - 0x50];
    int32_t  active0F8;               /* +0x0F8 */
    uint8_t  unk0FC[0x104 - 0xFC];
    M1ProbeTarget *target104;         /* +0x104 */
    uint8_t  unk108[0x278 - 0x108];
    M1ProbeRig *rig278;               /* +0x278 */
    uint8_t  unk27C[0x340 - 0x27C];
} M1Probe;

#endif
