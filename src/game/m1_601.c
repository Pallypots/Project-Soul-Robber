/* Area m1, file 601: partner walking a scripted path (0x00092730). Names inferred. */
#include <stdint.h>
#include "m1_seq.h"
#include "m1_pool150.h"

/* the argument slot doubles as a float scratch and as the loop count */
typedef union M1Arg601 { M1Actor260 *a; volatile float f; volatile int32_t n; } M1Arg601;
typedef struct M1PathXZ601 { float x, z; } M1PathXZ601;

extern struct M1Pool150 *g_playerObj;                /* 0x00420E98 */
extern float   m1_frameUnits42C858;                  /* 0x0042C858 frame time in 1/60 s units */
extern float   m1_fps42C964;                         /* 0x0042C964 */
extern int8_t  m1_pathIdx2718E0[][16];               /* 0x002718E0 point numbers, -1 ends */
extern float   m1_pathPts2716A0[][4];                /* 0x002716A0 x, y, z, heading */
extern M1PathXZ601 m1_pathEnd271960[];               /* 0x00271960 */
void  sub_000F5D40(float *d, const float *s);       /* copy vec4 */
int   sub_000A44C0(M1Actor260 *a);                  /* which of the four */
void  sub_001AD940(float *m);
void  sub_001AD8E0(float *d, const float *s, float a);
void  sub_001AD9B0(float *d, const float *m, const float *v);
void  sub_001ADAF0(float *d, const float *a, const float *b);
int   sub_000494D0(int id, const float *pos, int a);
float sub_001B2770(const float *a, const float *b); /* distance */
float sub_00113290(void *o, const float *pos);      /* target position in the model's frame */
void  m1_AnimScale0EE6D0(M1Pool150 *o, float s);
void  sub_000A22C0(M1Actor260 *a, M1Pool150 *pl);
void  m1_GrabReachBA1680(M1Actor260 *a, M1Pool150 *pl);
void  sub_000A41D0(M1Actor260 *a, int n);
void  sub_00048250(int h);                          /* stop a sound */

#define FU m1_frameUnits42C858

/* set the four draw mode words of o's rig */
#define SetMode(o, a, b)                    (o)->rig20->modeE0[0] = (a);            (o)->rig20->modeE0[1] = 0;              (o)->rig20->modeE0[2] = (b);            (o)->rig20->modeE0[3] = 0

/* 0x00092730: one frame of four partners walking path i110 in file. 0:
   face and stand at the first point (the four side by side 35/55/73 to
   the left), footstep sounds 0x31C/0x31F for the first. 1: aim at the next
   point. 2: walk to it (0.6 a frame, turning toward it); near the path's
   end slow to a stop (+0x100 shrinks to 0.2); at the last point step 80
   further and finish; 3: stop them all. */
