#ifndef M1_MOTION_H
#define M1_MOTION_H
/* Shared motion (animation playback) types for area m1. Names inferred. */
#include <stdint.h>

typedef struct M1MotionRig {
    uint8_t  unk00[0x84];
    int32_t  blendA;        /* +0x84 */
    int32_t  blendB;        /* +0x88 */
} M1MotionRig;

/* 32-byte playback controller; copied whole between objects. */
typedef struct M1MotionCtl {
    uint8_t  unk00[0x08];
    int32_t  kind;          /* +0x08  2 = rig-driven (0x183F10) */
    int32_t  playing;       /* +0x0C */
    uint8_t  unk10[4];
    M1MotionRig *rig;       /* +0x14  belongs to the object, kept across copies */
    int32_t  rigData;       /* +0x18  kept across copies */
    void    *owner;         /* +0x1C */
} M1MotionCtl;

/* Link in a motion node's list; type 1 = bound to a model slot. */
typedef struct M1MotionLink {
    int32_t  type;          /* +0x00 */
    uint8_t  unk04[4];
    struct M1MotionLink *next;   /* +0x08 */
    uint8_t  unk0C[0x30 - 0x0C];
    int32_t  slot;          /* +0x30  -1 = none */
} M1MotionLink;

typedef struct M1MotionNode {
    uint8_t  unk00[0x30];
    M1MotionCtl  *ctl;      /* +0x30 */
    uint8_t  unk34[0x40 - 0x34];
    M1MotionLink *links;    /* +0x40 */
} M1MotionNode;

/* An object that plays motions. */
typedef struct M1MotionObj {
    uint8_t  unk00[0x20];
    void    *model;         /* +0x20 */
    uint8_t  unk24[0x30 - 0x24];
    M1MotionCtl *ctl;       /* +0x30 */
    int32_t  hook;          /* +0x34 */
} M1MotionObj;

#endif
