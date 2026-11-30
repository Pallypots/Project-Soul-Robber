/* Area m1, file 401: frame loop with title text and prompt. Names inferred. */
#include "m1_screen.h"

extern M1Tint  m1_tintA3DE6B0;
extern M1Tint  m1_tintB3DE7A0;
extern int32_t a5b_g3E3944;          /* 2 = drawing paused */
extern int32_t m1_g3E3940;           /* 10000 = screen quad pass */
extern int32_t m1_mode3E3950;
extern uint8_t m1_fadeBuf428F40[];
void  sub_001A5310(void);            /* clear to the back colour */
void  sub_001A7B90(void);
void  sub_000580D0(void);            /* yield to the job system */
/* 0x541B0 takes the buffer in eax; written as an ordinary parameter. */
void *m1_ScreenQuad541B0(void *s);
void *sub_00055CB0(void *s);
void *m1_TitleText0324B0(void *s);
void *sub_000727E0(void *s, void *fade);
void *m2_Prompt79480(void *s);

/* 0x57160: reset both tints (colour 0, level 1), then loop forever: unless drawing is paused
   (mode 2), clear, draw either the screen-quad pass (with the mode's overlay and the fade)
   or the title text, then the prompt, and store the new buffer top; yield each frame. */
void m1_FrameLoop057160(void)
{
    void *s;
    M1Tint volatile *ta = &m1_tintA3DE6B0;   /* volatile view keeps the four byte stores apart */
    M1Tint volatile *tb = &m1_tintB3DE7A0;
    ta->c[0] = 0;
    ta->c[1] = 0;
    ta->c[2] = 0;
    ta->c[3] = 0;
    ta->level = 1.0f;
    tb->c[0] = 0;
    tb->c[1] = 0;
    tb->c[2] = 0;
    tb->c[3] = 0;
    tb->level = 1.0f;
    for (;;) {
        if (a5b_g3E3944 != 2) {
            s = m1_scrTbl42CAC8[m1_scrIdx42CAC0].top;
            sub_001A5310();
            if (m1_g3E3940 == 10000) {
                s = m1_ScreenQuad541B0(s);
                switch (m1_mode3E3950) {
                case 0:
                case 1:
                    s = sub_00055CB0(s);
                    break;
                case 2:
                    s = m1_TitleText0324B0(s);
                    break;
                }
                s = sub_000727E0(s, m1_fadeBuf428F40);
            } else {
                s = m1_TitleText0324B0(s);
            }
            if (a5b_g3E3944 != 2)
                s = m2_Prompt79480(s);
            sub_001A7B90();
            m1_scrTbl42CAC8[m1_scrIdx42CAC0].top = s;
        }
        sub_000580D0();
    }
}
