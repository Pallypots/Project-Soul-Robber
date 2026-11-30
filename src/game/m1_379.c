/* Area m1, file 379: bounding box of a leaf's geometry. Names inferred. */
#include <stdint.h>

extern float m1_leafMax3EC434[4];     /* running maximum (w = 1) while leaf geometry is measured */
extern float m1_leafMin3ECA54[4];     /* running minimum (w = 1) */
struct M1LeafItem;
void m1_LeafGrow0810F0(struct M1LeafItem *it);   /* regargs: it=EDX; grows the leaf bounds */
void sub_000F5D40(void *dst, const void *src);   /* copy vec3 */

/* 0x811D0: measure a leaf's geometry into min/max, making every side at least 0.01 long.
   Inputs items in EDX, min in ESI, max in EDI; written as ordinary parameters. */
void m1_LeafBounds0811D0(void *items, float *min, float *max) {
    m1_leafMax3EC434[2] = -8388000.0f;
    m1_leafMax3EC434[1] = -8388000.0f;
    m1_leafMax3EC434[0] = -8388000.0f;
    m1_leafMax3EC434[3] = 1.0f;
    m1_leafMin3ECA54[2] = 8388000.0f;
    m1_leafMin3ECA54[1] = 8388000.0f;
    m1_leafMin3ECA54[0] = 8388000.0f;
    m1_leafMin3ECA54[3] = 1.0f;
    m1_LeafGrow0810F0(items);
    sub_000F5D40(max, m1_leafMax3EC434);
    sub_000F5D40(min, m1_leafMin3ECA54);
    if (0.01f > max[0] - min[0])
        max[0] = min[0] + 0.01f;
    if (0.01f > max[1] - min[1])
        max[1] = min[1] + 0.01f;
    if (0.01f > max[2] - min[2])
        max[2] = min[2] + 0.01f;
}
