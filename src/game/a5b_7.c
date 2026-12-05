/* Sound channel script tick (0x0005E9B0). Reference build
 * OOGIE-XBOX-US-RETAIL. Names inferred. */
#include "a5b.h"

/* 0x0005E9B0: for both channels, count down each half's tick counter; when
 * it runs out step the cursor two bytes and load the next duration (0xFF
 * ends the script and clears the half). Then send the current byte of
 * each half to 0x4ED60 (zeros when 0x3E608C is clear). */
void a5b_ChansTick(void)
{
    int i, k;
    for (i = 0; i < 2; i++) {
        uint16_t v[2];
        v[1] = 0;
        v[0] = 0;
        for (k = 0; k < 2; k++) {
            A5bChanSub *s = &a5b_chans[i].sub[k];
            if (s->a == 0)
                continue;
            if ((int8_t)--s->c < 0) {
                uint8_t n;
                s->b += 2;
                n = s->b[1];
                if (n == 0xFF) {
                    s->c = n;
                    s->a = 0;
                    s->b = 0;
                    s->d = 0;
                } else {
                    s->c = n;
                }
            }
            if (s->b != 0)
                v[k] = s->b[0];
        }
        if (a5b_g3E608C != 0)
            a30_SetBytePair(i, (uint8_t)v[1], (uint8_t)v[0]);
        else
            a30_SetBytePair(i, 0, 0);
    }
}
