/* Area r1j, file 21: boot save-space check. Names inferred. */
#include "r1j.h"

extern float   r1j_ioWait3E39A0;
extern int32_t a5b_g3E3F4C;                     /* last save device status */
extern int32_t a5b_g3E3F48;                     /* message to show */
int      sub_001AA000(void);                    /* save device status 0..6 */
uint64_t sub_001A9750(void);                    /* free bytes on the save device */

/* 0x00054240: boot check of the save device. Step 0 allocates and clears the 0xAC0-byte IO
   buffer, starts reading the save and sets a 30-frame wait, then (as step 1) reads the device
   status and picks the message: 0/3 none, 1 0x13, 2 and 4/5 by free 16 KB blocks (2 -> base,
   1 -> base+1, else base+2, base 0x1C or 0x16), 6 0xF; each moves on a step. Later steps free
   the buffer and switch to mode 3. */
void r1j_BootSaveCheck(void)
{
    int r, n;
    switch (r1j_ioStep3E3954) {
    case 0:
        r1j_ioBuf3E397C = (R1jIoBuf *)sub_00053820(1, 0xAC0, 0, 0);
        __stosd((unsigned long *)r1j_ioBuf3E397C, 0, 0x2B0);
        sub_001A9740(r1j_ioBuf3E397C);
        r1j_ioWait3E39A0 = 30.0f;
        r1j_ioStep3E3954++;
        /* fall through */
    case 1:
        r = sub_001AA000();
        a5b_g3E3F4C = r;
        switch (r) {
        case 0:
        case 3:
            a5b_g3E3F48 = 0;
            break;
        case 1:
            a5b_g3E3F48 = 0x13;
            break;
        case 2:
            n = (int)(sub_001A9750() >> 14);
            a5b_g3E3F48 = (n == 2 ? 0 : n == 1 ? 1 : 2) + 0x1C;
            break;
        case 4:
        case 5:
            n = (int)(sub_001A9750() >> 14);
            a5b_g3E3F48 = (n == 2 ? 0 : n == 1 ? 1 : 2) + 0x16;
            break;
        case 6:
            a5b_g3E3F48 = 0xF;
            break;
        }
        r1j_ioStep3E3954++;
        break;
    default:
        sub_00053880(r1j_ioBuf3E397C);
        r1j_ioBuf3E397C = 0;
        r1j_mode3E3950 = 3;
        r1j_ioStep3E3954 = 0;
        break;
    }
}
