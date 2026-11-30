/* Area m1, file 380: bounding-volume subtree measure. Names inferred. */
#include "m1_bvh.h"

extern float m1_bvhMax3EC854[3];
extern float m1_bvhMin3ECA40[3];
void m1_LeafBounds0811D0(void *items, float *min, float *max);   /* regargs: items=EDX min=ESI max=EDI */

/* 0x81850: grow the running bounds by every leaf in a subtree (measuring each leaf's own
   bounds on the way). */
void m1_BvhMeasure081850(M1BvhNode *n) {
    do {
        if (n->items) {
            m1_LeafBounds0811D0(n->items, n->min, n->max);
            if (n->max[0] > m1_bvhMax3EC854[0])
                m1_bvhMax3EC854[0] = n->max[0];
            if (n->max[1] > m1_bvhMax3EC854[1])
                m1_bvhMax3EC854[1] = n->max[1];
            if (n->max[2] > m1_bvhMax3EC854[2])
                m1_bvhMax3EC854[2] = n->max[2];
            if (m1_bvhMin3ECA40[0] > n->min[0])
                m1_bvhMin3ECA40[0] = n->min[0];
            if (m1_bvhMin3ECA40[1] > n->min[1])
                m1_bvhMin3ECA40[1] = n->min[1];
            if (m1_bvhMin3ECA40[2] > n->min[2])
                m1_bvhMin3ECA40[2] = n->min[2];
        }
        if (n->child)
            m1_BvhMeasure081850(n->child);
        n = n->next;
    } while (n);
}
