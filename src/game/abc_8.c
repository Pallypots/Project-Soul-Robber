/* Area abc, file 8: the player's per-frame update. Names inferred. */
#include <xmmintrin.h>
#include "abc.h"

extern uint32_t abc_pad42CA34, abc_pad42CA38;
extern float    abc_camYaw420EB0;
void sub_000CC2A0(AbcPlayer *p);
void sub_000C6850(AbcPlayer *p);
void sub_000CC360(AbcPlayer *p);
void sub_000CC9E0(AbcPlayer *p);
void sub_000C4600(AbcPlayer *p);
void sub_000D0D30(AbcPlayer *p);
void sub_000C9790(void);
void m1_ValidateAimC6B90(AbcPlayer *p);
void ac0_Xforms_Step(void);
void sub_000C9980(void);
int  sub_0019BE60(int k);
void r2d_PlayerCheckFall(AbcPlayer *p);
void m1_InputStepCDA50(AbcPlayer *p, uint32_t a, uint32_t b);
void r2d_PlayerPulse(AbcPlayer *p);
void r2d_PlayerPulseB(AbcPlayer *p);                  /* 0x0D0A50 */
void sub_000C2A40(AbcPlayer *p);
void sub_000CCB30(AbcPlayer *p);
void sub_000CC920(AbcPlayer *p);
void sub_000D05B0(AbcPlayer *p);
void sub_000D0850(AbcPlayer *p);
void sub_000D2C40(AbcPlayer *p);
void sub_000243B0(int a, int b);
void sub_00023D80(int a, int b);
void sub_000CBD10(AbcPlayer *p);
void sub_000CA010(AbcPlayer *p);
void sub_000CA340(AbcPlayer *p);
void sub_000D1F90(AbcPlayer *p);
void sub_000D2090(AbcPlayer *p);
void sub_000CBA30(AbcPlayer *p);

/* 0x000D2F60: one frame of the player: the pre-update steps, two timers capped at 1000, the flag-0x1000 countdown
   (or busy) trigger, the transform steps, the 0xD2C timer; when free (no flags 0x82006, mode not 2/4/5, buttons 0x4101
   up) the root-motion velocity, fall check and the pad input, otherwise (root motion only in modes 4/5) the fall
   check, camera yaw reset and the pad input gated by buttons 0x4000/0x101; then the later steps, the mode-0 sound
   cue and the post-update steps. */
void abc_PlayerFrame(AbcPlayer *p)
{
    int m;
    uint32_t a;
    sub_000CC2A0(p);
    sub_000C6850(p);
    sub_000CC360(p);
    sub_000CC9E0(p);
    sub_000C4600(p);
    p->timeE8 = abc_frameUnits + p->timeE8;
    if (p->timeE8 > 1000.0f)
        p->timeE8 = 1000.0f;
    p->fE4 = p->fE4 + abc_frameUnits;
    if (p->fE4 > 1000.0f)
        p->fE4 = 1000.0f;
    if (p->i164 <= 0 && (p->flags150 & 0x1000)) {
        if (p->busy1B8 != 0 || (p->f168 -= abc_frameUnits, _mm_comigt_ss(_mm_setzero_ps(), _mm_load_ss(&p->f168))))
            sub_000D0D30(p);
    }
    sub_000C9790();
    m1_ValidateAimC6B90(p);
    ac0_Xforms_Step();
    sub_000C9980();
    if (p->iD2C) {
        p->fD30 -= abc_frameUnits;
        if (0.0f > p->fD30) {
            p->iD2C = 0;
            p->fD30 = 0.0f;
        }
    }
    if (!(p->flags150 & 0x82006) && (m = p->modeD4) != 2 && m != 4 && m != 5 && !sub_0019BE60(0x4101)) {
        p->vel110[0] = p->modelFD8->root34->dx70 / abc_frameUnits;
        p->vel110[2] = p->modelFD8->root34->dz78 / abc_frameUnits;
        r2d_PlayerCheckFall(p);
        m1_InputStepCDA50(p, abc_pad42CA38, abc_pad42CA34);
        r2d_PlayerPulseB(p);
    } else {
        m = p->modeD4;
        if (m == 4 || m == 5) {
            p->vel110[0] = p->modelFD8->root34->dx70 / abc_frameUnits;
            p->vel110[2] = p->modelFD8->root34->dz78 / abc_frameUnits;
        }
        r2d_PlayerCheckFall(p);
        abc_camYaw420EB0 = 0.0f;
        if (sub_0019BE60(0x4000) && !sub_0019BE60(0x101) && !(p->flags150 & 0x82006) && (m = p->modeD4) != 2
                && m != 4 && m != 5)
            a = abc_pad42CA34;
        else
            a = 0;
        m1_InputStepCDA50(p, 0, a);
        r2d_PlayerPulse(p);
    }
    if (!(p->flags150 & 4) && !sub_0019BE60(0x100))
        sub_000C2A40(p);
    sub_000CCB30(p);
    sub_000CC920(p);
    sub_000D05B0(p);
    sub_000D0850(p);
    sub_000D2C40(p);
    if (p->modeD4 == 0 && p->iEC != 0) {
        sub_000243B0(1, p->busy1B8);
        sub_00023D80(1, 0x78);
    }
    sub_000CBD10(p);
    sub_000CA010(p);
    sub_000CA340(p);
    sub_000D1F90(p);
    sub_000D2090(p);
    sub_000CBA30(p);
}
