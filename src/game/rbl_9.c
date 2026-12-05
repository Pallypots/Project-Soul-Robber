/* Area rbl, file 9: set-up of a small enemy in a free 0x003FDC70 record (0x0017D3F0). Names inferred. */
#include "rbl.h"

extern RblFn rbl_states32B718[];        /* 0x0032B718 */
extern RblFn rbl_states32B73C[];        /* 0x0032B73C */
extern const float rbl_vec27A544[4];    /* 0x0027A544 */
extern const float rbl_vec27A558[4];    /* 0x0027A558 */
extern const float rbl_vec27A568[4];    /* 0x0027A568 */
extern const float rbl_vec27A578[4];    /* 0x0027A578 */
int   m1_RecRelease17C530();
int   r3_Tick17CEA0();
int   m1_HitReact17D280();
void  sub_000F5DD0(void *o, float a, float b, const void *v);

/* 0x0017D3F0: take the first free record (none, no body or slot outside 0..5:
   return 0), link body o and actor a, install the state tables and callbacks,
   size 0.5, launch and collision values, ranges, animation 0, state 1. Returns 1. */
int rbl_SmallInit17D3F0(RblBody *o, RblBossAct *a, int slot)
{
    RblRec54 *r;
    int i;

    if (!o)
        return 0;
    if (slot < 0 || slot >= 6)
        return 0;
    for (i = 0; i < 6; i++)
        if (!rbl_recs3FDC70[i].obj00)
            break;
    if (i >= 6)
        return 0;
    r = &rbl_recs3FDC70[i];
    r->i08 = 0;
    r->w24 = 0;
    r->i18 = -1;
    r->w50 = -1;
    a->work278 = r;
    r->obj00 = o;
    r->act04 = a;
    r->slot1C = slot;
    a->tab28C = rbl_states32B718;
    a->tab290 = rbl_states32B73C;
    a->fn27C = m1_RecRelease17C530;
    a->fn288 = r3_Tick17CEA0;
    a->fn29C = m1_HitReact17D280;
    o->flags0C |= 3;
    a->i24 = 0;
    o->scale70[2] = 0.5f;
    o->scale70[1] = 0.5f;
    o->scale70[0] = 0.5f;
    o->f7C = 1.0f;
    r->size20 = 0.5f;
    o->i124 = 1;
    sub_000F5D60(o, 0.5f, -10.0f, 6.0f, rbl_vec27A544);
    sub_000F5DD0(o, 0.5f, 6.66f, rbl_vec27A558);
    o->iF0 = 2;
    o->uF4 = 2;
    sub_000F5E30(o, 0.5f, rbl_vec27A568, rbl_vec27A578);
    o->i11C = 1;
    o->u120 = 2;
    a->f28 = 0.0f;
    a->f2C = -7.5f;
    r->w50 = -1;
    r->w26 = 0;
    sub_000832D0(o->anim30, 0);
    sub_00113040(o, a, 1);
    return 1;
}
