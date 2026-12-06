/* Area m1, file 671: wobbling spin-out state (0x176F00). Names inferred. */
#include <stdint.h>

typedef struct M1Wk671 {
    uint32_t flags00;       /* bit 4 started, bit 5 spinning */
    uint8_t  unk04[0x10 - 0x04];
    float    sway10;        /* +0x10 */
    uint8_t  unk14[4];
    float    spin18;        /* +0x18 */
    float    left1C;        /* +0x1C */
    int32_t  n20;           /* +0x20 */
    float    wob24;         /* +0x24 */
    float    wobT28;        /* +0x28 */
} M1Wk671;
typedef struct M1Ai671 {
    uint8_t unk000[0x58]; int32_t n58; uint8_t unk05C[0x74 - 0x5C]; float f74;
    uint8_t unk078[0x278 - 0x78]; M1Wk671 *w278;
} M1Ai671;
typedef struct M1Ob671 {
    uint8_t unk00[0x58]; float roll58; uint8_t unk5C[0x60 - 0x5C]; float pos60[4];
    float   f70; uint8_t unk74[0x80 - 0x74]; float vel80; float vel84;
} M1Ob671;
extern float m1_frameTime42C858, m1_frameRate42C85C;
void m1_FxSpawn175310(void *o, const float *p, int v);
int  sub_000494D0(int id, const void *pos, int c);
int  sub_001C7EE1(void);                                 /* rand */
int  m1_AiGoto113040(void *o, void *e, int st);

/* 0x176F00: on entry lift the height by 30 x +0x70. Step 0 starts the spin effect and sound
   0x20F, a 90-unit timer and a one-degree roll; step 1 rocks the roll back and forth
   (flipping every 3 units), spends the spin over 90 units and when the timer is out plays
   sound 0x20D and settles; step 2 sways randomly toward zero until 10 units past the
   timer, then clears the spin bit and returns to state 0. Stack args (o e). */
void m1_SpinOut176F00(M1Ob671 *o, M1Ai671 *e) {
    M1Wk671 *w = e->w278;
    float x, r, t;
    if (!(w->flags00 & 0x10)) {
        o->pos60[1] += o->f70 * 30.0f;
        w->flags00 |= 0x10;
    }
    switch (e->n58) {
    case 0:
        w->left1C = w->spin18;
        w->n20 = 0;
        m1_FxSpawn175310(o, &w->spin18, 1);
        sub_000494D0(0x20F, o->pos60, 0);
        e->f74 = 90.0f / m1_frameTime42C858 * m1_frameRate42C85C;
        o->roll58 = m1_frameTime42C858 * 0.0174532924f;
        w->wob24 = m1_frameTime42C858 * 0.0174532924f;
        w->wobT28 = 3.0f / m1_frameTime42C858 * m1_frameRate42C85C;
        e->n58++;
        return;
    case 1:
        if (m1_frameRate42C85C > w->wobT28) {
            x = w->wob24 * -1.0f;
            w->wob24 = x;
            if (0.0f > x)
                w->wob24 = x - m1_frameTime42C858 * 0.00523598818f;
            else
                w->wob24 = m1_frameTime42C858 * 0.00523598818f + x;
            t = 3.0f / m1_frameTime42C858 * m1_frameRate42C85C;
        } else {
            o->roll58 += w->wob24 * 0.333333343f;
            t = w->wobT28 - m1_frameRate42C85C;
        }
        w->wobT28 = t;
        o->vel84 = 0.0f - w->spin18 / (90.0f / m1_frameTime42C858);
        w->left1C -= w->spin18 / (90.0f / m1_frameTime42C858);
        if (m1_frameRate42C85C > e->f74) {
            sub_000494D0(0x20D, o->pos60, 0);
            w->sway10 = 0.0f;
            o->roll58 = 0.0f;
            e->n58++;
        }
        return;
    case 2:
        if (-10.0f / m1_frameTime42C858 * m1_frameRate42C85C > e->f74) {
            o->vel80 = 0.0f - w->sway10;
            e->w278->flags00 &= ~0x20u;
            m1_AiGoto113040(o, e, 0);
            return;
        }
        r = (float)(sub_001C7EE1() % 10) * 0.100000001f;
        if (0.0f > w->sway10) {
            w->sway10 += m1_frameTime42C858 * r;
            o->vel80 = m1_frameTime42C858 * r;
        } else {
            w->sway10 -= m1_frameTime42C858 * r;
            o->vel80 = 0.0f - m1_frameTime42C858 * r;
        }
        return;
    }
}
