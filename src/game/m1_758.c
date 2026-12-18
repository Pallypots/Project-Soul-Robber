/* Area m1, file 758: arc side test (0x001561F0) and sound position (0x00048B70). Names inferred. */
#include <stdint.h>

typedef struct M1Ob758 { uint8_t _0[0x60]; float pos[4]; } M1Ob758;
typedef struct M1Pick758 { int32_t a, b; } M1Pick758;

void   sub_001AD9F0(float *d, const float *a, const float *b);   /* vector difference */
void   sub_001AD7E0(float *d, const float *s);                   /* normalise */
void   sub_001ADBA0(float *d, const float *s, float k);          /* scale */
void   sub_00145C50(float *d, const float *s, float ang);        /* turn about y */
void   sub_001ADAF0(float *d, const float *a, const float *b);   /* add */
void   sub_000F5D40(float *d, const float *s);
void   sub_001ADA60(float *d, const float *a, const float *b);   /* cross */
float  rfl_PickDistance(const float *from, const float *to, int a, M1Pick758 *q, int b);
double rfl_FacingAngleXZd(M1Ob758 *o, float x, float z);         /* 0x145820; value used on x87 */

/* 0x001561F0: probe two points 40 units either side (+-90 degrees) of the line from o
   to p, 20 units lower. If exactly one side is clear the answer follows it (left clear
   -> 0, right clear -> 1); otherwise, with a target, 1 when the target is on the left of
   the o->p direction (cross product y >= 0), else 1 when p is behind o's facing. */
int m1_AiArc1561F0(M1Ob758 *o, int unused, float *p, float *target)
{
    float d[4], c[4], r[4], a1[4], a2[4];
    float u[4], v[4];
    M1Pick758 q;
    float r1, r2;

    sub_001AD9F0(d, o->pos, p);
    d[1] = 0.0f;
    sub_001AD7E0(d, d);
    sub_001ADBA0(d, d, 40.0f);
    sub_00145C50(r, d, 1.57079637f);
    sub_001ADAF0(a1, r, p);
    sub_00145C50(r, d, -1.57079637f);
    sub_001ADAF0(a2, r, p);
    sub_000F5D40(c, o->pos);
    c[1] -= 20.0f;
    a1[1] -= 20.0f;
    a2[1] -= 20.0f;
    q.a = 2;
    q.b = 2;
    r1 = rfl_PickDistance(c, a1, 0, &q, 0);
    r2 = rfl_PickDistance(c, a2, 0, &q, 0);
    if (r1 == -1.0) {                     /* double compare: x87 fucompi like the original */
        if (r2 != -1.0f)
            return 0;
    } else if (r2 == -1.0f) {
        return 1;
    }
    if (target) {
        sub_001AD9F0(u, p, o->pos);
        u[1] = 0.0f;
        sub_001AD7E0(u, u);
        sub_001AD9F0(v, target, o->pos);
        v[1] = 0.0f;
        sub_001AD7E0(v, v);
        sub_001ADA60(d, u, v);
        if (d[1] >= 0.0f)
            return 1;
        return 0;
    }
    if (!(rfl_FacingAngleXZd(o, p[0], p[2]) >= 0.0f))
        return 1;
    return 0;
}

typedef struct M1Cam758 { uint8_t _0[0x154]; float view[12]; float pos184[4]; } M1Cam758;
extern M1Cam758 *m1_scene42C8E4;
extern uint8_t  *g_playerObj;
extern int8_t    m1_volCurve2C7160[256];
extern double    m1_dbgVec3DFFE0[3];
float  m1_Sqrtf1A3F50(float x);
double m1_Atan2f1A3EC0d(float y, float x);                      /* 0x1A3EC0; value used on x87 */
void   sub_001ADA40(float *d, const float *s);                  /* matrix copy */
void   sub_001AE060(float *d, const float *s);                  /* matrix inverse */
void   m1_VecXform1AD9B0(float *d, const float *m, const float *v);

/* 0x00048B70 (inputs p=EAX lvl=EDI ang=EBX, written as parameters): sound position of p
   relative to the camera (mode 0) or Jack (mode 1): level 0..255 from the distance
   (12.8 per unit inside 10, then 127 over `range` plus 128; useY adds height; remap 1
   goes through the volume curve) and pan angle 0..359 from the camera-space direction.
   No scene or player gives 90 / 255. */
void m1_SndPos48B70(float *p, int *lvl, int *ang, int mode, float range, int useY, int remap)
{
    float m[12];
    float d[4];
    float q[4];
    float dist, s;
    int a;

    if (!m1_scene42C8E4 || !g_playerObj) {
        *ang = 0x5A;
        *lvl = 0xFF;
        return;
    }
    switch (mode) {
    case 0:
        sub_001ADA40(m, m1_scene42C8E4->view);
        sub_001AD9F0(d, p, m1_scene42C8E4->pos184);
        break;
    case 1:
        sub_001ADA40(m, m1_scene42C8E4->view);
        sub_000F5D40(q, (float *)(g_playerObj + 0x60));
        sub_001AD9F0(d, p, (float *)(g_playerObj + 0x60));
        break;
    }
    s = d[2] * d[2];
    if (useY)
        s += d[1] * d[1];
    dist = m1_Sqrtf1A3F50(s + d[0] * d[0]);
    if (10.0f > dist)
        *lvl = (int)((double)dist * 12.8000002f);
    else
        *lvl = (int)(((double)dist - 10.0f) / range * 127.0f + 128.0f);
    if ((unsigned int)*lvl > 0xFF)
        *lvl = 0xFF;
    if (remap == 1)
        *lvl = m1_volCurve2C7160[*lvl];
    sub_001AE060(m, m);
    m1_VecXform1AD9B0(d, m, p);
    a = 0x5A - (int)(m1_Atan2f1A3EC0d(d[0], d[2]) * -57.2957764f);
    while (a > 359)
        a -= 360;
    while (a < 0)
        a += 360;
    *ang = a;
    m1_dbgVec3DFFE0[0] = d[0];
    m1_dbgVec3DFFE0[1] = d[1];
    m1_dbgVec3DFFE0[2] = d[2];
}
