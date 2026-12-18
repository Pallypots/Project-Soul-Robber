/* Area r4b, file 25: texture size rounding (0x001B9510). Names inferred.
   Register arguments in the original (format in CX, width in AX, height in DX)
   are written as plain parameters. */
#include <stdint.h>

/* Round a texture's size to what its format allows: small textures are raised to
   the format's minimum tile and made square (unless they are exactly one tile);
   large ones are raised to at least the format's maximum. Optionally returns the
   number of tiles and the row pitch in 64-byte units. */
void r4b_TexRound1B9510(uint16_t fmt, int16_t w16, int16_t h16, uint16_t *tiles, uint16_t *pitch)
{
    uint32_t w = (uint32_t)(int)w16, h = (uint32_t)(int)h16;
    volatile uint32_t hMax, wMax, hMin, wMin, row;   /* stored per format, not derived from each other */

    switch (fmt) {
    case 0x2: case 0xA: case 0x32: case 0x3A:
        hMax = 0x40; hMin = 0x10; wMax = 0x40; wMin = 8; row = 0x40;
        break;
    case 0x13:
        wMax = 0x80; hMin = 0x10; hMax = 0x40; wMin = 0x10; row = 0x80;
        break;
    case 0x14:
        wMax = 0x80; hMax = 0x80; hMin = 0x20; wMin = 0x10; row = 0x80;
        break;
    default:
        hMax = 0x20; hMin = 8; wMax = 0x40; wMin = 8; row = 0x40;
        break;
    }
    if (h <= hMax && w <= wMax) {
        if (h < hMin) h = hMin;
        if (w < wMin) w = wMin;
        if (h != hMin || w != wMin) {
            if (h < w) h = w;
            w = h;
        }
    } else {
        if (h < wMax) h = wMax;
        if (w < hMax) w = hMax;
    }
    if (tiles)
        *tiles = (uint16_t)((w / wMin) * (h / hMin));
    if (pitch) {
        if (row > h)
            *pitch = (uint16_t)(row >> 6);
        else
            *pitch = (uint16_t)(h >> 6);
    }
}
