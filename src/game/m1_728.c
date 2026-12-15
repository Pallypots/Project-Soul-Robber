/* Area m1, file 728: tinted 640x480 fade packet (0x000AA0B0). Names inferred. */
#include <stdint.h>

typedef struct M1Quad728 { uint8_t f0, r, g, b, a; uint8_t pad5[7]; int32_t zC; volatile int16_t x10, y12, w14, h16; } M1Quad728;
typedef struct M1Xy728 { int32_t x, y, z, w; } M1Xy728;

extern float m1_tintR3ED97C;        /* 0x003ED97C */
extern float m1_tintG3ED980;        /* 0x003ED980 */
extern float m1_tintB3ED984;        /* 0x003ED984 */
extern float m1_fadeB3ED988;        /* 0x003ED988 alpha */

void sub_001A6E40(int32_t v);
void sub_001A69C0(int32_t a, int32_t b);
void r4d_Call1A5F50(M1Quad728 *q);
void sub_000F5D40(void *dst, const void *src);

/* 0x000AA0B0: while the tint alpha is above 0 draws a 640x480 quad in
   the tint colour, then appends to GS packet p (passed in EAX) a DMA tag,
   the blend register writes, the colour and eight 0x400-wide sprite
   strips (x 0x7000..0x9000, y 0x7900..0x8700) and patches the tag with
   the quadword count; returns the packet end (p unchanged when off). */
uint32_t *m1_TintPacket0AA0B0(uint32_t *p)
{
    M1Xy728 a = { 0 }, b = { 0 };
    M1Quad728 q;
    uint32_t *tag;
    uint32_t *volatile s;       /* volatile: keeps the 16-byte pointer steps */
    int x, n;

    if (0.0f >= m1_fadeB3ED988)
        return p;
    sub_001A6E40(0);
    sub_001A69C0(0x44, 0);
    q.x10 = 0;
    q.w14 = 0x280;
    q.y12 = 0;
    q.h16 = 0x1E0;
    q.zC = 0x7FFFFF00;
    q.r = (uint8_t)(int)(double)m1_tintR3ED97C;
    q.g = (uint8_t)(int)(double)m1_tintG3ED980;
    q.b = (uint8_t)(int)(double)m1_tintB3ED984;
    q.a = (uint8_t)(int)(double)m1_fadeB3ED988;
    r4d_Call1A5F50(&q);
    sub_001A6E40(1);
    s = p;
    s[0] = 0x10000000;
    s[1] = 0;
    s[2] = 0;
    s[3] = 0x11000000;
    s += 4;
    s[4] = 4; s[5] = 0x10000000; s[6] = 0xE; s[7] = 0;
    tag = s;
    s += 4;
    s[4] = 0x44; s[5] = 0; s[6] = 0x42; s[7] = 0;
    s += 4;
    s[4] = 0x31001; s[5] = 0; s[6] = 0x47; s[7] = 0;
    s += 4;
    s += 4;
    s[0] = 1; s[1] = 0; s[2] = 0x14; s[3] = 0;
    s += 4;
    *(uint64_t *)s = (((((uint64_t)(int64_t)((int)m1_fadeB3ED988 | 0x100) << 8
                         | (uint64_t)(int64_t)(int)m1_tintB3ED984) << 8
                         | (uint64_t)(int64_t)(int)m1_tintG3ED980) << 8)
                      | (uint64_t)(int64_t)(int)m1_tintR3ED97C);
    s[2] = 1;
    s[3] = 0;
    s += 4;
    s[0] = 0x8010;
    s[1] = 0x10234000;
    s[2] = 4;
    s[3] = 0;
    s += 4;
    x = 0x7000;
    do {
        a.x = x;
        a.y = 0x7900;
        x += 0x400;
        b.x = x;
        b.y = 0x8700;
        sub_000F5D40(s, &a);
        sub_000F5D40(s + 4, &b);
        s += 8;
    } while (x < 0x9000);
    n = (int)(((uintptr_t)s - (uintptr_t)tag) >> 4) - 1;
    tag[0] = n | 0x10000000;
    tag[1] = 0;
    tag[2] = 0;
    tag[3] = n | 0x50000000;
    return s;
}
