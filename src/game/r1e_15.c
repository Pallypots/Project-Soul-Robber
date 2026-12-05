/* Area r1e, group 15: sequence C fade step (0x00032F90). Names inferred. */
#include "r1e.h"

extern uint8_t r1e_fadeA381876;      /* 0x00381876 */
extern uint8_t r1e_fadeB381877;      /* 0x00381877 */
extern float   r1e_lvlA38187C;       /* 0x0038187C */
extern float   r1e_lvlB381880;       /* 0x00381880 */
float sub_001A3ED0(float x);         /* sine */

/* 0x00032F90: fade step of sequence C: start a 20-unit timer, then each frame set
   both fade bytes to 0x80 - 128 * progress and both levels to a half-sine ease of
   0..-512; when the timer runs out shift the queue and go back to state 0. */
void r1e_SeqFadeC(void)
{
    float t;
    uint8_t b;
    switch (r1e_seqStateC381860) {
    case 0:
        r1e_seqTimeC381864 = 20.0f;
        r1e_seqStateC381860++;
        break;
    case 1:
        sub_000720A0(&r1e_seqTimeC381864, 0);
        t = (20.0f - r1e_seqTimeC381864) * 0.05f;
        b = (uint8_t)(0x80 - (int32_t)((double)t * 128.0f));
        r1e_fadeB381877 = b;
        r1e_fadeA381876 = b;
        r1e_lvlA38187C = r1e_lvlB381880 =
            (1.0f - sub_001A3ED0((t + 1.0f) * 90.0f * 0.017453292f)) * 0.5f * -512.0f;
        if (r1e_seqTimeC381864 <= 0.0f) {
            r1e_seqQC381850[0] = r1e_seqQC381850[1];
            r1e_seqQC381850[1] = r1e_seqQC381850[2];
            r1e_seqQC381850[2] = r1e_seqQC381850[3];
            r1e_seqQC381850[3] = 0;
            r1e_seqStateC381860 = 0;
        }
        break;
    }
}
