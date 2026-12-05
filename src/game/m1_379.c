/* Area m1, file 379: bounding box of a leaf's geometry. Names inferred. */
#include <stdint.h>

extern float m1_leafMax3EC434[4];     /* running maximum (w = 1) while leaf geometry is measured */
extern float m1_leafMin3ECA54[4];     /* running minimum (w = 1) */
/* leaf geometry: list items point at a part record in their owner's table; a non-zero offset
   in the record locates its bounding box (relative to the table) */
typedef struct M1LeafBox { uint8_t unk00[0x10]; float min10[4]; float max20[4]; } M1LeafBox;
typedef struct M1LeafPart { uint8_t unk00[0x28]; int32_t box28; uint8_t unk2C[0x50 - 0x2C]; } M1LeafPart;
typedef struct M1LeafOwner { uint8_t unk00[0xC]; M1LeafPart *parts0C; } M1LeafOwner;
typedef struct M1LeafItem { struct M1LeafItem *next0; uint8_t unk04[4]; M1LeafOwner *owner8; int32_t partC; } M1LeafItem;
void m1_LeafGrow0810F0(M1LeafItem *it);   /* regargs: it=EDX; grows the leaf bounds */
void sub_000F5D40(void *dst, const void *src);   /* copy vec3 */

/* 0x810F0: grow the running leaf bounds by the box of every list item that has one.
   Input it in EDX; written as an ordinary parameter. */
__declspec(noinline) void m1_LeafGrow0810F0(M1LeafItem *it) {
    float maxx = m1_leafMax3EC434[0], maxy = m1_leafMax3EC434[1], maxz = m1_leafMax3EC434[2];
    float minx = m1_leafMin3ECA54[0], miny = m1_leafMin3ECA54[1], minz = m1_leafMin3ECA54[2];
    M1LeafPart *parts;
    M1LeafBox *b;
    int32_t off;
    for (;;) {
        parts = it->owner8->parts0C;
        off = parts[it->partC].box28;
        if (off) {
            b = (M1LeafBox *)((uint8_t *)parts + off);
            if (b->max20[0] > maxx) m1_leafMax3EC434[0] = maxx = b->max20[0];
            if (b->max20[1] > maxy) m1_leafMax3EC434[1] = maxy = b->max20[1];
            if (b->max20[2] > maxz) m1_leafMax3EC434[2] = maxz = b->max20[2];
            if (minx > b->min10[0]) m1_leafMin3ECA54[0] = minx = b->min10[0];
            if (miny > b->min10[1]) m1_leafMin3ECA54[1] = miny = b->min10[1];
            if (minz > b->min10[2]) m1_leafMin3ECA54[2] = minz = b->min10[2];
        }
        if (!it->next0)
            return;
        it = it->next0;
    }
}

/* 0x811D0: measure a leaf's geometry into min/max, making every side at least 0.01 long.
   Inputs items in EDX, min in ESI, max in EDI; written as ordinary parameters. */
void m1_LeafBounds0811D0(M1LeafItem *items, float *min, float *max) {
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
