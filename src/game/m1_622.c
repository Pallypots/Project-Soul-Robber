/* Area m1, file 622: HUD bar segment layout (0x00023970). Names inferred. */
#include <stdint.h>

typedef struct M1BarSeg622 { float x00, y04; uint8_t unk08[0x9C - 8]; } M1BarSeg622;
/* The bar seen from segment i's row: the row starts i*0x9C bytes into the
   bar, so its +0x34/+0x38 are segment i's x and y. */
typedef struct M1BarRow622 { uint8_t unk00[0x34]; float x34, y38; uint8_t unk3C[0x9C - 0x3C]; } M1BarRow622;
typedef union M1Bar622 {
    struct {
        uint8_t     flags00;      /* bit 0: shown */
        uint8_t     unk01[0x28 - 1];
        int32_t     w28;          /* +0x28 */
        uint8_t     unk2C[0x34 - 0x2C];
        M1BarSeg622 seg34[4];     /* +0x34 */
    };
    M1BarRow622 row[4];
} M1Bar622;
extern M1Bar622 m1_hudBars37F550[2];   /* 0x0037F550 */
void *m1_TextDraw017C00(void *dl, M1BarSeg622 *s);
void  sub_00014E80(M1BarSeg622 *s);

/* 0x00023970: for both shown bars place the four segments in a row left of
   the bar width (x = b*13 - (w + 200), y = b*46 - 16), nudge the last segment
   right (1, or 7 for bar 1), then draw and update each one. */
void *m1_HudBarLayout023970(void *dl)
{
    M1Bar622 *volatile bv;
    M1Bar622 *bar;
    M1BarSeg622 *s;
    int b, i;
    float x, y;
    volatile int iv;
    M1BarRow622 *volatile rv;
    M1BarRow622 *r;

    for (b = 0; b < 2; b++) {
        bv = &m1_hudBars37F550[b];
        bar = bv;
        if (bar->flags00 & 1) {
            x = (float)b * 13.0f;
            y = (float)b * 46.0f - 16.0f;
            for (i = 0; i < 4; i++) {
                rv = &bar->row[i];
                r = rv;
                s = (M1BarSeg622 *)&r->x34;
                s->x00 = x - ((float)bar->w28 + 200.0f);
                r->y38 = y;
                iv = i;
                if (iv == 3)
                    bar->seg34[3].x00 += b ? 7.0f : 1.0f;
                dl = m1_TextDraw017C00(dl, s);
                sub_00014E80(s);
            }
        }
    }
    return dl;
}
