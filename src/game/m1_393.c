/* Area m1, file 393: float inverse sine and cosine wrappers. */
#include <math.h>

/* 0x001A3F10: asinf through the CRT x87 helper (_CIasin, tail jump). */
float m1_Asinf1A3F10(float x)
{
    return (float)asin(x);
}

/* 0x001A3F20: acosf through the CRT x87 helper (_CIacos, tail jump). */
float m1_Acosf1A3F20(float x)
{
    return (float)acos(x);
}
