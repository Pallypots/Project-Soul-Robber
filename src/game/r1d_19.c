/* Area r1d, group 19: logo sequence step (0x0003C7E0). Names inferred. */
#include "r1d.h"

extern uint8_t  r1d_fade428F40[];             /* 0x00428F40 screen fade */
extern int32_t  r1d_logoSnd3DDC78;            /* 0x003DDC78 */
extern int32_t  r1d_logoJingle3DDC7C;         /* 0x003DDC7C */
extern float    r1d_logoTime3DDC90;           /* 0x003DDC90 */
extern uint8_t  r1d_logoAlpha3DDC94;          /* 0x003DDC94 */
int   m1_PadHeld04ECD0(int pad);
int   m1_PadHit04ECE0(int pad);
int   sub_0004ECF0(int pad);
int   sub_0004ED00(int pad);
int   sub_0004ED20(int pad);
int   sub_0004ED40(int pad);
void  m1_FadeStart72EE0(void *f, int a, float t, int b);
int   sub_00048AF0(int id);
int16_t sub_00072FA0(void *f);
void  a60_StepByFrame(float *t, int v);
void  m1_FadeSet072F30(void *f, int a, float t, int b, int c);
void  m1_SndStop048250(int h);

/* 0x0003C7E0: one frame of the logo sequence in r1d_g3DDC80: 0 fades in and starts the
   two logo sounds; 1 waits for the fade, starts the jingle and a 120-frame timer; 2 counts
   the timer down and fades the logo with it (full when done); 3 waits for any button,
   then sets story bit 0xF8 and plays sound 1; 4 fades out over 8; 5 waits for the fade,
   stops the sounds and ends the sequence (0xFFFF). */
void r1d_LogoStep3C7E0(void)
{
    int keys;
    m1_PadHeld04ECD0(0);
    keys = m1_PadHit04ECE0(0);
    sub_0004ECF0(0);
    sub_0004ED00(0);
    keys |= sub_0004ED20(0);
    sub_0004ED40(0);
    switch (r1d_g3DDC80) {
    case 0:
        m1_FadeStart72EE0(r1d_fade428F40, 0, 1.0f, 0);
        sub_00048AF0(0x3c);
        r1d_logoSnd3DDC78 = sub_00048AF0(0x32);
        r1d_g3DDC80++;
        return;
    case 1:
        if (sub_00072FA0(r1d_fade428F40))
            return;
        r1d_logoJingle3DDC7C = sub_00048AF0(0x83);
        r1d_logoAlpha3DDC94 = 0;
        r1d_logoTime3DDC90 = 120.0f;
        r1d_g3DDC80++;
        return;
    case 2:
        a60_StepByFrame(&r1d_logoTime3DDC90, 0);
        r1d_logoAlpha3DDC94 = (uint8_t)(int)(unsigned int)((120.0f - r1d_logoTime3DDC90) * 1.06666672f);
        if (!(0.0f >= r1d_logoTime3DDC90))
            return;
        r1d_g3DDC80++;
        r1d_logoAlpha3DDC94 = 0x80;
        return;
    case 3:
        if (!(keys & 0xfff))
            return;
        sub_000D9AB0(0xf8);
        r1d_g3DDC80++;
        sub_00048AF0(1);
        return;
    case 4:
        m1_FadeSet072F30(r1d_fade428F40, 1, 8.0f, 0, 2);
        r1d_g3DDC80++;
        return;
    case 5:
        if (sub_00072FA0(r1d_fade428F40))
            return;
        m1_SndStop048250(r1d_logoJingle3DDC7C);
        m1_SndStop048250(r1d_logoSnd3DDC78);
        r1d_g3DDC80 = 0xffff;
        r1d_g3DDC84 = 0;
        r1d_g3DDC88 = 0;
        r1d_g3DDC8C = 0;
        return;
    }
}
