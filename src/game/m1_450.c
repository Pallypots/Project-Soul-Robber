/* Area m1, file 450: two nearest point lights (0x0003D360). Names inferred. */
#include <stdint.h>
#include "m1_lights.h"

float r4_Distance(const float *a, const M1PtLight *b);
void  rbj_VecSub(float *out, const float *a, const float *b);
void  rbj_VecNormalize(float *d, const float *s);

/* 0x0003D360: among the lights in group `bit` that reach pos, find the nearest two. For
   each found, write the unit direction from the light to pos and its colour faded by the
   distance over the range (w = 1). The second distance starts uninitialised, as in the
   original. regargs: l=EAX, bit=ECX. */
void m1_NearLights3D360(M1LightList *l, int bit, float *dir1, float *dir2, float *col1, float *col2, const float *pos)
{
    float best = 987654336.0f;
    float best2;
    float d;
    float v[4];
    float k;
    M1PtLight *first = 0;
    M1PtLight *second = 0;
    M1PtLight *p;
    M1LightNode *n = l->first04;
    uint32_t mask;
    if (!n)
        return;
    mask = 1u << bit;
    do {
        p = n->light0C;
        if (p->mask0C & mask) {
            d = r4_Distance(pos, p);
            if (d <= p->range1C) {
                if (best > d) {
                    second = first;
                    first = p;
                    best2 = best;
                    best = d;
                } else if (best2 > d) {
                    second = p;
                    best2 = d;
                }
            }
        }
        n = n->next00;
    } while (n);
    if (!first)
        return;
    v[0] = first->pos00[0];
    v[1] = first->pos00[1];
    v[2] = first->pos00[2];
    v[3] = 1.0f;
    rbj_VecSub(v, pos, v);
    rbj_VecNormalize(dir1, v);
    k = 1.0f - best / first->range1C;
    col1[0] = first->col10[0] * k;
    col1[1] = first->col10[1] * k;
    col1[2] = first->col10[2] * k;
    col1[3] = 1.0f;
    if (!second)
        return;
    v[0] = second->pos00[0];
    v[1] = second->pos00[1];
    v[2] = second->pos00[2];
    v[3] = 1.0f;
    rbj_VecSub(v, pos, v);
    rbj_VecNormalize(dir2, v);
    k = 1.0f - best2 / second->range1C;
    col2[0] = second->col10[0] * k;
    col2[1] = second->col10[1] * k;
    col2[2] = second->col10[2] * k;
    col2[3] = 1.0f;
}
