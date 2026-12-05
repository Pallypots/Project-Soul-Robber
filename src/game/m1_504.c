/* Area m1, file 504: x87 maths leaf helpers at 0x1A3EC0-0x1A3F50. Names inferred from the single x87 op each uses. */
#include <math.h>

#pragma intrinsic(atan2, sin, cos, tan, sqrt)
#pragma float_control(precise, off)

/* 0x001A3EC0: atan2(y, x) with fpatan; result in st0. */
float m1_Atan2f1A3EC0(float y, float x)
{
    return (float)atan2((double)y, (double)x);
}

/* 0x001A3ED0: sine (fsin). */
float m1_Sinf1A3ED0(float x)
{
    return (float)sin((double)x);
}

/* 0x001A3EE0: cosine (fcos). */
float m1_Cosf1A3EE0(float x)
{
    return (float)cos((double)x);
}

/* 0x001A3EF0: tangent (fptan, the pushed 1.0 popped). */
float m1_Tanf1A3EF0(float x)
{
    return (float)tan((double)x);
}

/* 0x001A3F50: square root (fsqrt). */
float m1_Sqrtf1A3F50(float x)
{
    return (float)sqrt((double)x);
}
