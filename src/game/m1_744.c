/* Area m1, file 744: results page builder (0x0004D530). Names inferred. */
#include <stdint.h>

typedef struct M1Glyph744 {
    float    x, y;              /* +0x00 */
    uint8_t  pad08[0x14];
    float    scale1C;           /* +0x1C */
    float    scale20;           /* +0x20 */
    uint8_t  pad24[0x68];
    uint32_t color8C;           /* +0x8C */
    uint8_t  pad90[0x0C];
} M1Glyph744;                   /* 0x9C bytes */

typedef struct M1Quad744 {
    float    u0, v0, u1, v1;    /* +0x00 */
    float    x0, y0, x1, y1;    /* +0x10 */
    uint32_t col[4];            /* +0x20 */
    int32_t  tex30;             /* +0x30 */
    int32_t  flags34;           /* +0x34 */
} M1Quad744;

typedef struct M1Score744 {
    int32_t  rank;              /* +0x00, < 0 = none */
    uint8_t  pad04[0x14];
} M1Score744;                   /* 0x18 bytes */

extern int32_t    m1_tex3E05CC;
extern int32_t    m1_roomCur413164;
extern int32_t    m1_level413178;
extern int32_t    r1h_g3E00CC;
extern float      r1j_titleVoice3E00D0;
extern M1Glyph744 r6j_titleBar3E00D4;
extern M1Glyph744 r6j_titleBottom3E02A8[3];
extern M1Glyph744 r6j_titleTop23E020C;
extern M1Glyph744 r6j_titleTop3E0170;
extern M1Glyph744 r1j_logoPos3E0030;
extern M1Score744 m1_scores4131C4[24];
extern uint32_t   m1_bonus413430;
extern float      m1_rankPos2C85B0[24][2];
extern float      m1_bonusPos2C8670[2][2];

void *m1_Sprite072420(void *p, M1Quad744 *q);
void  a1b_SetAnim(M1Glyph744 *s, int frame);
void *r1d_TrackApplyA(void *p, M1Glyph744 *s);
void *r1d_TrackApplyC(void *p, M1Glyph744 *s);
void *r1d_TrackApplyD(void *p, M1Glyph744 *s);
void  r1i_SeqPlayUpdate(M1Glyph744 *s);
int   a5b_GetVideoMode(void);
int   m3_Stat0CF940(void);
void *m1_HudSprite27B80(void *p, float x, float y, float scale, uint32_t color, int v);
void *m1_DrawNumber04BA60(void *p, float px, float py, int layer, uint32_t n,
                          uint32_t color, float scale, float scale2, uint32_t flags, uint32_t v);

/* 0x0004D530: builds the results page into packet p (EDX): background quad,
   title bar, three bottom banners from room 25 on, the clock and score for
   the current page, rank marks, bonus marks and the logo pair placed per
   video mode. Returns the packet end. */
