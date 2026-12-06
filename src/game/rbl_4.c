/* Area rbl: enemy state handlers of the 0x00113040 state machine (0x00142xxx family).
   Names inferred. */
#include "rbl.h"

/* 0x00142DA0: recovery state. Runs only while 0x00139FE0 allows it. Step 0 plays sound
   0xCB at the owner and waits 70 frames; step 1 moves to step 2; step 2 marks the enemy
   (+0x4C bits 3 and 4) and picks the next state: a side-0 enemy raises its work value
   +0x14 by 50 (capped at 255) and enters state 9 one time in four, else 8; a side-1 enemy
   enters state 8 one time in four, else waits 60 frames and enters state 5.
   Stack args (o e). */
void rbl_Recover142DA0(RblOwner *o, RblEnemy *e)
{
    if (!sub_00139FE0(o, e))
        return;
    switch (e->i58) {
    case 0:
        sub_000494D0(0xCB, o->model20 + 0x30, 0);
        e->f74 = 70.0f / a50_frameUnits * a50_frameSeconds;
        e->i58++;
        break;
    case 1:
        e->i58 = 2;
        break;
    case 2:
        e->flags4C |= 0x18;
        if (e->u20.b[0] & 1) {
            sub_00113C60(&e->work->f14, 50.0f, 255.0f);
            sub_00113040(o, e, sub_001C7EE1() % 4 < 1 ? 9 : 8);
        } else if (sub_001C7EE1() % 4 < 1) {
            sub_00113040(o, e, 8);
        } else {
            e->f74 = 60.0f / a50_frameUnits * a50_frameSeconds;
            sub_00113040(o, e, 5);
        }
        break;
    }
}

/* 0x00142F10: get-up state. Step 0 waits for the timer, lowers the work value +0x14 (by
   30 when work bit 31 is set, else by 10, floor 0) and sets state 0x32 + side (+2 with
   bit 31); step 1 waits until +0x68 reaches 34 frames and clears the owner's +0x10 bit 2;
   step 2 waits for the animation (0x000833E0) and picks the next state: 4 when work bit 2
   is set on a side-0 enemy, else 8 for a side-1 enemy facing within 60 degrees one time
   in four (setting work bit 1), else 5. Stack args (o e). */
void rbl_Rise142F10(RblOwner *o, RblEnemy *e)
{
    RblEWork *w = e->work;
    int k, st;

    switch (e->i58) {
    case 0:
        if (!(0.0f >= e->f74))
            return;
        k = (e->u20.b[2] & 1) + 0x32;
        if ((int32_t)w->flags04 < 0) {
            k += 2;
            sub_00113CB0(&w->f14, 30.0f, 0.0f);
        } else {
            sub_00113CB0(&w->f14, 10.0f, 0.0f);
        }
        sub_00113090(o, e, k);
        e->i58++;
        break;
    case 1:
        if (e->f68 >= 34.0f / a50_frameUnits * a50_frameSeconds) {
            o->flags10 &= ~4u;
            e->i58++;
        }
        break;
    case 2:
        if (!sub_000833E0(o->anim30))
            return;
        st = 4;
        if (!(e->work->flags04 & 4) || (e->u20.b[0] & 1)) {
            st = 5;
            if ((e->u20.b[2] & 1) && 1.0471976f > e->angFC && sub_001C7EE1() % 4 < 1) {
                w->flags04 |= 2;
                st = 8;
            }
        }
        o->flags10 &= ~4u;
        sub_00113040(o, e, st);
        break;
    }
}

/* 0x001440B0: stagger state. Step 0 waits 14 frames of state time (+0x5C), applies the
   hit (0x00142270) and advances; step 1 waits for the animation and picks the next state:
   after hit kind 4, 8 when the target is nearer than 45; after hit kind 0x15, 3 when
   check 0 of table 0x0031DBBC holds (0x00143740), else 8 one time in four when health is
   at most half and the facing angle is within 40 degrees (setting work bit 1); otherwise 5.
   Clears the owner's +0x10 bits 1-2. Stack args (o e);
   calls 0x00143740 with EAX=0 EDX=e and o on the stack. */
