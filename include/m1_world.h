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

typedef struct M1World {
    uint8_t  unk000[0x1E8];
    void    *modelRoot;     /* +0x1E8  models are attached here (0x1CFF0) */
} M1World;

M1ModelRes *sub_0001F210(int n, int k);                     /* 0x0001F210 load a model bank */
void        sub_0001DA40(M1ModelRes *r);                    /* 0x0001DA40 */
M1ModelRes *sub_0001F930(int kind, M1ModelRes *bank);       /* 0x0001F930 make a model from a bank */
void        sub_0001CFF0(void *root, M1ModelRes *m, int a); /* 0x0001CFF0 attach a model */

#endif
