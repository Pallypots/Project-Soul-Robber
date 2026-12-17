/* Area m1, file 739: turn toward a point by at most a step (0x00098320). Names inferred. */
#include <stdint.h>

typedef struct M1TAim739 { uint8_t unk00[0x40]; float fwd40[4]; } M1TAim739;
typedef struct M1TOwn739 { uint8_t unk00[0x20]; M1TAim739 *aim20; } M1TOwn739;
typedef struct M1TObj739 {
    uint8_t    unk000[0x70];
    float      pos70[4];        /* +0x070 */
    uint8_t    unk080[4];
    float      yaw84;           /* +0x084 */
    uint8_t    unk088[0x120 - 0x88];
    M1TOwn739 *own120;          /* +0x120 */
} M1TObj739;

void  sub_001AD9F0(float *dst, const float *a, const float *b);   /* a - b */
void  sub_000F5D40(float *dst, const float *src);
float sub_001B27C0(const float *a, const float *b);               /* signed flat angle */
float sub_001A3F30(float a);                                      /* fabsf */

/* 0x00098320: turns o's yaw toward pt (relative to its owner's forward
   vector) by at most step, then wraps it to +-pi. o comes in ESI and pt
   in ECX; written as ordinary parameters. */
void m1_TurnToward098320(M1TObj739 *o, const float *pt, float step)
{
    float d[4], f[4];
    float a;
    M1TOwn739 *w = o->own120;

    sub_001AD9F0(d, pt, o->pos70);
    sub_000F5D40(f, w->aim20->fwd40);
    a = sub_001B27C0(f, d);
    if (sub_001A3F30(step) >= sub_001A3F30(a))
        o->yaw84 = o->yaw84 + a;
    else if (a > 0.0f)
        o->yaw84 = o->yaw84 + step;
    else
        o->yaw84 = o->yaw84 - step;
    while (o->yaw84 > 3.1415927f)
        o->yaw84 -= 6.2831855f;
    while (-3.1415927f > o->yaw84)
        o->yaw84 += 6.2831855f;
}
