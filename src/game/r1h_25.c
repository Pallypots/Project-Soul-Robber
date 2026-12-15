/* Area r1h, group 25: debug node menu handler 0x0002F450. Names inferred. */
#include "r1h.h"

/* The node the menu edits (view): the 12 fixed node rows come first, then
   this node kind's own rows 12..21. */
typedef struct R1hNode25 {
    uint8_t  u00[0xB0];
    int32_t  vB0;               /* +0xB0 row 13 */
    uint8_t  uB4[0xC];
    int32_t  vC0;               /* +0xC0 row 19 */
    union {
        float f[16];            /* +0xC4 indexed by row (message 0 only) */
        struct {
            R1hNode *linkC4;    /* +0xC4 row 20 link */
            R1hNode *linkC8;    /* +0xC8 row 21 link */
            float    fCC[4];    /* +0xCC rows 14..17 */
        } s;
    } c4;
} R1hNode25;

float sub_0003EB60(R1hMenuItem *it);            /* float item value */
void  sub_0003EC90(R1hMenuItem *it, int v, int lo, int hi, int step, int big);
void  sub_0003ECD0(R1hMenuItem *it, float v, float lo, float hi, float step, float big);
extern const char r1h_fmt2609DC[];              /* 0x002609DC "%-16s " */

/* 0x0002F450: message handler of a debug node menu: rows 0..11 are the
   fixed node rows (0x0002EF30), rows 12..21 this node's own items.
   Message 0 loads the items from the node and message 1 stores the edited
   value back (both index the item list by the row itself, not row - 12, as
   the original does); rows 20 and 21 jump to the linked node on button
   0x20; message 2 draws the visible rows; other messages go to the default
   handler. */
void *r1h_NodeMenu2Proc(void *ctx, R1hMenu *m, int msg)
{
    R1hMenuItem *items = m->items ? m->items->items : 0;
    R1hNode25 *cur = (R1hNode25 *)m->data->cur;
    R1hNode *link;
    const char *name;
    int x, y, i, k;

    switch (msg) {
    case 0:
        ctx = sub_0002EF30(ctx, m, 0, 0, 0);
        for (i = 12; i < m->count; i++) {
            switch (i) {
            case 13: sub_0003EC90(&items[i], cur->vB0, 0, -1, 1, 10); break;
            case 14: case 15: case 16: case 17:
                sub_0003ECD0(&items[i], cur->c4.f[i], 0.0f, 256.0f, 1.0f, 10.0f); break;
            case 19: sub_0003EC30(&items[i], cur->vC0, 0x80000000, 0x7FFFFFFF, 1, 10); break;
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
        case 13: cur->vB0 = sub_0003EB10(&items[m->sel]); return ctx;
        case 14: cur->c4.s.fCC[0] = sub_0003EB60(&items[m->sel]); return ctx;
        case 15: cur->c4.s.fCC[1] = sub_0003EB60(&items[m->sel]); return ctx;
        case 16: cur->c4.s.fCC[2] = sub_0003EB60(&items[m->sel]); return ctx;
        case 17: cur->c4.s.fCC[3] = sub_0003EB60(&items[m->sel]); return ctx;
        case 19: cur->vC0 = sub_0003EB10(&items[m->sel]); return ctx;
        case 20:
            if (sub_0004ECE0(m->pad) & 0x20)
                sub_0002EB80(m, cur->c4.s.linkC4);
            return ctx;
        case 21:
            if (sub_0004ECE0(m->pad) & 0x20)
                sub_0002EB80(m, cur->c4.s.linkC8);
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
                    case 9:
                        link = cur->c4.s.linkC8;
                        name = items[9].name;
                        goto line;
                    case 8:
                        link = cur->c4.s.linkC4;
                        name = items[8].name;
                    line:
                        ctx = sub_0003E610(ctx, x, y, &x, &y, i == m->sel, link != 0, r1h_fmt2609DC, name);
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
