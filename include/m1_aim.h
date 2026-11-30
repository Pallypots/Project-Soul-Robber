#ifndef M1_AIM_H
#define M1_AIM_H
/* Shared types for enemy aiming/launch requests in area m1 (0x107220, 0x1954C0). Names
   inferred. m1_269.c (M1Seg269) and m1_273.c (M1Ce273) still carry per-file copies. */
#include <stdint.h>

/* Aim request handed to 0xEEB90: a point and a two-float launch range from 0xC4250. */
typedef struct M1AimReq {
    float    pos[4];        /* +0x00 */
    float    range[2];      /* +0x10 */
} M1AimReq;

/* Entry of a stage list (0xE0C30). */
typedef struct M1StageEntry {
    uint8_t  unk00[4];
    int32_t  kind;          /* +0x04 */
    int32_t  a8, aC;        /* +0x08 */
} M1StageEntry;

/* Collision probe sphere for 0xF61D0. */
typedef struct M1Sphere {
    float    c[4];          /* +0x00 centre */
    float    r;             /* +0x10 radius */
} M1Sphere;

#endif
