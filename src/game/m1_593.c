/* Area m1, file 593: collision tree split (0x000812B0). Names inferred. */
#include <stdint.h>
#include "m1_bvh.h"

/* triangle list entry, linked through link00 while the tree is built */
typedef struct M1BvhItem593 {
    struct M1BvhItem593 *link00;   /* +0x00 */
    uint8_t  unk04[4];
    struct M1BvhObj593 *obj08;     /* +0x08 */
    int32_t  idx0C;                /* +0x0C record index */
} M1BvhItem593;
typedef struct M1BvhRec593 { uint8_t unk00[8]; int32_t off08; uint8_t unk0C[0x44]; } M1BvhRec593;
typedef struct M1BvhObj593 { uint8_t unk00[0xC]; uint8_t *base0C; } M1BvhObj593;
/* bounds of one triangle, at base + record offset */
typedef struct M1BvhTri593 { uint8_t unk00[0x10]; float lo10[4]; float hi20[4]; } M1BvhTri593;

extern int32_t       m1_bvhState3ECA64;      /* 0 split, -1 leaf, 1 make children */
extern M1BvhItem593 *m1_bvhIt3EC444;
extern int32_t       m1_bvhI3ECA30;
extern float         m1_bvhHi3EC938[4];
extern float         m1_bvhLo3ECA68[4];
extern float         m1_bvhHalf3ECA0C[4];    /* [0] half the largest side, rest 0 */
extern float         m1_bvhSide3ECA3C;
extern float         m1_bvhBase3EC424[4];
extern int32_t       m1_bvhMoved3EC420;
extern float         m1_bvhHis3EC878[8][4];
extern float         m1_bvhLos3EC968[8][4];
extern M1BvhItem593 *m1_bvhLists3EC948[8];
extern M1BvhItem593 *m1_bvhTail3ECA28;
extern M1BvhItem593 *m1_bvhPrev3EC850;
extern M1BvhObj593  *m1_bvhObj3EC84C;
extern int32_t       m1_bvhUsed3ECA04;
extern M1BvhNode    *m1_bvhLast3EC9F8;
extern M1BvhNode    *m1_bvhNew3ECA24;
extern int32_t       m1_bvhDirty3EC9FC;      /* child nodes made */
void sub_000F5D40(void *dst, const void *src);                      /* copy vec4 */
void sub_001AD9F0(float *d, const float *a, const float *b);       /* d = a - b */

/* 0x000812B0: split node n of a collision tree. With 8 or more triangles,
   cut its box into 8 cubes of half the largest side (plus a 0.01 margin) and
   move every triangle that overlaps a cube into that cube's list; if fewer
   than 2 cubes get triangles, put the list back and retry with the smaller
   cube while it is over 1 unit. Otherwise make one child node per used cube
   from the free nodes at out. Recurses into the children and the next
   sibling; returns the next free node. */
