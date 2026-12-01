/* Area m1: point lights in a scene light list (0x0003D360). Names inferred. */
#ifndef M1_LIGHTS_H
#define M1_LIGHTS_H
#include <stdint.h>

typedef struct M1PtLight {
    float    pos00[3];                /* +0x00 */
    uint32_t mask0C;                  /* +0x0C groups it lights */
    float    col10[3];                /* +0x10 */
    float    range1C;                 /* +0x1C */
} M1PtLight;

typedef struct M1LightNode {
    struct M1LightNode *next00;       /* +0x00 */
    uint8_t  unk04[8];
    M1PtLight *light0C;               /* +0x0C */
} M1LightNode;

typedef struct M1LightList {
    uint8_t  unk00[4];
    M1LightNode *first04;             /* +0x04 */
} M1LightList;

#endif
