/* Area m1, file 766: load gauge draw (0x000E7A20). Names inferred.
   Draws the loading gauge: a colour-ramped bar that fills as units load
   (green while loading, a pulsing glow once done), the dark track, the
   caption and icon sprites (each plays its end animation once loading is
   under way), the three dots when nothing is queued, and the moving mark. */
#include "m1_sprite.h"

extern uint8_t  m1_qShow3F43DC;            /* bit 0: gauge shown */
extern uint8_t  m1_qAlpha3F43F8;
extern uint32_t m1_qDone3F43FC;            /* units loaded */
extern uint32_t m1_qTotal3F4400;           /* units to load */
extern float    m1_qLeft3F4404;            /* fraction left */
extern float    m1_qT3F4408;               /* fraction added this step */
extern M1Sprite m1_qBar3F440C, m1_qIcon3F44A8, m1_qDots3F4544[3], m1_qMark3F4718;
extern uint32_t m1_vsync42C918[2];         /* 64-bit frame counter */
extern float    m1_frameUnits42C858;
void *sub_00012300(void *dl, int a, int b, int c, int d);
void *m1_RectA0720D0(void *dl, float x, float y, float w, float h, int col, int a, int b, int c, int d);
float m1_Sinf1A3ED0(float a);
float sub_001A3F30(float a);
void *m1_TextDraw017C00(void *dl, M1Sprite *s);
void *sub_00017AE0(void *dl, M1Sprite *s);
void  sub_00014E80(M1Sprite *s);
void  sub_000150B0(M1Sprite *s, int track);

#define FTOI766(x) ((int)(__int64)(x))     /* _ftol2 */

void *m1_LoadGauge0E7A20(void *dl)
{
    float k, k0, f;
    volatile float kv;                  /* the done branch converts its own copies (no hoisting) */
    uint32_t a, ab, c1, c2, c3, c4, r, c, col, hi;
    __int64 lo64, hi64;
    int i;

    if (!(m1_qShow3F43DC & 1))
        return dl;
    k = 1.0f - (m1_qLeft3F4404 + m1_qT3F4408);
    dl = sub_00012300(dl, 0x42, 0, 0x44, 0);
    k0 = k * 0.0f;
    kv = k0;
    if (m1_qTotal3F4400 != m1_qDone3F43FC) {
        a = m1_qAlpha3F43F8;
        c1 = (a << 24) | 0x64FF;
        r = ((FTOI766(k0) | (a << 8)) << 8);
        c2 = FTOI766(255.0f - k * 55.0f);
        c2 |= (FTOI766(k * 155.0f + 100.0f) | r) << 8;
        c3 = (a << 24) | 0xA19;
        c4 = FTOI766(25.0f - k * 7.0f);
        c4 |= (FTOI766(k * 15.0f + 10.0f) | r) << 8;
    } else {
        a = m1_qAlpha3F43F8;
        c1 = (a << 24) | 0x64FF;
        ab = a << 8;
        c2 = (FTOI766(kv) | ab) << 8;
        c2 = (c2 | FTOI766(*(volatile float *)&k * 155.0f + 100.0f)) << 8;
        c2 |= FTOI766(255.0f + k0);
        c3 = (a << 24) | 0x40F19;
        c4 = (FTOI766(4.0f - k * 4.0f) | ab) << 8;
        c4 = (c4 | FTOI766(k * 10.0f + 15.0f)) << 8;
        c4 |= FTOI766(k0 + 25.0f);
    }
    dl = m1_RectA0720D0(dl, -209.0f, -139.0f, k * 100.0f, 12.0f, 0, c1, c2, c3, c4);
    if (m1_qTotal3F4400 == m1_qDone3F43FC) {
        /* unsigned 64-bit counter to float, as two signed halves */
        hi = m1_vsync42C918[1];
        lo64 = ((__int64)(hi & 0x7FFFFFFF) << 32) | m1_vsync42C918[0];
        hi64 = (__int64)((unsigned __int64)(hi & 0x80000000) << 32);
        f = (float)(((double)lo64 + -(double)hi64) * m1_frameUnits42C858 * 0.0500000007f * 2.09439468f);
        c = (uint8_t)FTOI766(sub_001A3F30(m1_Sinf1A3ED0(f)) * (int)m1_qAlpha3F43F8);
        c <<= 24;
        dl = m1_RectA0720D0(dl, -209.0f, -139.0f, 100.0f, 12.0f, 0,
                            c | 0xFFFF, c | 0x64FF, c | 0x1919, c | 0x40F19);
    }
    a = (uint32_t)m1_qAlpha3F43F8 << 24;
    dl = m1_RectA0720D0(dl, -109.0f, -139.0f, (m1_qLeft3F4404 + m1_qT3F4408) * -100.0f, 12.0f, 0, a, a, a, a);
    col = a + 0x808080;
    m1_qBar3F440C.x = 0.0f;
    m1_qBar3F440C.y = 0.0f;
    m1_qBar3F440C.color = col;
    dl = m1_TextDraw017C00(dl, &m1_qBar3F440C);
    sub_00014E80(&m1_qBar3F440C);
    if (m1_qBar3F440C.track == 1 && m1_qTotal3F4400 != m1_qDone3F43FC && (m1_qBar3F440C.flags & 0x80)) {
        sub_000150B0(&m1_qBar3F440C, 0);
        m1_qBar3F440C.flags &= ~0x80u;
    }
    m1_qIcon3F44A8.x = 0.0f;
    m1_qIcon3F44A8.y = 0.0f;
    m1_qIcon3F44A8.color = col;
    dl = sub_00017AE0(dl, &m1_qIcon3F44A8);
    sub_00014E80(&m1_qIcon3F44A8);
    if (m1_qIcon3F44A8.track == 0xC && m1_qTotal3F4400 != m1_qDone3F43FC && (m1_qIcon3F44A8.flags & 0x80)) {
        sub_000150B0(&m1_qIcon3F44A8, 0xB);
        m1_qIcon3F44A8.flags &= ~0x80u;
    }
    if (m1_qLeft3F4404 + m1_qT3F4408 == 0.0f)
        for (i = 0; i < 3; i++) {
            m1_qDots3F4544[i].x = 0.0f;
            m1_qDots3F4544[i].y = 0.0f;
            m1_qDots3F4544[i].color = col;
            dl = sub_00017AE0(dl, &m1_qDots3F4544[i]);
            sub_00014E80(&m1_qDots3F4544[i]);
        }
    m1_qMark3F4718.x = -109.0f - (m1_qLeft3F4404 + m1_qT3F4408) * 100.0f;
    m1_qMark3F4718.y = -133.0f;
    dl = sub_00017AE0(dl, &m1_qMark3F4718);
    sub_00014E80(&m1_qMark3F4718);
    return dl;
}
