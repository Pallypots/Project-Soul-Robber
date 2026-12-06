/* Area abc, group 6: player state step (0x000BEA00). Names inferred. */
#include "abc.h"

void sub_000CFF90(AbcPlayer *p, int a, float f);
void sub_000AA2E0(int id);
void sub_00019350(int id, float t);

/* 0x000BEA00: a timed player move. Step 0 starts it (anim by state, lift
   the model 1), 1-3 keep the stored velocity, 8 and 9 play the follow-up,
   10 waits out the hold timer (then continues, or ends in state 10 when
   flagged 0x80000), 11 returns to state 0x1D, 7 or 1. While in steps 2-7
   a flag 0x400080 cuts straight to step 8. */
void abc_StateMove(AbcPlayer *p)
{
    int st;
    volatile int t;          /* keeps (state-0x1B)*3+0x67 unfolded */
    volatile uint32_t step;  /* keeps both range tests (0x19A7E0 precedent) */
    sub_000CFF90(p, 1, 2.0f);
    switch (p->stepE0) {
    case 0:
        p->anim12C = (p->stateD8 + 7) * 3;
        p->flags150 |= 0x2800A001;
        p->modelFD8->pos60[1] = p->modelFD8->pos60[1] - 1.0f;
        sub_000CEE40(1, 1);
        p->fD44 = 0.0f;
        p->timeE8 = 0.0f;
        p->stepE0++;
        break;
    case 1:
        p->vel110[0] = p->velD4C[0];
        p->vel110[1] = p->velD4C[1];
        p->vel110[2] = p->velD4C[2];
        sub_000AA2E0(0x12);
        p->stepE0++;
        return;
    case 2:
    case 3:
        p->vel110[0] = p->velD4C[0];
        p->vel110[1] = p->velD4C[1];
        p->vel110[2] = p->velD4C[2];
        break;
    case 8:
        sub_000AA2E0(0x12);
        sub_00019350(0xE, 4.0f);
        t = p->stateD8 - 0x1B;
        p->anim12C = t * 3 + 0x67;
        p->stepE0++;
        break;
    case 9:
        if (abc_TimerDone(p)) {
            p->stepE0++;
            p->vel110[2] = 0.0f;
            p->vel110[0] = 0.0f;
        }
        break;
    case 10:
        if (!(0.0f >= p->fD44)) {
            p->fD44 = p->fD44 - abc_frameUnits;
            break;
        }
        p->fD44 = 0.0f;
        if (!(p->flags150 & 0x80000)) {
            p->flags150 &= ~8u;
            sub_000CEE40(0, 0);
            p->anim12C = p->stateD8 + 0x50;
            p->stepE0++;
            break;
        }
        sub_000193C0();
        if (p->modeD4 == 1) sub_00019370(4, 600.0f);
        sub_000AA2E0(0x11);
        abc_SetState(p, 10);
        p->stepE0 = 4;
        return;
    case 11:
        if (abc_TimerDone(p)) {
            sub_000CA600(p);
            sub_000CFF90(p, 1, 20.0f);
            if (p->flags150 & 0x10000) {
                st = 0x1D;
            } else {
                p->flags150 &= 0xFFFF5FFF;
                p->anim12C = 0;
                st = abc_IsActive(p) > 0 ? 7 : 1;
            }
            abc_SetState(p, st);
        }
        break;
    }
    step = p->stepE0;
    if (step > 1 && step < 8 && (p->flags150 & 0x400080)) {
        p->flags150 |= 8;
        p->vel110[2] = 0.0f;
        p->vel110[1] = 0.0f;
        p->vel110[0] = 0.0f;
        p->stepE0 = 8;
    }
}
