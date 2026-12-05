/* Area m1, file 505: reward split at 0x17AF00. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Bonus503 { uint8_t unk00[0x10]; int32_t amount10; } M1Bonus503;
M1Bonus503 *sub_001133E0(void *o, int k);
int sub_000A82C0(int k);

/* 0x17AF00: total = 1.25 x the object's link-2 amount plus 0xA82C0(k), paid in at most five pieces worth
   100, 30, 10 and 1 (largest first); returns the value actually paid.  regargs: o=EAX */
int m1_RewardSplit17AF00(void *o, int k)
{
    M1Bonus503 *b;
    int v, n100, n30 = 0, n10 = 0, n1 = 0, used;
    b = sub_001133E0(o, 2);
    if (b == 0)
        v = 0;
    else
        v = _mm_cvtt_ss2si(_mm_set_ss((float)b->amount10 * 1.25f));   /* cvttss2si, not _ftol */
    v += sub_000A82C0(k);
    n100 = v / 100;
    if (n100 > 5)
        n100 = 5;
    v += n100 * -100;
    if (n100 != 5 && v != 0) {
        n30 = v / 30;
        if (n30 + n100 > 5)
            n30 = 5 - n100;
        v += n30 * -30;
        used = n30 + n100;
        if (used != 5 && v != 0) {
            n10 = v / 10;
            if (n10 + used > 5)
                n10 = 5 - used;
            used += n10;
            v += n10 * -10;
            if (used != 5 && v != 0) {
                n1 = v;
                if (v + used > 5)
                    n1 = 5 - used;
            }
        }
    }
    return n1 + (n100 * 10 + n30 * 3 + n10) * 10;
}
