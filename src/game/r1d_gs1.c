/* Area r1d, /GS file 1: effect part loader (0x00035E30). Names inferred. */
#include "r1d.h"

/* 0x00035E30: make sure effect bank/set is cached, give the owner its effect group,
   then load part file `part` and copy each 0x90-byte part record into the group entry
   for `part` (kinds 0 and 1 get the high flag half set). Always returns 0. */
__declspec(noinline) int r1d_FxPartLoad(R1dFxOwner *o, int bank, int set, int part)
{
    char path[0x100];
    R1dFxFile *f;
    R1dGrpEnt *g;
    R1dFxPart *src, *dst;
    uint32_t i;
    if (!o)
        return 0;
    if (!a50_CacheGetData(bank, set))
        sub_000535F0(-1, bank, set);
    if (!o->grp130) {
        R1dFxGroup *n = (R1dFxGroup *)sub_00053AB0(0x18, 0, 0x1196);
        o->grp130 = n;
        if (n) {
            n->bank00 = 0;
            n->set04 = 0;
            sub_0003D860(n->list08);
        }
    }
    o->grp130->bank00 = bank;
    o->grp130->set04 = set;
    m1_FxPartPath034110(0, path, bank, set, part);
    f = r1e_FileLoadHigh(path, 0, 0);
    if (!f)
        return 0;
    g = r1d_GroupFindAdd((R1dGroup *)o->grp130, part);
    if (g) {
        src = f->part10;
        for (i = 0; i < f->count08; i++, src++) {
            dst = (R1dFxPart *)sub_00053AB0(0x90, 0, 0x11AF);
            src->self0C = src;
            src->p20 = src->data30;
            if (f->kind04 <= 1)
                src->flags64 |= 0xFFFF0000;
            *dst = *src;
            dst->self0C = dst;
            dst->p20 = dst->data30;
            a4c_ListAppend(g->sub, dst);
            dst->self0C = dst;
        }
    }
    a5b_HeapOp47640(f);
    return 0;
}

/* 0x00035FD0: load effect bank/set for the owner: acquire it, give the owner its effect
   group (created on first use) a fresh heap block, read the set's part list and load
   every part in it, then end the temporary heap slot. Always returns 0. */
int r1d_FxSetLoad(R1dFxOwner *o, int bank, int set)
{
    char path[0x100];
    R1dFxList *l;
    int i;
    if (o) {
        sub_000535F0(-1, bank, set);
        if (!o->grp130) {
            R1dFxGroup *g = (R1dFxGroup *)sub_00053AB0(0x18, 0, 0x125D);
            o->grp130 = g;
            if (g) {
                g->bank00 = 0;
                g->set04 = 0;
                sub_0003D860(g->list08);
            }
        }
        o->grp130->heap14 = a50_AllocTop(r1d_srcName261534, 0x1261);
        m1_FxPath034050(0, path, bank, set);
        l = (R1dFxList *)sub_00037570(path, 0x40);
        if (l) {
            for (i = 0; i < l->count08; i++)
                r1d_FxPartLoad(o, bank, set, l->part10[i]);
        }
        a5b_CurSlotEndTemp();
    }
    return 0;
}
