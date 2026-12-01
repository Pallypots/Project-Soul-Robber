/* Area m1, file 422: boss frame step. Names inferred. */
#include <stdint.h>
#include "m1_mob.h"

extern float m1_frameRate42C85C;
void r1_NodeShow(M1Mob *o);
void r2_SetComp5Mode(M1Mob *o, int mode);   /* regargs: o=ESI mode=EDI */
void sub_00108BB0(M1Mob *o);                /* regargs: o=EDI */
void sub_00108CF0(M1Mob *o);                /* regargs: o=EDI (inferred) */
void rfl_BossApplyDamage(M1Mob *o);         /* regargs: o=EDI */
void r2d_ObjDestroy(M1Mob *o);
void r4e_VecAdd4(float *d, const float *a, const float *b);

/* 0x0010A2F0: boss frame step: advance the loop time, then by phase: 0 show, part-5 mode 1,
   phase 2, flags 0x31; 2 run the state, the part updates and damage, then move by the
   velocity; 3 remove; 4 -> 5 -> 0. Clears the hit flag. Register inputs of the callees
   written as ordinary parameters. */
void m1_BossStep10A2F0(M1Mob *o)
{
    M1MobState *s;
    sub_0001D960(o, 0xD);
    s = (M1MobState *)sub_0001D960(o, 5);
    if (o == 0 || s == 0) return;
    s->time8C += m1_frameRate42C85C;
    switch (sub_000F3B50(o)) {
    case 0:
        r1_NodeShow(o);
        r2_SetComp5Mode(o, 1);
        sub_000F3B70(o, 2);
        sub_000F3B00(o, 0x31);
        break;
    case 2:
        sub_000F3CD0(o, s);
        sub_00108BB0(o);
        sub_00108CF0(o);
        rfl_BossApplyDamage(o);
        sub_000F3C40(o);
        r4e_VecAdd4(o->pos60, o->pos60, s->moveD8);
        o->pos60[3] = 1.0f;
        break;
    case 3:
        sub_00108BB0(o);
        r2d_ObjDestroy(o);
        break;
    case 4:
        sub_000F3B70(o, 5);
        break;
    case 5:
        sub_000F3B70(o, 0);
        break;
    }
    s->hitB0 = 0;
}
