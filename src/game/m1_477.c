/* Area m1, file 477: player finishing-move action (0xC0C90). Names inferred. */
#include "m1_player.h"

extern uint8_t r6e_obj420EC0[];
int  sub_000BC650(void *o);
void sub_000BC670(void *o);
void sub_000BC670p(void *o), sub_000BC670q(void *o), sub_000BC670r(void *o), sub_000BC670s(void *o);   /* 0xBC670 aliases: one per tail, as in the original */
void abc_SetState(M1Player *p, int st);
void sub_000CA400(M1Player *p);
int  sub_000C0BF0(M1Player *p);              /* regargs: p=EDI */
void sub_000CB990(M1Player *p, float t);
void m1_ClearWordsC44E0(M1Player *p);
void sub_000CD830(M1Player *p, int k);
void sub_000CD830p(M1Player *p, int k), sub_000CD830q(M1Player *p, int k), sub_000CD830r(M1Player *p, int k), sub_000CD830s(M1Player *p, int k);   /* 0xCD830 aliases */
void m1_PlayerReset0C03E0(M1Player *p);      /* regargs: p=ESI */
int  m1_ActReady0CF070(M1Player *p);
void sub_000CD430(M1Player *p, int k);
void sub_00019350(int a, float b);
void sub_000C9B40(M1Player *p, int k);
void sub_000CCC50(M1Player *p, int k);

/* 0xC0C90: phase 0 starts the move (animation 0x38, 4-frame blend); phase 1 waits for the
   animation (then a 2 s rumble, animation 0x39) or 7 frames; phase 2 after 24 frames reads
   the pressed command: 14 = state 0x28 with animation 0x13 or 0x30, 50 = reset and flag,
   46-49 = combo state, 36 = state 11, 5 = state 0x2C when allowed; otherwise reset when the
   animation is done, else channel 3. Then run slot totals. */
void m1_FinishMoveC0C90(M1Player *p) {
    volatile int le;   /* keeps the original setle/dec/and select (cl would use cmov) */
    switch (p->phase) {
    case 0:
        p->ctlFlags |= 0x400;
        p->animReq = 0x38;
        sub_000C9B40(p, 0);
        sub_000CB990(p, 4.0f);
        sub_000CCC50(p, 0);
        m1_ClearWordsC44E0(p);
        goto next;
    case 1:
        if (m1_ActReady0CF070(p)) {
            sub_00019350(8, 2.0f);
            p->animReq = 0x39;
            goto next;
        }
        if (!(p->phaseTime >= 7.0f))
            break;
        goto chan;
    case 2:
        if (!(p->phaseTime >= 24.0f))
            goto chan;
        switch (sub_000BC650(r6e_obj420EC0)) {
        case 14:
            abc_SetState(p, 0x28);
            p->stateFlags |= 0x20000000;
            sub_000CA400(p);
            p->phase = 8;
            le = sub_000C0BF0(p) <= 0;
            p->animReq = (le - 1 & 0x1D) + 0x13;
            sub_000CB990(p, 4.0f);
            m1_ClearWordsC44E0(p);
            sub_000BC670(r6e_obj420EC0);
            sub_000CD830(p, 0);
            return;
        case 50:
            m1_PlayerReset0C03E0(p);
            p->f1C0 = 0;
            p->stateFlags |= 0x80000000;
            sub_000BC670p(r6e_obj420EC0);
            sub_000CD830p(p, 0);
            return;
        case 46: case 47: case 48: case 49:
            m1_PlayerReset0C03E0(p);
            abc_SetState(p, p->comboStep + 0x13);
            sub_000BC670q(r6e_obj420EC0);
            sub_000CD830q(p, 0);
            return;
        case 36:
            m1_PlayerReset0C03E0(p);
            abc_SetState(p, 11);
            sub_000BC670r(r6e_obj420EC0);
            sub_000CD830r(p, 0);
            return;
        case 5:
            if (p->f204) {
                abc_SetState(p, 0x2C);
                return;
            }
            break;
        }
        if (m1_ActReady0CF070(p)) {
            m1_PlayerReset0C03E0(p);
            sub_000BC670s(r6e_obj420EC0);
            sub_000CD830s(p, 0);
            return;
        }
        sub_000CD430(p, 3);
        return;
    }
    goto done;
chan:
    sub_000CD430(p, 3);
    sub_000CD830(p, 0);
    return;
next:
    p->phase++;
    p->phaseTime = 0.0f;
done:
    sub_000CD830(p, 0);
}
