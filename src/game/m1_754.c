/* Area m1, file 754: enemy wait states (0x001391B0, 0x00139270). Names inferred. */
#include <stdint.h>

typedef struct M1Ao754 { uint8_t _0[0x30]; int32_t id30; uint8_t _34[0x60 - 0x34]; float pos60[4]; } M1Ao754;
typedef struct M1As754 { uint8_t _0[0x58]; int32_t step58; uint8_t _5c[0x74 - 0x5C]; float hp74; } M1As754;

extern uint8_t *g_playerObj;
int   sub_00087500(void);
float sub_001B2770(const float *a, const float *b);
void  m1_AiGoto113040(M1Ao754 *o, M1As754 *s, int st);
void  sub_00113090(M1Ao754 *o, M1As754 *s, int st);
int   sub_000833E0(int id);
int   aab_Rand(void);

/* 0x001391B0: give up (state 9) when 0x87500 is set, out of health or within 15 units
   of Jack. Step 0 waits for the motion to end, then half the time moves to step 1
   (motion 0) or starts state 0x20; step 1 waits again and starts state 0x20. */
void m1_WaitStep1391B0(M1Ao754 *o, M1As754 *s)
{
    if (sub_00087500() || 0.0f >= s->hp74 || 15.0f >= sub_001B2770(o->pos60, g_playerObj + 0x60))
        m1_AiGoto113040(o, s, 9);
    switch (s->step58) {
    case 0:
        if (sub_000833E0(o->id30)) {
            if (aab_Rand() % 2 < 1) {
                sub_00113090(o, s, 0x20);
                s->step58 = 0;
            } else {
                sub_00113090(o, s, 0);
                s->step58++;
            }
        }
        break;
    case 1:
        if (sub_000833E0(o->id30)) {
            sub_00113090(o, s, 0x20);
            s->step58 = 0;
        }
        break;
    }
}

/* 0x00139270: twin of 0x1391B0 with states 0x41 (from either step) and 0x16 (step 0). */
void m1_WaitStep139270(M1Ao754 *o, M1As754 *s)
{
    if (sub_00087500() || 0.0f >= s->hp74 || 15.0f >= sub_001B2770(o->pos60, g_playerObj + 0x60))
        m1_AiGoto113040(o, s, 9);
    switch (s->step58) {
    case 0:
        if (sub_000833E0(o->id30)) {
            if (aab_Rand() % 2 < 1) {
                sub_00113090(o, s, 0x41);
                s->step58 = 0;
            } else {
                sub_00113090(o, s, 0x16);
                s->step58++;
            }
        }
        break;
    case 1:
        if (sub_000833E0(o->id30)) {
            sub_00113090(o, s, 0x41);
            s->step58 = 0;
        }
        break;
    }
}