void rbl_Stagger1440B0(RblOwner *o, RblEnemy *e)
{
    int st;

    switch (e->i58) {
    case 0:
        if (e->f5C >= 14.0f / a50_frameUnits * a50_frameSeconds) {
            sub_00142270(o, e);
            e->i58++;
        }
        break;
    case 1:
        if (!sub_000833E0(o->anim30))
            return;
        st = 5;
        if (e->i64 == 4) {
            if (45.0f > e->f100)
                st = 8;
        } else if (e->i64 == 0x15) {
            if (r3b_Dispatch143740(0, e, o)) {
                st = 3;
            } else if (e->maxHp270 * 0.5f >= e->hp274 &&
                       0.6981317f >= sub_001A3F30(e->angFC) && sub_001C7EE1() % 4 < 1) {
                e->work->flags04 |= 2;
                st = 8;
            }
        }
        o->flags10 &= ~6u;
        e->flags4C |= 0x10;
        sub_00113040(o, e, st);
        break;
    }
}


extern float b10_f3F7504;               /* 0x003F7504 shared cooldown */
int sub_000CF560(void *p, int a);

/* 0x001441E0: pick the next state. 3 when check 0 holds; 4 for a side-0 enemy with work
   bit 2; otherwise the work value +0x14 rises by 0.17 per frame (cap 255) and, once the
   timer is out, 7 without +0x20 bit 16. A side-1 enemy goes to 6 below 20, 8 at 180 or
   more, and near the player with the cooldown over (unless 0x000CF560(7) holds) to 8 at
   130 or more while facing 30-150 degrees or when hurt past half, else after check 4.
   Otherwise checks 3, 4 and 5 lead to 8 (marking work bit 1; check 5 only when hurt past
   half), and none to 6. A side-0 enemy at 180 or more counts to 10 between visits of 4
   and 8; below that checks 1, 2 and 5 lead to 8 (bit 1), none to 6. Stack args (o e). */
void rbl_Choose1441E0(RblOwner *o, RblEnemy *e)
{
    RblEWork *w;
    float *v;
    int st;

    if (r3b_disp31DBBC[0](o, e, r3b_recs279848)) {
        sub_00113040(o, e, 3);
        return;
    }
    w = e->work;
    if ((w->flags04 & 4) && !(e->u20.b[0] & 1)) {
        sub_00113040(o, e, 4);
        return;
    }
    v = &w->f14;
    sub_00113C60(v, a50_frameUnits * 0.17f, 255.0f);
    if (!(0.0f >= e->f74))
        return;
    if (!(e->u20.w & 0x10000)) {
        st = 7;
    } else if (e->u20.w & 1) {
        if (20.0f > *v) {
            st = 6;
        } else if (*v >= 180.0f) {
            st = 8;
        } else if (30.0f > e->f100 && 0.0f >= b10_f3F7504 && !sub_000CF560(&g_stats, 7)) {
            if (*v >= 130.0f && e->angFC >= 0.523598790f && 2.61799383f >= e->angFC) {
                st = 8;
            } else if (e->maxHp270 * 0.5f >= e->hp274 || r3b_Dispatch143740(4, e, o)) {
                w->flags04 |= 2;
                st = 8;
            } else {
                st = 6;
            }
        } else if (r3b_Dispatch143740(3, e, o) || r3b_Dispatch143740(4, e, o)) {
            w->flags04 |= 2;
            st = 8;
        } else if (!r3b_Dispatch143740(5, e, o)) {
            st = 6;
        } else {
            if (e->maxHp270 * 0.5f >= e->hp274)
                w->flags04 |= 2;
            st = 8;
        }
    } else if (*v >= 180.0f) {
        if (w->i1C >= 10) {
            w->i1C = 0;
            st = 4;
        } else {
            w->i1C++;
            st = 8;
        }
    } else if (r3b_Dispatch143740(1, e, o) || r3b_Dispatch143740(2, e, o)
               || r3b_Dispatch143740(5, e, o)) {
        w->flags04 |= 2;
        st = 8;
    } else {
        st = 6;
    }
    sub_00113040(o, e, st);
}

