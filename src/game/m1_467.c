/* Area m1, file 467: lurking enemy set-up (0x00175E00). Names inferred. */
#include <stdint.h>
#include "m1_aisetup.h"

extern float m1_frameRate42C85C;                 /* 0x0042C85C */
extern const uint8_t m1_lurkTblA32B27C[];        /* 0x0032B27C */
extern const uint8_t m1_lurkTblB32B29C[];        /* 0x0032B29C */
M1AiRigD *m1_LurkRig175190(void);
void  m1_LurkTick1753F0(void);
void  m1_LurkAct175430(void);
void  m1_LurkMove1754E0(void);
void  m1_MoveApply145E10(void);
void  m1_HitReact1756A0(void);
int   sub_0001BC40(M1AiBody *o);
float rfl_TableValue(int kind, int sub, int v);
void  sub_00113090(M1AiBody *o, M1AiHostD *h, int v);
void  m1_AiGoto113040(M1AiBody *o, M1AiHostD *h, int state);

/* 0x00175E00: set up the lurking enemy in start mode `mode` (0-11): take a rig (none: 0),
   install hooks and tables, size 1, its reach and look offsets, ranges and table height,
   copy its yaw and a range of 30 x its size into the rig, flag it. Modes 2-5 start it
   hidden (state 0 after 0x113090) with variant bits from the mode; the others start it
   waiting a second (state 5) with bits 4/0x10/8 by mode. Returns 1. */
int m1_LurkSetup175E00(M1AiBody *o, M1AiHostD *h, int mode)
{
    M1AiRigD *r = m1_LurkRig175190();
    int k;
    h->rig278 = r;
    if (!r)
        return 0;
    h->tick27C = m1_LurkTick1753F0;
    h->act280 = m1_LurkAct175430;
    h->move284 = m1_LurkMove1754E0;
    h->hit288 = m1_MoveApply145E10;
    h->tblA28C = m1_lurkTblA32B27C;
    h->tblB290 = m1_lurkTblB32B29C;
    h->end29C = m1_HitReact1756A0;
    o->scale70[2] = 1.0f;
    o->scale70[1] = 1.0f;
    o->scale70[0] = 1.0f;
    o->alpha7C = 1.0f;
    o->shadowD0 = sub_0001BC40(o);
    o->reachB0 = 6.0f;
    o->liftB4 = -25.0f;
    o->lookD8[1] = -6.0f;
    o->senseE8 = -5.0f;
    o->pt108[1] = 0.0f;
    o->modeEC = 0;
    o->mode118 = 0;
    o->modeF0 = 2;
    o->modeF4 = 2;
    o->mode120 = 2;
    o->mode124 = 1;
    o->mode11C = 1;
    h->near28 = -13.0f;
    h->far2C = -27.0f;
    h->mode24 = 4;
    h->height270 = h->height274 = rfl_TableValue(o->kind04, o->sub08, 0);
    r->yaw08 = o->rot50[1];
    r->range10 = o->scale70[0] * 30.0f;
    o->flags0C |= 0x100;
    o->flags10 |= 0x40;
    h->flags4C |= 0x1000000;
    h->voice6C = -1;
    switch (mode) {
    case 2: case 3: case 4: case 5:
        r->flags00 |= 8;
        k = mode - 2;
        if (k & 1)
            r->flags00 |= 4;
        if (k & 2)
            r->flags00 |= 0x10;
        sub_00113090(o, h, 3);
        m1_AiGoto113040(o, h, 0);
        return 1;
    case 7:
        r->flags00 |= 0x10;
    case 6:
        r->flags00 |= 4;
        break;
    case 8: case 9: case 10: case 11:
        r->flags00 |= 8;
        k = mode - 8;
        if (k & 1)
            r->flags00 |= 4;
        if (k & 2)
            r->flags00 |= 0x10;
        break;
    case 1:
        r->flags00 |= 0x10;
    case 0:
        break;
    default:
        return 0;
    }
    h->wait74 = m1_frameRate42C85C * 60.0f;
    r->flags00 |= 2;
    o->flags10 |= 1;
    m1_AiGoto113040(o, h, 5);
    return 1;
}
