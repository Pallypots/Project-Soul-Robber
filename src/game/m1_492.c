/* Area m1, file 492: flyer set-up (0x0012D3D0). Names inferred. */
#include <stdint.h>
#include "m1_aisetup.h"
#include "m1_flyer.h"

extern const uint8_t m1_flyTblA31B388[];         /* 0x0031B388 */
extern const uint8_t m1_flyTblB31B468[];         /* 0x0031B468 */
extern const uint8_t m1_flyTblC31B548[];         /* 0x0031B548 */
extern const uint8_t m1_flyMoves31B330[];        /* 0x0031B330 */
void  b13_Release137C30(void);
void  sub_00120A90(void);
void  m1_AimTick120BF0(void);
void  m1_HoverFly120C80(void);
void  m1_MoveApply145E10(void);
void  sub_0011E260(void);
void  r2d_HookAttach(M1AiBody *o, M1AiHostG *h, int v);
void  m1_AiParts120720(M1AiBody *o, M1AiHostG *h);
void  r2_HookInit(M1AiBody *a, M1AiHostG *b);                      /* regargs: a=EBX b=EDI */
int   sub_0001BC40(M1AiBody *o);
void  sub_0011F0C0(M1AiHostG *h);                                  /* regargs: h=EAX */
float rfl_TableValue(int kind, int sub, int v);
void  sub_0011FCC0(M1AiHostG *h, M1AiBody *o, int anim, int flag); /* regargs: h=EAX o=ECX anim=EBX flag=EDI */
void  sub_000EE760(M1AiBody *o, float k);
void  sub_0011F2B0(M1AiBody *o, M1AiHostG *h);                     /* regargs: o=EDI, h on the stack */

/* 0x0012D3D0: set up the flyer in start mode 0..12 (others hang): link the rig,
   install tables and callbacks, hook 3, body-part trackers, its hook init, move
   set, ranges (far range -13 for sub-type 5, else -16), modes, health from the
   table, range 100, then by mode pick its start animation (0x30..0x37), a flag
   and rig bits, start it, size 1 and arm it. Returns 1. */
int m1_FlyerSetup12D3D0(M1AiBody *o, M1AiHostG *h, int mode)
{
    M1FlyerState *r = h->rig278;
    int anim;
    int flag;

    r->owner00 = o;
    h->tblA28C = m1_flyTblA31B388;
    h->tblB290 = m1_flyTblB31B468;
    h->tblC294 = m1_flyTblC31B548;
    h->tick27C = b13_Release137C30;
    h->end29C = sub_00120A90;
    h->act280 = m1_AimTick120BF0;
    h->move284 = m1_HoverFly120C80;
    h->hit288 = m1_MoveApply145E10;
    h->step298 = sub_0011E260;
    r2d_HookAttach(o, h, 3);
    m1_AiParts120720(o, h);
    r2_HookInit(o, h);
    h->moves30 = m1_flyMoves31B330;
    h->near28 = -1.0f;
    h->far2C = (o->sub08 == 5) ? -13.0f : -16.0f;
    h->mode24 = 0x16;
    o->mode124 = 1;
    o->shadowD0 = sub_0001BC40(o);
    o->mode118 = 2;
    o->modeF0 = 2;
    o->modeF4 = 4;
    o->mode120 = 4;
    flag = 0;
    o->modeEC = 0;
    o->mode11C = 1;
    sub_0011F0C0(h);
    o->flags0C |= 0x100;
    h->flags4C |= 0x200;
    h->turn54 = 0;
    h->turn50 = 0;
    h->height270 = h->height274 = rfl_TableValue(o->kind04, o->sub08, 0);
    r->range7C = 100.0f;
    switch (mode) {
    case 0:
        anim = 0x30;
        break;
    case 1:
        flag = 1;
        anim = 0x30;
        break;
    case 2: case 3: case 4:
        r->variant94 = mode - 2;
        anim = 0x31;
        break;
    case 5:
        anim = 0x34;
        flag = 1;
        break;
    case 6:
        anim = 0x33;
        flag = 1;
        break;
    case 7:
        anim = 0x32;
        break;
    case 8:
        r->hoverFlags |= 0x40000;
        anim = 0x30;
        break;
    case 10:
        flag = 1;
    case 9:
        anim = 0x30;
        r->hoverFlags |= 0x12000000;
        break;
    case 11:
        anim = 0x36;
        break;
    case 12:
        anim = 0x37;
        r->hoverFlags |= 0x12000000;
        break;
    default:
        for (;;) ;
    }
    sub_0011FCC0(h, o, anim, flag);
    sub_000EE760(o, 1.0f);
    sub_0011F2B0(o, h);
    return 1;
}
