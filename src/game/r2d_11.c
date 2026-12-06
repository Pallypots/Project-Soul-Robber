/* Area r2d, file 11: bank entry select (0x000ED1B0). Names inferred. */
#include "r2d.h"

/* Kind -> object list table at 0x002780E8 ({1, list}, {2, list}, {3, list},
   {-1, 0}), viewed from its first pointer so each record pairs a list with the
   key of the record after it (the first key, 1, was folded by the compiler). */
typedef struct R2dKindList { R2dList **list; int32_t nextKey; } R2dKindList;
extern const R2dKindList r2d_kindLists2780EC[];   /* 0x002780EC */
typedef struct R2dBankKey { int32_t kind; int32_t id; } R2dBankKey;
extern const R2dBankKey r2d_bankKeys318778[5];    /* 0x00318778 */
typedef struct R2dBankHdr { uint8_t unk00[8]; int32_t count08; } R2dBankHdr;
/* regargs: l=ESI */
R2dEnt *r2d_ListFirstActive(R2dList *l);
/* regargs: l=ECX cur=EAX */
R2dEnt *r2d_ListNextActive(R2dList *l, R2dEnt *cur);
typedef struct R2dEntKey { uint8_t unk00[4]; int32_t kind04; int32_t id08; } R2dEntKey;

/* 0x000ED1B0: for bank i (not -1), find the active object of the bank's kind
   and id in that kind's list and make it the bank's entry, selecting item n
   (the previous item is kept, or n itself when there was none) with value a.
   Hangs on a bad bank or item. Stack args (i n a). */
void r2d_BankSelect(int i, int n, int a)
{
    R2dBank *b;
    R2dList **lp;
    R2dList *l;
    R2dEntKey *e;
    int kind, k, c, prev;
    volatile int off;     /* keeps the original's imul by 0x1C */
    if (i == -1)
        return;
    if (i >= 5)
        for (;;) ;
    off = (int)sizeof(R2dBank);
    off = i * off;
    b = (R2dBank *)((uint8_t *)aec_recs1C + off);
    if (n >= ((R2dBankHdr *)b->data14)->count08)
        for (;;) ;
    kind = r2d_bankKeys318778[i].kind;
    c = 0;
    k = 1;
    while (k != kind) {
        k = r2d_kindLists2780EC[c].nextKey;
        c++;
        if (k == -1)
            break;
    }
    lp = r2d_kindLists2780EC[c].list;
    if (!lp)
        return;
    l = *lp;
    if (!l)
        return;
    e = (R2dEntKey *)r2d_ListFirstActive(l);
    if (!e)
        return;
    while (e->kind04 != kind || e->id08 != r2d_bankKeys318778[i].id) {
        e = (R2dEntKey *)r2d_ListNextActive(l, (R2dEnt *)e);
        if (!e)
            return;
    }
    prev = b->cur08;
    b->arg0C = a;
    b->ent00 = e;
    b->prev04 = prev;
    b->cur08 = n;
    b->v10 = -1;
    if (prev < 0)
        b->prev04 = n;
}
