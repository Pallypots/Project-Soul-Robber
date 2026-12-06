/* Area m1, file 669: circling flyer steered through a ring of ten points (0x17A440).
   Names inferred. */
#include <stdint.h>

typedef struct M1Ob669 {
    uint8_t unk00[0x54]; float yaw54; float roll58; uint8_t unk5C[0x60 - 0x5C]; float pos60[4];
} M1Ob669;
typedef struct M1Wk669 {
    uint32_t flags00;   /* bit 0 ring half, bit 1 direction, bit 2 fast turn, bit 5 in view */
    float    pt04[4];   /* current target point */
    int32_t  idx14;     /* ring point 0..9 */
    uint8_t  unk18[4];
    float    turn1C;    /* yaw step per frame */
} M1Wk669;
typedef struct M1Ai669 {
    uint8_t unk000[0x58]; int32_t n58; uint8_t unk05C[0x6C - 0x5C]; int32_t fx6C;
    uint8_t unk070[0x74 - 0x70]; float f74; uint8_t unk078[0xF8 - 0x78]; int32_t iF8;
    uint8_t unk0FC[0x104 - 0xFC]; void *tgt104; uint8_t unk108[0x278 - 0x108]; M1Wk669 *w278;
} M1Ai669;
typedef struct M1Tm669 { uint8_t unk00[0x10]; int32_t i10; } M1Tm669;
extern void *g_playerObj;
extern float m1_frameTime42C858, m1_frameRate42C85C;
extern const float m1_ringPts32B4F0[20][4];   /* 0x0032B4F0 two rings of ten points */
M1Tm669 *sub_00113430(void *e, int k);
int   sub_000494D0(int id, const void *pos, int c);
void  sub_000F5D40(void *d, const void *s);       /* 16-byte copy */
float sub_00113290(void *o, const float *pos);    /* signed angle to a point */
int   sub_001C7EE1(void);                          /* rand */

/* 0x17A440: step 0 starts the loop sound (0x215) aimed at the player; step 1 takes the
   next ring point and sets a slow turn toward it for 20 units; step 2 turns and banks
   (bank clamped to about 25.7 degrees, damped while turning fast), switches to a fast turn
   when the timer runs out, wraps the yaw, and once the point has been in front (within 35
   degrees) and is now behind, at points 1 / 9 may swap ring half and direction (half the
   time each) and at points 4 / 6 may reverse (one time in four), then steps to the next
   point and goes back to step 1. Stack args (o e). */
void m1_RingFly17A440(M1Ob669 *o, M1Ai669 *e) {
    M1Wk669 *w = e->w278;
    float a;
    switch (e->n58) {
    case 0:
        sub_00113430(e, 1)->i10 = 0;
        e->tgt104 = g_playerObj;
        e->iF8 = 1;
        e->fx6C = sub_000494D0(0x215, o->pos60, 1);
        e->n58++;
    case 1:
        sub_000F5D40(w->pt04, m1_ringPts32B4F0[((w->flags00 & 1) ? 10 : 0) + w->idx14]);
        w->turn1C = sub_00113290(o, w->pt04) * 0.05f * m1_frameTime42C858;
        e->f74 = m1_frameRate42C85C * 20.0f;
        w->flags00 &= ~0x24u;
        e->n58++;
    case 2:
        o->yaw54 += w->turn1C;
        o->roll58 -= w->turn1C * 0.333333343f;
        if (w->flags00 & 4)
            o->roll58 *= 0.899999976f;
        if (-0.448798954f > o->roll58 || o->roll58 > 0.448798954f)
            o->roll58 = (0.0f > o->roll58) ? -0.448798954f : 0.448798954f;
        if (0.0f > e->f74) {
            w->turn1C = sub_00113290(o, w->pt04) * 0.2f * m1_frameTime42C858;
            e->f74 = m1_frameRate42C85C * 5.0f;
            w->flags00 |= 4;
        } else if (-3.14159274f > o->yaw54 || o->yaw54 > 3.14159274f) {
            o->yaw54 += (0.0f > o->yaw54) ? 6.28318548f : -6.28318548f;
        }
        a = sub_00113290(o, w->pt04);
        if (0.610865235f > a && a > -0.610865235f && !(w->flags00 & 0x20))
            w->flags00 |= 0x20;
        if (!(w->flags00 & 0x20))
            return;
        if (!(a > 1.57079637f || -1.57079637f > a))
            return;
        if (w->idx14 == 1 || w->idx14 == 9) {
            if (sub_001C7EE1() % 2 == 1) {
                w->flags00 ^= 1;
                if (sub_001C7EE1() % 2 == 1)
                    w->flags00 ^= 2;
            }
        } else if (w->idx14 == 4 || w->idx14 == 6) {
            if (!(sub_001C7EE1() & 3))
                w->flags00 ^= 2;
        }
        if (!(w->flags00 & 2)) {
            w->idx14 = (w->idx14 + 1) % 10;
        } else if (--w->idx14 < 0) {
            w->idx14 += 10;
        }
        e->n58--;
        return;
    }
}
