/* Area m1, file 487: falling debris (0x000F66E0). Names inferred. */
#include "m1_faller.h"

extern float a50_frameUnits;              /* 0x0042C858 */
extern float a50_framesPerSecond;         /* 0x0042C964 */
void  aa0_Vec4Copy(float *dst, const float *src);   /* 0x000F5D40 */
void *r1b_Pool80970(void);
void  sub_000822D0(void *world, void *pool, const float *pos, float r, void *list, void *out);
void  sub_000824F0(void *world, void *pool, const float *from, const float *to, void *list, void *out);
M1CollHit *sub_00080CF0(void *pool, const float *pos);
M1CollHit *sub_00080CB0(void *pool, const float *from, const float *to);
void  sub_000F3FD0(M1FallModel *m);
void  r4i_SetScale(M1FallModel *m, float s);         /* 0x000EE760 */
void  r1_NodeHide(void *n);                          /* 0x0001D700 */

#define M1_PI 3.1415927f
#define M1_2PI 6.2831855f

/* 0x000F66E0: state 1 drops the model with growing speed and tumbles it; when it hits
   the ground it bounces back up (30% speed lost) until the third bounce, where it lies
   flat and switches to state 2; state 2 grows it while fading it out, then hides it. */
void m1_FallerStep0F66E0(M1Faller *o)
{
    M1FallModel *m;
    M1CollHit *hit;
    void *pool;
    float d, a, b, c;
    if (!o)
        return;
    if (o->stateF8 == 3)
        return;
    m = o->model98;
    if (o->stateF8 == 1) {
        aa0_Vec4Copy(o->prev100, m->pos60);
        m->pos60[1] += o->fallFC;
        o->fallFC += 2.5f / a50_framesPerSecond;
        d = a50_frameUnits * 0.034906585f;
        a = m->rot50 + d;
        b = d * 2.0f + m->rot54;
        c = d * 3.0f + m->rot58;
        m->rot50 = a;
        m->rot54 = b;
        m->rot58 = c;
        if (a > M1_PI)
            m->rot50 = a - M1_2PI;
        if (b > M1_PI)
            m->rot54 = b - M1_2PI;
        if (c > M1_PI)
            m->rot58 = c - M1_2PI;
        if (o->fallFC > 0.0f) {
            pool = r1b_Pool80970();
            sub_000822D0(m1_coll42C8E4->world54, pool, m->pos60, 0.7f, 0, 0);
            hit = sub_00080CF0(pool, m->pos60);
            if (!hit) {
                pool = r1b_Pool80970();
                sub_000824F0(m1_coll42C8E4->world54, pool, o->prev100, m->pos60, 0, 0);
                hit = sub_00080CB0(pool, o->prev100, m->pos60);
                if (!hit)
                    goto done;
            }
            if (o->bounce110 == 3) {
                aa0_Vec4Copy(m->pos60, hit->pos40);
                o->scale114 = 1.0f;
                o->stateF8 = 2;
                m->rot50 = 1.5707964f;
                m->rot54 = 0.0f;
                m->rot58 = 0.0f;
                sub_000F3FD0(m);
                return;
            }
            aa0_Vec4Copy(m->pos60, hit->pos40);
            m->pos60[1] -= 0.01f;
            o->bounce110++;
            o->fallFC *= -0.7f;
        }
    done:
        sub_000F3FD0(m);
        return;
    }
    if (o->stateF8 == 2) {
        o->scale114 += 2.0f / (100.0f / a50_frameUnits);
        m->alpha9C -= 128.0f / (100.0f / a50_frameUnits);
        r4i_SetScale(m, o->scale114);
        if (0.0f > m->alpha9C) {
            m->alpha9C = 0.0f;
            r1_NodeHide(m);
            o->stateF8 = 3;
        }
        sub_000F3FD0(m);
    }
}
