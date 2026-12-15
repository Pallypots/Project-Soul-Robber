/* Area m1, file 726: full-screen fade packet (0x00036D70). Names inferred. */
#include <stdint.h>

typedef struct M1Quad726 { uint8_t f0, r, g, b, a; uint8_t pad5[7]; int32_t zC; volatile int16_t x10, y12, w14, h16; } M1Quad726;

extern float r1e_lsPos3DA0A4;       /* 0x003DA0A4 fade red */
extern float m1_fadeG3DA0A8;        /* 0x003DA0A8 fade green */
extern float m1_fadeB3DA0AC;        /* 0x003DA0AC fade blue */
extern float m1_fadeA3DA0B0;        /* 0x003DA0B0 fade alpha */

void sub_001A6E40(int32_t v);
void sub_001A69C0(int32_t a, int32_t b);
void r4d_Call1A5F50(M1Quad726 *q);

/* 0x00036D70: while the fade alpha is above 0 appends to GS packet p a
   DMA tag, register writes (alpha blend, test, colour = fade RGBA) and
   a 512x448 quad drawn in the fade colour, patches the tag with the
   quadword count and returns the end (p + 0x180); else returns p. */
uint32_t *m1_FadePacket036D70(uint32_t *p)
{
    M1Quad726 q;
    uint32_t *tag;
    uint32_t *volatile s;       /* volatile: keeps the 16-byte pointer steps */
    int n;

    if (m1_fadeA3DA0B0 <= 0.0f)
        return p;
    s = p;
    s[0] = 0x10000000;
    s[3] = 0x11000000;
    s += 4;
    s[-3] = 0;
    s[-2] = 0;
    s[4] = 4; s[5] = 0x10000000; s[6] = 0xE; s[7] = 0;
    tag = s;
    s += 4;
    s[4] = 0x44; s[5] = 0; s[6] = 0x42; s[7] = 0;
    s += 4;
    s[4] = 0x31001; s[5] = 0; s[6] = 0x47; s[7] = 0;
    s += 4;
    s[4] = 1; s[5] = 0; s[6] = 0x14; s[7] = 0;
    s += 4;
    s += 4;
    *(uint64_t *)s = (((((uint64_t)(int64_t)((int)m1_fadeA3DA0B0 | 0x100) << 8
                         | (uint64_t)(int64_t)(int)m1_fadeB3DA0AC) << 8
                         | (uint64_t)(int64_t)(int)m1_fadeG3DA0A8) << 8)
                      | (uint64_t)(int64_t)(int)r1e_lsPos3DA0A4);
    s[2] = 1;
    s[3] = 0;
    s += 4;
    sub_001A6E40(0);
    q.x10 = 0;
    q.w14 = 0x200;
    q.y12 = 0;
    q.h16 = 0x1C0;
    q.zC = 0x7FFFFF00;
    q.r = (uint8_t)(int)(double)r1e_lsPos3DA0A4;
    q.g = (uint8_t)(int)(double)m1_fadeG3DA0A8;
    q.b = (uint8_t)(int)(double)m1_fadeB3DA0AC;
    q.a = (uint8_t)(int)(double)m1_fadeA3DA0B0;
    sub_001A69C0(0x44, 0);
    r4d_Call1A5F50(&q);
    sub_001A6E40(1);
    s[3] = 0;
    s[0] = 0x8010;
    s[1] = 0x10234000;
    s[2] = 4;
    s += 0x44;
    n = (int)(((uintptr_t)s - (uintptr_t)tag) >> 4) - 1;
    tag[1] = 0;
    tag[2] = 0;
    tag[3] = n | 0x50000000;
    tag[0] = n | 0x10000000;
    return s;
}
