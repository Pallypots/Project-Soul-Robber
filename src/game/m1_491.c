/* Area m1, file 491: enemy set-up with its blocks in registers (0x0011DD70). Names inferred. */
#include <stdint.h>
#include "m1_aisetup.h"

extern const uint8_t m1_aiHits31DAC0[];          /* 0x0031DAC0 */
extern const uint8_t m1_tblA31AFD0[];            /* 0x0031AFD0 */
extern const uint8_t m1_tblB31B038[];            /* 0x0031B038 */
extern const uint8_t m1_tblC31B09C[];            /* 0x0031B09C */
extern const uint8_t m1_moves31A998[];           /* 0x0031A998 */
extern const uint8_t m1_moves31AF60[];           /* 0x0031AF60 sub-type 4 */
void  m1_RigCleanup119F30(void);
void  sub_00137C70(void);
void  m1_PartnerTimers11B210(void);
void  sub_0011B2F0(void);
void  b3b_Lookup142440(void);
void  m1_AiLinkInit113E90(M1AiBody *o, M1AiHostF *h, const void *hits);
void  r2d_HookAttach(M1AiBody *o, M1AiHostF *h, int v);
float rfl_TableValue(int kind, int sub, int v);
int   sub_0001BC40(M1AiBody *o);
void *aec_ListFind(int kind, int sub);
void  m1_SpawnBuddy142270(M1AiBody *o, M1AiHostF *h);
void  r1b_RecSyncVisible(void *r);

/* 0x0011DD70: set up the enemy: callbacks, state tables and hook, hit links and
   hook 0x11, table health, its move set (another for sub-type 4), size 1.4, joints
   15/17, reach, ranges and modes; sub-types 3 and 4 look for their buddy record
   (2, 4 or 3) and get a 20 buddy range when found; flag, spawn the buddy, show it.
   regargs: o=ESI h=EDI */
void m1_EnemySetup11DD70(M1AiBody *o, M1AiHostF *h)
{
    M1AiRigF *r = h->rig278;
    float v;
    int k;

    h->tick27C = m1_RigCleanup119F30;
    h->hit288 = sub_00137C70;
    h->step298 = m1_PartnerTimers11B210;
    h->end29C = sub_0011B2F0;
    h->tblA28C = m1_tblA31AFD0;
    h->tblB290 = m1_tblB31B038;
    h->tblC294 = m1_tblC31B09C;
    h->hook40 = b3b_Lookup142440;
    m1_AiLinkInit113E90(o, h, m1_aiHits31DAC0);
    r2d_HookAttach(o, h, 0x11);
    h->flags4C |= 0x1000018;
    o->flags10 &= ~0x20u;
    h->height274 = h->height270 = rfl_TableValue(o->kind04, o->sub08, 0);
    h->moves30 = m1_moves31A998;
    if (o->sub08 == 4)
        h->moves30 = m1_moves31AF60;
    o->scale70[2] = 1.4f;
    o->scale70[1] = 1.4f;
    o->scale70[0] = 1.4f;
    o->alpha7C = 1.0f;
    r->lift10 = -4.2f;
    r->joint08 = 0xF;
    r->joint0C = 0x11;
    h->near28 = -21.0f;
    h->mode24 = 2;
    h->far2C = -35.0f;
    o->mode124 = 2;
    o->shadowD0 = sub_0001BC40(o);
    o->reachB0 = 9.0999994f;   /* 0x41119999, one ulp under 9.1 */
    o->senseE8 = 14.0f;
    o->lookD8[1] = -21.0f;
    o->ptF8[1] = -21.0f;
    o->modeF0 = 2;
    o->modeF4 = 2;
    o->mode118 = 2;
    o->mode11C = 1;
    o->mode120 = 2;
    r->range14 = 100.0f;
    r->count24 = 0;
    r->count28 = 0;
    r->time18 = 0.0f;
    r->time30 = 0.0f;
    v = 0.0f;
    switch (o->sub08) {
    case 3:
        k = 4;
        goto find;
    case 4:
        k = 3;
    find:
        if (aec_ListFind(2, k)) {
            r->flags04 |= 8;
            v = 20.0f;
        } else {
            v = 0.0f;
        }
        break;
    }
    r->buddy2C = v;
    o->flags10 |= 0x80;
    m1_SpawnBuddy142270(o, h);
    r1b_RecSyncVisible(h->rig278->rec20);
}
