/* Shared types for the player object (abc_player, 0x41FEC0) in area m1. */
#ifndef M1_PLAYER_H
#define M1_PLAYER_H
#include <stdint.h>

typedef struct M1Player {
    uint8_t  unk000[0xD4];
    int32_t  mode;          /* +0xD4  4/5 = special moves handled by 0xBD770 */
    int32_t  action;        /* +0xD8  index into the mode's handler table */
    uint8_t  unk0DC[0xE0 - 0xDC];
    int32_t  phase;         /* +0xE0  step inside the current action */
    uint8_t  unkE4[4];
    float    phaseTime;     /* +0xE8  frames in the current phase */
    uint32_t ctlFlags;      /* +0xEC */
    float    timerF0;       /* +0xF0  hold timer (-1 = idle) */
    uint8_t  unkF4[0xFC - 0xF4];
    float    spin;          /* +0xFC  spin angle, kept in [-pi, pi] (0xC3730) */
    uint8_t  unk100[0x10C - 0x100];
    float    phaseTimeC;    /* +0x10C */
    float    vel110[3];     /* +0x110 */
    uint8_t  unk11C[0x12C - 0x11C];
    int32_t  animReq;       /* +0x12C requested animation id */
    uint8_t  unk130[0x150 - 0x130];
    uint32_t stateFlags;    /* +0x150  bit 0x800 = locked (no slot actions) */
    uint8_t  unk154[0x16C - 0x154];
    float    spinRate;      /* +0x16C spin speed per frame */
    int32_t  spinBoost;     /* +0x170 stick input gathered while spinning (0..50) */
    uint8_t  unk174[0x188 - 0x174];
    int32_t  holdFrames188; /* +0x188 frames the button was held */
    int32_t  f18C;          /* +0x18C nonzero blocks the spin's pad checks */
    uint8_t  unk190[0x1B8 - 0x190];
    int32_t  costumeSet;    /* +0x1B8  which handler table set (0..2) */
    uint8_t  unk1BC[0x1C0 - 0x1BC];
    int32_t  f1C0;          /* +0x1C0 */
    uint8_t  unk1C4[0x1D8 - 0x1C4];
    int32_t  comboStep;     /* +0x1D8 (Hypothesis: added to state 0x13) */
    uint8_t  unk1DC[0x204 - 0x1DC];
    int32_t  f204;          /* +0x204 */
    uint8_t  unk208[0x318 - 0x208];
    int32_t  lockCount;     /* +0x318  lock-on targets in the list */
    int32_t  lockSel;       /* +0x31C  selected entry of lockOrder */
    uint8_t  unk320[0x3A8 - 0x320];
    int32_t  lockKind[32];  /* +0x3A8 */
    struct M1Actor *lockTarget[64];   /* +0x428 */
    int32_t  lockOrder[32]; /* +0x528 */
    uint8_t  unk5A8[0xD8C - 0x5A8];
    int32_t  modeD8C;       /* +0xD8C */
    uint8_t  unkD90[0xE04 - 0xD90];
    int32_t  soulPoints;    /* +0xE04 */
    uint8_t  unkE08[0xEFC - 0xE08];
    struct M1Actor *held;   /* +0xEFC  object in the player's hands, 0 = none */
    uint8_t  unkF00[0xFA4 - 0xF00];
    int32_t  fxKind;        /* +0xFA4 */
    uint8_t  unkFA8[0xFD8 - 0xFA8];
    struct M1PlBody *body;  /* +0xFD8 model; position at +0x60 */
} M1Player;

#endif
