/* Area m1, file 451: scatter the four pieces of a broken object (0x000C77B0). Names inferred. */
#include <stdint.h>
#include "m1_shards.h"

void  sub_000F5D40(float *dst, const float *src);
void  rbj_VecNormalize(float *d, const float *s);
float m1_VecLen082D70(const float *v);
int   aab_Rand(void);
void  rbj_VecScale4(float *d, const float *s, float k);

/* 0x000C77B0: send each of the four pieces outward from the centre along its bone's
   flat direction (a random one when the bone sits on the centre), at 0.04 to 0.23 units a
   frame and an upward speed of -4 to -2.6, with a random spin of 0.05 to 0.14 turns per
   axis wrapped to [-pi, pi], and restart its timer. regargs: o=EAX. */
void m1_Shatter0C77B0(M1ShardObj *o)
{
    float v[4];
    M1ShardBone *bones;
    int i;
    int r;
    M1ShardSkel *k = o->modelE8->skel20;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    for (i = 1; i < 5; i++) {
        sub_000F5D40(v, k->bonesC4[i].pos30);
        v[1] = 0.0f;
        rbj_VecNormalize(v, v);
        r = (int)(unsigned int)m1_VecLen082D70(v);
        if (r < 0)
            r = -r;
        if (1.0f > (float)r) {
            v[0] = 1.2f - (float)(aab_Rand() % 20) * 0.1f;
            v[2] = (float)(aab_Rand() % 20) * 0.1f - 1.2f;
            v[1] = 0.0f;
            v[3] = 1.0f;
            rbj_VecNormalize(v, v);
        }
        r = aab_Rand() % 20;
        rbj_VecScale4(o->shards58[i - 1].vel00, v, (float)(r * 0.01 + 0.04f));
        o->shards58[i - 1].vel00[1] = -4.0f - (float)(aab_Rand() % 15) * 0.1f;
        rbj_VecScale4(o->shards58[i - 1].spin10, v, ((float)(aab_Rand() % 10) * 0.01f + 0.05f) * 3.14159274f);
        if (o->shards58[i - 1].spin10[0] > 3.14159274f)
            o->shards58[i - 1].spin10[0] -= 6.28318548f;
        if (-3.14159274f > o->shards58[i - 1].spin10[0])
            o->shards58[i - 1].spin10[0] += 6.28318548f;
        if (o->shards58[i - 1].spin10[1] > 3.14159274f)
            o->shards58[i - 1].spin10[1] -= 6.28318548f;
        if (-3.14159274f > o->shards58[i - 1].spin10[1])
            o->shards58[i - 1].spin10[1] += 6.28318548f;
        if (o->shards58[i - 1].spin10[2] > 3.14159274f)
            o->shards58[i - 1].spin10[2] -= 6.28318548f;
        if (-3.14159274f > o->shards58[i - 1].spin10[2])
            o->shards58[i - 1].spin10[2] += 6.28318548f;
        o->shards58[i - 1].time20 = 0.0f;
    }
}
