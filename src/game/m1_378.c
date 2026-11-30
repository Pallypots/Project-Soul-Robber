/* Area m1, file 378: bounding-volume tree finish. Names inferred. */
#include "m1_bvh.h"

extern float m1_bvhMax3EC854[3];       /* running maximum while a subtree is measured */
extern float m1_bvhMin3ECA40[3];       /* running minimum */
void  sub_000811D0(void *items, float *min, float *max);   /* regargs: items=EDX min=ESI max=EDI */
void  sub_00081850(M1BvhNode *n);      /* grow the running bounds by a subtree */
void  sub_000F5D40(void *dst, const void *src);            /* copy vec3 */
void  sub_001ADAF0(float *d, const float *a, const float *b);   /* d = a + b */
void  sub_001ADBA0(float *d, const float *a, float k);      /* d = a * k */
void  sub_001AD9F0(float *d, const float *a, const float *b);   /* d = a - b */
float m1_VecLen082D70(const float *v);

/* 0x81930: finish the bounds of every node in a sibling list: leaves add their geometry,
   inner nodes take the bounds of their subtree (measured, then finished recursively); then
   each node gets its centre and a bounding radius (half-diagonal plus 0.01). */
void m1_BvhFinish081930(M1BvhNode *n) {
    float sum[4], half[4];
    do {
        if (n->items)
            sub_000811D0(n->items, n->min, n->max);
        if (n->child) {
            m1_bvhMax3EC854[2] = -8388000.0f;
            m1_bvhMax3EC854[1] = -8388000.0f;
            m1_bvhMax3EC854[0] = -8388000.0f;
            m1_bvhMin3ECA40[2] = 8388000.0f;
            m1_bvhMin3ECA40[1] = 8388000.0f;
            m1_bvhMin3ECA40[0] = 8388000.0f;
            sub_00081850(n->child);
            sub_000F5D40(n->max, m1_bvhMax3EC854);
            sub_000F5D40(n->min, m1_bvhMin3ECA40);
            m1_BvhFinish081930(n->child);
        }
        sub_001ADAF0(sum, n->max, n->min);
        sub_001ADBA0(n->center, sum, 0.5f);
        sub_001AD9F0(half, n->max, n->center);
        n->radius = m1_VecLen082D70(half) + 0.01f;
        n = n->next;
    } while (n);
}
