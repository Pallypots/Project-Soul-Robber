/* Area r1f, file 18: timed intro sequence step (0x000403A0). Names inferred.
   Steps a short fade-in / wait / sound / count-down sequence one state per
   call; a button press (bit 0x800) skips straight to the end state 0xF0. In
   state 0xF0 any button records the bonus for the previous room and fades
   out, and state 0xF1 hands over to menu step 4 when the fade is done. */
#include "r1f.h"
#include <xmmintrin.h>

extern int32_t  r1k_g3DF1F0;           /* 0x003DF1F0 sequence state */
extern int32_t  r1k_g3DF1F4;           /* 0x003DF1F4 */
extern float    r1f_seqTime3DF200;     /* 0x003DF200 state timer */
extern uint8_t  r1f_seqFade3DF204[8];  /* 0x003DF204 fade levels (0x80 = full) */
extern int32_t  r1f_seqLabel3DF2E4;    /* 0x003DF2E4 shown value */
extern int32_t  r1f_g3DF2E8;           /* 0x003DF2E8 value at the start */
extern int32_t  r1f_g3DF2EC;           /* 0x003DF2EC value at the end */
extern int32_t  r1f_snd3DF210;         /* 0x003DF210 sound handle, -1 = none */
extern int32_t  a30_g3DF9BC;           /* 0x003DF9BC previous room */
extern uint32_t r1f_bonus413430;       /* 0x00413430 bonus rooms seen */
uint32_t sub_0004ECE0(int pad);
void     sub_00072EB0(void *obj, int a);
void     r1f_FadeStart72EE0(void *obj, int a, float t, int b);
void     r1f_FadeSet72F30(void *obj, int a, float t, int b, int c);
int32_t  r1f_SndStart48B20(int id, int a);
int      r1f_SndBusy482B0(int h);
void     r1f_SndStop48330(int h, int a);
void     r1f_Op19D8A0(int a);
void     r1f_StreamStop47BF0(int ms);

void r1f_SeqStep0403A0(void)
{
    volatile uint32_t v;               /* unsigned converts keep test+jge */
    uint32_t pad;
#define F ((volatile uint8_t *)r1f_seqFade3DF204)   /* byte stores stay apart */
    int32_t end;

    sub_0004ECD0(0);
    pad = sub_0004ECE0(0);
    sub_0004ECF0(0);
    sub_0004ED00(0);
    pad |= sub_0004ED20(0);
    sub_0004ED40(0);
    switch (r1k_g3DF1F0) {
    case 0:
        sub_00072EB0(a4c_obj428F40, 0);
        r1f_FadeStart72EE0(a4c_obj428F40, 1, 8.0f, 2);
        r1k_g3DF1F0++;
        goto tail;
    case 1:
        if (sub_00072FA0(a4c_obj428F40) == 0) {
            r1f_seqTime3DF200 = 30.0f;
            r1k_g3DF1F0++;
        }
        goto tail;
    case 2:
        sub_000720A0(&r1f_seqTime3DF200, 0);
        if (0.0f >= r1f_seqTime3DF200) {
            r1f_seqTime3DF200 = 30.0f;
            r1f_snd3DF210 = r1f_SndStart48B20(0x68, 0);
            r1k_g3DF1F0++;
        }
        goto tail;
    case 3:
        sub_000720A0(&r1f_seqTime3DF200, 0);
        r1f_seqFade3DF204[1] = (uint8_t)(int)(__int64)((30.0f - r1f_seqTime3DF200) * 4.26666689f);
        if (0.0f >= r1f_seqTime3DF200) {
            r1f_seqFade3DF204[1] = 0x80;
            r1f_seqTime3DF200 = 30.0f;
            r1k_g3DF1F0++;
        }
        goto tail;
    case 4:
        if (r1f_SndBusy482B0(r1f_snd3DF210) == 0) {
            r1f_seqTime3DF200 = 120.0f;
            r1k_g3DF1F0++;
        }
        goto tail;
    case 5:
        sub_000720A0(&r1f_seqTime3DF200, 0);
        if (_mm_cvttss_si32(_mm_set_ss(r1f_seqTime3DF200)) % 10 == 0)
            sub_00048AF0(0x362);
        v = (int)(__int64)r1f_seqTime3DF200 & 1;
        v = (int)(__int64)(r1f_seqTime3DF200 - (float)v);
        end = r1f_g3DF2EC;
        {
            float k = (120.0f - (float)v) * 0.00833333377f;
            v = end - r1f_g3DF2E8;
            k = k * (float)v;
            v = r1f_g3DF2E8;
            r1f_seqLabel3DF2E4 = (int)(__int64)(k + (float)v);
        }
        if (0.0f >= r1f_seqTime3DF200) {
            r1k_g3DF1F0++;
            r1f_seqLabel3DF2E4 = end;
            r1f_seqTime3DF200 = 30.0f;
        }
tail:                                  /* shared skip check, placed after case 5 like the original */
        if ((uint32_t)r1k_g3DF1F0 < 0xF0 && (pad & 0x800)) {
            F[0] = 0x80;
            F[1] = 0x80;
            F[2] = 0x80;
            F[3] = 0x80;
            F[4] = 0x80;
            F[5] = 0x80;
            F[6] = 0x80;
            F[7] = 0x80;
            r1f_seqLabel3DF2E4 = r1f_g3DF2EC;
            r1f_seqTime3DF200 = 0.0f;
            if (r1f_snd3DF210 != -1 && r1f_SndBusy482B0(r1f_snd3DF210))
                r1f_SndStop48330(r1f_snd3DF210, 0);
            r1k_g3DF1F0 = 0xF0;
        }
        return;
    case 6:
        sub_000720A0(&r1f_seqTime3DF200, 0);
        r1f_seqFade3DF204[7] = (uint8_t)(int)(__int64)((30.0f - r1f_seqTime3DF200) * 4.26666689f);
        if (0.0f >= r1f_seqTime3DF200) {
            r1f_seqFade3DF204[7] = 0x80;
            r1k_g3DF1F0 = 0xF0;
        }
        goto tail;
    case 0xF0:
        if (pad & 0xFFF) {
            r1f_bonus413430 |= 1 << (a30_g3DF9BC - 0x19);
            r1f_Op19D8A0(5);
            r1f_FadeSet72F30(a4c_obj428F40, 1, 8.0f, 0, 2);
            r1k_g3DF1F0++;
            sub_00048AF0(1);
            r1f_StreamStop47BF0(1000);
        }
        goto tail;
    case 0xF1:
        if (sub_00072FA0(a4c_obj428F40) == 0) {
            r1f_g3DF1E8 = 4;
            a4c_mode3DF1EC = 0;
            r1k_g3DF1F0 = 0;
            r1k_g3DF1F4 = 0;
        }
        goto tail;
    }
    goto tail;
}
