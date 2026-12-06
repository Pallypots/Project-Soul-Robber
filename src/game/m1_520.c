/* Area m1, file 520: combo counter HUD. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Spr520 { float x, y; uint8_t unk08[0x14]; float sx1C, sy20; uint8_t unk24[0x68]; uint32_t col8C;
    uint8_t unk90[0xC]; } M1Spr520;                                     /* 0x9C */

/* combo HUD block at 0x0037EDDC */
typedef struct M1ComboHud520 {
    int16_t  baseX00, baseY02;        /* +0x000 */
    int16_t  capX04, capY06;          /* +0x004 */
    int16_t  numX08, numY0A;          /* +0x008 */
    int16_t  digX0C, digY0E;          /* +0x00C */
    uint8_t  flags10;                 /* +0x010 bit 0 = shown */
    uint8_t  unk011[0x40 - 0x11];
    uint8_t  alpha40;                 /* +0x040 */
    uint8_t  unk041[3];
    int32_t  step44[13];              /* +0x044 digit spacing */
    float    size78[13][2];           /* +0x078 digit scale x, y */
    int16_t  rankE0, comboE2;         /* +0x0E0 */
    int16_t  rankShownE4, comboShownE6; /* +0x0E4 */
    int32_t  resetE8;                 /* +0x0E8 */
    float    timerEC;                 /* +0x0EC */
    int32_t  stateF0;                 /* +0x0F0 */
    uint8_t  unk0F4[0x110 - 0xF4];
    int32_t  mode110;                 /* +0x110 */
    uint8_t  alpha114;                /* +0x114 */
    uint8_t  unk115[3];
    M1Spr520 digit118;                /* +0x118 */
    M1Spr520 count1B4;                /* +0x1B4 */
    M1Spr520 cap250;                  /* +0x250 */
} M1ComboHud520;

extern M1ComboHud520 m1_comboHud37EDDC;
extern int32_t m1_comboDigits2812F8[];          /* [mode][rank 0..5][13] */
extern int32_t m1_comboDir281CB8[2];
int   sub_001C7EE1(void);
int   sub_000529F0(void);
void  sub_000150B0(M1Spr520 *s, int32_t k);
void *sub_00017C00(void *dl, M1Spr520 *s);
void  sub_00014E80(M1Spr520 *s);
void *sub_00026910(void *dl, float x, float y, int32_t d, int32_t e, int32_t f, uint32_t col, float sx, float sy,
                   int32_t j);

/* 0x00028080: draw the combo HUD while shown: shake by a random 0..15 at a 999 combo in state 3 / mode 2 after
   30 s, the rank digits (spacing alternates down/up, table by video mode and rank, -1 ends) with the end cap,
   then from 5 hits (SSE intrinsics keep the -48/-8 multiplies) the counter sprite and its number (0x26910: EDX=count ECX=3 EBX=0). Returns the list end. */
void *m1_ComboHud28080(void *dl)
{
    M1ComboHud520 *h = &m1_comboHud37EDDC;
    short j;
    int32_t *p;
    float *q;
    int i, k;
    float sx, sy;
    if (!(h->flags10 & 1))
        return dl;
    if (h->comboE2 == 999 && h->stateF0 == 3 && h->mode110 == 2 && h->timerEC > 30.0f)
        j = sub_001C7EE1() % 16;
    else
        j = 0;
    if (h->rankShownE4 > 0) {
        h->digit118.col8C = (h->alpha40 << 24) + 0x808080;
        for (i = 0, p = h->step44, q = &h->size78[0][1]; (int)p < (int)(h->step44 + 13); p++, i++, q += 2) {
            k = m1_comboDigits2812F8[(h->rankShownE4 + sub_000529F0() * 6) * 13 + i];
            if (k == -1)
                break;
            h->digit118.x = (float)(h->baseX00 - *p + h->digX0C);
            h->digit118.y = (float)(m1_comboDir281CB8[i & 1] * *p + h->baseY02 + h->digY0E + j);
            h->digit118.sx1C = q[-1];
            h->digit118.sy20 = q[0];
            sub_000150B0(&h->digit118, k);
            dl = sub_00017C00(dl, &h->digit118);
        }
        h->cap250.x = h->digit118.x;
        h->cap250.y = h->digit118.y;
        h->cap250.col8C = (h->alpha40 << 24) + 0x808080;
        dl = sub_00017C00(dl, &h->cap250);
        sub_00014E80(&h->cap250);
    }
    if (h->comboShownE6 >= 5) {
        h->count1B4.x = (float)(h->baseX00 + h->numX08);
        h->count1B4.y = (float)(h->baseY02 + (h->numY0A + j));
        h->count1B4.col8C = (h->alpha114 << 24) | 0x5A6464;
        dl = sub_00017C00(dl, &h->count1B4);
        sx = h->count1B4.sx1C * 0.75f;
        sy = h->count1B4.sy20 * 0.75f;
        dl = sub_00026910(dl, (float)(h->capX04 + h->baseX00) + _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(h->count1B4.sx1C - 1.0f), _mm_set_ss(-48.0f))),
                          (float)(h->capY06 + h->baseY02) + _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(h->count1B4.sy20 - 1.0f), _mm_set_ss(-8.0f))) + (float)j,
                          0, h->comboShownE6, 3, h->count1B4.col8C, sx, sy, 0);
    }
    return dl;
}
