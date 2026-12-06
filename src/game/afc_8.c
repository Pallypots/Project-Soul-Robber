/* Area afc: minion helpers (afc_8). Names inferred. */
#include "afc.h"

float sub_000FB4A0(float *pos);
void  aab_Vec1AD9F0(float *d, const float *a, const void *b);
int   sub_000F61D0(AfcMinionObj *o, void *ray, int a, void *hit);
void  sub_00033880(void *h, float *v);
void  sub_00034DD0(void *h, float *a, float *b, float *c);
void  sub_000F8270(AfcSingleton *m);
void  aab_Effect494D0(int id, float *pos, int a);
void  sub_0001D720(AfcPart *p);
void  sub_0001D7A0(struct AfcMinionObj *t);
void  sub_00194D30(void *a, int b);

typedef struct AfcRay { float p[4]; float r; } AfcRay;

/* 0x000FF710: move the minion's object o after its target (or the minion's own slot when it has
   none): pull the target point in to range 105 of the origin, place o there with the bob
   height, advance the bob, then probe the ground 1.7 below o (radius 2). On a hit start its landing motion and
   effect 0x14C and mark the minion landed. Once landed, face it away from the origin and switch o
   to state 0x26; otherwise, when o's +0x128 flags have 0x18, hide the minion's parts and switch o
   to state 0x27. */
void afc_MinionFollowFF710(AfcMinionObj *o, void *arg)
{
    AfcSingleton *m = afc_minion;
    AfcMinionObj **pp = &m->tgt1A8;
    float *pos;
    float d;
    float dir[4];
    float hit[4];
    AfcRay ray;
    float q[4], a[4], b[4];
    float *p;
    void *h;

    pos = *pp ? (*pp)->pos60 : (float *)pp;
    d = sub_000FB4A0(pos);
    if (d > 105.0f) {
        aab_Vec1AD9F0(dir, pos, &afc_vec318E18);
        sub_001AD7E0((AfcVec4 *)dir, (AfcVec4 *)dir);
        sub_001ADB60(dir, dir, d - 105.0f);
        aab_Vec1AD9F0(pos, pos, dir);
    }
    o->pos60[0] = pos[0];
    o->pos60[2] = pos[2];
    o->pos60[1] = m->f198 + m->f188;
    m->f188 += m->f178;
    m->f178 += 3.7f / aec_fps42C964;
    p = o->pos60;
    sub_000F5D40(ray.p, p);
    ray.p[1] -= 1.7f;
    ray.r = 2.0f;
    if (sub_000F61D0(o, &ray, 1, hit) != -1) {
        dir[0] = 0.0f;
        dir[1] = 1.0f;
        dir[2] = 0.0f;
        dir[3] = 1.0f;
        h = sub_00035DD0(o, (void *)o->i130, 1, 1);
        sub_00033880(h, q);
        sub_00034DD0(h, b, a, dir);
        sub_000F8270(m);
        aab_Effect494D0(0x14C, p, 1);
        m->w1AC = 1;
    }
    if (m->w1AC != 0) {
        aab_Vec1AD9F0(dir, p, &afc_vec318E18);
        dir[1] = 0.0f;
        dir[3] = 0.0f;
        sub_001AD7E0((AfcVec4 *)dir, (AfcVec4 *)dir);
        sub_001ADB60(&m->vec158, dir, -1.0f);
        m->f16C = 10.0f;
        m->f168 = 30.0f / (50.0f / aec_fps42C964);
        m->f170 = 30.0f;
        o->flags10 = (o->flags10 & ~0x40) | 0x220;
        sub_000F3D10((AfcPart *)o, (AfcActor *)arg, 0x26);
        return;
    }
    if (o->flags128 & 0x18) {
        sub_0001D720(afc_minion->part8C);
        sub_0001D7A0(afc_minion->tgt1A8);
        o->flags10 = (o->flags10 & ~0x40) | 0x220;
        sub_00194D30(*pp, 0xB);
        sub_000F3D10((AfcPart *)o, (AfcActor *)arg, 0x27);
    }
}
