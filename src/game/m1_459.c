/* Area m1, file 459: flying enemy set-up (0x00119D30). Names inferred. */
#include <stdint.h>
#include "m1_aisetup.h"

extern const uint8_t m1_flyTblA31A130[];        /* 0x0031A130 */
extern const uint8_t m1_flyTblB31A1C8[];        /* 0x0031A1C8 */
extern const uint8_t m1_flyTblC31A260[];        /* 0x0031A260 */
void *sub_00166110(void);
void  a80_SetFlags(void *p, int f);
void  b16_SetFloats(void *p, float a, float b);
void  b16_SetInts(void *p, int a, int b);
void  m1_ActorRelease114650(void);
void  m1_TakeHit1177A0(void);
void  m1_FlyAct119B20(void);
void  m1_FlyMove114A30(void);
void  m1_MoveApply145E10(void);
void  m1_FlyStep114930(void);
void  r2d_HookAttach(M1AiBody *o, M1AiHostB *h, int v);
int   sub_0001BC40(M1AiBody *o);
void  m1_FlyPlace114E90(M1AiBody *o);           /* regargs: o=ESI */
float rfl_TableValue(int kind, int sub, int v);
int   aab_Rand(void);
void  sub_001130F0(M1AiBody *o, M1AiHostB *h, int v);
void  sub_00117580(M1AiBody *o, int st);

/* 0x00119D30: set up the flying enemy: make its path (hangs if none), install the AI
   hooks and tables, size it 1.25, attach hook set 10, set its ranges and modes, place it,
   take its height from the table, pick a random 10-20 s wait, and start state 0x24.
   Hangs when given a non-zero third argument. Returns 1. */
int m1_FlySetup119D30(M1AiBody *o, M1AiHostB *h, int bad)
{
    M1AiRigB *r = h->rig278;
    void *p;
    r->owner00 = o;
    p = sub_00166110();
    r->path08 = p;
    if (!p)
        for (;;)
            ;
    a80_SetFlags(p, 6);
    b16_SetFloats(r->path08, 100.0f, 50.0f);
    b16_SetInts(r->path08, 2, 2);
    h->tblA28C = m1_flyTblA31A130;
    h->tblB290 = m1_flyTblB31A1C8;
    h->tblC294 = m1_flyTblC31A260;
    h->tick27C = m1_ActorRelease114650;
    h->end29C = m1_TakeHit1177A0;
    h->act280 = m1_FlyAct119B20;
    h->move284 = m1_FlyMove114A30;
    h->hit288 = m1_MoveApply145E10;
    h->step298 = m1_FlyStep114930;
    o->scale70[2] = 1.25f;
    o->scale70[1] = 1.25f;
    o->scale70[0] = 1.25f;
    o->alpha7C = 1.0f;
    r2d_HookAttach(o, h, 0xa);
    h->near28 = -6.25f;
    h->mode24 = 2;
    h->far2C = -12.5f;
    o->mode124 = 1;
    o->shadowD0 = sub_0001BC40(o);
    o->modeEC = 0;
    o->mode118 = 2;
    m1_FlyPlace114E90(o);
    o->flags0C |= 0x100;
    o->flags10 |= 0x200;
    o->modeF0 = 2;
    o->modeF4 = 2;
    o->mode11C = 1;
    o->mode120 = 2;
    h->flags4C |= 0x200;
    r->flags04 |= 0x200;
    h->turn54 = 0;
    h->turn50 = 0;
    h->height270 = h->height274 = rfl_TableValue(o->kind04, o->sub08, 0);
    r->wait44 = ((float)aab_Rand() * 3.05185094e-05f + 1.0f) * 10.0f;
    r->mode50 = 2;
    r->step3C = 0;
    r->count54 = 0x14;
    r->hits58 = 0;
    if (bad)
        for (;;)
            ;
    r->flags04 &= ~0x2000;
    sub_001130F0(o, h, 0);
    sub_00117580(o, 0x24);
    return 1;
}
