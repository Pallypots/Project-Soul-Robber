/* Area m1, file 727: flat triangle GS packet (0x00072280). Names inferred. */
#include <stdint.h>

/* GS screen coordinate: 12.4 fixed point with the 2048 offset (8.0 * v + 32768). */
#define GSX(v) ((uint64_t)(int64_t)(double)((v) * 8.0f + 32768.0f))
#define GSY(v) ((uint64_t)(int64_t)(double)((v) * 16.0f + 32768.0f))

/* 0x00072280: appends to GS packet p a DMA tag, a GIF tag and a
   Gouraud triangle: per vertex the RGBAQ word c0..c2 and an XYZ2 word
   (x, y, depth z + 0xFFFFF0); returns the end tag (p + 0x70) after
   writing it. Vertex k is (xk, yk) with y given first. */
uint32_t *m1_TriPacket072280(uint32_t *p, float y0, float x0, float y1, float x1,
                             float y2, float x2, uint32_t z, uint32_t c0, uint32_t c1, uint32_t c2)
{
    uint32_t *volatile s;       /* volatile: keeps the pointer steps */
    uint32_t *volatile w;
    uint64_t zz;

    s = p;
    s[1] = 0;
    s[2] = 0;
    s[0] = 0x10000000;
    s[3] = 0x11000000;
    s[5] = 0;
    s[6] = 0;
    s[4] = 0x10000005;
    s[7] = 0x50000005;
    s += 4;
    s += 4;
    s[3] = 0;
    s[0] = 0x8001;
    s[1] = 0x84000000;
    s[2] = 0xF4141410;
    zz = (uint64_t)(z + 0xFFFFF0) << 16;
    s += 4;
    w = s + 2;
    s[1] = 0;
    s[0] = 0x4C;
    w[0] = c0;
    w[1] = 0;
    w += 2;
    *(uint64_t *)w = (zz | GSX(x0)) << 16 | GSY(y0);
    w += 2;
    w[0] = c1;
    w[1] = 0;
    w += 2;
    *(uint64_t *)w = (zz | GSX(x1)) << 16 | GSY(y1);
    w += 2;
    w[0] = c2;
    w[1] = 0;
    s += 0x10;
    *(uint64_t *)(w + 2) = (zz | GSX(x2)) << 16 | GSY(y2);
    s[1] = 0;
    s[2] = 0;
    s[3] = 0;
    s[0] = 0x70000000;
    return s;
}
