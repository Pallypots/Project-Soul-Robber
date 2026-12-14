/* Area r4, file 34: split a mesh into VU-sized DMA batches (0x001B2C80). Names inferred. */
#include "r4.h"

typedef struct R4Mesh34 {
    uint32_t count00;       /* +0x00 vertex count */
    uint32_t prim04;        /* +0x04 primitive; bits 0-2 = type */
    uint8_t  unk08[8];
    /* +0x10 vertex data */
} R4Mesh34;
typedef struct R4Stats34 { uint8_t unk00[0x0C]; int32_t prims0C; } R4Stats34;

extern R4Stats34 *r4_stats412F64;
void r4_VtxChain1B2B20(uint32_t **pp, uint32_t *addr, uint32_t n, uint8_t flags,
                       uint32_t prim, int stride);
__declspec(noreturn) void sub_001C9664(int code);   /* fatal stop */

/* 0x1B2C80: emit mesh *pm as DMA batches of at most `room` VU quadwords
   (ECX input; flags in BL, written as parameters): the batch size is a
   multiple of 6 vertices; strips (types 2 and 4) restart each batch 1 or 2
   vertices back. Counts the primitives and advances *pp past the chain and
   *pm past the mesh data. */
void r4_MeshDma1B2C80(uint32_t **pp, R4Mesh34 **pm, uint32_t room, uint8_t flags)
{
    R4Mesh34 *m = *pm;
    uint32_t batch = (room - 2) >> 2;
    uint32_t left = m->count00;
    uint32_t *p;
    uint32_t a;
    int k;
    uint32_t volatile six = 6;   /* divided with div like the original */

    batch -= batch % six;
    r4_stats412F64->prims0C += left - 2;
    p = *pp;
    a = (uint32_t)m + 0x10;
    while (left > batch) {
        r4_VtxChain1B2B20(&p, &a, batch, flags, m->prim04, m->count00);
        switch (m->prim04 & 7) {
        case 0:
        case 1:
        case 3:
            left -= batch;
            break;
        case 2:
            a -= 0x10;
            left += 1 - batch;
            break;
        case 4:
            a -= 0x20;
            left += 2 - batch;
            break;
        default:
            sub_001C9664(0);
        }
    }
    if (left)
        r4_VtxChain1B2B20(&p, &a, left, flags, m->prim04, m->count00);
    k = 0;
    if (flags & 1)
        k = 1;
    if (flags & 2)
        k++;
    if (flags & 4)
        k++;
    *pp = p;
    *(uint32_t *)pm = m->count00 * k * 16 + a;
}
