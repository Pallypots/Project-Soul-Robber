/* Area rfl, file 19: first caption request by phase (0x000E9A60). Names inferred. */
#include "rfl.h"

void rfl_CaptionFadeIn(void);     /* 0x000E8F80 */
void rfl_CaptionFadeOut(void);    /* 0x000E9040 */
void sub_000E9100(void);

/* 0x000E9A60: act on the first caption's current phase (q[0]): 0 clears flag bit 0,
   1 fades in, 2 fades out, 3 sets the state to 1 when it is still 0, 4 runs 0xE9100. */
void rfl_CaptionKick(void)
{
    switch (rfl_caption.q[0]) {
    case 0:
        rfl_caption.flags0 &= ~1u;
        break;
    case 1:
        rfl_CaptionFadeIn();
        break;
    case 2:
        rfl_CaptionFadeOut();
        break;
    case 3:
        if (!rfl_caption.state14)
            rfl_caption.state14 = 1;
        break;
    case 4:
        sub_000E9100();
        break;
    }
}
