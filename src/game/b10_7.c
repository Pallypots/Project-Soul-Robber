/* Area b10, file 7: scripted swing of an enemy's limb (0x0011E790). Names inferred. */
#include <stdint.h>
#include "b10.h"

#define B10_END7 3.40282347e+38f     /* FLT_MAX: end of a swing pattern */

typedef struct B10Step7 { float ang; float rate; } B10Step7;  /* target angle, progress per frame */
typedef struct B10Swing7 {
    uint8_t unk00[0x10];
    float   pattern10;              /* +0x10 pattern number (0-9) */
    float   step14;                 /* +0x14 step within the pattern */
    float   t18;                    /* +0x18 0..1 blend to the step's angle */
} B10Swing7;
typedef struct B10Limb7 {
    uint8_t unk000[0x50];
    float   pos50[4];               /* +0x50 */
    uint8_t unk060[0xB8 - 0x60];
    float   from0B8[16];            /* +0xB8 start pose (row 1 at +0xC8) */
    float   cur0F8[16];             /* +0xF8 blended pose */
    float   to138[16];              /* +0x138 target pose */
} B10Limb7;
typedef struct B10Enemy7 { uint8_t unk000[0x278]; B10Limb7 *limb278; } B10Enemy7;

extern float a50_frameUnits;        /* 0x0042C858 */
extern float b10_frameDelta;        /* 0x0042C85C */
void sub_001AD940(void *m);
void sub_00145AA0(void *dst, const void *src, const void *axis, float ang);
void sub_001ADA40(void *a, const void *p);
void sub_00145A50(void *from, void *to, void *out, float t);
void sub_001ADBA0(void *dst, const void *v, float s);

/* 0x11E790: step a limb through one of ten swing patterns. Each pattern is
   up to seven target angles about the limb's z axis; at the start of a step
   the limb's pose is saved and the target pose built, then the pose blends
   over t. Patterns 0-3 also push the limb along its y axis. When a pattern
   reaches its end marker the swing node is released. */
