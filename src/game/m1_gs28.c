/* Area m1, /GS file 28: digit / clock number drawer (0x0004BA60). Names inferred. */
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>

#pragma optimize("s", on)   /* real div by 3600/60/10 like the original */

typedef struct M1Glyph28 {
    float    x, y;              /* +0x00 */
    uint8_t  pad08[0x10];
    int32_t  layer18;           /* +0x18 */
    float    scale1C;           /* +0x1C */
    float    scale20;           /* +0x20 */
    uint8_t  pad24[0x68];
    uint32_t color8C;           /* +0x8C */
    uint8_t  pad90[0x0C];
} M1Glyph28;                    /* 0x9C bytes */

extern M1Glyph28 r6j_titleTop3E0170;     /* digit sprite template */
void  a1b_SetAnim(M1Glyph28 *s, int frame);
void *r1d_TrackApplyA(void *p, M1Glyph28 *s);

/* 0x0004BA60: draws value v (EDX) centred on (px, py). Digits are kept
   lowest first in a buffer of n entries pre-filled with 0 (flag 1: leading
   zeros) or 0xFF (blank). Flag 4 draws v seconds as HH:MM:SS (capped at
   99:59:59, 12 = colon). A digit is 12 units wide, a colon 5. Returns the
   packet end. */
void *m1_DrawNumber04BA60(void *p, float px, float py, int layer, uint32_t n,
                          uint32_t color, float scale, float scale2, uint32_t flags, uint32_t v)
{
    M1Glyph28 s;
    uint8_t d[0x10];
    float w, x;
    uint32_t i, r;
    uint8_t c, fill;

    s = r6j_titleTop3E0170;
    if (flags & 1) {
        if (n == 0)
            goto filled;
        fill = 0;
    } else {
        if (n == 0)
            goto filled;
        fill = 0xFF;
    }
    __stosd((unsigned long *)d, fill ? 0xFFFFFFFFu : 0u, n >> 2);
    __stosb(d + (n - (n & 3)), fill, n & 3);
filled:
    if (flags & 4) {
        if (v > 359999) {
            volatile uint8_t *vd = d;   /* single byte stores, as the original */
            vd[7] = 9;
            vd[6] = 9;
            vd[4] = 5;
            vd[3] = 9;
            vd[1] = 5;
            vd[0] = 9;
        } else {
            r = v % 3600;
            d[7] = (uint8_t)(v / 3600 / 10);
            d[6] = (uint8_t)(v / 3600 % 10);
            d[4] = (uint8_t)(r / 60 / 10);
            d[3] = (uint8_t)(r / 60 % 10);
            d[1] = (uint8_t)(r % 60 / 10);
            d[0] = (uint8_t)(r % 60 % 10);
        }
        d[2] = 12;
        d[5] = 12;
        n = 8;
    } else {
        i = 0;
        do {
            d[i++] = (uint8_t)(v % 10);
            v /= 10;
        } while (v != 0);
    }
    w = 0.0f;
    i = 0;
    if ((int)n >= 4) {          /* the original's loop is unrolled four times */
        do {
            w += d[i] == 12 ? 5.0f : 12.0f;
            w += d[i + 1] == 12 ? 5.0f : 12.0f;
            w += d[i + 2] == 12 ? 5.0f : 12.0f;
            w += d[i + 3] == 12 ? 5.0f : 12.0f;
            i += 4;
        } while ((int)i < (int)n - 3);
    }
    for (; i < n; i++)
        w += d[i] == 12 ? 5.0f : 12.0f;
    s.scale1C = scale;
    s.scale20 = scale2;
    s.color8C = color;
    s.layer18 = layer;
    x = 0.0f;
    do {
        c = d[--n];
        if (c == 0xFF) {
            x += 12.0f;
        } else {
            s.x = (_mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(w), _mm_set_ss(-0.5f))) + x) * scale + px;
            s.y = py;
            a1b_SetAnim(&s, c + 6);
            p = r1d_TrackApplyA(p, &s);
            x += c == 12 ? 5.0f : 12.0f;
        }
    } while (n != 0);
    return p;
}
