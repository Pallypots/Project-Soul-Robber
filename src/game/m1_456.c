/* Area m1, file 456: enemy AI set-up (0x001453B0). Names inferred. */
#include <stdint.h>
#include "m1_aisetup.h"

extern const uint8_t m1_aiHits31DAC0[];          /* 0x0031DAC0 */
extern const uint8_t m1_aiTblA31DAC8[];          /* 0x0031DAC8 */
extern const uint8_t m1_aiTblB31DB30[];          /* 0x0031DB30 */
extern const uint8_t m1_aiTblC31DB98[];          /* 0x0031DB98 */
extern const uint8_t m1_aiMovesBig31DA78[];      /* 0x0031DA78 */
extern const uint8_t m1_aiMoves31D580[];         /* 0x0031D580 */
void  m1_AiTick1421C0(void);
void  sub_00137C70(void);
void  m1_AiStep1423E0(void);
void  m1_AiEnd143850(void);
void  m1_AiHook142440(void);
void  sub_00113E90(M1AiBody *o, M1AiHost *h, const void *hits);
void  r2d_HookAttach(M1AiBody *o, M1AiHost *h, int v);
float rfl_TableValue(int kind, int sub, int v);
int   sub_0001BC40(M1AiBody *o);
void  m1_SpawnBuddy142270(M1AiBody *o, M1AiHost *h);

/* 0x001453B0: install this enemy's AI hooks and tables, attach its hit list, flag it,
   clear body flag 5, take its height from the table, pick the move set (the big one for
   sub-kind 16), scale it (1.2 for sub-kind 2), derive the rig and reach values from the
   scale, set the default modes and spawn its companion. regargs: o=ESI, h=EDI. */
void m1_AiSetup1453B0(M1AiBody *o, M1AiHost *h)
{
    M1AiRig *r = h->rig278;
    float s;
    float v;
    int k;
    h->tick27C = m1_AiTick1421C0;
    h->hit288 = sub_00137C70;
    h->step298 = m1_AiStep1423E0;
    h->end29C = m1_AiEnd143850;
    h->tblA28C = m1_aiTblA31DAC8;
    h->tblB290 = m1_aiTblB31DB30;
    h->tblC294 = m1_aiTblC31DB98;
    h->hook40 = m1_AiHook142440;
    sub_00113E90(o, h, m1_aiHits31DAC0);
    r2d_HookAttach(o, h, 0x11);
    h->flags4C |= 0x1000018;
    o->flags10 &= ~0x20;
    h->height270 = h->height274 = rfl_TableValue(o->kind04, o->sub08, 0);
    h->moves30 = o->sub08 == 0x10 ? m1_aiMovesBig31DA78 : m1_aiMoves31D580;
    s = 1.2f;
    if (o->sub08 != 2)
        s = 1.0f;
    o->scale70[2] = s;
    o->scale70[1] = s;
    o->scale70[0] = s;
    o->alpha7C = 1.0f;
    r->joint08 = 0xf;
    r->joint0C = 0x11;
    r->lift10 = o->scale70[0] * -3.0f;
    h->mode24 = 2;
    h->near28 = o->scale70[0] * -15.0f;
    h->far2C = o->scale70[0] * -25.0f;
    o->mode124 = 2;
    k = sub_0001BC40(o);
    o->reachB0 = o->scale70[0] * 6.5f;
    o->senseE8 = o->scale70[0] * 10.0f;
    v = o->scale70[0] * -15.0f;
    o->lookD8[1] = v;
    o->ptF8[1] = v;
    o->shadowD0 = k;
    o->modeF0 = 2;
    o->modeF4 = 2;
    o->mode118 = 2;
    o->mode11C = 1;
    o->mode120 = 2;
    h->rig278->range14 = 100.0f;
    h->rig278->time18 = 0.0f;
    h->rig278->count1C = 0;
    m1_SpawnBuddy142270(o, h);
}
