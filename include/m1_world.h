/* Shared world types for area m1: the world/scene object at 0x0042C8E4 and loaded model
   resources. Names inferred. Older files (m1_121.c, m1_172.c, m1_177.c) still carry
   per-file copies of these layouts. */
#ifndef M1_WORLD_H
#define M1_WORLD_H
#include <stdint.h>

/* A loaded model or model bank (returned by 0x1F210 and 0x1F930). */
typedef struct M1ModelRes {
    uint8_t  unk00[8];
    int32_t  id;            /* +0x08 */
} M1ModelRes;

typedef struct M1PoseTR { float t[4]; float r[4]; } M1PoseTR;   /* translation, rotation (degrees) */

typedef struct M1World {
    uint8_t  unk000[0x0C];
    float    f00C;          /* +0x00C */
    uint8_t  unk010[0x10];
    float    f020[4];       /* +0x020 */
    uint8_t  unk030[0x10];
    float   *color40;       /* +0x040 four colour words */
    uint8_t  unk044[0xE4 - 0x44];
    M1PoseTR tr[3];         /* +0x0E4 pose rows */
    float    v144[4];       /* +0x144 */
    uint8_t  unk154[0x194 - 0x154];
    float    ang194[3];     /* +0x194 radians */
    uint8_t  unk1A0[4];
    float    f1A4[3];       /* +0x1A4 */
    uint8_t  unk1B0[8];
    uint32_t flags1B8;      /* +0x1B8 */
    float    f1BC[5];       /* +0x1BC */
    int32_t  i1D0[3];       /* +0x1D0 */
    uint8_t  unk1DC[4];
    int32_t  i1E0;          /* +0x1E0 */
    float    f1E4;          /* +0x1E4 */
    void    *modelRoot;     /* +0x1E8  models are attached here (0x1CFF0) */
} M1World;

M1ModelRes *sub_0001F210(int n, int k);                     /* 0x0001F210 load a model bank */
void        sub_0001DA40(M1ModelRes *r);                    /* 0x0001DA40 */
M1ModelRes *sub_0001F930(int kind, M1ModelRes *bank);       /* 0x0001F930 make a model from a bank */
void        sub_0001CFF0(void *root, M1ModelRes *m, int a); /* 0x0001CFF0 attach a model */

#endif