void m1_PartnerPath92730(M1Arg601 u)
{
    M1Actor260 *a = u.a;
    M1Pool150 *p = a->obj120;
    M1Actor260 *b;
    M1Pool150 *o;
    float *pos;
    float r;
    int k;
    float v[4];
    float m[16];

    switch (a->state40) {
    case 0:
        a->flags00 &= ~0xA40;
        a->i114 = 0;
        p->flags0C |= 0x20;
        k = m1_pathIdx2718E0[a->i110][a->i114];
        r = m1_pathPts2716A0[k][3] * 3.14159274f * 0.00555555569f;
        u.f = r;
        if (a->flags00 & 0x400) {
            u.f = (float)(u.f + 3.1415927410125732);
            r = u.f;
            if (u.f > 3.14159274f)
                r -= 6.28318548f;
            if (-3.14159274f > r)
                r += 6.28318548f;
        }
        a->v80[1] = r;
        p->rot50[1] = r;
        k = m1_pathIdx2718E0[a->i110][a->i114];
        v[0] = m1_pathPts2716A0[k][0];
        v[1] = m1_pathPts2716A0[k][1];
        v[2] = m1_pathPts2716A0[k][2];
        v[3] = 1.0f;
        sub_000F5D40(a->v70, v);
        switch (sub_000A44C0(a)) {
        case 0: v[0] = 0.0f; break;
        case 1: v[0] = -35.0f; break;
        case 2: v[0] = -55.0f; break;
        case 3: v[0] = -73.0f; break;
        }
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
        sub_001AD940(m);
        sub_001AD8E0(m, m, a->v80[1]);
        sub_001AD9B0(v, m, v);
        sub_001ADAF0(a->v70, a->v70, v);
        sub_000F5D40(p->pos60, a->v70);
        if (!sub_000A44C0(a)) {
            a->h154 = sub_000494D0(0x31C, a->obj120->pos60, 1);
            sub_000494D0(0x31F, a->obj120->pos60, 0);
        }
        a->i114++;
        a->state40++;
        a->t98 = 0.0f;
        a->bounces94 = 0.0f;
        a->spin90 = 0.0f;
        return;
    case 1:
        k = m1_pathIdx2718E0[a->i110][a->i114];
        ((int32_t *)a->vB0)[0] = ((int32_t *)m1_pathPts2716A0[k])[0];
        ((int32_t *)a->vB0)[1] = ((int32_t *)m1_pathPts2716A0[k])[1];
        ((int32_t *)a->vB0)[2] = ((int32_t *)m1_pathPts2716A0[k])[2];
        a->vB0[3] = 1.0f;
        a->state40 = 2;
        /* fall through */
    case 2:
        pos = p->pos60;
        sub_000F5D40(a->v70, pos);
        if (!(a->flags00 & 0x200)) {
            v[0] = m1_pathEnd271960[a->i110].x;
            v[2] = m1_pathEnd271960[a->i110].z;
            v[3] = 0.0f;
            v[1] = 0.0f;
            if (!(40.0f < sub_001B2770(a->v70, v))) {
                SetMode(p, 0x44, 0x5000D);
                if (p->sub3C != 0) {
                    SetMode(p->sub3C, 0x44, 0x5000D);
                }
                p->flags0C &= ~0x20;
                a->flags00 |= 0x240;
                a->f100 = 1.0f;
                if (!sub_000A44C0(a))
                    sub_000494D0(0x31F, a->obj120->pos60, 0);
                else if (sub_000A44C0(a) == 3)
                    a->f104 = m1_fps42C964;
            }
        }
        if (a->flags00 & 0x200) {
            a->f100 -= FU * 0.00666666683f;
            if (0.2f > a->f100)
                a->f100 = 0.2f;
            m1_AnimScale0EE6D0(p, a->f100);
            if (sub_000A44C0(a) == 3) {
                if (0.0f >= a->f104)
                    sub_000A22C0(a, g_playerObj);
                else
                    m1_GrabReachBA1680(a, g_playerObj);
                a->f104 -= 1.0f;
            }
        }
        u.f = sub_00113290(p, a->vB0) + 1.57079637f;
        a->v80[1] = u.f / (FU * 20.0f) + a->v80[1];
        if (a->v80[1] > 3.14159274f)
            a->v80[1] -= 6.28318548f;
        if (-3.14159274f > a->v80[1])
            a->v80[1] += 6.28318548f;
        v[0] = (float)(FU * 0.6);
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
        sub_001AD940(m);
        sub_001AD8E0(m, m, a->v80[1]);
        sub_001AD9B0(v, m, v);
        sub_000F5D40(&a->spin90, v);
        if (FU * 0.6 * 0.5 * 10.0 < sub_001B2770(pos, a->vB0))
            return;
        if (a->flags00 & 0x800) {
            a->flags00 &= ~0x800;
            a->state40++;
            return;
        }
        a->i114++;
        if (m1_pathIdx2718E0[a->i110][a->i114] == -1) {
            v[0] = 80.0f;
            a->flags00 |= 0x800;
            v[1] = 0.0f;
            v[2] = 0.0f;
            v[3] = 1.0f;
            sub_001AD940(m);
            sub_001AD8E0(m, m, a->v80[1]);
            sub_001AD9B0(v, m, v);
            sub_001ADAF0(a->vB0, a->vB0, v);
            return;
        }
        a->state40 = 1;
        return;
    case 3:
        sub_000A41D0(a, -1);
        sub_000A41D0(a + 1, -1);
        sub_000A41D0(a + 2, -1);
        sub_000A41D0(a + 3, -1);
        sub_00048250(a->h154);
        b = a;
        u.n = 4;
        do {
            o = b->obj120;
            SetMode(o, 0xA, 0x5040D);
            if (o->sub3C != 0) {
                SetMode(o->sub3C, 0xA, 0x5040D);
            }
            m1_AnimScale0EE6D0(o, 1.0f);
            b++;
        } while (--u.n);
        return;
    }
}
