/* Area r1h, group 19: debug light menu handler 0x00030D60. Names inferred. */
#include "r1h.h"

/* The record the menu edits (view): two numbers, six flag bits, a 3-bit
   value at +0x0A and a vector of four floats at +0x40. */
typedef struct R1hLight19 {
    int32_t  v00;               /* +0x00 */
    int32_t  v04;               /* +0x04 */
    union {
        uint32_t flags;         /* +0x08 bits 0..4 */
        uint8_t  b[4];          /* +0x0A bits 0..2: a small value */
    } f08;
    uint8_t  u0C[0x34];
    float    vec40[4];          /* +0x40 */
} R1hLight19;

void sub_0003EC90(R1hMenuItem *it, int v, int lo, int hi, int step, int big);
extern const char r1h_fmt2609E4[];              /* 0x002609E4 "%-16s %.3f %.3f %.3f %.3f" */

/* 0x00030D60: message 0 counts the items and loads them from the record
   (item 0 and 1 numbers, items 3..7 flag bits, item 8 the small value);
   message 1 moves the cursor and lets the selected item edit itself;
   message 2 draws the title, the visible items (item 10 shows the float
   vector) and the page arrows; other messages go to the default handler. */
void *r1h_LightMenuProc(void *ctx, R1hMenu *m, int msg)
{
    R1hMenuItem *items = m->items ? m->items->items : 0;
    R1hLight19 *cur = (R1hLight19 *)m->data->cur;
    int i, x, y;

    switch (msg) {
    case 0:
        m->count = sub_0003E9E0(m->items);
        for (i = 0; i < m->count; i++) {
            switch (i) {
            case 0: sub_0003EC90(&items[0], cur->v00, 0x80000000, 0x7FFFFFFF, 0, 0); break;
            case 1: sub_0003EC30(&items[1], cur->v04, 0x80000000, 0x7FFFFFFF, 0, 0); break;
            case 3: sub_0003EAF0(&items[3], cur->f08.flags & 1); break;
            case 4: sub_0003EAF0(&items[4], cur->f08.flags & 2); break;
            case 5: sub_0003EAF0(&items[5], cur->f08.flags & 4); break;
            case 6: sub_0003EAF0(&items[6], cur->f08.flags & 8); break;
            case 7: sub_0003EAF0(&items[7], cur->f08.flags & 0x10); break;
            case 8: sub_0003EC30(&items[8], cur->f08.b[2] & 7, 0, 0x7FFFFFFF, 0, 0); break;
            }
        }
        return ctx;
    case 1:
        if (r1h_MenuCursor(m, 1))
            return ctx;
        sub_0003F570(m);
        return ctx;
    case 2:
        x = m->x;
        y = m->y;
        ctx = sub_0003E460(ctx, x, y, &x, &y, m);
        ctx = sub_0003E550(ctx, x, y, &x, &y, m);
        if (items) {
            for (i = m->first; i < m->count; i++) {
                if (i >= m->first + m->visible)
                    break;
                if (i != 10)
                    ctx = sub_0002EBC0(ctx, x, y, &x, &y, i == m->sel, &items[i]);
                else
                    ctx = sub_0003E610(ctx, x, y, &x, &y, m->sel == 10, 0, r1h_fmt2609E4,
                                       items[10].name, (double)cur->vec40[0], (double)cur->vec40[1],
                                       (double)cur->vec40[2], (double)cur->vec40[3]);
            }
        }
        return sub_0003E5B0(ctx, x, y, &x, &y, m);
    default:
        return sub_0003F780(ctx, m, msg);
    }
}
