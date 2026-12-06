/* Area m1, file 630: random float in a range (0x001B34D0). Names inferred. */
#include <stdint.h>

int aab_Rand(void);

/* 0x001B34D0: a random value between lo and hi (either order). The orig
   returns it in XMM0; this C version returns it the usual way (ST0). */
float sub_001B34D0(float lo, float hi)
{
    float t;

    if (lo > hi) {
        t = lo;
        lo = hi;
        hi = t;
    }
    return (float)aab_Rand() * 3.0518509e-05f * (hi - lo) + lo;
}
