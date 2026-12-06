/* Area abc, group 7: player charge state (0x000C2510). Names inferred. */
#include "abc.h"

void  m1_LockNearest0C2420(AbcPlayer *p);      /* regarg EDI */
void  sub_000CB990(AbcPlayer *p, float f);
void  sub_000CFF90(AbcPlayer *p, int a, float f);
int   sub_000D08F0(AbcPlayer *p, int a);
void  sub_000C57C0(AbcPlayer *p);
int   sub_000CCD60(int pad, uint32_t key, int edge);
int   sub_000CCB00(AbcPlayer *p);
void  sub_000AA2E0(int id);
void *abc_FxDrop0D00A0(AbcPlayer *p, void *fx);
void  abc_ClearEC(void);
void  m1_RingClear0BC5F0(void *ring);
extern uint8_t abc_ring420EC0[];               /* 0x00420EC0 */

/* 0x000C2510: hold still and charge: step 0 starts (anim 0x210), 4 waits
   and lights the charge effect (a fallback effect 0x43 when not allowed),
   5 keeps charging while the button is held (pulsing every 5 s, anim
   0x211/0x214 by stick), then 16 drops the effect after 10 s and returns
   to state 1 or 6. */
void abc_StateCharge(AbcPlayer *p)
{
    int k;
    volatile int r;   /* keeps both range tests (0x19A7E0 precedent) */
    if ((uint32_t)p->stepE0 >= 5) m1_LockNearest0C2420(p);
    p->vel110[2] = 0.0f;
    p->vel110[1] = 0.0f;
    p->vel110[0] = 0.0f;
    switch (p->stepE0) {
    case 0:
        p->flags150 |= 0x8000001;
        p->timeE8 = 0.0f;
        sub_000CB990(p, 4.0f);
        p->fx608 = 0;
        sub_000CFF90(p, 1, 9.0f);
        p->anim12C = 0x210;
        p->stepE0 = 4;
        return;
    case 4:
        if (!abc_TimerDone(p)) return;
        if (p->fx608 == 0) {
            k = p->iD74 + 0x16;
            if (sub_000D08F0(p, 1) < 0) {
                p->fx608 = abc_PlayerD0030(p, 0x43);
                sub_000494D0(0x5E, p->modelFD8->pos60, 0);
            } else {
                p->fx608 = abc_PlayerD0030(p, k);
                sub_000C57C0(p);
                p->fD98 = p->fD98 + abc_frameUnits;
                if (p->sfx5F0 < 0)
                    p->sfx5F0 = sub_000494D0(0x32, p->modelFD8->pos60, 1);
            }
        }
        p->anim12C = 0x211;
        p->timeE8 = 10.0f;
        p->i158 = 1;
        p->stepE0++;
        return;
    case 5:
        if (sub_000CCD60(0, 0, 1) && sub_000D08F0(p, 1) >= 0) {
            if (p->timeE8 >= 5.0f) {
                sub_000C57C0(p);
                sub_000AA2E0(10);
                p->fD98 = p->fD98 + abc_frameUnits;
                p->timeE8 = 0.0f;
            }
            r = sub_000CCB00(p);
            if (r == 0) { p->anim12C = 0x211; return; }
            if (r <= 0) return;
            if (r > 2) return;
            p->anim12C = 0x214;
            return;
        }
        p->anim12C = 0x212;
        p->timeE8 = 0.0f;
        p->i158 = 0;
        p->stepE0 = 0x10;
        return;
    case 0x10:
        if (p->timeE8 >= 10.0f) {
            if (p->fx608) p->fx608 = abc_FxDrop0D00A0(p, p->fx608);
            if (p->sfx5F0 >= 0) {
                sub_00048250(p->sfx5F0);
                p->sfx5F0 = -1;
            }
        }
        if (abc_TimerDone(p)) {
            abc_ClearEC();
            m1_RingClear0BC5F0(abc_ring420EC0);
            if (abc_IsActive(p) > 0) abc_SetState(p, 1);
            else abc_SetState(p, 6);
        }
        return;
    }
}
