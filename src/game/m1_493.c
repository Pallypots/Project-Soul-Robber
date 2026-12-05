/* Area m1, file 493: set-up of a single-instance enemy (0x00165CC0). Names inferred. */
#include <stdint.h>
#include "m1_aisetup.h"

extern const uint8_t m1_tblA31E690[];            /* 0x0031E690 */
extern const uint8_t m1_tblB31E790[];            /* 0x0031E790 */
extern const uint8_t m1_tblC31E890[];            /* 0x0031E890 */
extern const uint8_t m1_moves31E668[];           /* 0x0031E668 */
extern float m1_frameUnits42C858;                /* 0x0042C858 */
extern float m1_frameRate42C85C;                 /* 0x0042C85C */
int   aec_ListCount(int kind, int sub);
void *m1_SlotNew166110(void);
void  a80_SetFlags(void *s, int bits);
void  b16_SetFloats(void *s, float a, float b);
void  b16_SetInts(void *s, int a, int b);
void  b4c_Release1460E0(void);
void  m1_TakeHit15A550(void);
void  m1_PathStep156500(void);
void  b3b_Update15A650(void);
void  m1_MoveApply145E10(void);
void  m1_AiPickTarget155330(void);
void  r1c_FxCtlSetParam(M1AiBody *o, void (*fn)(void));
void  m1_DropToNode156440(void);
void  r2d_HookAttach(M1AiBody *o, M1AiHostH *h, int v);
int   sub_0001BC40(M1AiBody *o);
float rfl_TableValue(int kind, int sub, int v);
void  b10_EnemySetFlag(M1AiBody *o, M1AiHostH *h, int on);
void  m1_ChainShow1130F0(M1AiBody *o, M1AiHostH *h, int on);
void  sub_0015A270(M1AiBody *o, int anim);

/* 0x00165CC0: set up the enemy in start mode 0..3 (others hang) unless one of
   kind 2/6 already exists (then 0): link the body, take a slot and configure it,
   install tables and callbacks, size 1.3, drop hook, hook 0x13, ranges, move set,
   reach, aim/look/point offsets, modes, table health, rig speeds; modes pick
   animation 0x3B or 0x3C and a flag. Returns 1. */
#pragma fenv_access(on)
int m1_SoloSetup165CC0(M1AiBody *o, M1AiHostH *h, int mode)
{
    M1AiRigH *r;
    int anim;
    int flag;

    if (aec_ListCount(2, 6) >= 1)
        return 0;
    r = h->rig278;
    r->body34 = o;
    r->slot3C = m1_SlotNew166110();
    if (!r->slot3C)
        for (;;) ;
    a80_SetFlags(r->slot3C, 6);
    b16_SetFloats(r->slot3C, 100.0f, 30.0f);
    b16_SetInts(r->slot3C, 2, 2);
    h->tblA28C = m1_tblA31E690;
    h->tblB290 = m1_tblB31E790;
    h->tblC294 = m1_tblC31E890;
    h->tick27C = b4c_Release1460E0;
    h->end29C = m1_TakeHit15A550;
    h->act280 = m1_PathStep156500;
    h->move284 = b3b_Update15A650;
    h->hit288 = m1_MoveApply145E10;
    h->step298 = m1_AiPickTarget155330;
    o->scale70[2] = 1.3f;
    o->scale70[1] = 1.3f;
    o->scale70[0] = 1.3f;
    o->alpha7C = 1.0f;
    r1c_FxCtlSetParam(o, m1_DropToNode156440);
    r2d_HookAttach(o, h, 0x13);
    h->near28 = -1.3f;
    h->moves30 = m1_moves31E668;
    h->mode24 = 2;
    h->far2C = -11.699999f;     /* 0xC13B3332 */
    o->mode124 = 1;
    o->shadowD0 = sub_0001BC40(o);
    o->liftB4 = -7.8f;
    o->reachB0 = 5.2f;
    o->aimA0[0] = 0.0f;
    o->aimA0[1] = 0.0f;
    o->aimA0[2] = 0.0f;
    o->aimA0[3] = 1.0f;
    o->senseE8 = 5.2f;
    o->aimA0[1] -= -2.6f;
    o->modeEC = 0;
    o->lookD8[0] = 0.0f;
    o->lookD8[1] = 0.0f;
    o->lookD8[2] = 0.0f;
    o->lookD8[3] = 1.0f;
    o->mode118 = 2;
    o->lookD8[1] -= 5.2f;
    o->ptF8[0] = 0.0f;
    o->ptF8[1] = 0.0f;
    o->ptF8[2] = 0.0f;
    o->ptF8[3] = 1.0f;
    o->pt108[0] = 0.0f;
    o->pt108[1] = 0.0f;
    o->pt108[2] = 0.0f;
    o->pt108[3] = 1.0f;
    o->ptF8[1] -= 2.6f;
    o->modeF0 = 2;
    o->modeF4 = 2;
    o->mode120 = 2;
    o->mode11C = 1;
    o->pt108[1] += 2.6f;
    h->flags4C |= 0x200;
    o->flags0C |= 0x100;
    h->turn54 = 0;
    h->turn50 = 0;
    h->height270 = h->height274 = rfl_TableValue(o->kind04, o->sub08, 0);
    r->range54 = 100.0f;
    r->i38 = 0;
    r->v24[2] = 0.0f;
    r->v24[1] = 0.0f;
    r->v24[0] = 0.0f;
    r->t10 = 0.0f;
    r->step0C = m1_frameUnits42C858 * 0.005f;
    r->weight30 = 1.0f;
    r->rise04 = -10.0f;
    r->step08 = m1_frameRate42C85C * 10.0f;
    switch (mode) {
    case 0:
        flag = 0;
        anim = 0x3B;
        break;
    case 1:
        anim = 0x3B;
        flag = 1;
        break;
    case 2:
        flag = 0;
        anim = 0x3C;
        break;
    case 3:
        anim = 0x3C;
        flag = 1;
        break;
    default:
        for (;;) ;
    }
    b10_EnemySetFlag(o, h, 1);
    m1_ChainShow1130F0(o, h, flag);
    sub_0015A270(o, anim);
    return 1;
}
