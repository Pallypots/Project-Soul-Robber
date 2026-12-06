/* Area m1, file 675: shatter start (0x1859C0). Names inferred. */
#include <stdint.h>

typedef struct M1Jt675 {
    float    m00[12];       /* +0x00 orientation rows */
    float    vel30[4];      /* +0x30 */
    uint8_t  unk40[0x70 - 0x40];
    float    pos70[4];      /* +0x70 */
    uint8_t  unk80[0x90 - 0x80];
    uint32_t flags90;       /* +0x90 */
    uint8_t  unk94[0x17C - 0x94];
    int32_t  i17C;          /* +0x17C */
} M1Jt675;
typedef struct M1Md675 { uint8_t unk00[0x8C]; int32_t state8C; } M1Md675;
typedef struct M1Rn675 { uint8_t unk00[0xBC]; uint32_t flagsBC; } M1Rn675;
typedef struct M1Sk675 { uint8_t unk00[0x14]; M1Rn675 *rn14; } M1Sk675;
typedef struct M1Ob675 {
    uint8_t  unk00[0x10]; uint32_t flags10; uint8_t unk14[0x20 - 0x14];
    M1Md675 *md20; uint8_t unk24[0x30 - 0x24]; M1Sk675 *sk30;
    uint8_t  unk34[0x60 - 0x34]; float pos60[4];
} M1Ob675;
typedef struct M1Wk675 { uint8_t unk00[0x18]; uint32_t flags18; } M1Wk675;
typedef struct M1Ai675 {
    uint8_t unk000[0x74]; float f74; uint8_t unk078[0x278 - 0x78]; M1Wk675 *w278;
} M1Ai675;
extern float m1_frameTime42C858, m1_frameRate42C85C;
void     sub_0001D190(void *o);
M1Jt675 *sub_0001D0F0(void *o, int k);
int      sub_001C7EE1(void);                                     /* rand */
void    *sub_00035D80(void *o, int a, int b);
int      sub_000494D0(int id, const void *pos, int c);
void     r1e_PartValues(int *n, int a, void *o);                 /* 0x0001E7D0 */
void     sub_001AD9F0(float *d, const float *a, const float *b);  /* d = a - b */
float    sub_001AD9D0(const float *a, const float *b);            /* dot */
void     sub_001AD7E0(float *d, const float *s);                  /* normalize */
void     sub_00145C50(float *d, const float *s, float angle);     /* rotate s about Y */
void     sub_001ADA60(float *d, const float *a, const float *b);  /* cross */
float    sub_001A3ED0(float x);                                   /* sin */
float    sub_001A3EE0(float x);                                   /* cos */
void     r3b_Fwd145A40(float *m, const float *q);                 /* quaternion to rows */
void     sub_001ADBA0(float *d, const float *s, float k);         /* scale */
void     sub_001ADA40(void *dst, const float *src);               /* orientation copy */
void     sub_000F5D40(void *d, const void *s);                    /* 16-byte copy */

/* 0x1859C0: break o apart: mark it (flags 0xD), play sound 0x11B, and once the model is
   in state 9 sends every joint after the first flying out from the first joint's
   position (straight up and back when they coincide), turned up to 60 degrees about the
   vertical, with a random tumble of 1..21 degrees per frame (half step) about the axis
   across its flight and a speed of up to 100 units. Stack args (o e). */
void m1_Shatter1859C0(M1Ob675 *o, M1Ai675 *e)
{
    M1Wk675 *w = e->w278;
    M1Jt675 *base, *j;
    float *bp;
    float up[4], d[4], ax[4], q[4], m[16];
    float s, cs, sn;
    int n, i;

    up[0] = 0.0f;
    up[1] = 1.0f;
    up[2] = 0.0f;
    up[3] = 0.0f;
    sub_0001D190(o);
    o->flags10 |= 0xD;
    w->flags18 |= 0x1000;
    e->f74 = 1.0f;
    w->flags18 &= ~2u;
    o->sk30->rn14->flagsBC |= 2;
    sub_0001D0F0(o, 0)->flags90 |= 0x20;
    base = sub_0001D0F0(o, 4);
    sub_001C7EE1();
    sub_00035D80(o, 2, 1);
    sub_000494D0(0x11B, o->pos60, 0);
    if (o->md20->state8C != 9)
        for (;;);
    r1e_PartValues(&n, 0, o);
    i = 1;
    if (n <= 1)
        return;
    bp = base->pos70;
    do {
        j = sub_0001D0F0(o, i);
        j->flags90 |= 0x20;
        j->i17C = 0;
        sub_001AD9F0(d, j->pos70, bp);
        if (0.0 >= sub_001AD9D0(d, d)) {
            d[1] = -1.0f;
            d[2] = 0.2f;
            d[3] = 0.0f;
            d[0] = 0.0f;
        } else {
            sub_001AD7E0(d, d);
        }
        sub_00145C50(d, d, (float)sub_001C7EE1() * 3.05185094e-05f * 60.0f * 0.0174532924f);
        sub_001ADA60(ax, d, up);
        s = ((float)sub_001C7EE1() * 3.05185094e-05f * 20.0f * 0.0174532924f + 0.0174532924f)
            * m1_frameTime42C858 * 0.5f;
        sn = sub_001A3ED0(s);
        cs = sub_001A3EE0(s);
        sub_001ADBA0(q, ax, sn);
        q[3] = cs;
        r3b_Fwd145A40(m, q);
        sub_001ADBA0(d, d, (float)sub_001C7EE1() * 3.05185094e-05f * 10.0f * 10.0f * m1_frameRate42C85C);
        d[3] = 1.0f;
        sub_001ADA40(j, m);
        sub_000F5D40(j->vel30, d);
        i++;
    } while (i < n);
}
