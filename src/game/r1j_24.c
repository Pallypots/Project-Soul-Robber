/* Area r1j, group 24: title intro steps 0x0004E3A0.
   Names inferred. */
#include "r1j.h"

extern float    r1j_titleT3E0028;                /* 0x003E0028 step countdown */
extern uint8_t  r6j_titleAlphaA3E002C;           /* 0x003E002C logo alpha */
extern uint8_t  r6j_titleAlphaB3E002D;           /* 0x003E002D prompt alpha */
extern uint32_t r1j_titleFlags3E0230;            /* 0x003E0230 bit 0 = logo sprite waiting */
extern uint8_t  r6j_titleBar3E00D4[];            /* 0x003E00D4 sprite */
extern int32_t  r1h_g3E00CC;                     /* 0x003E00CC voice index */
extern int32_t  r1j_titleVoiceOn3E00DC;          /* 0x003E00DC 1 = voice already played */
extern int32_t  r1j_titleVoice3E00D0;            /* 0x003E00D0 voice record */
extern int32_t  r1j_titleVoices2C8680[];         /* 0x002C8680 voice ids */
int  sub_00048B20(int id, int k);
int  r1c_GetRecThunk(int rec);
void sub_00049870(void);

/* 0x0004E3A0: one step of the title intro (skipped while a movie plays). Reads the pads,
   then by step: 0 clears both alphas; 1 waits for the fade, 2 waits 120 frames; 3 fades the
   logo in over 90 frames, then shows the bar sprite and plays sound 0x3D3; 4 plays the title
   voice once the sprite is up; 5 waits for it; 6 fades the prompt in over 30 frames; 7 waits
   for any button (sound 1); 8 fades out over 8 frames; 9 when faded goes to the rank reward
   check (0x0004BE80: none goes to mode 5); 0x100/0x101 load as in 0x0004E1C0 and switch to
   mode 4. */
void r1j_TitleIntroStep(void)
{
    uint32_t pad;
    if (sub_00079460() != 0)
        return;
    sub_0004ECD0(0);
    pad = sub_0004ECE0(0);
    sub_0004ECF0(0);
    sub_0004ED00(0);
    pad |= sub_0004ED20(0);
    sub_0004ED40(0);
    switch ((uint32_t)r1j_menuFlow.step) {
    case 0:
        r6j_titleAlphaA3E002C = 0;
        r6j_titleAlphaB3E002D = 0;
        r1j_menuFlow.step = 1;
        return;
    case 1:
        if (sub_00072FA0(r1j_fade428F40) != 0)
            return;
        r1j_titleT3E0028 = 120.0f;
        r1j_menuFlow.step++;
        return;
    case 2:
        sub_000720A0(&r1j_titleT3E0028, 0);
        if (!(0.0f >= r1j_titleT3E0028))
            return;
        r1j_titleT3E0028 = 90.0f;
        r1j_menuFlow.step++;
        return;
    case 3:
        sub_000720A0(&r1j_titleT3E0028, 0);
        r6j_titleAlphaA3E002C = (uint8_t)(int)(__int64)((90.0f - r1j_titleT3E0028) * 1.4222223f);
        if (!(0.0f >= r1j_titleT3E0028))
            return;
        r1j_titleFlags3E0230 &= ~1u;
        r6j_titleAlphaA3E002C = 0x80;
        sub_000150B0(r6j_titleBar3E00D4, 1);
        sub_00048AF0(0x3D3);
        r1j_menuFlow.step++;
        return;
    case 4:
        if (!(r1j_titleFlags3E0230 & 1))
            return;
        if (r1j_titleVoiceOn3E00DC == 1)
            return;
        r1j_titleVoice3E00D0 = sub_00048B20(r1j_titleVoices2C8680[r1h_g3E00CC], 0);
        r1j_menuFlow.step++;
        return;
    case 5:
        if (r1c_GetRecThunk(r1j_titleVoice3E00D0) != 0)
            return;
        r1j_titleT3E0028 = 30.0f;
        r1j_menuFlow.step++;
        return;
    case 6:
        sub_000720A0(&r1j_titleT3E0028, 0);
        r6j_titleAlphaB3E002D = (uint8_t)(int)(__int64)((30.0f - r1j_titleT3E0028) * 4.2666669f);
        if (!(0.0f >= r1j_titleT3E0028))
            return;
        r1j_menuFlow.step++;
        r6j_titleAlphaB3E002D = 0x80;
        return;
    case 7:
        if ((pad & 0xFFF) == 0)
            return;
        r1j_menuFlow.step = 8;
        sub_00048AF0(1);
        return;
    case 8:
        sub_00072F30(r1j_fade428F40, 1, 8.0f, 0, 2);
        r1j_menuFlow.step++;
        return;
    case 9:
        if (sub_00072FA0(r1j_fade428F40) != 0)
            return;
        if (sub_0004BE80() != -1) {
            r1j_menuFlow.step = 0x100;
            return;
        }
        r1j_menuFlow.mode = 5;
        r1j_menuFlow.step = 0;
        r1j_menuFlow.a = 0;
        r1j_menuFlow.b = 0;
        return;
    case 0x100:
        r1j_loading3E0540 = 1;
        sub_000325A0(1);
        sub_00049870();
        r1j_menuFlow.step++;
        return;
    case 0x101:
        if (sub_0004BFA0() != 0)
            return;
        r1j_loading3E0540 = 0;
        sub_000325A0(0);
        r1j_menuFlow.mode = 4;
        r1j_menuFlow.step = 0;
        r1j_menuFlow.a = 0;
        r1j_menuFlow.b = 0;
        return;
    }
}
