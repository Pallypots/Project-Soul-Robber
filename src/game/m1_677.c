/* Area m1, file 677: carried-into-the-pit sequence (0xF1660). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Cl677 { uint8_t unk00[0xC4]; float lenC4; uint8_t unkC8[0xD8 - 0xC8]; float nowD8; } M1Cl677;
typedef struct M1An677 { uint8_t unk00[0x14]; M1Cl677 *clip14; } M1An677;
typedef struct M1Ob677 {
    uint8_t  unk000[0x20];
    uint8_t *model20;       /* +0x20 (+0x30 / +0x70 positions) */
    uint8_t  unk024[0x30 - 0x24];
    M1An677 *anim30;        /* +0x30 */
    uint8_t  unk034[0x54 - 0x34];
    float    yaw54;         /* +0x54 */
    uint8_t  unk058[0x60 - 0x58];
    float    pos60[4];      /* +0x60 */
    uint8_t  unk070[0x10C - 0x70];
    float    f10C;          /* +0x10C */
    uint8_t  unk110[0x128 - 0x110];
    uint8_t  b128;          /* +0x128 ground contact bits */
} M1Ob677;
typedef struct M1Hd677 {
    uint8_t  unk000[0x8C];
    M1Ob677 *carrier8C;     /* +0x8C */
    float    pos90[4];      /* +0x90 */
    uint8_t  unk0A0[4];
    float    spinA4;        /* +0xA4 */
} M1Hd677;
extern float m1_frameRate42C85C;
extern const float m1_pit318C00[4];                     /* 0x00318C00 */
M1Ob677 *sub_000A42A0(int k);
void     sub_001B2080(void *m);
void     sub_001B2020(void *joint, void *m);
void    *sub_0001D0F0(void *o, int k);
void    *sub_0001D960(void *o, int k);
float    sub_001A3ED0(float x);                          /* sin */
float    sub_001A3EE0(float x);                          /* cos */
void     sub_000F5D40(void *d, const void *s);           /* 16-byte copy */
__m128   m1_AngleToPoint10A140(M1Ob677 *o, const float *p);   /* regargs o=ESI p=EAX; result in XMM0 */
void     r4e_MatIdentity(float *m);                      /* 0x001AD940 */
void     sub_001AD8E0(float *d, const float *m, float a); /* rotate about Y */
int      sub_001AEE90(M1Cl677 *c, int k);
void     sub_000F3D10(void *o, void *s, int k);

/* 0xF1660: past 100% of the clip set +0x10C to 5; past 50% on the ground, once, take
   carrier slot 0: attach o's model to its joint 1, move o by the carrier's yaw (its
   position, the model's two positions and h's +0x90 all get the turned point), face
   away from the pit point (0x00318C00) and reset the spin to -pi and +0x10C to 0.
   Between 50% and 92% spin by -4.49 per second (wrapped to +-pi) and set joint 1's
   rows to that turn. A clip event bit 2 sends part 5 message 0. Stack args (o h). */
void m1_PitCarry0F1660(M1Ob677 *o, M1Hd677 *h)
{
    M1Cl677 *c;
    float v[4];
    float m[16];
    float r, sn, cs, x;
    uint8_t *j;
    volatile float spin;    /* keeps the -4.49 constant (cl would subtract 4.49) */

    c = o->anim30->clip14;
    r = c->nowD8 / c->lenC4;
    if (r > 100.0f) {
        o->f10C = 5.0f;
    } else if (r > 50.0f && (o->b128 & 0x18) && h->carrier8C == 0
               && (h->carrier8C = sub_000A42A0(0)) != 0) {
        sub_001B2080(o->model20);
        sub_001B2020(sub_0001D0F0(h->carrier8C, 1), o->model20);
        sn = sub_001A3ED0(h->carrier8C->yaw54);
        cs = sub_001A3EE0(h->carrier8C->yaw54);
        v[0] = cs * o->pos60[0] - sn * o->pos60[2];
        v[1] = o->pos60[1];
        v[2] = cs * o->pos60[2] + sn * o->pos60[0];
        v[3] = 1.0f;
        sub_000F5D40(o->pos60, v);
        sub_000F5D40(o->model20 + 0x30, v);
        sub_000F5D40(o->model20 + 0x70, v);
        sub_000F5D40(h->pos90, v);
        o->yaw54 = _mm_cvtss_f32(m1_AngleToPoint10A140(o, m1_pit318C00)) + o->yaw54 + 3.14159274f;
        h->spinA4 = -3.14159274f;
        o->f10C = 0.0f;
    }
    c = o->anim30->clip14;
    r = c->nowD8 / c->lenC4;
    if (r >= 50.0f && 92.0f > r) {
        spin = -4.48798990f;
        h->spinA4 += m1_frameRate42C85C * spin;
        if (h->spinA4 > 3.14159274f) {
            x = h->spinA4;
            do
                x -= 6.28318548f;
            while (x > 3.14159274f);
            h->spinA4 = x;
        }
        if (-3.14159274f > h->spinA4) {
            x = h->spinA4;
            do
                x += 6.28318548f;
            while (-3.14159274f > x);
            h->spinA4 = x;
        }
        j = (uint8_t *)sub_0001D0F0(o, 1);
        r4e_MatIdentity(m);
        sub_001AD8E0(m, m, h->spinA4);
        sub_000F5D40(j, &m[0]);
        sub_000F5D40(j + 0x10, &m[4]);
        sub_000F5D40(j + 0x20, &m[8]);
    }
    if (sub_001AEE90(o->anim30->clip14, 0) & 2)
        sub_000F3D10(o, sub_0001D960(o, 5), 0);
}
