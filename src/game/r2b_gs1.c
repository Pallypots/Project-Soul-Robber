/* Area r2b, /GS group 1: table file loader (0x000E0940). Names inferred. */
#include "r2b.h"

/* 0x000E0940: load the "MBTL" table file named by (kind, a, b, c) and store it in the
   slot for its kind; returns 1 on a missing file or a bad header. */
int r2b_LoadTable(R2bTblSet *o, int kind, int a, int b, int c)
{
    int err = 0;
    char name[0x100];
    R2bTblHdr *h;
    if (!o)
        for (;;) ;
    r2b_FormatName(name, kind, a, b, c);
    h = (R2bTblHdr *)sub_00037550(name, 0);
    if (!h) {
        err = 1;
    } else {
        if (h->magic00 != 0x4C54424D)
            err = 1;
        if (h->ver04 != 1)
            err = 1;
        if (h->kind0E != kind) {
            err = 1;
        } else if (!err) {
            switch (kind) {
            case 0: o->k0[0] = h; break;
            case 1: o->k0[1] = h; break;
            case 2: o->k0[2] = h; break;
            case 3: o->k0[3] = h; break;
            case 4:
                if (b >= 0 && c >= 0)
                    o->grid[b][c] = h;
                break;
            case 5: o->k5[0] = h; break;
            case 6: o->k5[1] = h; break;
            case 7: o->k5[2] = h; break;
            }
        }
    }
    return err;
}
