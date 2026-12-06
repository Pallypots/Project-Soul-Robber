/* Area r1k, /GS file 1: language select page 0x00059720. Names inferred. */
#include "r1k.h"

extern uint32_t *m1_padMasks2C4AE8;              /* 0x002C4AE8 [0] confirm, [1] cancel */
extern const char *const r1k_langFiles2DD190[3]; /* 0x002DD190 per-language file formats */
uint32_t sub_0004ECE0(int pad);
int  sub_0007E0A0(char *buf, const char *fmt, ...);   /* sprintf */
void sub_00053E20(const char *path, void *dst);       /* start a file read */
int  sub_00053CA0(int a);                             /* nonzero while reads are pending */
void r1h_AnimSetLoad(int set);                        /* 0x00059020, set in EAX */

/* 0x00059720: one step of the language select page (step 0x003E4754):
   fade in, move the cursor over the five languages (0x003E4760, wrapping),
   confirm, load the three language files into the work block, fade out
   and finish with the loading screen sprites (0x00059020(1)). */
void r1k_LangSelectStep(void)
{
    char name[0x40];
    uint32_t pressed, held;
    int busy;

    sub_0004ECD0(0);
    pressed = sub_0004ECE0(0);
    held = sub_0004ECF0(0);
    sub_0004ED00(0);
    pressed |= sub_0004ED20(0);
    held |= sub_0004ED40(0);

    switch (r1k_g3E4754) {
    case 0:
        sub_00072EE0(a4c_obj428F40, 0, 4.0f, 0);
        r1k_g3E4754++;
        return;
    case 1:
        busy = a60_TimerKind(a4c_obj428F40);
        goto wait;
    case 2:
        if (held & 0x1000) {
            if (r1h_lang3E4760 > 0) {
                r1h_lang3E4760--;
                sub_00048AF0(0);
                return;
            }
            r1h_lang3E4760 = 4;
            sub_00048AF0(0);
            return;
        }
        if (held & 0x4000) {
            if (r1h_lang3E4760 < 4) {
                r1h_lang3E4760++;
                sub_00048AF0(0);
                return;
            }
            r1h_lang3E4760 = 0;
            sub_00048AF0(0);
            return;
        }
        if (m1_padMasks2C4AE8[0] & pressed) {
            r1k_g3E4754 = 3;
            sub_00048AF0(1);
        }
        return;
    case 3:
        sub_0007E0A0(name, r1k_langFiles2DD190[0], r1h_lang3E4760);
        sub_00053E20(name, r1e_bank3E474C + 0x21580);
        sub_0007E0A0(name, r1k_langFiles2DD190[1], r1h_lang3E4760);
        sub_00053E20(name, r1e_bank3E474C + 0x31680);
        sub_0007E0A0(name, r1k_langFiles2DD190[2], r1h_lang3E4760);
        sub_00053E20(name, r1e_bank3E474C + 0x51780);
        sub_00072F30(a4c_obj428F40, 0, 4.0f, 0, 0);
        r1k_g3E4754++;
        return;
    case 4:
        busy = sub_00053CA0(1);
    wait:
        if (busy)
            return;
        r1k_g3E4754++;
        return;
    case 5:
        if (a60_TimerKind(a4c_obj428F40))
            return;
        r1h_AnimSetLoad(1);
        r1k_done3E4750 = 1;
        r1k_g3E4754 = 0;
        r1k_g3E4758 = 0;
        r1k_g3E475C = 0;
        return;
    }
}
