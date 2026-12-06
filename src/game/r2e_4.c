/* Area r2e, file 4: stage teardown (0x000E4F70). Names inferred. */
#include "r2e.h"

typedef struct R2eKObj { uint8_t unk00[4]; int32_t kind04; } R2eKObj;
typedef struct R2eCNode { struct R2eCNode *next00; uint8_t unk04[8]; void *item0C; } R2eCNode;
typedef struct R2eBufPair { void *a00; void *b04; uint8_t unk08[4]; } R2eBufPair;   /* 0x0C */
typedef struct R2eBuf28 { void *p00; uint8_t unk04[0x28 - 4]; } R2eBuf28;          /* 0x28 */
extern R2eBufPair r2e_bufs3F0C8C[8];    /* 0x003F0C8C */
extern R2eBuf28   r2e_bufs3F0FC4[5];    /* 0x003F0FC4 */
void      r2d_StageStreamStop(void *o);   /* 0x000E3BA0 */
void      sub_0019AAA0(void);
void      sub_000D1930(void *p);
R2eKObj  *sub_000EDB10(int a);
R2eKObj  *sub_000EDB90(void);
int       r2d_ObjDestroy(R2eKObj *o);     /* 0x000ED780 */
void      sub_000A5520(void);
R2eCNode *sub_000EC620(void);
int       sub_000EC670(void *item);
void      sub_0001EB80(void *p);
void      sub_00034B70(void);

/* 0x000E4F70: leave the stage: stop its stream and the sound, update the
   player stats, destroy every object of kinds 2..5 (restarting the walk after
   each one), drop the component list entries that let go, release the eight
   buffer pairs and the five 0x28-byte buffers, then 0x00034B70. */
void r2e_StageLeave(void)
{
    R2eKObj *o;
    R2eCNode *n;
    R2eBufPair *bp;
    R2eBuf28 *b;
    int k;
    uint8_t *q;     /* walks the pairs from their second field (signed compare) */

    r2d_StageStreamStop(&r2e_stage3F0758);
    sub_0019AAA0();
    sub_000D1930(r2e_player41FEC0);
    for (o = sub_000EDB10(0); o; ) {
        k = o->kind04;
        if ((k == 3 || k == 2 || k == 4 || k == 5) && r2d_ObjDestroy(o))
            o = sub_000EDB10(0);
        else
            o = sub_000EDB90();
    }
    sub_000A5520();
    for (n = sub_000EC620(); n; ) {
        if (sub_000EC670(n->item0C))
            n = sub_000EC620();
        else
            n = n->next00;
    }
    for (q = (uint8_t *)&r2e_bufs3F0C8C[0].b04; (int)q < (int)&r2e_bufs3F0C8C[8].b04; q += sizeof(R2eBufPair)) {
        bp = (R2eBufPair *)(q - 4);
        if (bp->a00)
            sub_0001EB80(bp->a00);
        if (bp->b04)
            sub_0001EB80(bp->b04);
        bp->a00 = 0;
        bp->b04 = 0;
    }
    for (b = r2e_bufs3F0FC4; (int)b < (int)(r2e_bufs3F0FC4 + 5); b++) {
        if (b->p00)
            sub_0001EB80(b->p00);
        b->p00 = 0;
    }
    sub_00034B70();
}
