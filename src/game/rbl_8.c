/* Area rbl, file 8: set-up of the boss's helper in slot `mode` (0x00181A40). Names inferred. */
#include "rbl.h"

extern RblFn rbl_states32B840[];        /* 0x0032B840 */
extern RblFn rbl_states32B858[];        /* 0x0032B858 */
extern const float rbl_launch27A824[4]; /* 0x0027A824 */
int   m1_RecRelease180AF0();
int   sub_00180BC0();
int   m1_Damage180CE0();
float rfl_TableValue(int kind, int sub, int v);
void  afc_SetLaunch(RblBody *o, float k, float a, float b, const void *v);
void  a1b_SetSub14(RblBody *o, int32_t v);
void  r4_NodeDetach(void *node);
void  r4_NodeAttach(void *parent, void *child);
void *b7c_BossOwner182750(void);
void *r1b_PartItemChecked(void *o, int part);
void  m1_AiGoto113040(RblBody *o, RblBossAct *a, int state);

/* 0x00181A40: take helper slot `mode` (0..3) of 0x003FE1C8 for body o and actor a,
   install its state tables and callbacks, its health from the table, flags, launch
   values and ranges, size 1, hang the model under the boss owner's part for the slot
   (1, 3, 2, 4), keep part 3 of o, start state 0 and animation 0. Returns 1. */
int rbl_HelperInit181A40(RblBody *o, RblBossAct *a, int mode)
{
    RblSlot44 *s;
    int part;

    if (!o)
        for (;;) ;
    if (!a)
        for (;;) ;
    if (mode >= 4)
        for (;;) ;
    s = &r3c_slots3FE1C8[mode];
    a->work278 = s;
    s->obj00 = o;
    s->act04 = a;
    s->i08 = mode;
    a->tab28C = rbl_states32B840;
    a->tab290 = rbl_states32B858;
    a->fn27C = m1_RecRelease180AF0;
    a->fn288 = sub_00180BC0;
    a->fn29C = m1_Damage180CE0;
    a->hp274 = a->maxHp270 = rfl_TableValue(o->i04, o->i08, 0);
    o->flags10 |= 0x44D;
    o->flags0C = (o->flags0C & 0xFFFFFF1F) | 0x201;
    o->i124 = 0;
    afc_SetLaunch(o, 1.0f, -20.0f, 8.5f, rbl_launch27A824);
    a->f28 = 0.0f;
    a->f2C = -20.0f;
    a1b_SetSub14(o, 2);
    o->scale70[2] = 1.0f;
    o->scale70[1] = 1.0f;
    o->scale70[0] = 1.0f;
    if (mode == 0)
        part = 1;
    else if (mode == 1)
        part = 3;
    else if (mode == 2)
        part = 2;
    else if (mode == 3)
        part = 4;
    r4_NodeDetach(o->model20);
    r4_NodeAttach(r1b_PartItemChecked(b7c_BossOwner182750(), part), o->model20);
    a1b_SetSub14(o, 3);
    s->i34 = (int32_t)(intptr_t)r1b_PartItemChecked(o, 3);
    s->v38[1] = 0.0f;
    s->v38[2] = 0.0f;
    *(int32_t *)s->unk14 = 0;
    m1_AiGoto113040(o, a, 0);
    sub_000832D0(o->anim30, 0);
    return 1;
}
