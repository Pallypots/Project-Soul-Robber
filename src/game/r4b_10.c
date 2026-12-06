/* Area r4b, file 10: block size for a pixel format (0x001BB240). Names inferred. */
#include <stdint.h>

/* 0x001BB240: w * h * bytes-per-pixel / 4096 (in 4 KB pages, rounded down).
   Formats 2 and 10 use 2 bytes per pixel; every other format uses 4. */
uint32_t sub_001BB240(int fmt, uint32_t w, uint32_t h)
{
    uint32_t bpp;

    switch (fmt) {
    case 0:
    case 1:
        bpp = 4;
        break;
    case 2:
    case 10:
        bpp = 2;
        break;
    default:
        bpp = 4;
        break;
    }
    return bpp * w * h >> 12;
}
