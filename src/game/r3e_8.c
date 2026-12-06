/* Area r3e: game functions in 0x00160000..0x0017FFFF (r3e_8). Names inferred. */
#include "r3e.h"

extern int32_t   *r3e_recCount3F92F0;
extern R3eRec150 *r3e_recPool3F92F4;
extern float      r3e_recScale2799FC[6];
extern float      r3e_recRange279A14[6];
void        aec_InitCbObj(void *cb);
int         b16_Stop1EB80(void);
int         sub_001701A0(void);
int         r3e_OnMsg170200(void);
int         m1_Damage1702B0(void);
int         m2_Classify1BC40(R3eRec150 *e);
void        r1_NodeHide(R3eRec150 *e);
void        m2_AnimSet832D0(R3eRecAnim *a, int id);
float       rfl_TableValue(int mode, int kind, int c);
void        aac_SetC4(R3eRecMesh *m, int v);

/* 0x00171270: spawn record kind id (0..4, or 10..14 for the second set; slot = id mod 10) from
   the template of that slot into the first free pool record (hangs while the pool is missing):
   rebuild it, set mode 8, zero its velocity, place it at pos/rot when given, scale it from the
   slot table and set up its kind-10 component with the handlers and arg. Ids below 10 start
   hidden in state 1; ids from 10 use the 0x1702B0 damage handler and the table value, then start
   hidden in state 0 (arg 0) or flagged 0x10 in state 1. Returns the record or 0. */
R3eRec150 *r3e_Spawn171270(int id, const float *pos, const float *rot, int arg)
{
    int slot, i, k, n;
    R3eRec150 *e;
    R3eRecTask *t;
    volatile int vid;

    while (!*(R3eRec150 * volatile *)&r3e_recPool3F92F4)
        ;
    vid = id;
    if (vid >= 0 && vid <= 4)
        slot = id;
    else if (vid >= 10 && vid <= 14)
        slot = id - 10;
    else
        return 0;
    if (slot < 0)
        return 0;
    n = *b16_task3F92E8;
    for (i = 0; i < n; i++)
        if (b16_taskId3F92EC[i].kind08 == slot)
            break;
    if (i == n)
        return 0;
    n = *r3e_recCount3F92F0;
    for (k = 0; k < n; k++)
        if (!(r3e_recPool3F92F4[k].flags0C & 1))
            break;
    if (k == n)
        return 0;
    e = &r3e_recPool3F92F4[k];
    sub_0016FE00(&b16_taskId3F92EC[i]);
    e->unk04 = 8;
    e->kind08 = id;
    e->vel80[0] = 0.0f;
    e->vel80[1] = 0.0f;
    e->vel80[2] = 0.0f;
    e->vel80[3] = 1.0f;
    if (pos)
        sub_000F5D40(e->pos60, pos);
    if (rot)
        sub_000F5D40(e->rot50, rot);
    e->f78 = e->f74 = e->f70 = r3e_recScale2799FC[slot];
    e->f7C = 1.0f;
    t = (R3eRecTask *)sub_0001D960(e, 10);
    aec_InitCbObj(t->cb10);
    t->fn34 = (void *)b16_Stop1EB80;
    t->fn38 = (void *)sub_001701A0;
    t->fn3C = (void *)r3e_OnMsg170200;
    t->i24 = 2;
    t->f28 = e->f70 * -3.0f;
    t->f2C = r3e_recRange279A14[slot] * e->f70;
    t->i4C = 0;
    t->v5C[0] = 0.0f;
    t->v5C[1] = 0.0f;
    t->v5C[2] = 0.0f;
    t->v5C[3] = 1.0f;
    t->arg6C = arg;
    e->iD0 = m2_Classify1BC40(e);
    e->fE8 = e->fB0 = e->f70 * 3.0f;
    e->fB4 = e->f70 * -5.2f;
    e->fDC = e->f70 * -3.2f;
    e->fFC = e->f70 * -6.4f;
    e->iF0 = 2;
    e->i11C = 1;
    if (e->kind08 < 10) {
        e->flags10 |= 5;
        t->state50 = 1;
        t->i54 = 0;
        t->f58 = 0.0f;
        r1_NodeHide(e);
        m2_AnimSet832D0(e->anim30, -1);
        return e;
    }
    t->fn3C = (void *)m1_Damage1702B0;
    t->f70 = t->f74 = rfl_TableValue(e->unk04, e->kind08, 0);
    e->flags10 |= 0x200;
    aac_SetC4(e->anim30->mesh14, 0);
    e->anim30->mesh14->flagsB8 |= 1;
    if (arg == 0) {
        e->flags10 |= 5;
        t->state50 = 0;
        t->i54 = 0;
        t->f58 = 0.0f;
        r1_NodeHide(e);
        return e;
    }
    e->flags128 |= 0x10;
    t->state50 = 1;
    t->i54 = 0;
    t->f58 = 0.0f;
    return e;
}
