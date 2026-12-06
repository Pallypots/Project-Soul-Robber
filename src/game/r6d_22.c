/* Area r6d, file 22: link a free motion slot (0x0008AB40). Names inferred. */
#include "r6d.h"

/* Per-file views of the type-7 node's track table. */
typedef struct R6dTrkUse { int32_t used00; float rate04; uint8_t unk08[8]; void *xf10; } R6dTrkUse;   /* 0x14 */
typedef struct R6dTrkXf { uint8_t unk00[0x34]; uint32_t flags34; uint8_t unk38[0x60 - 0x38]; } R6dTrkXf; /* 0x60 */
typedef struct R6dTrk {
    uint8_t    unk00[0x14];
    int32_t    pool14;      /* +0x14 */
    float      t18;         /* +0x18 */
    uint8_t    unk1C[0x64 - 0x1C];
    R6dTrkUse *use64;       /* +0x64 */
    R6dTrkXf  *xf68;        /* +0x68 */
} R6dTrk;
typedef struct R6dTrkNode { uint8_t unk00[0x28]; uint8_t table28[4]; } R6dTrkNode;
char *sub_000363F0(void *table, int key);
int   r1g_PoolAlloc(int32_t *pool);            /* 0x00035700 */
void  r1e_XformInit(void *xf);               /* 0x00033C80 */

/* 0x0008AB40: find the type-7 node of p, take the first of its tracks that
   gives back slot 0 from its pool, reset that track and mark the slot in use
   (rate 0.1, transform flags 0x120000), then link o's link record to the node
   with the track index and slot (both -1 when there is no node). Returns -1
   without o, else 0. */
int r6d_LinkTrack(R6dLinkObj *o, R6dLinkSrc *p)
{
    R6dLink *l;
    R6dTrkNode *n;
    R6dTrk *t;
    int i, k;
    volatile int off;   /* keeps the original's k*5 << 2 byte offset */
    if (!o)
        return -1;
    l = o->link;
    if (!p)
        return 0;
    n = (R6dTrkNode *)sub_0008C3C0(p->id, 7);
    if (n) {
        for (i = 0;; i++) {
            t = (R6dTrk *)sub_000363F0(n->table28, i);
            k = r1g_PoolAlloc(&t->pool14);
            if (k >= 0 && k < 1)
                break;
        }
        r1e_XformInit(t->xf68);
        t->t18 = 0.0f;
        t->pool14 = 0;
        off = k * 5;
        off = off << 2;
        ((R6dTrkUse *)((uint8_t *)t->use64 + off))->used00 = 1;
        ((R6dTrkUse *)((uint8_t *)t->use64 + off))->rate04 = 0.1f;
        ((R6dTrkUse *)((uint8_t *)t->use64 + off))->xf10 = t->xf68;
        t->xf68[k].flags34 = 0x120000;
    } else {
        i = -1;
        k = -1;
    }
    sub_0008B3B0(l, (R6dLinkNode *)n);
    l->b = k;
    l->a = i;
    l->head = p->value;
    return 0;
}
