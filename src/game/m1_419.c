/* Area m1, file 419: title-sequence frame loop. Names inferred. */
#include "m1_screen.h"

extern M1Tint  m1_tintA3DE6B0;
extern M1Tint  m1_tintB3DE7A0;
extern int32_t rtc_g3DF9B4;          /* 10000 = title pass */
extern int32_t m1_mnNext3DF1E8;      /* title stage 0..3 */
extern uint8_t m1_fadeBuf428F40[];
void  sub_001A5310(void);            /* clear to the back colour */
void  sub_001A7B90(void);
void  sub_000580D0(void);            /* yield to the job system */
void *r1k_TitleStarsDraw(void *s);
void *r1k_LogoDraw(void *s);
void *sub_00041730(void *s);
void *sub_00042740(void *s);
void *sub_000436E0(void *s);
void *m1_TitleText0324B0(void *s);
void *sub_000727E0(void *s, void *fade);
void *m2_Prompt79480(void *s);

/* 0x46D90: reset both tints (colour 0, level 1), then loop forever: clear, draw either the
   title pass (stars, then the current stage's layer, then the fade) or the title text, then
   the prompt, store the new buffer top, and yield. */
void m1_TitleLoop046D90(void)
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
        s = m1_scrTbl42CAC8[m1_scrIdx42CAC0].top;
        sub_001A5310();
        if (rtc_g3DF9B4 == 10000) {
            s = r1k_TitleStarsDraw(s);
            switch (m1_mnNext3DF1E8) {
            case 0: s = r1k_LogoDraw(s); break;
            case 1: s = sub_00041730(s); break;
            case 2: s = sub_00042740(s); break;
            case 3: s = sub_000436E0(s); break;
            }
            s = sub_000727E0(s, m1_fadeBuf428F40);
        } else {
            s = m1_TitleText0324B0(s);
        }
        s = m2_Prompt79480(s);
        m1_scrTbl42CAC8[m1_scrIdx42CAC0].top = s;
        sub_001A7B90();
        sub_000580D0();
    }
}
