/* Area abc, file 9: player guard / counter state step (0x000C2FF0). Names inferred. */
#include "abc.h"

/* camera rig at *0x0042C8EC, the two fields read here */
typedef struct AbcRig9 {
    uint8_t unk000[0x384];
    float   v384[4];         /* +0x384 */
    uint8_t unk394[0x398 - 0x394];
    float   f398;            /* +0x398 */
} AbcRig9;

extern AbcRig9 *r2b_rig42C8EC;                       /* 0x0042C8EC */
void m1_SendActionC2AA0(int k, AbcPlayer *p, int v);  /* regargs k=EAX p=ECX */
void sub_000CCC50(AbcPlayer *p, int a);
void sub_000CFF90(AbcPlayer *p, int a, float f);
void sub_000D5620(int a);
int  sub_000CCD60(int pad, uint32_t key, int edge);
int  m1_ActionReady0C9CE0(AbcPlayer *p);
void sub_000C44E0(AbcPlayer *p);
void sub_000CA400(AbcPlayer *p);
void sub_000CB990(AbcPlayer *p, float f);
void sub_000CBC00(AbcPlayer *p);
void sub_000C5F80(AbcPlayer *p, AbcAction *act, int a);
void sub_000D45B0(void *rig, int a, int b, float f);
void m1_PlayerReset0C03E0(AbcPlayer *p);              /* regarg ESI */
void m1_FxOnHeld0BD670(AbcPlayer *p, int kind);       /* regargs p=EBX kind=EDI */
void m3_FlickCountCD070(AbcPlayer *p, int a);
int  m3_TgtProbeCACB0(AbcPlayer *p);
int  m3_CamProbeCAB90(void);
int  m1_PlayerRestart0CD750(AbcPlayer *p);
void m1_CounterBump0CD970(AbcPlayer *p, int a);
int  sub_00171AA0(AbcPlayer *p, int id);
void sub_000AA2E0(int a);
void sub_00019350(int a, float t);
void sub_001AD9F0(float *d, const float *a, const float *b); /* d = a - b */
float sub_00082D70(const float *v);                   /* length */
int  sub_001C7EE1(void);                              /* rand */
void sub_000BD4D0(AbcPlayer *p, int state);          /* abc_SetState */

/* 0x000C2FF0: one frame of the player's guard state. 0: guard pose (anim
   0x19, action 0x10, sound 0x2C); 1: held - on release attack (state 0x2A or
   0x2B, or a random one of them while flag 0x40 of +0xEC is up) or drop to
   2 (anim 0x1A, action 0x11); button 0xB or a cancel-able action jumps to 8.
   2/3: lowered guard; a probe hit gives 5; when the timer runs out and the
   player moved more than 0.2 from the camera mark (or after 28 frames) back
   off through 0x20. 4/5: hit while guarding (count +0x174, 10 or more hits
   use anim 0x1B) and back to 1 or, from 5, 8. 8-10: counter attack (action
   0x27, then aim reset and restart). 16/17 and 32: leave (anim 0x15). */
