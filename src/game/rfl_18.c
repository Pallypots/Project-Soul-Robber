/* Area rfl, file 18: fourth caption request by phase (0x000E9AB0). Names inferred. */
#include "rfl.h"

void rfl_Caption4FadeIn(void);    /* 0x000E96B0 */
void rfl_Caption4FadeOut(void);   /* 0x000E9770 */
void sub_000E9830(void);

/* 0x000E9AB0: act on the fourth caption's current phase (q[0]): 0 clears flag bit 0,
   1 fades in, 2 fades out, 3 sets the state to 1 when it is still 0, 4 runs 0xE9830. */
void rfl_Caption4Kick(void)
{
    switch (rfl_caption4.q[0]) {
    case 0:
        rfl_caption4.flags0 &= ~1u;
        break;
    case 1:
        rfl_Caption4FadeIn();
        break;
    case 2:
        rfl_Caption4FadeOut();
        break;
    case 3:
        if (!rfl_caption4.state14)
            rfl_caption4.state14 = 1;
        break;
    case 4:
        sub_000E9830();
        break;
    }
}
