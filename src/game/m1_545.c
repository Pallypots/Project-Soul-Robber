/* Area m1, file 545: player charge/hold action (0xC1BB0). Names inferred. */
#include <stdint.h>
#include "m1_player.h"

extern float   r3_frameUnits;         /* 0x0042C858 */
extern uint8_t abc_ring420EC0[];

void  sub_000CB990(M1Player *p, float t);
void  m1_ActStart0C1A90(M1Player *p);          /* regargs: p=EAX */
void  m1_LinkFromBone0C1B10(M1Player *p);      /* regargs: p=ESI */
void  sub_000193C0(void);
void  sub_00019370(int id, float t);
void  sub_000D0530(M1Player *p, int a, int b);
void  sub_000D0560(M1Player *p, int anim, int c);
void  sub_000AA2E0(int a);
int   m1_ActReady0CF070(M1Player *p);
int   m1_PadKeyCCD60(int pad, int mask, int edge);
int   m1_ActCanAct0CC970(M1Player *p);
int   m1_PadDispatch0CD660(M1Player *p);
void  sub_000BC5D0(void);
void  m1_RingClear0BC5F0(void *ring);
void  sub_000BD4D0(M1Player *p, int st);
void  sub_000CFA20(M1Player *p);
int   Stats_Get(M1Player *p, int k);
void  m1_FxMake0D0030(M1Player *p, int k);

/* 0x000C1BB0: steps of the hold-to-charge action (+0xE0): 0 start, 4 wait to recover,
   5 wait for the button (or dispatch the pad), 8/9 count the hold time while the button is
   down and fire after 18 or 25 frames, 0x20 fire, 0x21-0x23 finish. */
void m1_ChargeStepC1BB0(M1Player *p)
{
    p->vel110[2] = 0.0f;
    p->vel110[1] = 0.0f;
    p->vel110[0] = 0.0f;
    switch (p->phase) {
    case 0:
        p->stateFlags |= 0x28000001;
        p->timerF0 = -1.0f;
        p->phaseTime = 0.0f;
        sub_000CB990(p, 4.0f);
        m1_ActStart0C1A90(p);
        if (p->modeD8C != 3) {
            p->animReq = 0x316;
            p->phase = 8;
        } else {
            sub_000193C0();
            if (p->mode == 1)
                sub_00019370(0xC, 60.0f);
            p->animReq = 0x31A;
            p->phase = 0x20;
        }
        sub_000D0530(p, 1, 3);
        sub_000D0560(p, p->animReq, 3);
        sub_000AA2E0(2);
        return;
    case 4:
        if (!m1_ActReady0CF070(p))
            return;
        p->phase++;
        goto anim313;
    case 5:
        if (m1_PadKeyCCD60(0, 0, 0)) {
            if (m1_ActCanAct0CC970(p) < 0)
                return;
            m1_ActStart0C1A90(p);
            if (p->modeD8C != 3) {
                sub_000CB990(p, 4.0f);
                p->phase = 8;
                return;
            }
            sub_000193C0();
            if (p->mode == 1)
                sub_00019370(5, 60.0f);
            p->phase = 0x20;
            return;
        }
        switch (m1_PadDispatch0CD660(p)) {
        case 0:
            sub_000D0560(p, 0, 3);
            sub_000BC5D0();
            m1_RingClear0BC5F0(abc_ring420EC0);
            sub_000BD4D0(p, 2);
            return;
        case 1:
            sub_000D0560(p, 0, 3);
            sub_000BC5D0();
            m1_RingClear0BC5F0(abc_ring420EC0);
            p->f1C0 = 0;
            m1_RingClear0BC5F0(abc_ring420EC0);
            return;
        case 2:
            sub_000D0560(p, 0, 3);
            sub_000BC5D0();
            m1_RingClear0BC5F0(abc_ring420EC0);
            sub_000BD4D0(p, p->comboStep + 0x13);
            return;
        case 3:
            sub_000D0560(p, 0, 3);
            sub_000BC5D0();
            m1_RingClear0BC5F0(abc_ring420EC0);
            sub_000BD4D0(p, 0xB);
            return;
        }
        return;
    case 8:
        if (m1_PadKeyCCD60(0, 0, 1)) {
            if (p->timerF0 >= 0.0f)
                p->timerF0 = p->timerF0 + r3_frameUnits;
        } else if (p->timerF0 >= 0.0f) {
            p->holdFrames188 = (int)p->timerF0;
            p->timerF0 = -1.0f;
        }
        /* fall through */
    case 0x20:
        if (p->phaseTime >= 18.0f) {
            m1_LinkFromBone0C1B10(p);
            p->phase++;
        }
        return;
    case 9:
        if (m1_PadKeyCCD60(0, 0, 1)) {
            if (p->timerF0 >= 0.0f)
                p->timerF0 = p->timerF0 + r3_frameUnits;
        } else if (p->timerF0 >= 0.0f) {
            p->holdFrames188 = (int)p->timerF0;
            p->timerF0 = -1.0f;
        }
        if (p->phaseTime >= 25.0f && p->timerF0 >= 0.0f) {
            p->holdFrames188 = (int)p->timerF0;
            p->timerF0 = -1.0f;
        }
        /* fall through */
    case 0x23:
        if (!m1_ActReady0CF070(p))
            return;
        p->ctlFlags &= ~0x40u;
        p->phase = 5;
    anim313:
        p->animReq = 0x313;
        sub_000D0560(p, 0x313, 3);
        return;
    case 0x21:
        if (!m1_ActReady0CF070(p))
            return;
        sub_000193C0();
        sub_000CFA20(p);
        m1_FxMake0D0030(p, Stats_Get(p, 0xB) + 0x3F);
        p->phase++;
        p->animReq = 0x318;
        p->phaseTime = 0.0f;
        return;
    case 0x22:
        if (p->phaseTime >= 8.0f) {
            p->animReq = 0x319;
            p->phase = 0x23;
        }
        return;
    }
}
