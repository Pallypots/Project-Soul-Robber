/* Area r4e, file 26: mode wrappers around the 0x001A61D0 draw call. Names inferred. */
#include <stdint.h>

/* 0x001A61D0 takes six floats in XMM0/XMM1/XMM5/XMM2/XMM6/XMM3 and seven stack values;
   written as ordinary parameters in that order. */
void sub_001A61D0(float x0, float x1, float x5, float x2, float x6, float x3,
                  int32_t s0, int32_t s1, int32_t s2, int32_t s3, int32_t s4, int32_t s5, int32_t mode);

/* 0x001A78A0: call 0x1A61D0 in mode 0, reordering the arguments (a9 is unused). */
void r4e_DrawMode0(float a1, int32_t a2, float a3, float a4, float a5, float a6, float a7,
                   int32_t a8, int32_t a9, int32_t a10, int32_t a11, int32_t a12, int32_t a13)
{
    sub_001A61D0(a1, a3, a4, a5, a6, a7, a2, a8, a13, a12, a11, a10, 0);
}

/* 0x001A78F0: the same in mode 1. */
void r4e_DrawMode1(float a1, int32_t a2, float a3, float a4, float a5, float a6, float a7,
                   int32_t a8, int32_t a9, int32_t a10, int32_t a11, int32_t a12, int32_t a13)
{
    sub_001A61D0(a1, a3, a4, a5, a6, a7, a2, a8, a13, a12, a11, a10, 1);
}
