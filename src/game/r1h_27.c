/* Area r1h, group 27: debug node menu handler 0x00030010. Names inferred. */
#include "r1h.h"

/* The node the menu edits (view): the 12 fixed node rows come first, then
   this node kind's own rows 12..16. */
typedef struct R1hNode27 {
    uint8_t  u00[0xB0];
    int32_t  vB0;               /* +0xB0 row 13 */
    int32_t  vB4;               /* +0xB4 row 14 */
    R1hNode *linkB8;            /* +0xB8 row 15 link */
    uint8_t  uBC[0x17C - 0xBC];
    R1hNode *link17C;           /* +0x17C row 16 link */
} R1hNode27;

void sub_0003EC90(R1hMenuItem *it, int v, int lo, int hi, int step, int big);

/* 0x00030010: message handler of a debug node menu: rows 0..11 are the
   fixed node rows (0x0002EF30), rows 13/14 two numbers, rows 15/16 links.
   Message 0 loads the items from the node; message 1 lets the selected item
   edit itself and stores the value back (the links jump to the linked node
   on button 0x20); message 2 draws the visible rows; other messages go to
   the default handler. */
void *r1h_NodeMenu7Proc(void *ctx, R1hMenu *m, int msg)
{
    R1hMenuItem *items = m->items ? m->items->items : 0;
    R1hNode27 *cur = (R1hNode27 *)m->data->cur;
    R1hNode *link;
    const char *name;
    int x, y, i, k;

    switch (msg) {
    case 0:
        ctx = sub_0002EF30(ctx, m, 0, 0, 0);
        for (i = 12; i < m->count; i++) {
            switch (i - 12) {
            case 1: sub_0003EC90(&items[1], cur->vB0, 0, -1, 0, 0); break;
            case 2: sub_0003EC30(&items[2], cur->vB4, 0x80000000, 0x7FFFFFFF, 1, 10); break;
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
        case 15:
            if (sub_0004ECE0(m->pad) & 0x20)
                sub_0002EB80(m, cur->linkB8);
            return ctx;
        case 16:
            if (sub_0004ECE0(m->pad) & 0x20)
                sub_0002EB80(m, cur->link17C);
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
                    case 4:
                        link = cur->link17C;
                        name = items[4].name;
                        goto line;
                    case 3:
                        link = cur->linkB8;
                        name = items[3].name;
                    line:
                        ctx = sub_0003E610(ctx, x, y, &x, &y, i == m->sel, link != 0, r1h_fmt26094C, name);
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
