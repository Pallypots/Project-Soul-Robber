/* Area m1, file 415: mob set-up. Names inferred. */
#include <stdint.h>
#include "m1_mob.h"

extern const float m1_launch27919C[], m1_push2791B0[], m1_moverA2791C0[], m1_moverB2791D0[];
extern const uint8_t m1_animA319584[], m1_animB31958C[];
void m1_cbDetach106020(void);
void m1_cbAttach106140(void);

/* 0x001061B0: set up a mob: body flags 0x4C5, draw mode 3, unit scale, launch, push and
   mover limits, event offsets (-15, -30) with attach/detach callbacks, animation tables,
   state block 2, speed from the kind table, then state 0. o arrives in ESI; written here
   as an ordinary parameter. */
void m1_MobInit1061B0(M1Mob *o)
{
    M1MobEvt *e = (M1MobEvt *)sub_0001D960(o, 0xD);
    M1MobState *s = (M1MobState *)sub_0001D960(o, 5);
    float v;
    o->bodyFlags10 |= 0x4C5;
    o->drawFlagsC = (o->drawFlagsC & ~0xE0u) | 3;
    o->scale70[2] = 1.0f;
    o->scale70[1] = 1.0f;
    o->scale70[0] = 1.0f;
    o->scale70[3] = 1.0f;
    o->f124 = 0;
    sub_000F5D60(o, 1.0f, -80.0f, 21.0f, m1_launch27919C);
    sub_000F5DD0(o, 1.0f, 30.0f, m1_push2791B0);
    r2d_MoverSet(o, 1.0f, m1_moverA2791C0, m1_moverB2791D0);
    e->off18 = -15.0f;
    e->off1C = -30.0f;
    e->f14 = 0;
    e->onDetach24 = (void *)m1_cbDetach106020;
    e->onAttach28 = (void *)m1_cbAttach106140;
    s->anim74 = m1_animA319584;
    s->anim78 = m1_animB31958C;
    sub_000F3B70(o, 2);
    v = sub_00171D50(o->kind4, o->subKind8, 0);
    s->speed58 = v;
    s->speed54 = v;
    sub_000F3D10(o, s, 0);
}
