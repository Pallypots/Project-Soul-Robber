/* Area r1h, group 21: debug node menu handler 0x0002F8F0. Names inferred. */
#include "r1h.h"

/* The node the menu edits (view): the 12 fixed node rows come first, then
   this node kind's own rows 12..21. */
typedef struct R1hNode21 {
    uint8_t  u00[0xB0];
    int32_t  vB0;               /* +0xB0 row 13 */
    int32_t  vB4;               /* +0xB4 row 14 */
    uint8_t  uB8[8];
    R1hNode *linkC0;            /* +0xC0 row 15 link */
    uint8_t  uC4[4];
    union {
        float f[9];             /* +0xC8 indexed by row - 12 (rows 17..20) */
        struct {
            uint8_t  u[0x0C];
            R1hNode *linkD4;    /* +0xD4 row 16 link */
            int32_t  vD8;       /* +0xD8 row 21 */
            float    fDC[4];    /* +0xDC rows 17..20 */
        } s;
    } c8;
} R1hNode21;

float sub_0003EB60(R1hMenuItem *it);            /* float item value */
void  sub_0003EC90(R1hMenuItem *it, int v, int lo, int hi, int step, int big);
void  sub_0003ECD0(R1hMenuItem *it, float v, float lo, float hi, float step, float big);

/* 0x0002F8F0: message handler of a debug node menu: rows 0..11 are the
   fixed node rows (0x0002EF30), rows 12..21 this node's own items.
   Message 0 counts rows and loads the items from the node; message 1
   lets the selected item edit itself and stores the value back (rows 15
   and 16 jump to the linked node on button 0x20); message 2 draws the
   visible rows; other messages go to the default handler. */
void *r1h_NodeMenu3Proc(void *ctx, R1hMenu *m, int msg)
{
    R1hMenuItem *items = m->items ? m->items->items : 0;
    R1hNode21 *cur = (R1hNode21 *)m->data->cur;
    int x, y, i, k;

    switch (msg) {
    case 0:
        ctx = sub_0002EF30(ctx, m, 0, 0, 0);
        for (i = 12; i < m->count; i++) {
            switch (i) {
            case 13: sub_0003EC90(&items[i - 12], cur->vB0, 0, -1, 0, 0); break;
            case 14: sub_0003EC30(&items[i - 12], cur->vB4, 0x80000000, 0x7FFFFFFF, 1, 10); break;
            case 17: case 18: case 19: case 20:
                sub_0003ECD0(&items[i - 12], cur->c8.f[i - 12], 0.0f, 256.0f, 1.0f, 10.0f); break;
            case 21: sub_0003EC30(&items[i - 12], cur->c8.s.vD8, 0x80000000, 0x7FFFFFFF, 1, 10); break;
            }
        }
        return ctx;
    case 1:
        if (sub_0003ED50(m, 1))
            return ctx;
        if (m->sel >= 12)
            sub_0003EF00(&items[m->sel - 12], m->pad);
        ctx = sub_0002EF30(ctx, m, 0, 0, 1);
        if (m->sel < 12)
            return ctx;
        switch (m->sel) {
        case 13: cur->vB0 = sub_0003EB10(&items[m->sel - 12]); return ctx;
        case 14: cur->vB4 = sub_0003EB10(&items[m->sel - 12]); return ctx;
        case 17: cur->c8.s.fDC[0] = sub_0003EB60(&items[m->sel - 12]); return ctx;
        case 18: cur->c8.s.fDC[1] = sub_0003EB60(&items[m->sel - 12]); return ctx;
        case 19: cur->c8.s.fDC[2] = sub_0003EB60(&items[m->sel - 12]); return ctx;
        case 20: cur->c8.s.fDC[3] = sub_0003EB60(&items[m->sel - 12]); return ctx;
        case 21: cur->c8.s.vD8 = sub_0003EB10(&items[m->sel - 12]); return ctx;
        case 15:
            if (sub_0004ECE0(m->pad) & 0x20)
                sub_0002EB80(m, cur->linkC0);
            return ctx;
        case 16:
            if (sub_0004ECE0(m->pad) & 0x20)
                sub_0002EB80(m, cur->c8.s.linkD4);
            return ctx;
        }
        return ctx;
    case 2:
        x = m->x;
        y = m->y;
        ctx = sub_0003E460(ctx, x, y, &x, &y, m);
        ctx = sub_0003E550(ctx, x, y, &x, &y, m);
        ctx = sub_0002EF30(ctx, m, &x, &y, 2);
        if (items) {
            for (i = m->first; i < m->count; i++) {
                if (i >= m->first + m->visible)
                    break;
                k = i - 12;
                if (k >= 0) {
                    switch (k) {
                    case 3:
                        ctx = sub_0003E610(ctx, x, y, &x, &y, i == m->sel, cur->linkC0 != 0,
                                           r1h_fmt26094C, items[3].name);
                        break;
                    case 4:
                        ctx = sub_0003E610(ctx, x, y, &x, &y, i == m->sel, cur->c8.s.linkD4 != 0,
                                           r1h_fmt26094C, items[4].name);
                        break;
                    default:
                        ctx = sub_0002EBC0(ctx, x, y, &x, &y, i == m->sel, &items[k]);
                        break;
                    }
                }
            }
        }
        return sub_0003E5B0(ctx, x, y, &x, &y, m);
    default:
        return sub_0003F780(ctx, m, msg);
    }
}