void abc_StateGuard(AbcPlayer *p)
{
    AbcRig9 *rig;
    float v[4];
    volatile int m;

    switch (p->stepE0) {
    case 0:
        p->flags150 = (p->flags150 & ~0x10000000u) | 0x20000000u;
        p->anim12C = 0x19;
        sub_000CCC50(p, 0);
        p->i174 = 0;
        m1_SendActionC2AA0(0x10, p, 0);
        sub_000494D0(0x2C, p->modelFD8->pos60, 1);
        sub_000CFF90(p, 1, 32.0f);
        sub_000D5620(1);
        p->timeE8 = 0.0f;
        p->stepE0++;
        break;
    case 1:
        p->iFA4 = 2;
        if (m1_ActionReady0C9CE0(p) < 0)
            goto back;
        if (abc_TimerDone(p)) {
            if (p->i18C == 0) {
                if (p->i204 != 0) {
                    if (p->i204 <= 0)
                        abc_SetState(p, 0x2A);
                    else
                        sub_000BD4D0(p, 0x2B);
                    return;
                }
            } else if (p->iEC & 0x40) {
                abc_SetState(p, (sub_001C7EE1() & 1) + 0x2A);
                return;
            }
            sub_000CCC50(p, 1);
            sub_000C44E0(p);
            m1_SendActionC2AA0(0x11, p, 0);
            p->anim12C = 0x1A;
            p->fE4 = 0.0f;
            p->timeE8 = 0.0f;
            p->stepE0++;
            break;
        }
        if (p->i18C != 0 && (p->iEC & 0x40))
            return;
        if ((sub_000CCD60(0, 0xB, 0) != 0 || (p->actEFC->flags10 & 0x800))
         && m1_ActionReady0C9CE0(p) >= 0) {
            sub_000C44E0(p);
            p->stepE0 = 8;
            return;
        }
        break;
    case 2:
        if ((sub_000CCD60(0, 0xB, 0) != 0 || (p->actEFC->flags10 & 0x800))
         && m1_ActionReady0C9CE0(p) >= 0) {
            sub_000C44E0(p);
            p->stepE0++;
            return;
        }
        /* fall through */
    case 3:
        m3_FlickCountCD070(p, 1);
        m1_FxOnHeld0BD670(p, 8);
        if (m3_TgtProbeCACB0(p) > 0 || m3_CamProbeCAB90() > 0) {
            p->iFA4 = 1;
            p->fE4 = 0.0f;
            p->timeE8 = 0.0f;
            p->stepE0 += 2;
            break;
        }
        if (!abc_TimerDone(p))
            break;
        rig = r2b_rig42C8EC;
        if (!(rig->f398 >= 1.0f) && p->iFA8 != 0)
            break;
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
        sub_001AD9F0(v, rig->v384, p->vF00);
        if (0.2f > sub_00082D70(v))
            goto back;
        if (m1_ActionReady0C9CE0(p) < 0)
            goto back;
        if (p->timeE8 > 28.0f)
            goto back;
        break;
    case 4:
    case 5:
        m3_FlickCountCD070(p, 1);
        m1_FxOnHeld0BD670(p, 8);
        if (!abc_TimerDone(p))
            break;
        m1_SendActionC2AA0(0xD, p, sub_00171AA0(p, 0xD));
        sub_000AA2E0(9);
        sub_00019350(0xA, 2.0f);
        sub_00019370(7, 120.0f);
        if (p->i290 == 0 && p->stepE0 != 5) {
            if (p->actEFC->kind04 == 9 && p->actEFC->i08 == 0) {
                sub_000494D0(0x2C, p->modelFD8->pos60, 1);
                p->stepE0 = 8;
                return;
            }
            goto leave;
        }
        p->i174 += p->i290;
        if (p->i174 >= 10)
            *(volatile int32_t *)&p->anim12C = 0x1B;
        else
            *(volatile int32_t *)&p->anim12C = 0x19;
        sub_000CB990(p, 8.0f);
        sub_000CBC00(p);
        m1_SendActionC2AA0(0x10, p, 0);
        p->fE4 = 0.0f;
        p->timeE8 = 0.0f;
        if (m1_ActionReady0C9CE0(p) <= 0)
            goto leave;
        sub_000494D0(0x2C, p->modelFD8->pos60, 1);
        m = ((p->stepE0 != 5) - 1) & 7;
        p->stepE0 = m + 1;              /* 1, or 8 when coming from 5 */
        break;
    case 8:
        if (m1_ActionReady0C9CE0(p) < 0)
            goto back;
        p->iFA4 = 2;
        if (abc_TimerDone(p) && p->timeE8 > 2.0f) {
            p->anim12C = 0x1C;
            p->timeE8 = 0.0f;
            p->stepE0++;
            sub_000CB990(p, 8.0f);
            sub_000C44E0(p);
            m1_SendActionC2AA0(0x27, p, 0);
        }
        break;
    case 9:
        if (p->timeE8 >= 20.0f) {
            if (p->actEFC)
                sub_000C5F80(p, p->actEFC, 1);
            sub_000CA400(p);
            sub_000D45B0(r2b_rig42C8EC, 0, 0, -1.0f);
            p->stepE0++;
        }
        break;
    case 10:
        if (abc_TimerDone(p)) {
            sub_000193C0();
            m1_PlayerReset0C03E0(p);
            break;
        }
        if (p->timeE8 >= 46.0f && m1_PlayerRestart0CD750(p) > 0)
            return;
        break;
    case 16:
        if (p->timeE8 > 4.0f) {
            if (p->actEFC)
                m1_SendActionC2AA0(0x1C, p, 0);
            sub_000CA400(p);
            p->anim12C = 0x15;
            p->stepE0++;
        }
        break;
    case 17:
        if (abc_TimerDone(p)) {
            sub_000193C0();
            m1_PlayerReset0C03E0(p);
        }
        sub_000D45B0(r2b_rig42C8EC, 0, 0, -1.0f);
        break;
    case 32:
        if (p->timeE8 > 4.0f) {
            if (p->actEFC)
                m1_SendActionC2AA0(0x1A, p, 0);
            p->anim12C = 0x15;
            sub_000CA400(p);
            p->stepE0 = 0x11;
        }
        break;
    }
    if (p->i18C == 0 && (p->iEC & 0x40))
        m1_CounterBump0CD970(p, 0);
    return;
back:
    p->anim12C = 0x16;
    p->timeE8 = 0.0f;
    p->stepE0 = 0x20;
    return;
leave:
    p->anim12C = 0x16;
    p->timeE8 = 0.0f;
    p->stepE0 = 0x10;
}
