/* Area abc, group 5: player state step (0x000C3EF0). Names inferred. */
#include "abc.h"

void m1_SendActionC2AA0(int k, AbcPlayer *p, int v);  /* regargs k=EAX p=ECX */
void sub_000CCC50(AbcPlayer *p, int a);
void sub_000CFF90(AbcPlayer *p, int a, float f);
void sub_000D5620(int a);
int  sub_000CCD60(int pad, uint32_t key, int edge);
int  m1_ActionReady0C9CE0(AbcPlayer *p);
void sub_000C44E0(AbcPlayer *p);
int  sub_000CCB00(AbcPlayer *p);
void sub_000D5650(void);
void sub_000CA400(AbcPlayer *p);
void sub_000CB990(AbcPlayer *p, float f);
void sub_000C5F80(AbcPlayer *p, void *act, int a);
void sub_000D45B0(void *rig, int a, int b, float f);
void m1_PlayerReset0C03E0(AbcPlayer *p);              /* regarg ESI */
extern void *r2b_rig42C8EC;                          /* 0x0042C8EC */

/* 0x000C3EF0: a scripted player sequence. Step 0 starts it (anim 0x1B,
   sound 0x2C at Jack), 1 waits and enters anim 0x22, 2 reads the pad
   (0xB: jump to 16, 0xC or not ready: give up to step 8), 8 stops the
   action, 16/17 wind down after 24 s, 9 and 18 return to state 1. */
void abc_StateScript(AbcPlayer *p)
{
    volatile int r;   /* keeps both range tests (0x19A7E0 precedent) */
    switch (p->stepE0) {
    case 0:
        p->flags150 &= 0xCFFFFFFF;
        p->anim12C = 0x1B;
        sub_000CCC50(p, 0);
        m1_SendActionC2AA0(0x10, p, 0);
        sub_000494D0(0x2C, p->modelFD8->pos60, 1);
        sub_000CFF90(p, 1, 32.0f);
        sub_000D5620(1);
        p->stepE0++;
        break;
    case 1:
        if (!abc_TimerDone(p)) break;
        m1_SendActionC2AA0(0x28, p, 0);
        p->flags150 &= ~0x20000000u;
        p->iFA4 = 2;
        p->anim12C = 0x22;
        p->f10C = 10.0f;
        p->stepE0++;
        break;
    case 2:
        if (sub_000CCD60(0, 0xC, 0) == 0 && m1_ActionReady0C9CE0(p) >= 0) {
            if (sub_000CCD60(0, 0xB, 0)) {
                sub_000C44E0(p);
                p->anim12C = 0x24;
                p->timeE8 = 0.0f;
                p->stepE0 = 0x10;
                break;
            }
            r = sub_000CCB00(p);
            if (r == 0) { p->anim12C = 0x22; break; }
            if (r <= 0) break;
            if (r > 2) break;
            p->anim12C = 0x23;
            break;
        }
        sub_000D5650();
        p->anim12C = 0x25;
        p->stepE0 = 8;
        break;
    case 8:
        if (p->actEFC) m1_SendActionC2AA0(0x1A, p, 0);
        sub_000CA400(p);
        p->stepE0++;
        break;
    case 0x10:
        sub_000CB990(p, 4.0f);
        sub_000C44E0(p);
        p->stepE0++;
        break;
    case 0x11:
        if (p->timeE8 >= 24.0f) {
            if (p->actEFC) sub_000C5F80(p, p->actEFC, 1);
            sub_000CA400(p);
            sub_000D45B0(r2b_rig42C8EC, 0, 0, -1.0f);
            p->stepE0++;
        }
        break;
    case 9:
    case 0x12:
        if (abc_TimerDone(p)) {
            m1_PlayerReset0C03E0(p);
            abc_SetState(p, 1);
        }
        break;
    }
}