#pragma optimize("s", on)   /* imul by 7, as the original */
void b10_LimbSwing11E790(int unused, B10Enemy7 *e, B10Swing7 *s)
{
    B10Step7 t[10][7];
    float v[4];
    float m[16];
    float fu = a50_frameUnits;
    B10Limb7 *l;
    B10Step7 *volatile st;     /* step kept as a pointer (field +4 read through it) */
    int p;

    t[0][0].ang = 2.09439516f; t[0][0].rate = fu * 0.0500000007f;
    t[0][1].ang = -2.09439516f; t[0][1].rate = fu * 0.0500000007f;
    t[0][2].ang = 0.0f; t[0][2].rate = fu * 0.0500000007f;
    t[0][3].ang = B10_END7; t[0][3].rate = 0.0f;
    t[0][4].ang = 0.0f; t[0][4].rate = 0.0f;
    t[0][5].ang = 0.0f; t[0][5].rate = 0.0f;
    t[0][6].ang = 0.0f; t[0][6].rate = 0.0f;
    t[1][0].ang = -2.09439516f; t[1][0].rate = fu * 0.0500000007f;
    t[1][1].ang = 2.09439516f; t[1][1].rate = fu * 0.0500000007f;
    t[1][2].ang = 0.0f; t[1][2].rate = fu * 0.0500000007f;
    t[1][3].ang = B10_END7; t[1][3].rate = 0.0f;
    t[1][4].ang = 0.0f; t[1][4].rate = 0.0f;
    t[1][5].ang = 0.0f; t[1][5].rate = 0.0f;
    t[1][6].ang = 0.0f; t[1][6].rate = 0.0f;
    t[2][0].ang = 2.09439516f; t[2][0].rate = fu * 0.0500000007f;
    t[2][1].ang = -2.09439516f; t[2][1].rate = fu * 0.0500000007f;
    t[2][2].ang = 0.0f; t[2][2].rate = fu * 0.0500000007f;
    t[2][3].ang = -2.09439516f; t[2][3].rate = fu * 0.0500000007f;
    t[2][4].ang = 2.09439516f; t[2][4].rate = fu * 0.0500000007f;
    t[2][5].ang = 0.0f; t[2][5].rate = fu * 0.0500000007f;
    t[2][6].ang = B10_END7; t[2][6].rate = 0.0f;
    t[3][0].ang = -2.09439516f; t[3][0].rate = fu * 0.0500000007f;
    t[3][1].ang = 2.09439516f; t[3][1].rate = fu * 0.0500000007f;
    t[3][2].ang = 0.0f; t[3][2].rate = fu * 0.0500000007f;
    t[3][3].ang = 2.09439516f; t[3][3].rate = fu * 0.0500000007f;
    t[3][4].ang = -2.09439516f; t[3][4].rate = fu * 0.0500000007f;
    t[3][5].ang = 0.0f; t[3][5].rate = fu * 0.0500000007f;
    t[3][6].ang = B10_END7; t[3][6].rate = 0.0f;
    t[4][0].ang = -0.785398185f; t[4][0].rate = fu * 0.0833333358f;
    t[4][1].ang = B10_END7; t[4][1].rate = 0.0f;
    t[4][2].ang = 0.0f; t[4][2].rate = 0.0f;
    t[4][3].ang = 0.0f; t[4][3].rate = 0.0f;
    t[4][4].ang = 0.0f; t[4][4].rate = 0.0f;
    t[4][5].ang = 0.0f; t[4][5].rate = 0.0f;
    t[4][6].ang = 0.0f; t[4][6].rate = 0.0f;
    t[5][0].ang = -0.785398185f; t[5][0].rate = fu * 0.0833333358f;
    t[5][1].ang = B10_END7; t[5][1].rate = 0.0f;
    t[5][2].ang = 0.0f; t[5][2].rate = 0.0f;
    t[5][3].ang = 0.0f; t[5][3].rate = 0.0f;
    t[5][4].ang = 0.0f; t[5][4].rate = 0.0f;
    t[5][5].ang = 0.0f; t[5][5].rate = 0.0f;
    t[5][6].ang = 0.0f; t[5][6].rate = 0.0f;
    t[6][0].ang = -1.48352993f; t[6][0].rate = fu * 0.0277777761f;
    t[6][1].ang = -2.96705985f; t[6][1].rate = fu * 0.0277777761f;
    t[6][2].ang = 1.57079637f; t[6][2].rate = fu * 0.0416666679f;
    t[6][3].ang = 0.0f; t[6][3].rate = fu * 0.0416666679f;
    t[6][4].ang = B10_END7; t[6][4].rate = 0.0f;
    t[6][5].ang = 0.0f; t[6][5].rate = 0.0f;
    t[6][6].ang = 0.0f; t[6][6].rate = 0.0f;
    t[7][0].ang = -0.52359879f; t[7][0].rate = fu * 0.0555555522f;
    t[7][1].ang = -1.39626348f; t[7][1].rate = fu * 0.0416666679f;
    t[7][2].ang = B10_END7; t[7][2].rate = 0.0f;
    t[7][3].ang = 0.0f; t[7][3].rate = 0.0f;
    t[7][4].ang = 0.0f; t[7][4].rate = 0.0f;
    t[7][5].ang = 0.0f; t[7][5].rate = 0.0f;
    t[7][6].ang = 0.0f; t[7][6].rate = 0.0f;
    t[8][0].ang = 2.3561945f; t[8][0].rate = fu * 0.020833334f;
    t[8][1].ang = 1.48352993f; t[8][1].rate = fu * 0.0277777761f;
    t[8][2].ang = 0.0f; t[8][2].rate = fu * 0.0277777761f;
    t[8][3].ang = B10_END7; t[8][3].rate = 0.0f;
    t[8][4].ang = 0.0f; t[8][4].rate = 0.0f;
    t[8][5].ang = 0.0f; t[8][5].rate = 0.0f;
    t[8][6].ang = 0.0f; t[8][6].rate = 0.0f;
    t[9][0].ang = -0.785398185f; t[9][0].rate = fu * 0.0333333351f;
    t[9][1].ang = -1.04719758f; t[9][1].rate = fu * 0.0333333351f;
    t[9][2].ang = B10_END7; t[9][2].rate = 0.0f;
    t[9][3].ang = 0.0f; t[9][3].rate = 0.0f;
    t[9][4].ang = 0.0f; t[9][4].rate = 0.0f;
    t[9][5].ang = 0.0f; t[9][5].rate = 0.0f;
    t[9][6].ang = 0.0f; t[9][6].rate = 0.0f;

    l = e->limb278;
    st = &t[(int)s->pattern10][(int)s->step14];
    if (s->t18 == 0.0f) {
        sub_001AD940(m);
        sub_00145AA0(m, m, &m[8], st->ang);
        sub_001ADA40(l->cur0F8, l->from0B8);
        sub_001ADA40(l->to138, m);
    }
    sub_00145A50(l->from0B8, l->to138, l->cur0F8, s->t18);
    s->t18 += st->rate;
    if (s->t18 > 1.0f) {
        s->t18 = 0.0f;
        s->step14 += 1.0f;
    }
    p = (int)s->pattern10;
    if (p == 0 || p == 1 || p == 2 || p == 3) {
        b10_VecOp2(v, &l->from0B8[4]);
        sub_001ADBA0(l->pos50, v, b10_frameDelta * -50.0f);
    }
    if (t[(int)s->pattern10][(int)s->step14].ang == B10_END7)
        sub_00113370((B10Enemy *)e, (B10Node *)s);
}
