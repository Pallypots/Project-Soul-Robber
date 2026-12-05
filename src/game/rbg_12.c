/* Area rbg, group 12: take a hit (0x001480E0). Names inferred. */
#include "rbg.h"

int  rbg_HitState146140(RbgComp *act);          /* regarg EBX */
int  sub_00146030(int kind);
void sub_0015A490(void *h, int mode);

/* 0x001480E0: store the hit record, take its damage off hp274 (at 0 mark
   the object and work block as dead), react with the chosen state (0x17
   only counts heavy hits), update the held effect, and return 1 for hit
   kinds of class 1 else -1. Returns 0 when already dead. */
int rbg_TakeHit(RbgRec150 *obj, RbgComp *act, const struct RbgHitRec *hit)
{
    RbgWork *w = act->work278;
    int st, ret;
    if (obj->flags10 & 8) return 0;
    if (w->flags50 & 0x10) return 0;
    w->hitRec = *hit;
    act->hp274 -= w->dmg1C8;
    if (act->hp274 <= 0.0f) {
        act->hp274 = 0.0f;
        obj->flags10 |= 8;
        w->flags50 |= 0x10;
    }
    st = rbg_HitState146140(act);
    ret = sub_00146030(w->hit1BC) == 1 ? 1 : -1;
    if (st == 0x17) {
        if (w->dmg1C8 > 0.0f) w->i58++;
    } else {
        sub_00147580(obj, st, act);
    }
    if (w->refs34[1]) {
        if (w->flags50 & 0x10) sub_0015A490(w->refs34[1], 1);
        else sub_0015A490(w->refs34[1], 0);
        if (w->flags50 & 0x400) {
            w->flags50 &= ~0x400u;
            sub_0015A490(w->refs34[1], 3);
        }
    }
    return ret;
}
