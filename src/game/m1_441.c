/* Area m1, file 441: circle around a target (0x001678F0). Names inferred. */
#include <stdint.h>
#include "m1_probe.h"

extern float m1_frameRate42C85C;                 /* 0x0042C85C */
extern float m1_frameUnits42C858;                /* 0x0042C858 */
void  sub_000F5D40(float *dst, const float *src);
void  rbj_VecSub(float *out, const float *a, const float *b);
void  rbj_VecNormalize(float *d, const float *s);
void  rbj_VecScale4(float *d, const float *s, float k);
void  rbj_MatIdentity(float *m);
void  rbj_MatRotY(float *d, const float *s, float a);
void  rbj_VecTransform(float *d, const float *m, const float *v);
void  rbj_VecAdd(float *d, const float *a, const float *b);
float m1_FaceAngle113200(M1ProbeTarget *o, const float *pt);

/* 0x001678F0: move o round the circling centre (the locked target or the state's spot):
   the next point is o's direction from the centre at the state's radius, turned 10 degrees
   (sign by state bit 9). Unless bit 15 holds the facing, o turns toward that point; the
   facing is wrapped once into [-pi, pi] and o's velocity becomes 30 units per second
   forward along it. regargs: e=EAX, o=ECX. */
void m1_Circle1678F0(M1ProbeOwner *e, M1ProbeTarget *o)
{
    float yaw;
    float d[4];
    float c[4];
    float m[16];
    M1ProbeState *s = e->state74;
    if (s->lock40)
        sub_000F5D40(c, s->lock40->pos60);
    else
        sub_000F5D40(c, s->spot1C);
    rbj_VecSub(d, o->pos60, c);
    d[1] = 0.0f;
    rbj_VecNormalize(d, d);
    rbj_VecScale4(d, d, s->radius04);
    rbj_MatIdentity(m);
    if (s->flags0 & 0x200)
        rbj_MatRotY(m, m, 0.174532935f);
    else
        rbj_MatRotY(m, m, -0.174532935f);
    rbj_VecTransform(d, m, d);
    rbj_VecAdd(d, c, d);
    if ((int16_t)s->flags0 < 0)
        yaw = o->yaw54;
    else
        yaw = m1_FaceAngle113200(o, d) + o->yaw54;
    if (yaw > 3.14159274f)
        yaw -= 6.28318548f;
    else if (-3.14159274f > yaw)
        yaw += 6.28318548f;
    d[3] = 1.0f;
    d[1] = 0.0f;
    d[0] = 0.0f;
    d[2] = 0.0f - m1_frameRate42C85C * 30.0f * m1_frameUnits42C858;
    rbj_MatIdentity(m);
    rbj_MatRotY(m, m, yaw);
    rbj_VecTransform(o->vel80, m, d);
}
