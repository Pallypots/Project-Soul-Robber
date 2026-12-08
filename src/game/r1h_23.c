/* Area r1h, group 23: debug node menu handler 0x000308A0. Names inferred. */
#include "r1h.h"

/* The node the menu edits (view): the 12 fixed node rows come first, then
   this node kind's own rows 12..22. */
typedef struct R1hNode23 {
    uint8_t  u00[0xB0];
    int32_t  vB0;               /* +0xB0 row 13 */
    R1hNode *linkB4;            /* +0xB4 row 14 link */
    int32_t  vB8;               /* +0xB8 row 16 */
    uint8_t  uBC[4];
    uint32_t lightC0;           /* +0xC0 record opened by row 17 */
    uint8_t  uC4[8];
    int32_t  vCC;               /* +0xCC row 18 */
    float    fD0;               /* +0xD0 row 19 */
    uint8_t  uD4[0x10];
    int32_t  vE4;               /* +0xE4 row 21 */
    float    fE8;               /* +0xE8 row 22 */
} R1hNode23;

float sub_0003EB60(R1hMenuItem *it);            /* float item value */
void  sub_0003EC90(R1hMenuItem *it, int v, int lo, int hi, int step, int big);
void  sub_0003ECD0(R1hMenuItem *it, float v, float lo, float hi, float step, float big);
void *sub_0003F9C0(void *a, const void *b);     /* open a submenu */
extern const uint8_t r1h_lightMenu2835D0[];     /* 0x002835D0 light submenu (handler 0x00030D60) */

/* 0x000308A0: message handler of a debug node menu: rows 0..11 are the
   fixed node rows (0x0002EF30), rows 12..22 this node's own items.
   Message 0 counts rows and loads the items from the node; message 1
   lets the selected item edit itself and stores the value back (on button
   0x20 row 14 jumps to the linked node and row 17 opens the light
   submenu on the node's light record); message 2 draws the visible rows;
   other messages go to the default handler. */
void *r1h_NodeMenu5Proc(void *ctx, R1hMenu *m, int msg)
{
    R1hMenuItem *items = m->items ? m->items->items : 0;
    R1hNode23 *cur = (R1hNode23 *)m->data->cur;
    int x, y, i, k;

    switch (msg) {
    case 0:
        ctx = sub_0002EF30(ctx, m, 0, 0, 0);
        for (i = 12; i < m->count; i++) {
            switch (i) {
            case 13: sub_0003EC30(&items[i - 12], cur->vB0, 0x80000000, 0x7FFFFFFF, 1, 10); break;
            case 16: sub_0003EC90(&items[i - 12], cur->vB8, 0, -1, 0, 0); break;
            case 18: sub_0003EC30(&items[i - 12], cur->vCC, 0x80000000, 0x7FFFFFFF, 1, 10); break;
            case 19: sub_0003ECD0(&items[i - 12], cur->fD0, -100000.0f, 100000.0f, 0.5f, 10.0f); break;
            case 21: sub_0003EC30(&items[i - 12], cur->vE4, 0x80000000, 0x7FFFFFFF, 1, 10); break;
            case 22: sub_0003ECD0(&items[i - 12], cur->fE8, -100000.0f, 100000.0f, 0.5f, 10.0f); break;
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
        case 16: cur->vB8 = sub_0003EB10(&items[m->sel - 12]); return ctx;
        case 17:
            if (sub_0004ECE0(m->pad) & 0x20) {
                m->u2C = cur->lightC0;
                sub_0003F9C0(m->owner, r1h_lightMenu2835D0);
            }
            return ctx;
        case 18: cur->vCC = sub_0003EB10(&items[m->sel - 12]); return ctx;
        case 19: cur->fD0 = sub_0003EB60(&items[m->sel - 12]); return ctx;
        case 21: cur->vE4 = sub_0003EB10(&items[m->sel - 12]); return ctx;
        case 22: cur->fE8 = sub_0003EB60(&items[m->sel - 12]); return ctx;
        case 14:
            if (sub_0004ECE0(m->pad) & 0x20)
                sub_0002EB80(m, cur->linkB4);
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
                    case 2:
                        ctx = sub_0003E610(ctx, x, y, &x, &y, i == m->sel, cur->linkB4 != 0,
                                           r1h_fmt26094C, items[2].name);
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
