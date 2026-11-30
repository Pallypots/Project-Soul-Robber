#ifndef M1_ENT_H
#define M1_ENT_H
/* Shared entity table for area m1: 32 records of 0x260 bytes at 0x004242C0 (loop bound
   0x428EC0). Each record wraps a world object (M1Actor). Declare it here once; older area
   headers (aa0.h, aab.h, ac0.h, r6*.h) still carry their own copies, to be merged in cleanup. */
#include <stdint.h>
#include "m1_enemy.h"

typedef struct M1Ent {
    uint32_t flags;          /* +0x000 bit 0 active, bit 7 solid (inferred), 0x2000 = hit this frame */
    int32_t  kind;           /* +0x004 0x73, 0xBB seen */
    uint8_t  unk008[0x11C - 0x08];
    uint8_t  entFlags;       /* +0x11C bit 2: hits everything */
    uint8_t  unk11D[3];
    M1Actor *actor;          /* +0x120 */
    uint8_t  unk124[0x260 - 0x124];
} M1Ent;

extern M1Ent m1_ents4242C0[32];

/* Collision volume filled from an object by 0x9F710: centre, radius and height. */
typedef struct M1Volume {
    float pos[4];            /* +0x00 */
    float radius;            /* +0x10 */
    float height;            /* +0x14 */
} M1Volume;

void sub_0009F710(M1Actor *o, M1Volume *out);
int  sub_000EE2B0(const M1Volume *a, const M1Volume *b, float *hit);
void sub_000F5D40(void *dst, const void *src);   /* copy vec3 */
M1Actor *sub_000EDC20(int kind, int id);          /* first object of kind (-1, -1: next) */
void sub_000EDEC0(M1Actor *o, M1Volume *out);

#endif
