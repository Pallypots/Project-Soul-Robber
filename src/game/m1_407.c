/* Area m1, file 407: field frame loop. Names inferred. */
#include "m1_screen.h"

extern int32_t m1_res3E4B1C;         /* 10000 = field drawing on */
extern int32_t m1_fieldFade3E4770;   /* nonzero: fading */
extern int32_t m1_fieldMode3E4750;
extern uint8_t m1_fadeBuf428F40[];
/* The draw callees take the buffer in EAX (0x58C10 in EDX) and return the new top; written
   as ordinary parameters. */
void *m1_FieldFade059690(void *s);
void *r1k_LoadingDraw(void *s);
void *m1_FieldMenuDraw0595D0(void *s);
void *m1_TimerScreen58C10(void *s);
void *sub_000727E0(void *s, void *fade);
void  sub_000580D0(void);            /* yield to the job system */

/* 0x5A2F0: field frame loop: with field drawing on, draw the fade, or by mode the loading
   screen (0), the field menu (1) or the timer screen (2), then the fade overlay unless fading;
   store the buffer top and yield, forever. */
void m1_FieldLoop05A2F0(void)
{
    for (;;) {
        void *s = m1_scrTbl42CAC8[m1_scrIdx42CAC0].top;
        if (m1_res3E4B1C == 10000) {
            if (!m1_fieldFade3E4770) {
                switch (m1_fieldMode3E4750) {
                case 0:
                    s = r1k_LoadingDraw(s);
                    break;
                case 1:
                    s = m1_FieldMenuDraw0595D0(s);
                    break;
                case 2:
                    s = m1_TimerScreen58C10(s);
                    break;
                }
            } else {
                s = m1_FieldFade059690(s);
            }
            if (!m1_fieldFade3E4770)
                s = sub_000727E0(s, m1_fadeBuf428F40);
        }
        m1_scrTbl42CAC8[m1_scrIdx42CAC0].top = s;
        sub_000580D0();
    }
}