/* Views used by 0x00144460: turn node fields as floats, and the animation clock. */
typedef struct RblTurn4 { uint8_t unk00[0x10]; float f10, f14; } RblTurn4;
typedef struct RblClip4 { uint8_t unk00[0xC4]; float lenC4; uint8_t unkC8[0xD8 - 0xC8]; float nowD8; } RblClip4;
typedef struct RblAnim4 { uint8_t unk00[0x14]; RblClip4 *clip14; } RblAnim4;
void sub_00113480(void *e, int k);

/* 0x00144460: guard step. The work value +0x14 rises by 0.1 per frame (cap 255); the
   enemy turns by one degree per frame during set frames of its animation (0-26, 66-98
   and 132-140 on side 1; 0-26, 86-129 and 195-200 on side 0). Then the next state: 3
   when check 0 holds; 4 for a side-0 enemy with work bit 2; at 180 or more a side-0
   enemy counts to 10 between 4 and 8, a side-1 enemy goes to 8; below that a side-1
   enemy near the player with the cooldown over (unless 0x000CF560(7)) goes to 8 at 130
   or more while facing 30-150 degrees, or marks work bit 1 and goes to 8 when hurt past
   half or after checks 4 / 5; otherwise checks 3 (table), 4 and 5 (side 1, marking only
   when hurt past half on 5) or 1 (table), 2 and 5 (side 0) lead to a marked 8. When no
   check holds the state is kept. Stack args (o e). */
void rbl_Guard144460(RblOwner *o, RblEnemy *e)
{
    RblEWork *w = e->work;
    float *v = &w->f14;
    RblTurn4 *t;
    RblClip4 *c;
    float f, a1, a2, a3, a4, x, y;
    int st;

    sub_00113C60(v, a50_frameUnits * 0.100000001f, 255.0f);
    c = ((RblAnim4 *)o->anim30)->clip14;
    f = c->nowD8 / c->lenC4;
    t = (RblTurn4 *)sub_001133E0(e, 3);
    if (e->u20.b[0] & 1) {
        a1 = 66.0f;
        a2 = 98.0f;
        a3 = 132.0f;
        a4 = 140.0f;
    } else {
        a1 = 86.0f;
        a2 = 129.0f;
        a3 = 195.0f;
        a4 = 200.0f;
    }
    y = 0.0f;
    if ((f >= 0.0f && 26.0f >= f) || (f >= a1 && a2 >= f) || (f >= a3 && a4 >= f)) {
        x = a50_frameUnits * 0.0174532924f;
        t->f10 = x;
        y = 0.0f - x;
    } else {
        t->f10 = y;
    }
    t->f14 = y;
    if (r3b_disp31DBBC[0](o, e, &r3b_recs279848[0])) {
        st = 3;
    } else if ((e->work->flags04 & 4) && !(e->u20.b[0] & 1)) {
        st = 4;
    } else if (*v >= 180.0f) {
        if (!(e->u20.b[0] & 1) && w->i1C >= 10) {
            st = 4;
            w->i1C = 0;
        } else {
            w->i1C++;
            st = 8;
        }
    } else if (e->u20.b[0] & 1) {
        if (30.0f > e->f100 && 0.0f >= b10_f3F7504 && !sub_000CF560(&g_stats, 7)) {
            if (*v >= 130.0f && e->angFC >= 0.523598790f && 2.61799383f >= e->angFC) {
                st = 8;
            } else if (e->maxHp270 * 0.5f >= e->hp274) {
                w->flags04 |= 2;
                st = 8;
            } else if (r3b_Dispatch143740(4, e, o) || r3b_Dispatch143740(5, e, o)) {
                w->flags04 |= 2;
                st = 8;
            } else {
                return;
            }
        } else if (r3b_disp31DBBC[3](o, e, &r3b_recs279848[3]) || r3b_Dispatch143740(4, e, o)) {
            w->flags04 |= 2;
            st = 8;
        } else if (!r3b_Dispatch143740(5, e, o)) {
            return;
        } else {
            st = 8;
            if (e->maxHp270 * 0.5f >= e->hp274)
                w->flags04 |= 2;
        }
    } else if (r3b_disp31DBBC[1](o, e, &r3b_recs279848[1]) || r3b_Dispatch143740(2, e, o)
               || r3b_Dispatch143740(5, e, o)) {
        w->flags04 |= 2;
        st = 8;
    } else {
        return;
    }
    sub_00113480(e, 3);
    sub_00113040(o, e, st);
}
