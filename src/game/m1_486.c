/* Area m1, file 486: rising, spinning platform (0x0009EA70). Names inferred. */
#include "m1_lift.h"

extern float a50_frameSeconds;            /* 0x0042C85C */
extern float a50_framesPerSecond;         /* 0x0042C964 */
void  sub_001AD940(void *model);

#define M1_PI 3.1415927f
#define M1_2PI 6.2831855f

/* 0x0009EA70: state 0 resets the platform, 1 returns to the saved state, 2/3 start or
   stop turning, 4/5 lower or raise it over riseTime (6/7 snap it), 8/9 spin the turn up
   or down; every frame applies both speeds and wraps the angle to -pi..pi. */
void m1_LiftStep09EA70(M1Lift *o)
{
    void *model = o->obj120->model24;
    float lim;
    switch (o->state40) {
    case 0:
        o->flags00 = (o->flags00 & ~0x600) | 0x30;
        sub_001AD940(model);
        o->prev110 = 0;
        o->vel100 = 0.0f;
        o->spin104 = 0.0f;
        o->height74 = 0.0f;
        o->state40 = 2;
        break;
    case 1:
        o->state40 = o->prev110;
        break;
    case 2:
        o->spin104 = a50_frameSeconds * m1_liftParam2E17A8.turnRate;
        o->state40 = 1;
        break;
    case 3:
        o->spin104 = 0.0f;
        o->state40 = 1;
        break;
    case 4:
        o->vel100 = m1_liftParam2E17A8.height * -1.0f / (a50_framesPerSecond * m1_liftParam2E17A8.riseTime);
        if (0.0f < o->height74)
            break;
        o->vel100 = 0.0f;
        o->height74 = 0.0f;
        o->state40 = 1;
        break;
    case 5:
        o->vel100 = m1_liftParam2E17A8.height / (a50_framesPerSecond * m1_liftParam2E17A8.riseTime);
        if (o->height74 < m1_liftParam2E17A8.height)
            break;
        o->vel100 = 0.0f;
        o->height74 = m1_liftParam2E17A8.height;
        o->state40 = 1;
        break;
    case 6:
        o->vel100 = 0.0f;
        o->height74 = 0.0f;
        o->state40 = 1;
        break;
    case 7:
        o->vel100 = 0.0f;
        o->height74 = m1_liftParam2E17A8.height;
        o->state40 = 1;
        break;
    case 8:
        lim = a50_frameSeconds * m1_liftParam2E17A8.turnRate;
        o->spin104 += a50_frameSeconds * m1_liftParam2E17A8.turnRate / (m1_liftParam2E17A8.spinUp * a50_framesPerSecond);
        if (o->spin104 < lim)
            break;
        o->spin104 = lim;
        o->state40 = 1;
        break;
    case 9:
        o->spin104 -= a50_frameSeconds * m1_liftParam2E17A8.turnRate / (m1_liftParam2E17A8.spinDown * a50_framesPerSecond);
        if (0.0f < o->spin104)
            break;
        o->spin104 = 0.0f;
        o->state40 = 1;
        break;
    }
    o->prev110 = o->state40;
    o->height74 += o->vel100;
    o->angle84 += o->spin104;
    if (o->angle84 >= M1_PI) {
        float a = o->angle84;
        do
            a -= M1_2PI;
        while (a >= M1_PI);
        o->angle84 = a;
    }
    if (-M1_PI >= o->angle84) {
        float a = o->angle84;
        do
            a += M1_2PI;
        while (-M1_PI >= a);
        o->angle84 = a;
    }
}
