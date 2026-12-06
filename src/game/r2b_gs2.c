/* Area r2b, /GS group 2: stage table loader (0x000E34A0). Names inferred. */
#include "r2b.h"
#include "r2.h"

int   sub_000E2420(R2bTblSet *o);
void *m1_LoadMbBmsE0DD0(int i, int id);
void  aec_ResetRec(int h);
void  r2d_BankLoadData(int h);
void  sub_000ED1B0(int h, int a, int b);

/* Inline copy of r2b_LoadTable (0x000E0940) with r2b_FormatName (0x000E0870), result unused. */
static __forceinline void r2b_LoadTableIn(R2bTblSet *o, int kind, int a, int b, int c, int row)
{
    int err;
    char name[0x100];
    R2bTblHdr *h;

    if (kind == 1 || kind == 2 || kind == 5 || kind == 6 || kind == 7) {
        c = 0;
        b = 0;
    }
    a6b_Printf3(name, 0x100, r2b_fmt27772C, r2b_str317CBC, r2b_names317CD0[kind], a, b, c);
    err = 0;
    h = (R2bTblHdr *)sub_00037550(name, 0);
    if (h) {
        if (h->magic00 != 0x4C54424D)
            err = 1;
        if (h->ver04 != 1)
            err = 1;
        if (h->kind0E == kind && !err) {
            switch (kind) {
            case 0: o->k0[0] = h; break;
            case 1: o->k0[1] = h; break;
            case 2: o->k0[2] = h; break;
            case 3: o->k0[3] = h; break;
            case 4:   /* row = 0x2F + 16*b: dword index of grid[b][0] in o */
                if (row >= 0x2F && c >= 0)
                    ((R2bTblHdr **)o)[row + c] = h;
                break;
            case 5: o->k5[0] = h; break;
            case 6: o->k5[1] = h; break;
            case 7: o->k5[2] = h; break;
            }
        }
    }
}

/* 0x000E34A0: load all table files of stage o->id000 (kinds 0..7, kind 4 as an 8x16 grid),
   the eight BMS banks, then set up the stage's sound bank (slot from the stage id). */
void r2b_LoadStageTables(R2bTblSet *o)
{
    int a, b, k;
    volatile int row;
    int h;

    r2b_LoadTable(o, 0, o->id000, 3, sub_000E2420(o));
    r2b_LoadTable(o, 1, o->id000, 3, o->id000);
    r2b_LoadTableIn(o, 2, o->id000, 0, 0, 0);
    r2b_LoadTableIn(o, 3, o->id000, 3, sub_000E2420(o), 0);
    for (a = 0, row = 0x2F; row < 0xAF; row += 0x10, a++)
        for (b = 0; b < 16; b++)
            r2b_LoadTableIn(o, 4, o->id000, a, b, row);
    r2b_LoadTableIn(o, 5, o->id000, 0, 0, 0);
    r2b_LoadTableIn(o, 6, o->id000, 0, 0, 0);
    r2b_LoadTableIn(o, 7, o->id000, 0, 0, 0);
    for (a = 0; a < 8; a++)
        o->bms2C8[a] = m1_LoadMbBmsE0DD0(a, o->id000);
    switch (o->id000) {
    case 1: k = 1; break;
    case 2: k = 6; break;
    case 3: k = 3; break;
    case 4: k = 7; break;
    case 5: k = 8; break;
    case 6: k = 9; break;
    default: k = 0; break;
    }
    h = sub_000ED0C0(3, k);
    aec_ResetRec(h);
    r2d_BankLoadData(h);
    sub_000ED1B0(h, 0, 0);
    sub_000ECC50(h, 0);
}