void *m1_ResultsPage04D530(void *p)
{
    M1Quad744 q;
    M1Glyph744 *s;
    M1Score744 *sc;
    void *a, *b;
    float f, *pos;
    int i;
    volatile int j;

    q.tex30 = m1_tex3E05CC;
    q.flags34 = 0;
    q.u0 = 0.0f;
    q.u1 = 512.0f;
    q.v0 = 0.0f;
    q.v1 = 448.0f;
    q.x0 = 0.0f;
    q.y0 = 0.0f;
    q.x1 = 512.0f;
    q.y1 = 448.0f;
    q.col[3] = 0x80808080;
    q.col[2] = 0x80808080;
    q.col[1] = 0x80808080;
    q.col[0] = 0x80808080;
    a = m1_Sprite072420(p, &q);
    r6j_titleBar3E00D4.x = 3.0f;
    r6j_titleBar3E00D4.y = -177.0f;
    a1b_SetAnim(&r6j_titleBar3E00D4, 0);
    b = r1d_TrackApplyC(a, &r6j_titleBar3E00D4);
    if (m1_roomCur413164 >= 25) {
        for (i = 0; i < 3; i++) {
            s = &r6j_titleBottom3E02A8[i];
            s->x = 0.0f;
            s->y = 25.0f;
            s->scale1C = 1.5f;
            s->scale20 = 0.95f;
            s->color8C = 0x50000000;
            a1b_SetAnim(s, i);
            b = r1d_TrackApplyA(b, s);
            r1i_SeqPlayUpdate(s);
        }
    }
    if (r1h_g3E00CC >= 0) {
        r6j_titleBar3E00D4.x = 0.0f;
        r6j_titleBar3E00D4.y = 0.0f;
        a1b_SetAnim(&r6j_titleBar3E00D4, m1_level413178 + 1);
        a = r1d_TrackApplyC(b, &r6j_titleBar3E00D4);
        r6j_titleBar3E00D4.x = 0.0f;
        r6j_titleBar3E00D4.y = 0.0f;
        a1b_SetAnim(&r6j_titleBar3E00D4, 4);
        a = r1d_TrackApplyC(a, &r6j_titleBar3E00D4);
        f = 0.0f;
        if (a5b_GetVideoMode() == 6)
            f = -20.0f;
        a = m1_DrawNumber04BA60(a, f - 24.0f, -74.0f, 0, 8, 0x80204F5A, 1.2f, 1.2f, 4,
                                (uint32_t)(int32_t)(double)r1j_titleVoice3E00D0);
        switch (a5b_GetVideoMode()) {
        case 4:  f = -8.0f;  break;
        case 6:  f = -20.0f; break;
        default: f = 0.0f;   break;
        }
        a = m1_HudSprite27B80(a, f - 61.0f, -34.0f, 0.8f, 0x80153F4A, m3_Stat0CF940());
        r6j_titleTop23E020C.x = 153.0f;
        r6j_titleTop23E020C.y = -88.0f;
        a1b_SetAnim(&r6j_titleTop23E020C, r1h_g3E00CC + 19);
        b = r1d_TrackApplyC(a, &r6j_titleTop23E020C);
        r1i_SeqPlayUpdate(&r6j_titleTop23E020C);
    }
    r6j_titleBar3E00D4.x = 0.0f;
    r6j_titleBar3E00D4.y = 0.0f;
    a1b_SetAnim(&r6j_titleBar3E00D4, 5);
    b = r1d_TrackApplyC(b, &r6j_titleBar3E00D4);
    sc = m1_scores4131C4;
    for (pos = &m1_rankPos2C85B0[0][1]; (int32_t)pos < (int32_t)&m1_rankPos2C85B0[24][1]; pos += 2) {
        if (sc->rank >= 0) {
            r6j_titleTop3E0170.x = pos[-1];
            r6j_titleTop3E0170.y = pos[0];
            a1b_SetAnim(&r6j_titleTop3E0170, sc->rank + 29);
            b = r1d_TrackApplyA(b, &r6j_titleTop3E0170);
        }
        sc++;
    }
    for (j = 0; j < 2; j++) {
        if ((1 << j) & m1_bonus413430) {
            r6j_titleTop3E0170.x = m1_bonusPos2C8670[j][0];
            r6j_titleTop3E0170.y = m1_bonusPos2C8670[j][1];
            a1b_SetAnim(&r6j_titleTop3E0170, 34);
            b = r1d_TrackApplyA(b, &r6j_titleTop3E0170);
        }
    }
    switch (a5b_GetVideoMode()) {
    case 0: case 5: r1j_logoPos3E0030.x = 188.0f; break;
    case 1: case 2: r1j_logoPos3E0030.x = 178.0f; break;
    case 3:         r1j_logoPos3E0030.x = 163.0f; break;
    case 4:         r1j_logoPos3E0030.x = 180.0f; break;
    case 6:         r1j_logoPos3E0030.x = 176.0f; break;
    }
    r1j_logoPos3E0030.y = 196.0f;
    r1j_logoPos3E0030.color8C = 0x80808080;
    a1b_SetAnim(&r1j_logoPos3E0030, 0);
    a = r1d_TrackApplyD(b, &r1j_logoPos3E0030);
    switch (a5b_GetVideoMode()) {
    case 0:         r1j_logoPos3E0030.x = 267.0f; break;
    case 1: case 2: r1j_logoPos3E0030.x = 253.0f; break;
    case 3:         r1j_logoPos3E0030.x = 238.0f; break;
    case 4:         r1j_logoPos3E0030.x = 255.0f; break;
    case 5:         r1j_logoPos3E0030.x = 263.0f; break;
    case 6:         r1j_logoPos3E0030.x = 251.0f; break;
    }
    a1b_SetAnim(&r1j_logoPos3E0030, 9);
    return r1d_TrackApplyD(a, &r1j_logoPos3E0030);
}
