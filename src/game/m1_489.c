/* Area m1, file 489: spinning enemy set-up (0x001781F0). Names inferred. */
#include <stdint.h>
#include "m1_aisetup.h"

extern const uint8_t m1_spinTblA32B304[];        /* 0x0032B304 */
extern const uint8_t m1_spinTblB32B324[];        /* 0x0032B324 */
extern float m1_frameRate42C85C;                 /* 0x0042C85C */
M1AiRigE *m1_SpinRig177760(void);
void  m1_SpinFree177800(void);
void  m1_LurkAct175430(void);
void  m1_Spin177840(void);
void  m1_MoveApply145E10(void);
void  m1_HitReact1779A0(void);
int   sub_0001BC40(M1AiBody *o);
float rfl_TableValue(int kind, int sub, int v);
void  sub_00113090(M1AiBody *o, M1AiHostE *h, int next);
void  m1_AiGoto113040(M1AiBody *o, M1AiHostE *h, int state);

/* 0x001781F0: set up the spinning enemy in start mode `mode` (0..11, else 0 returned):
   take a rig (none: 0), install its hooks and tables, size 1, its reach, heights and
   ranges, copy its yaw into the rig and flag it. Modes 2..5 place it (bit 8, with the
   low two bits of mode-2 as alerted/keep-sound) and start idle; the others start
   state 5 after a one-second wait, modes 8..11 also placed. Returns 1. */
int m1_SpinSetup1781F0(M1AiBody *o, M1AiHostE *h, int mode)
{
    M1AiRigE *r = m1_SpinRig177760();
    int k;
    h->rig278 = r;
    if (!r)
        return 0;
    h->tick27C = m1_SpinFree177800;
    h->act280 = m1_LurkAct175430;
    h->move284 = m1_Spin177840;
    h->hit288 = m1_MoveApply145E10;
    h->tblA28C = m1_spinTblA32B304;
    h->tblB290 = m1_spinTblB32B324;
    h->end29C = m1_HitReact1779A0;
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
    r->range14 = 30.0f;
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
        if (!(r->flags00 & 0x10))
            r->sound10 = 0xE3;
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
    if (!(r->flags00 & 0x10))
        r->sound10 = 0xE3;
    return 1;
}
