/* Area r4f, file 24: look up a pad's music cue for the current track (0x001AAA20). Names inferred. */
#include "r4f.h"

extern R4fCueRec r4f_cues340218[];               /* 0x00340218 */

/* 0x001AAA20: 0 when pad is not track 0's id (the original's search loop
   compares that same word four times); else map track 0's cue to a group
   (3/0x31/0x32: 1, 5/0x33/0x34: 2, 6/0x35/0x36: 3, 7/0x37/0x38: 4,
   otherwise 0) and read cue (n + group * 2) of the table. Volatile copies
   keep the loop, the equality chain and the group * 2 (cl would fold them). */
int r4f_PadCue1AAA20(int pad, int n)
{
    volatile int i;
    volatile int t;
    volatile int g;
    int r;
    for (i = 0; i < 4; i++)
        if (r4f_mus40E358[0].id24 == pad)
            break;
    if (i == 4)
        return 0;
    t = r4f_mus40E358[0].cue00;
    g = 0;
    if (t == 3 || t == 0x31 || t == 0x32)
        g = 1;
    else if (t == 4 || t == 0x2F || t == 0x30)
        g = 0;
    else if (t == 5 || t == 0x33 || t == 0x34)
        g = 2;
    else if (t == 6 || t == 0x35 || t == 0x36)
        g = 3;
    else if (t == 7 || t == 0x37 || t == 0x38)
        g = 4;
    sub_0022268D(r4f_engines40C868[0], &r4f_cues340218[n + g * 2], &r);
    return r;
}
