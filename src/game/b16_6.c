/* Area b16, file 6: lunge-at-target state (0x0016AA00). Names inferred. */
#include "b16.h"

extern float m1_frameTime42C858;            /* 0x0042C858 frame units */

float sub_001B2770(const float *a, const float *b);        /* distance */
float b1b_EnemyAim(B16Model *m, const float *target);      /* 0x00113290 angle to target */
float sub_00113200(void *o, const float *target);
int   sub_00169BA0(B16Model *m, int k);                    /* m=ECX: nearest point */
void  sub_00169DA0(void);
void  sub_000CA400(void *stats);
int   sub_000833E0(B16Anim *a);                            /* animation finished */
void  sub_001AD940(float *mtx);                            /* identity */
void  sub_001AD8E0(float *dst, const float *src, float yaw);   /* rotate about Y */
void  sub_001AD9B0(float *dst, const float *mtx, const float *v);
void  sub_001ADAF0(float *dst, const float *a, const float *b);  /* add */

/* 0x0016AA00: step 0 picks the nearest point, faces the player and marks
   the work far (flag 0x80, 30+ units) or near; under 20 units it clears
   the model's 0x80 flag and waits. Step 1 turns 3 degrees a frame toward
   the point until the animation ends (anim 2). Step 2 moves forward
   (50 or 22 a frame, by flag 0x80) and, once the animation ends, hits
   (0x000CA400, state 5) when still at the same point, within 12 units
   and +-30 degrees; otherwise back to step 0. */
void b16_Lunge16AA00(B16Model *m, B16Act *a)
{
    B16Work *w = a->work;
    uint8_t *pl = b16_player;
    const float *tgt;
    float d, ang, rate;
    float v[4], mtx[16];

    d = sub_001B2770(m->pos60, (float *)(pl + 0x60));
    tgt = w->point < 0 ? (const float *)(b16_player + 0x60) : b16_points[w->point];
    ang = b1b_EnemyAim(m, tgt);
    switch (a->step) {
    case 0:
        b16_PlayAnim(m, a, 1);
        w->point = sub_00169BA0(m, -1);
        m->yaw54 = sub_00113200(pl, m->pos60) + *(float *)(pl + 0x54);
        tgt = w->point < 0 ? (const float *)(b16_player + 0x60) : b16_points[w->point];
        ang = b1b_EnemyAim(m, tgt);
        sub_00169DA0();
        if (30.0f > d) {
            if (20.0f > d) {
                *(uint32_t *)((uint8_t *)m + 0x10) &= ~0x80u;
                return;
            }
            w->flags &= ~0x80u;
        } else {
            w->flags |= 0x80;
        }
        a->step++;
        /* fall through */
    case 1:
        if (sub_000833E0(m->anim)) {
            b16_PlayAnim(m, a, 2);
            a->step++;
            return;
        }
        if (ang > 0.08726647f)
            m->yaw54 += m1_frameTime42C858 * 0.05235988f;
        else if (-0.08726647f > ang)
            m->yaw54 -= m1_frameTime42C858 * 0.05235988f;
        return;
    case 2:
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
        sub_001AD940(mtx);
        if ((int8_t)w->flags < 0)
            rate = b16_frameDelta * 50.0f;
        else
            rate = b16_frameDelta * 22.0f;
        v[2] = 0.0f - rate;
        sub_001AD8E0(mtx, mtx, m->yaw54);
        sub_001AD9B0(v, mtx, v);
        sub_001ADAF0((float *)((uint8_t *)m + 0x80), (float *)((uint8_t *)m + 0x80), v);
        if (!sub_000833E0(m->anim))
            return;
        tgt = w->point < 0 ? (const float *)(b16_player + 0x60) : b16_points[w->point];
        d = sub_001B2770(m->pos60, tgt);
        if (w->point == sub_00169BA0(m, -1) && 12.0f > d
            && 0.5235988f > ang && ang > -0.5235988f) {
            sub_000CA400(&g_stats);
            b16_SetState(m, a, 5);
            return;
        }
        a->step = 0;
        return;
    }
}
