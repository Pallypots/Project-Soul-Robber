#ifndef M1_BVH_H
#define M1_BVH_H
/* Bounding-volume tree nodes (area m1). Names inferred. */
#include <stdint.h>

typedef struct M1BvhNode {
    struct M1BvhNode *child;   /* +0x00 */
    struct M1BvhNode *next;    /* +0x04 */
    void    *items;            /* +0x08  leaf geometry, 0 = none */
    uint8_t  unk0C[4];
    float    center[3];        /* +0x10 */
    float    radius;           /* +0x1C */
    float    min[4];           /* +0x20 */
    float    max[4];           /* +0x30 */
} M1BvhNode;

#endif
