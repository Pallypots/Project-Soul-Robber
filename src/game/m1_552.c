/* Area m1, file 552: boss minion orbit step. Names inferred. */
#include <stdint.h>

/* Boss manager (0x100110) fields this step uses. */
typedef struct M1Mgr552 {
    uint8_t unk000[0x138];
    int32_t snd138;            /* +0x138 */
    uint8_t unk13C[0x1E8 - 0x13C];
    float   radius;            /* +0x1E8 orbit radius */
    float   cx;                /* +0x1EC orbit centre */
    float   unk1F0;
    float   cz;                /* +0x1F4 */
    uint8_t unk1F8[0x1FC - 0x1F8];
    int16_t phase;             /* +0x1FC 0 sink, 1 rise, 2 done */
} M1Mgr552;
typedef struct M1St552 {
    int32_t a00, a04, a08;
    void   *fx;                /* +0x0C */
    float   t;                 /* +0x10 time in this step */
    float   ang;               /* +0x14 orbit angle */
    float   spd;               /* +0x18 vertical speed */
    float   cool[5];           /* +0x1C..+0x2C countdowns; [4] = shot cooldown */
    int16_t unk30;
    int16_t step;              /* +0x32 */
} M1St552;
typedef struct M1Ai552 { uint8_t unk000[0x278]; M1St552 *st; } M1Ai552;
typedef struct M1Ob552 {
    uint8_t unk000[0x60];
    float   pos[4];            /* +0x60 */
    uint8_t unk070[0x130 - 0x70];
    int32_t res;               /* +0x130 */
} M1Ob552;

extern float m1_frameTime42C858, m1_frameRate42C85C, m1_fps42C964;
extern uint8_t *g_playerObj;
M1Mgr552 *r4i_GetMgr(void);
void  m1_SndStop048250(int h);
void  sub_00036750(void *o, int k);
void  sub_00033A40(void *fx);
int   acb_PlayerState45(void);
int   sub_000F60C0(void *o, int a, int b);
void  sub_000F5D40(void *d, const void *s);
void *sub_00035DD0(void *o, int a, int b, int c);
void  sub_00033880(void *fx, float *m);
void  sub_00034DD0(void *fx, const float *pos, const float *m, const float *col);
void  sub_000F8270(void *mgr);
int   sub_000494D0(int id, const float *pos, int k);
float m1_Cosf1A3EE0(float a);
float sub_001A3ED0(float a);
void  sub_000ED780(void *o);

/* 0x1848F0: minion circling the boss. Phase 0 shrinks the orbit to 15 and sinks the minion
   to -6 (speeding up below -2.2), phase 1 (after 3.5) rises it to 14; timed effects 3/4 at
   0.2 and 5 at 3.8, which also stops the boss sound. Countdowns run down, and with the shot
   cooldown spent and a target it fires a shot just below the player (sound 0x14C,
   0.5 cooldown). It then orbits at radius around the centre; phase 2 removes it. */
void m1_MinionOrbit1848F0(M1Ob552 *o, M1Ai552 *e)
{
    M1Mgr552 *m = r4i_GetMgr();
    M1St552 *s = e->st;
    float col[4];
    float p[4];
    float mt[3][4];
    void *fx;
    if (m->phase == 0) {
        if (15.0f > m->radius)
            m->radius = 15.0f;
        else
            m->radius -= 4.0f / m1_fps42C964;
        if (-6.0f >= o->pos[1]) {
            o->pos[1] = -6.0f;
            m->phase = 1;
        } else {
            if (-2.2f > o->pos[1]) {
                s->spd -= 0.45f / m1_fps42C964;
                if (2.4f / m1_fps42C964 > s->spd)
                    s->spd = 2.4f / m1_fps42C964;
            }
            o->pos[1] = o->pos[1] - s->spd;
        }
    } else if (m->phase == 1) {
        if (s->t > 3.5f) {
            if (o->pos[1] >= 14.0f) {
                m->phase = 2;
            } else {
                if (-2.2f > o->pos[1]) {
                    s->spd = 0.45f / m1_fps42C964 + s->spd;
                    if (s->spd > 15.0f / m1_fps42C964)
                        s->spd = 15.0f / m1_fps42C964;
                }
                o->pos[1] = s->spd + o->pos[1];
            }
        }
    }
    if (s->t > 3.8f && m->snd138 != -1) {
        m1_SndStop048250(m->snd138);
        m->snd138 = -1;
    }
    if (s->step == 0) {
        if (s->t > 0.2f) {
            sub_00036750(o, 3);
            sub_00036750(o, 4);
            s->step = 1;
        }
    } else if (s->step == 1) {
        if (s->t > 3.8f) {
            sub_00036750(o, 5);
            s->step = 2;
        }
    }
    s->t += m1_frameRate42C85C;
    if (0.0f >= s->cool[0]) {
        if (s->fx) {
            sub_00033A40(s->fx);
            s->fx = 0;
        }
    } else {
        s->cool[0] -= m1_frameRate42C85C;
    }
    if (s->cool[1] > 0.0f)
        s->cool[1] -= m1_frameRate42C85C;
    if (s->cool[2] > 0.0f)
        s->cool[2] -= m1_frameRate42C85C;
    if (s->cool[3] > 0.0f)
        s->cool[3] -= m1_frameRate42C85C;
    if (s->cool[4] > 0.0f)
        s->cool[4] -= m1_frameRate42C85C;
    if (!acb_PlayerState45() && sub_000F60C0(o, 0, 0) != -1 && 0.0f >= s->cool[4]) {
        col[0] = 0.0f;
        col[1] = 1.0f;
        col[2] = 0.0f;
        col[3] = 1.0f;
        sub_000F5D40(p, g_playerObj + 0x60);
        p[1] = p[1] - 10.0f;
        fx = sub_00035DD0(o, o->res, 1, 1);
        sub_00033880(fx, mt[0]);
        sub_00034DD0(fx, p, mt[2], col);
        sub_000F8270(r4i_GetMgr());
        sub_000494D0(0x14C, o->pos, 1);
        s->cool[4] = 0.5f;
    }
    o->pos[0] = m1_Cosf1A3EE0(s->ang) * m->radius + m->cx;
    o->pos[2] = sub_001A3ED0(s->ang) * m->radius + m->cz;
    s->ang += m1_frameTime42C858 * 0.157079637f;
    if (m->phase == 2) {
        if (s->fx) {
            sub_00033A40(s->fx);
            s->fx = 0;
        }
        sub_000ED780(o);
        s->a00 = 0;
        s->a04 = 0;
        s->a08 = 0;
        s->fx = 0;
    }
}
