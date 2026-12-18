/* Area r1b, /GS file 2: number / timer drawer (0x0002C920). Names inferred. */
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>

/* Text draw record at 0x381628 (same layout as M1Txt146). */
typedef struct R1bTxt2 {
    float    x;             /* +0x00 */
    float    y;             /* +0x04 */
    uint8_t  pad08[0x10];
    int32_t  i18;           /* +0x18 */
    float    scale1C;       /* +0x1C */
    float    f20;           /* +0x20 */
    uint8_t  pad24[0x68];
    int32_t  i8C;           /* +0x8C */
    uint8_t  pad90[8];
} R1bTxt2;

extern R1bTxt2 r1b_numTxt381628;            /* 0x00381628 */
extern int32_t r1b_bonus38143C;             /* 0x0038143C time display mode */

void sub_000150B0(R1bTxt2 *t, int glyph);
int  sub_00017AE0(int pkt, R1bTxt2 *t);

#define DIGIT_W 43.0f   /* glyph advance */
#define COLON_W 32.0f   /* ':' advance */

/* 0x2C920: draw value v with n glyph slots at (x, y), centred on x. Flag 1
   pads with '0' glyphs, else with blanks. Flag 2 shows v (frames) as a
   timer "M:SS" in hundredths of a minute, or a fixed pattern per display
   mode, 9:99 from 600 on; otherwise v in decimal. Glyph 10 is ':'. Returns
   the packet pointer. n and v arrive in ECX and EDX (caller cleans the
   stack); written as the first two parameters, precedent 0x27B80. */
int r1b_DrawNumber02C920(uint32_t n, uint32_t v, int pkt, float x, float y,
                                    int a18, int a8C, float scale, float a20, uint8_t flags)
{
    uint8_t buf[16];
    volatile uint32_t d60 = 60, d10 = 10;
    uint32_t zero = 0;
    volatile uint8_t *vb = buf;   /* byte stores stay single bytes */
    float w, cx;
    uint32_t t;
    int i;
    uint8_t c;

    if (flags & 1) {
        if (n > *(volatile uint32_t *)&zero) {
            __stosb(buf, 0, n);
        }
    } else {
        if (n > *(volatile uint32_t *)&zero) {
            __stosb(buf, 0xFF, n);
        }
    }
    if (flags & 2) {
        if (v < 600) {
            if (r1b_bonus38143C == 0) {
                vb[2] = 10;
                t = v % d60;
                vb[3] = (uint8_t)((v / d60) % d10);
                t = t * 100 / 60;
                vb[1] = (uint8_t)(t / d10);
                vb[0] = (uint8_t)(t % d10);
                n = 4;
            } else if (r1b_bonus38143C == 1) {
                vb[3] = 0;
                vb[1] = 0;
                vb[0] = 1;
                vb[2] = 10;
                n = 4;
            } else if (r1b_bonus38143C == 2) {
                vb[3] = 6;
                vb[1] = 6;
                vb[0] = 6;
                vb[2] = 10;
                n = 4;
            } else if (r1b_bonus38143C == 3) {
                vb[3] = 7;
                vb[1] = 7;
                vb[0] = 7;
                vb[2] = 10;
                n = 4;
            } else {
                n = 4;
            }
        } else {
            vb[3] = 9;
            vb[1] = 9;
            vb[0] = 9;
            vb[2] = 10;
            n = 4;
        }
    } else {
        uint8_t *p = buf;
        do {
            *p++ = (uint8_t)(v % d10);
            v = v / d10;
        } while (v);
    }

    /* width of glyphs 1..n-1, unrolled by four like the original */
    w = 0.0f;
    i = 1;
    if ((int)(n - 1) >= 4) {
        do {
            w += buf[i] == 10 ? COLON_W : DIGIT_W;
            w += buf[i + 1] == 10 ? COLON_W : DIGIT_W;
            w += buf[i + 2] == 10 ? COLON_W : DIGIT_W;
            w += buf[i + 3] == 10 ? COLON_W : DIGIT_W;
            i += 4;
        } while (i < (int)(n - 3));
    }
    for (; (uint32_t)i < n; i++)
        w += buf[i] == 10 ? COLON_W : DIGIT_W;

    r1b_numTxt381628.scale1C = scale;
    r1b_numTxt381628.f20 = a20;
    r1b_numTxt381628.i8C = a8C;
    r1b_numTxt381628.i18 = a18;
    cx = 0.0f;
    do {
        c = buf[--n];
        if (c == 0xFF) {
            cx += DIGIT_W;
        } else {
            r1b_numTxt381628.x = (_mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(w), _mm_set_ss(-0.5f))) + cx) * scale + x;
            r1b_numTxt381628.y = y;
            sub_000150B0(&r1b_numTxt381628, c + 9);
            pkt = sub_00017AE0(pkt, &r1b_numTxt381628);
            cx += c == 10 ? COLON_W : DIGIT_W;
        }
    } while (n);
    return pkt;
}
