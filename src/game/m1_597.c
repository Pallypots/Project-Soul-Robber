/* Area m1, file 597: spinning partner on a path (0x00090580). Names inferred. */
#include <stdint.h>
#include "m1_seq.h"
#include "m1_pool150.h"

typedef struct M1PathPt597 { float x, z; } M1PathPt597;
/* the argument slot doubles as a float scratch for the angle wraps */
typedef union M1Arg597 { M1Actor260 *a; volatile float t; } M1Arg597;

extern float       m1_frameUnits42C858;             /* 0x0042C858 frame time in 1/60 s units */
extern float       m1_fps42C964;                    /* 0x0042C964 */
extern M1PathPt597 m1_spinPath271108[];             /* 0x00271108 path points */
void  sub_001AD940(float *m);
void  sub_001AD8B0(float *d, const float *s, float a);
void  sub_001AD8E0(float *d, const float *s, float a);
void  sub_001ADA40(float *d, const float *m);
void  sub_001AD9B0(float *d, const float *m, const float *v);
void  sub_000F5D40(void *dst, const void *src);     /* copy vec4 */
float sub_001B2770(const float *a, const float *b); /* distance */
float sub_00113290(void *o, const float *pos);      /* target position in the model's frame */
int   sub_000494D0(int id, const float *pos, int a); /* start a looping sound */
void  sub_00048250(int h);                          /* stop a sound */
int   m1_SndPlayAt49700(int id, int r, int g, int b, const void *pos, int a, float size, int c);
int   sub_00035D80(void *o, int a, int b);
void  sub_00034F00(int h, void *o, int n);
void  aab_Free33A40(int h);
void  aab_SlotA4870(M1Actor260 *a, float t);
void  rtc_ProximityShock(M1Actor260 *a);
void  sub_000A41D0(M1Actor260 *a, int n);
void  sub_000A5440(M1Actor260 *a);

/* 0x00090580: one frame of a partner that spins along a path. 0: reset,
   loop sound 0x165. 1: spin (yaw +0.088 per frame, wrapped to +-pi), roll
   forward until within 5 of the first point -> 2. 2/3: aim at path point
   i114 and follow it, sound 0x29D and effect when bit 0x200 is set late,
   effect 1 and sound when touched, turn toward the target when bumped,
   shrink once it has climbed past 15; past height 100 -> 4, else next
   point within 5 (up to 0xB2). 4: free effects and sound, remove. */
void m1_PartnerSpin90580(M1Arg597 u)
{
    M1Actor260 *a = u.a;
    M1Pool150 *p;
    float *mo;
    float v[4];
    float m[16];

    a->f100 += 1.0f;
    p = a->obj120;
    mo = p->m24;
    switch (a->state40) {
    case 0:
        a->flags00 = (a->flags00 & ~0xE00) | 0x30;
        sub_001AD940(mo);
        a->vB0[0] = -95.3f;
        a->t98 = 0.0f;
        a->bounces94 = 0.0f;
        a->spin90 = 0.0f;
        a->i114 = 0;
        a->f100 = 0.0f;
        a->vB0[2] = -4.4f;
        a->vB0[1] = 0.0f;
        a->vB0[3] = 0.0f;
        a->h154 = sub_000494D0(0x165, a->obj120->pos60, 1);
        goto next;
    case 1:
        u.t = (float)(m1_frameUnits42C858 * 0.08796459674835205 + a->v80[0]);
        a->v80[0] = u.t;
        if (u.t > 3.14159274f)
            a->v80[0] = u.t - 6.28318548f;
        if (-3.14159274f > a->v80[0])
            a->v80[0] += 6.28318548f;
        sub_001AD940(m);
        sub_001AD8B0(m, m, a->v80[0]);
        sub_001ADA40(mo, m);
        v[0] = 0.0f;
        v[1] = (float)(m1_frameUnits42C858 * 0.29);
        v[2] = (float)(m1_frameUnits42C858 * -0.84);
        v[3] = 1.0f;
        sub_001AD940(m);
        sub_001AD8E0(m, m, a->v80[1]);
        sub_001AD9B0(v, m, v);
        sub_000F5D40(&a->spin90, v);
        if (5.0 > sub_001B2770(p->pos60, a->vB0)) {
            a->flags00 &= ~0x20;
            a->i114++;
            sub_00048250(a->h154);
            a->flags00 |= 0x200;
            a->state40++;
        }
        break;
    case 2:
        a->vB0[0] = m1_spinPath271108[a->i114].x;
        a->vB0[2] = m1_spinPath271108[a->i114].z;
        a->state40 = 3;
        /* fall through */
    case 3:
        sub_000F5D40(a->v70, p->pos60);
        if ((a->flags00 & 0x200) && a->f100 > m1_fps42C964 * 1.5) {
            m1_SndPlayAt49700(0x29D, 0x80, 0x80, 0x80, a->obj120->pos60, 0, 520.0f, 0);
            sub_00034F00(sub_00035D80(p, 0, 3), p, -1);
            a->flags00 &= ~0x200;
        }
        if (!(a->flags00 & 0x400) && (p->b128 & 8)) {
            a->flags00 |= 0x400;
            a->h14C = sub_00035D80(p, 1, 3);
            sub_00034F00(a->h14C, p, -1);
            a->h154 = sub_000494D0(0x165, a->obj120->pos60, 1);
        }
        u.t = (float)(m1_frameUnits42C858 * 0.08796459674835205 + a->v80[0]);
        a->v80[0] = u.t;
        if (u.t > 3.14159274f)
            a->v80[0] = u.t - 6.28318548f;
        if (-3.14159274f > a->v80[0])
            a->v80[0] += 6.28318548f;
        sub_001AD940(m);
        sub_001AD8B0(m, m, a->v80[0]);
        sub_001ADA40(mo, m);
        if (!(a->flags00 & 0x800) && (p->b128 & 6)) {
            u.t = sub_00113290(a->obj120, a->vB0) * 0.0333333351f + a->v80[1];
            a->v80[1] = u.t;
            if (u.t > 3.14159274f)
                a->v80[1] = u.t - 6.28318548f;
            if (-3.14159274f > a->v80[1])
                a->v80[1] += 6.28318548f;
        }
        if (a->flags00 & 0x800) {
            u.t = (float)(a->f10 - m1_frameUnits42C858 * 0.01);
            if (0.2 > u.t)
                u.t = 0.2f;
            aab_SlotA4870(a, u.t);
        } else if (a->v70[1] > 15.0f) {
            a->flags00 |= 0x800;
            a->obj120->flags0C &= ~0x80;
        }
        if (!(100.0f > a->v70[1]))
            goto next;
        v[2] = (float)(m1_frameUnits42C858 * -0.84);
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[3] = 1.0f;
        if (!(a->flags00 & 0x200))
            rtc_ProximityShock(a);
        sub_001AD940(m);
        sub_001AD8E0(m, m, a->v80[1]);
        sub_001AD9B0(v, m, v);
        sub_000F5D40(&a->spin90, v);
        if (5.0 > sub_001B2770(p->pos60, a->vB0) && a->i114 < 0xB2) {
            a->i114++;
            a->state40--;
        }
        break;
    next:
        a->state40++;
        break;
    case 4:
        aab_Free33A40(a->h14C);
        a->h14C = 0;
        sub_00048250(a->h154);
        a->h154 = -1;
        sub_000A41D0(a, -1);
        sub_000A5440(a);
        break;
    }
}
