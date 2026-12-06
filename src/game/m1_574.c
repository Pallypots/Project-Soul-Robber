/* Area m1, file 574: race timer HUD (0x00027C90). Names inferred. */
#include <stdint.h>
#include <immintrin.h>

typedef struct M1Spr574 { float x, y; uint8_t unk08[0x84]; uint32_t col8C; uint8_t unk90[0xC]; } M1Spr574;   /* 0x9C */
typedef struct M1Quad574 { float uv[4]; float xywh[4]; uint32_t col[4]; int32_t tex30; int32_t z34; } M1Quad574;

/* timer HUD block at 0x0037DC1C */
typedef struct M1TimerHud574 {
    int16_t  x00, y02;         /* +0x00 */
    int16_t  dx04, dy06;       /* +0x04 overlay sprite offset */
    uint8_t  flags08;          /* +0x08 bit 0 = shown */
    uint8_t  unk09[0x34 - 0x09];
    uint8_t  alpha34;          /* +0x34 */
    uint8_t  fade35;           /* +0x35 */
    uint8_t  unk36[2];
    float    time38;           /* +0x38 frames */
    M1Spr574 spr3C;            /* +0x3C */
} M1TimerHud574;

extern M1TimerHud574 m1_timerHud37DC1C;
extern int32_t m1_hudTex380C30;
void *sub_00026910(void *dl, float x, float y, int32_t d, int32_t e, int32_t f, uint32_t col, float sx, float sy,
                   int32_t j);                                  /* number: EDX=e ECX=f EBX=j */
int   sub_000529F0(void);
void *sub_00072420(void *dl, M1Quad574 *q);
void *m1_RectA0720D0(void *dl, float x, float y, float w, float h, int col, int a, int b, int c, int d);
void *sub_00017C00(void *dl, M1Spr574 *s);

/* 0x00027C90 (regargs dl=EAX): while shown, draw the timer as minutes,
   seconds and hundredths (capped at 99:59:99; dark blue under 30 s of
   frames, else purple), the two separators (texture rows by video mode),
   then when fading a full-screen rectangle and the overlay sprite. Returns
   the list end. */
void *m1_TimerHud27C90(void *dl)
{
    M1TimerHud574 *h = &m1_timerHud37DC1C;
    unsigned t, m, c;
    volatile unsigned s;                 /* kept in its stack slot like the original */
    uint32_t col;
    M1Quad574 q;
    int v;

    if (!(h->flags08 & 1))
        return dl;
    t = (int)(double)h->time38;
    {
        unsigned r, r2;
        m = _udiv64(t, 3600, &r);          /* div keeps quotient and remainder */
        s = _udiv64(r, 60, &r2);
        c = r2 * 100 / 60;
    }
    if (m > 99) {
        m = 99;
        s = 59;
        c = 99;
    }
    col = 1800.0f >= h->time38 ? 0x2F2F50 : 0x4D3A48;
    col |= (uint32_t)h->alpha34 << 24;
    dl = sub_00026910(dl, (float)h->x00, (float)h->y02, 0, m, 2, col, 1.0f, 1.0f, 3);
    dl = sub_00026910(dl, (float)(h->x00 + 0x40), (float)h->y02, 0, s, 2, col, 1.0f, 1.0f, 3);
    dl = sub_00026910(dl, (float)(h->x00 + 0x80), (float)h->y02, 0, c, 2, col, 1.0f, 1.0f, 3);
    q.tex30 = m1_hudTex380C30;
    q.z34 = 0;
    q.col[0] = col;
    q.col[1] = col;
    q.col[2] = col;
    q.col[3] = col;
    if (!sub_000529F0()) {
        q.uv[0] = 24.0f; q.uv[2] = 40.0f; q.uv[1] = 64.0f; q.uv[3] = 80.0f;
    } else {
        q.uv[0] = 64.0f; q.uv[2] = 80.0f; q.uv[1] = 80.0f; q.uv[3] = 96.0f;
    }
    q.xywh[0] = (float)h->x00 + 56.0f;
    q.xywh[1] = (float)h->y02 + 24.0f;
    q.xywh[2] = 16.0f;
    q.xywh[3] = 16.0f;
    dl = sub_00072420(dl, &q);
    q.xywh[0] = (float)h->x00 + 120.0f;
    dl = sub_00072420(dl, &q);
    if (!sub_000529F0()) {
        q.uv[0] = 40.0f; q.uv[2] = 24.0f; q.uv[1] = 80.0f; q.uv[3] = 64.0f;
    } else {
        q.uv[2] = 64.0f; q.uv[0] = 80.0f; q.uv[1] = 96.0f; q.uv[3] = 80.0f;
    }
    q.xywh[0] = (float)h->x00 + 56.0f;
    q.xywh[1] = (float)h->y02 + 8.0f;
    q.xywh[2] = 16.0f;
    q.xywh[3] = 16.0f;
    dl = sub_00072420(dl, &q);
    q.xywh[0] = (float)h->x00 + 120.0f;
    dl = sub_00072420(dl, &q);
    if (h->fade35) {
        v = (h->fade35 & ~1) << 23;
        dl = m1_RectA0720D0(dl, -256.0f, -224.0f, 512.0f, 448.0f, 0, v, v, v, v);
        h->spr3C.x = (float)(h->x00 + h->dx04);
        h->spr3C.y = (float)(h->y02 + h->dy06);
        ((uint8_t *)&h->spr3C.col8C)[3] = 0;
        h->spr3C.col8C |= (uint32_t)h->fade35 << 24;
        dl = sub_00017C00(dl, &h->spr3C);
    }
    return dl;
}
