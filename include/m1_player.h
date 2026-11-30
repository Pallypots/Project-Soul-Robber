/* Shared types for the player object (abc_player, 0x41FEC0) in area m1. */
#ifndef M1_PLAYER_H
#define M1_PLAYER_H
#include <stdint.h>

typedef struct M1Player {
    uint8_t  unk000[0xD4];
    int32_t  mode;          /* +0xD4  4/5 = special moves handled by 0xBD770 */
    int32_t  action;        /* +0xD8  index into the mode's handler table */
    uint8_t  unk0DC[0x150 - 0xDC];
    uint32_t stateFlags;    /* +0x150  bit 0x800 = locked (no slot actions) */
    uint8_t  unk154[0x1B8 - 0x154];
    int32_t  costumeSet;    /* +0x1B8  which handler table set (0..2) */
    uint8_t  unk1BC[0x318 - 0x1BC];
    int32_t  lockCount;     /* +0x318  lock-on targets in the list */
    int32_t  lockSel;       /* +0x31C  selected entry of lockOrder */
    uint8_t  unk320[0x3A8 - 0x320];
    int32_t  lockKind[32];  /* +0x3A8 */
    struct M1Actor *lockTarget[64];   /* +0x428 */
    int32_t  lockOrder[32]; /* +0x528 */
    uint8_t  unk5A8[0xE04 - 0x5A8];
    int32_t  soulPoints;    /* +0xE04 */
    uint8_t  unkE08[0xEFC - 0xE08];
    struct M1Actor *held;   /* +0xEFC  object in the player's hands, 0 = none */
} M1Player;

#endif
