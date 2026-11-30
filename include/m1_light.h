#ifndef M1_LIGHT_H
#define M1_LIGHT_H
/* Light set record ("@LGT", version "0100") built for scenes in area m1. Names inferred. */
#include <stdint.h>

typedef struct M1Vec4 { float v[4]; } M1Vec4;

typedef struct M1LightEntry {   /* 0x30 bytes */
    M1Vec4   colour;            /* +0x00 */
    M1Vec4   dir;               /* +0x10 */
    M1Vec4   ambient;           /* +0x20 */
} M1LightEntry;

typedef struct M1PointLight {   /* 0x20 bytes */
    float    pos[3];            /* +0x00 */
    int32_t  flags;             /* +0x0C */
    float    colour[3];         /* +0x10 */
    float    range;             /* +0x1C */
} M1PointLight;

typedef struct M1LightSet {
    uint32_t magic;             /* +0x00  '@LGT' */
    uint32_t version;           /* +0x04  '0100' */
    int32_t  pointCount;        /* +0x08 */
    int32_t  f0C;               /* +0x0C */
    M1LightEntry light[4];      /* +0x10 */
    M1PointLight point[64];     /* +0xD0 */
} M1LightSet;

#endif
