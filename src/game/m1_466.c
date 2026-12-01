/* Area m1, file 466: wandering enemy set-up (0x00177500). Names inferred. */
#include <stdint.h>
#include "m1_aisetup.h"

extern const uint8_t m1_wanderTblA32B2BC[];      /* 0x0032B2BC */
extern const uint8_t m1_wanderTblB32B2E0[];      /* 0x0032B2E0 */
M1AiRigC *m1_WanderRig1764A0(void);
void  b16_EWorkFree(void);
void  m1_WanderAct176510(void);
void  m1_WanderMove1765C0(void);
void  m1_MoveApply145E10(void);
void  m1_HitReact176810(void);
int   sub_0001BC40(M1AiBody *o);
float rfl_TableValue(int kind, int sub, int v);
void  rbj_MatIdentity(float *m);
void  rbj_MatRotY(float *d, const float *s, float a);
void *m1_SpawnKindED630(int kind, int id, const float *pos, const float *rot, M1AiBody *owner);
void  sub_0018C450(void *e, M1AiBody *o, int a, int b);
float *sub_0001D0F0(M1AiBody *o, int joint);
void  m1_AiGoto113040(M1AiBody *o, M1AiHostC *h, int state);

typedef struct M1WanderJoint { uint8_t unk00[0xD4]; int32_t linkD4; } M1WanderJoint;
M1WanderJoint *m1_WanderJoint1D0F0(M1AiBody *o, int joint);

/* 0x00177500: set up the wandering enemy in start mode `mode`: take a rig (none: 0), install
   its hooks and tables, size 1, reach 6, its table height and ranges, copy its yaw into
   the rig and its matrix, flag it, spawn its companion effect once, move joint 2's link to
   the rig, then by mode: 0/2 start wandering (state 6), 1 and 4 start idle (state 0), 3/5
   wander alerted; modes 2 and 5 also mark it hidden, 1 and 4 mark it fixed. Returns 1. */
int m1_WanderSetup177500(M1AiBody *o, M1AiHostC *h, int mode)
{
    M1AiRigC *r = m1_WanderRig1764A0();
    M1AiRigC *rr;
    M1WanderJoint *j;
    void *e;
    uint32_t f;
    int st;
    h->rig278 = r;
    if (!r)
        return 0;
    h->tick27C = b16_EWorkFree;
    h->act280 = m1_WanderAct176510;
    h->move284 = m1_WanderMove1765C0;
    h->hit288 = m1_MoveApply145E10;
    h->tblA28C = m1_wanderTblA32B2BC;
    h->tblB290 = m1_wanderTblB32B2E0;
    h->end29C = m1_HitReact176810;
    o->scale70[2] = 1.0f;
    o->scale70[1] = 1.0f;
    o->scale70[0] = 1.0f;
    o->alpha7C = 1.0f;
    o->shadowD0 = sub_0001BC40(o);
    o->modeF0 = 2;
    o->modeF4 = 2;
    o->mode120 = 2;
    o->mode11C = 1;
    o->mode124 = 1;
    o->reachB0 = 6.0f;
    o->liftB4 = -30.0f;
    h->height270 = h->height274 = rfl_TableValue(o->kind04, o->sub08, 0);
    h->near28 = -14.0f;
    h->far2C = -27.0f;
    h->mode24 = 0x1e;
    r->yaw04 = o->rot50[1];
    r->range18 = 30.0f;
    rbj_MatIdentity(o->mat20);
    rbj_MatRotY(o->mat20, o->mat20, o->rot50[1]);
    o->flags10 |= 0x40;
    o->flags0C |= 0x100;
    h->flags4C |= 0x1000000;
    h->voice6C = -1;
    rr = h->rig278;
    if (!rr->buddy2C) {
        e = m1_SpawnKindED630(5, 0x10, 0, o->rot50, o);
        rr->buddy2C = e;
        if (e)
            sub_0018C450(e, o, 0x1e, rr->mode30);
    }
    j = m1_WanderJoint1D0F0(o, 2);
    r->link14 = j->linkD4;
    j->linkD4 = 0;
    switch (mode) {
    case 1:
        f = r->flags00 | 6;
        r->mode30 = 0;
        st = 0;
        goto go;
    case 2:
        r->flags00 |= 4;
    case 0:
        r->mode30 = 0;
        m1_AiGoto113040(o, h, 6);
        return 1;
    case 4:
        f = r->flags00 | 0xc06;
        st = 0;
        goto set1;
    case 5:
        r->flags00 |= 4;
    case 3:
        f = r->flags00 | 0xc00;
        st = 6;
    set1:
        r->mode30 = 1;
    go:
        r->flags00 = f;
        m1_AiGoto113040(o, h, st);
        break;
    }
    return 1;
}