M1BvhNode *m1_BvhSplit0812B0(M1BvhNode *out, M1BvhNode *n)
{
    M1BvhNode *c;
    M1BvhTri593 *t;
    uint8_t *base;
    float *p;

    m1_bvhState3ECA64 = 0;
    m1_bvhIt3EC444 = (M1BvhItem593 *)n->items;
    for (m1_bvhI3ECA30 = 0; m1_bvhIt3EC444; m1_bvhIt3EC444 = m1_bvhIt3EC444->link00)
        m1_bvhI3ECA30++;
    if (m1_bvhI3ECA30 < 8)
        m1_bvhState3ECA64 = -1;
    sub_000F5D40(m1_bvhHi3EC938, n->max);
    sub_000F5D40(m1_bvhLo3ECA68, n->min);
    while (m1_bvhState3ECA64 == 0) {
        sub_001AD9F0(m1_bvhHalf3ECA0C, m1_bvhHi3EC938, m1_bvhLo3ECA68);
        m1_bvhSide3ECA3C = m1_bvhHalf3ECA0C[0];
        if (m1_bvhHalf3ECA0C[1] > m1_bvhSide3ECA3C)
            m1_bvhSide3ECA3C = m1_bvhHalf3ECA0C[1];
        if (m1_bvhHalf3ECA0C[2] > m1_bvhSide3ECA3C)
            m1_bvhSide3ECA3C = m1_bvhHalf3ECA0C[2];
        m1_bvhHalf3ECA0C[0] = m1_bvhSide3ECA3C * 0.5f + 0.01f;
        m1_bvhHalf3ECA0C[3] = 0.0f;
        m1_bvhHalf3ECA0C[2] = 0.0f;
        m1_bvhHalf3ECA0C[1] = 0.0f;
        sub_000F5D40(m1_bvhBase3EC424, m1_bvhLo3ECA68);
        m1_bvhBase3EC424[0] -= 0.01f;
        m1_bvhBase3EC424[1] -= 0.01f;
        m1_bvhBase3EC424[2] -= 0.01f;
        m1_bvhBase3EC424[3] = 1.0f;
        m1_bvhMoved3EC420 = 0;
        for (m1_bvhI3ECA30 = 0; m1_bvhI3ECA30 < 8; m1_bvhI3ECA30++) {
            m1_bvhLo3ECA68[0] = m1_bvhHalf3ECA0C[m1_bvhI3ECA30 & 1] + m1_bvhBase3EC424[0];
            m1_bvhLo3ECA68[1] = m1_bvhHalf3ECA0C[(m1_bvhI3ECA30 >> 1) & 1] + m1_bvhBase3EC424[1];
            m1_bvhLo3ECA68[2] = m1_bvhHalf3ECA0C[(m1_bvhI3ECA30 >> 2) & 1] + m1_bvhBase3EC424[2];
            m1_bvhLo3ECA68[3] = 1.0f;
            m1_bvhHi3EC938[0] = m1_bvhLo3ECA68[0] + m1_bvhHalf3ECA0C[0] + 0.01f;
            m1_bvhHi3EC938[1] = m1_bvhLo3ECA68[1] + m1_bvhHalf3ECA0C[0] + 0.01f;
            m1_bvhHi3EC938[2] = m1_bvhLo3ECA68[2] + m1_bvhHalf3ECA0C[0] + 0.01f;
            m1_bvhHi3EC938[3] = 1.0f;
            sub_000F5D40(m1_bvhHis3EC878[m1_bvhI3ECA30], m1_bvhHi3EC938);
            sub_000F5D40(m1_bvhLos3EC968[m1_bvhI3ECA30], m1_bvhLo3ECA68);
            m1_bvhLists3EC948[m1_bvhI3ECA30] = 0;
            m1_bvhTail3ECA28 = 0;
            m1_bvhPrev3EC850 = 0;
            for (m1_bvhIt3EC444 = (M1BvhItem593 *)n->items; m1_bvhIt3EC444;
                 m1_bvhIt3EC444 = m1_bvhIt3EC444->link00) {
                m1_bvhObj3EC84C = m1_bvhIt3EC444->obj08;
                base = m1_bvhObj3EC84C->base0C;
                if (((M1BvhRec593 *)(base + 0x20))[m1_bvhIt3EC444->idx0C].off08) {
                    t = (M1BvhTri593 *)(base + ((M1BvhRec593 *)(base + 0x20))[m1_bvhIt3EC444->idx0C].off08);
                    if ((t->lo10[0] - m1_bvhHi3EC938[0]) * (t->hi20[0] - m1_bvhLo3ECA68[0]) <= 0.0f
                     && (t->lo10[1] - m1_bvhHi3EC938[1]) * (t->hi20[1] - m1_bvhLo3ECA68[1]) <= 0.0f
                     && (t->lo10[2] - m1_bvhHi3EC938[2]) * (t->hi20[2] - m1_bvhLo3ECA68[2]) <= 0.0f) {
                        if (!m1_bvhTail3ECA28)
                            m1_bvhLists3EC948[m1_bvhI3ECA30] = m1_bvhIt3EC444;
                        else
                            m1_bvhTail3ECA28->link00 = m1_bvhIt3EC444;
                        m1_bvhTail3ECA28 = m1_bvhIt3EC444;
                        if (!m1_bvhPrev3EC850)
                            n->items = m1_bvhIt3EC444->link00;
                        else
                            m1_bvhPrev3EC850->link00 = m1_bvhIt3EC444->link00;
                        m1_bvhMoved3EC420++;
                        continue;
                    }
                }
                m1_bvhPrev3EC850 = m1_bvhIt3EC444;
            }
            if (m1_bvhTail3ECA28)
                m1_bvhTail3ECA28->link00 = 0;
        }
        m1_bvhUsed3ECA04 = 0;
        m1_bvhTail3ECA28 = 0;
        for (m1_bvhI3ECA30 = 0; m1_bvhI3ECA30 < 8; m1_bvhI3ECA30++) {
            if (m1_bvhLists3EC948[m1_bvhI3ECA30]) {
                m1_bvhUsed3ECA04++;
                m1_bvhTail3ECA28 = m1_bvhLists3EC948[m1_bvhI3ECA30];
                sub_000F5D40(m1_bvhHi3EC938, m1_bvhHis3EC878[m1_bvhI3ECA30]);
                sub_000F5D40(m1_bvhLo3ECA68, m1_bvhLos3EC968[m1_bvhI3ECA30]);
            }
        }
        m1_bvhState3ECA64 = 1;
        if (m1_bvhUsed3ECA04 < 2) {
            m1_bvhState3ECA64 = -1;
            if (m1_bvhTail3ECA28) {
                n->items = m1_bvhTail3ECA28;
                if (m1_bvhHalf3ECA0C[0] > 1.0f)
                    m1_bvhState3ECA64 = 0;
            }
        }
    }
    if (m1_bvhState3ECA64 > 0) {
        m1_bvhLast3EC9F8 = 0;
        for (m1_bvhI3ECA30 = 0; m1_bvhI3ECA30 < 8; m1_bvhI3ECA30++) {
            if (m1_bvhLists3EC948[m1_bvhI3ECA30]) {
                c = out++;
                c->items = 0;
                *(int32_t *)c->unk0C = 0;
                c->child = 0;
                c->next = 0;
                c->center[0] = 0.0f; c->center[1] = 0.0f; c->center[2] = 0.0f; c->radius = 1.0f;
                p = c->max; p[0] = 0.0f; p[1] = 0.0f; p[2] = 0.0f; p[3] = 1.0f;
                c->min[0] = 0.0f; c->min[1] = 0.0f; c->min[2] = 0.0f; c->min[3] = 1.0f;
                m1_bvhNew3ECA24 = c;
                c->items = m1_bvhLists3EC948[m1_bvhI3ECA30];
                sub_000F5D40(p, m1_bvhHis3EC878[m1_bvhI3ECA30]);
                sub_000F5D40(m1_bvhNew3ECA24->min, m1_bvhLos3EC968[m1_bvhI3ECA30]);
                m1_bvhNew3ECA24->child = 0;
                if (m1_bvhLast3EC9F8)
                    m1_bvhLast3EC9F8->next = m1_bvhNew3ECA24;
                else
                    n->child = m1_bvhNew3ECA24;
                m1_bvhLast3EC9F8 = m1_bvhNew3ECA24;
                m1_bvhDirty3EC9FC++;
            }
        }
        n->items = 0;
        if (n->child)
            out = m1_BvhSplit0812B0(out, n->child);
    }
    if (n->next)
        out = m1_BvhSplit0812B0(out, n->next);
    return out;
}
