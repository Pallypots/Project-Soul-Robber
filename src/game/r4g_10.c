/* Area r4g, group 10: skinned node set-up (0x001B85B0). Names inferred. */
#include "r4g.h"

void r4b_NodeReset(void *n);   /* 0x001B25B0 */

/* 0x001B85B0: give model m its skin nodes in items: each node gets type 13, a reset, its
   bone descriptor from the skeleton image and, when the bone has mesh data, that data's
   value and pointer; then link the nodes from the root index and make the root node m's
   child (its parent is m). The member pair is cleared through a null-checked pointer as the
   original does (placement construction); a volatile pointer keeps that check. */
void r4g_SkinNodesInit(R4gSkinNode *items, R4gModel *m)
{
    R4gBoneDesc *bone = ((R4gSkelHdr *)m->infoBC->base)->bones;
    int i;
    int32_t idx;
    m->itemsC4 = items;
    for (i = 0; i < m->countC0; i++, bone++) {
        R4gSkinNode *n = &items[i];
        int32_t *volatile pair = &n->srcF4;
        int32_t off;
        if (pair) {
            n->srcF4 = 0;
            n->dataF8 = 0;
        }
        n->type8C = 13;
        r4b_NodeReset(n);
        m->itemsC4[i].descB8 = bone;
        off = m->itemsC4[i].descB8->off08;
        if (off) {
            R4gSkinData *d = (R4gSkinData *)(m->infoBC->base + off);
            n->srcF4 = d->v80;
            n->dataF8 = d->data90;
        }
    }
    idx = ((R4gSkelHdr *)m->infoBC->base)->root0C;
    r4g_SkinLinkNode(m, m->itemsC4, idx);
    m->root88 = &items[idx];
    items[idx].parent80 = (R4gSkinNode *)m;
}
