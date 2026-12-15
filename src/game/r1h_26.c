/* Area r1h, group 26: debug node menu handler 0x0002FDD0. Names inferred. */
#include "r1h.h"

/* The node the menu edits (view): the 12 fixed node rows come first, then
   this node kind's own rows; rows 13..16 are four 0..255 colour values. */
typedef struct R1hNode26 {
    uint8_t  u00[0xCC];
    float    fCC[5];            /* +0xCC indexed by row - 12 (1..4 used) */
} R1hNode26;

float sub_0003EB60(R1hMenuItem *it);            /* float item value */
void  sub_0003ECD0(R1hMenuItem *it, float v, float lo, float hi, float step, float big);

/* 0x0002FDD0: message handler of a debug node menu (colour node): rows
   0..11 are the fixed node rows (0x0002EF30), rows 13..16 the colour.
   Message 0 loads the items, message 1 lets the selected item edit itself
   and stores the value back, message 2 draws the visible rows, other
   messages go to the default handler. */
void *r1h_NodeMenu6Proc(void *ctx, R1hMenu *m, int msg)
{
    R1hMenuItem *items = m->items ? m->items->items : 0;
    R1hNode26 *cur = (R1hNode26 *)m->data->cur;
    int x, y, i, k;
    volatile int vk;            /* keeps the separate k > 0 / k <= 4 tests */

    switch (msg) {
    case 0:
        ctx = sub_0002EF30(ctx, m, 0, 0, 0);
        if (m->count > 12) {
            for (k = 0; k + 12 < m->count; k++) {
                vk = k;
                if (vk > 0 && vk <= 4)
                    sub_0003ECD0(&items[k], cur->fCC[k], 0.0f, 255.0f, 1.0f, 10.0f);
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
        vk = m->sel - 12;
        if (vk > 0 && vk <= 4) {
            k = vk;
            cur->fCC[k] = sub_0003EB60(&items[k]);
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
                if (i >= 12)
                    ctx = sub_0002EBC0(ctx, x, y, &x, &y, i == m->sel, &items[i - 12]);
            }
        }
        return sub_0003E5B0(ctx, x, y, &x, &y, m);
    default:
        return sub_0003F780(ctx, m, msg);
    }
}
