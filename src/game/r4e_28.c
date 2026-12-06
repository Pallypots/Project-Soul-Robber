/* Area r4e, file 28: render view reset (0x00038FA0). Names inferred. */
#include "a3c.h"

void sub_000F5D40(void *dst, const void *src);
void r1d_SprTplInit(void *t, int32_t n);
void sub_001A5210(void);

/* 0x00038FA0: reset the render view: grey (128, 128, 128, 24) colour, sprite
   template, screen size words, and the viewport centred in the 4096-pixel
   guard band (1/16 pixel units), then 0x1A5210. */
void sub_00038FA0(void)
{
    float c[4];
    int x, y;
    volatile int x6;              /* keeps (x + 2w - 2) << 3 */
    volatile int zero = 0;        /* keeps the two 16-bit clears separate */
    int z;
    volatile int band = 0xF000;   /* keeps the orig's 0xF000 - w (cl folds it to -0x1000 - w) */

    c[0] = 128.0f;
    c[1] = 128.0f;
    c[2] = 128.0f;
    c[3] = 24.0f;
    sub_000F5D40(a3c_obj3DCDA8.pos, c);
    r1d_SprTplInit(a3c_obj3DCDA8.sub10, -4);
    z = zero;
    a3c_obj3DCDA8.f3C = z;
    a3c_obj3DCDA8.vp[0] = (uint16_t)z;
    a3c_obj3DCDA8.vp[1] = (uint16_t)z;
    a3c_obj3DCDA8.vp[5] = (uint16_t)(a3c_h3DCE5C << 4);
    a3c_obj3DCDA8.vp[4] = (uint16_t)(a3c_w3DCE58 << 4);
    x = (band - a3c_w3DA4A0) & 0xFFFE;
    a3c_obj3DCDA8.vp[2] = (uint16_t)(x * 8);
    y = (band - a3c_h3DCDA4) & 0xFFFE;
    x6 = x + a3c_w3DA4A0 * 2;
    x6 = x6 - 2;
    a3c_obj3DCDA8.vp[6] = (uint16_t)(x6 << 3);
    a3c_obj3DCDA8.mode = 0x51001;
    a3c_obj3DCDA8.vp[3] = (uint16_t)(y * 8);
    a3c_obj3DCDA8.vp[7] = (uint16_t)((y + a3c_h3DCDA4 * 2) * 8 - 8);
    sub_001A5210();
}
