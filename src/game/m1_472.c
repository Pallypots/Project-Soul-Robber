/* Area m1, file 472: countdown caption stages (0xE9380). Names inferred. */
#include <stdint.h>

extern uint32_t m1_capFlags3F4870;
extern int32_t  m1_capMode3F4874;
extern int32_t  m1_capQueue3F4878[3];     /* next caption modes */
extern int32_t  m1_capReady3F4884;        /* countdown stage */
extern float    m1_capTimer3F4888;        /* frames left in the stage */
extern uint8_t  m1_alpha3F488C;
extern int32_t  m1_capMs3F4890;           /* countdown length in milliseconds */
extern int32_t  m1_count3F4894;           /* seconds shown */
extern uint8_t  m1_cntSpr3F4934[];
void sub_00014E30(void *spr, int a, int b, int c, int d);
void sub_000720A0(float *t, int k);       /* step a timer down by the frame time */
void sub_00048AF0(int snd);

/* 0xE9380: run the countdown caption's stage: 0 starts it (whole seconds shown, first stage
   lasts the leftover milliseconds); 1 ticks a second, with a beep and a fade-in from 3 down;
   2 fades the number in over 10 frames; 3 holds 4 frames; 4 fades out, then either beeps the
   next number or pops the next caption mode off the queue. */
void m1_CountdownE9380(void) {
    int32_t n, r;
    volatile int32_t ms = 1000;
    switch (m1_capReady3F4884) {
    case 0:
        m1_capFlags3F4870 |= 1;
        n = m1_capMs3F4890 / ms;
        r = m1_capMs3F4890 % ms;
        m1_alpha3F488C = 0;
        m1_capReady3F4884 = 1;
        m1_count3F4894 = n;
        if (r)
            m1_count3F4894++;
        else
            r = 1000;
        m1_capTimer3F4888 = (float)r * 0.06f;
        sub_00014E30(m1_cntSpr3F4934, 2, 0, 0, 0);
        m1_capReady3F4884 = 1;
        return;
    case 1:
        sub_000720A0(&m1_capTimer3F4888, 0);
        if (!(0.0f >= m1_capTimer3F4888))
            return;
        n = --m1_count3F4894;
        if (n <= 3) {
            sub_00048AF0(0x3A4);
            m1_capTimer3F4888 += 10.0f;
            m1_capReady3F4884 = 2;
            return;
        }
        m1_capTimer3F4888 += 60.0f;
        m1_capReady3F4884 = 1;
        return;
    case 2:
        sub_000720A0(&m1_capTimer3F4888, 0);
        m1_alpha3F488C = (uint8_t)(uint32_t)((10.0f - m1_capTimer3F4888) * 0.1f * 128.0f);
        if (!(0.0f >= m1_capTimer3F4888))
            return;
        m1_capTimer3F4888 += 46.0f;
        m1_alpha3F488C = 0x80;
        m1_capReady3F4884++;
        return;
    case 3:
        sub_000720A0(&m1_capTimer3F4888, 0);
        if (!(0.0f >= m1_capTimer3F4888))
            return;
        m1_capTimer3F4888 += 4.0f;
        m1_capReady3F4884++;
        return;
    case 4:
        sub_000720A0(&m1_capTimer3F4888, 0);
        m1_alpha3F488C = (uint8_t)(uint32_t)(m1_capTimer3F4888 * 0.25f * 128.0f);
        if (!(0.0f >= m1_capTimer3F4888))
            return;
        n = --m1_count3F4894;
        m1_alpha3F488C = 0;
        if (n > 0) {
            sub_00048AF0(0x3A7 - n);
            m1_capTimer3F4888 = 10.0f;
            m1_capReady3F4884 = 2;
            return;
        }
        m1_capMode3F4874 = m1_capQueue3F4878[0];
        m1_capQueue3F4878[0] = m1_capQueue3F4878[1];
        m1_capQueue3F4878[1] = m1_capQueue3F4878[2];
        m1_capQueue3F4878[2] = 0;
        m1_capReady3F4884 = 0;
        return;
    }
}
