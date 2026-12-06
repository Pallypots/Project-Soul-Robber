/* Area m1, file 612: move along a velocity and advance a clamped timer (0x000C4AB0). Names inferred. */
#include <stdint.h>

typedef struct M1Mv612 {
    uint32_t flags00;          /* 0x8000000: velocity is already world space */
    uint8_t  unk04[0x10 - 4];
    float    t10;              /* +0x10 timer */
    float    max14;            /* +0x14 */
    float    rate18;           /* +0x18 */
    uint8_t  unk1C[0x24 - 0x1C];
    float    pos24[4];         /* +0x24 */
    float    rot34[4];         /* +0x34 */
    float    vel44[4];         /* +0x44 */
} M1Mv612;

extern float m1_frameTime42C858;                 /* 0x0042C858 */
void sub_00082A30(float *d, const float *q, const float *v);   /* rotate v by q */
void sub_001ADBA0(float *d, const float *s, float k);          /* d = s * k */
void sub_001ADBA0b(float *d, const float *s, float k);         /* alias: keeps the two scale calls */
void sub_001ADAF0(float *d, const float *a, const float *b);   /* d = a + b */

/* 0x000C4AB0: add one frame of velocity to the position (rotated by rot34
   unless flag 0x8000000), then advance t10 by rate18 per frame, clamped to
   0..max14. */
void m1_MoveStepC4AB0(M1Mv612 *o)
{
    float v[4];
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    if (!(o->flags00 & 0x8000000)) {
        sub_00082A30(v, o->rot34, o->vel44);
        sub_001ADBA0(v, v, m1_frameTime42C858);
    } else {
        sub_001ADBA0b(v, o->vel44, m1_frameTime42C858);
    }
    sub_001ADAF0(o->pos24, o->pos24, v);
    o->t10 = o->rate18 * m1_frameTime42C858 + o->t10;
    if (0.0f > o->t10)
        o->t10 = 0.0f;
    if (o->t10 > o->max14)
        o->t10 = o->max14;
}
