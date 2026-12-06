/* Area m1, file 554: mini-boss jump step (0x00110CE0) and turn step (0x001100A0).
   Names inferred. */
#include <stdint.h>
#include "m1_minboss.h"
#include <xmmintrin.h>

typedef struct M1MinBossCam { float v[5]; } M1MinBossCam;    /* 20 bytes */

extern float        m1_frameRate42C85C;                     /* 0x0042C85C */
extern float        m1_frameTime42C858;                     /* 0x0042C858 */
extern float        m1_fps42C964;                           /* 0x0042C964 */
extern uint8_t      m1_rumbleOn413142;                      /* 0x00413142 */
extern M1MinBossCam m1_minBossCam319D28[];                  /* 0x00319D28 per kind */

int   sub_001AEE90(void *ctl, int b);
void  sub_0010FD50(M1MinBoss *o);                 /* regargs: o=EAX */
void  sub_0005EB10(int a, int b);
void  a1b_SetPair(int a, float b);                /* 0x00019350 */
void  sub_000F3B30(M1MinBoss *o, int v);
void  sub_000F3DA0(M1MinBoss *o, int anim, int a, int b);
float m1_Sinf1A3ED0(float x);
float m1_Cosf1A3EE0(float x);
float sub_001A3F50(float x);                      /* sqrt */
void  sub_001AD7E0(float *dst, const float *src); /* normalise */
float sub_001AD9D0(const float *a, const float *b);   /* dot */
int   sub_001C7EE1(void);                         /* rand */
extern M1MinBoss *g_playerObj;                    /* 0x00420E98 */
__m128 sub_0010A140(M1MinBoss *o, const float *p);    /* regargs: o=ESI p=EAX; signed yaw to p in XMM0 */
void  sub_000F3F00(M1MinBoss *o, float v);
void  sub_000F3D10(M1MinBoss *o, void *c, int v);
M1MinBossComp *sub_0001D960(M1MinBoss *o, int kind);

/* 0x00110CE0: mini-boss jump by animation.  0x20 (once the animation is done):
   aim at the kind's camera point and set the jump velocity +0x15C (height from
   a quadratic on the facing/target angle, or a random 50-90 range in modes
   0-3), then animation 0x21.  0x21: at height 0.6 clear +0x10C and play 0x22.
   0x22: on landing stop the fall, mark the fight ready, rumble, shake and clear
   flag 4 on both bosses; when the animation ends run 0x10FD50. */
void m1_MinBossJump110CE0(M1MinBoss *o, M1MinBossComp *c)
{
    float v[4], w[4];
    float k, dist, sum, d, r, a, m, val, g, t, inv;
    const M1MinBossCam *cam;

    switch (o->anim30->cur08) {
    case 0x20:
        if (!(sub_001AEE90(o->anim30->ctl14, 0) & 2))
            return;
        k = m1_fps42C964 * 0.75f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
        v[0] = m1_Sinf1A3ED0(o->rot50[1]) * -1.0f;
        v[2] = m1_Cosf1A3EE0(o->rot50[1]) * -1.0f;
        cam = &m1_minBossCam319D28[c->kindD4];
        w[1] = 0.0f;
        w[3] = 1.0f;
        w[2] = cam->v[2] - o->pos60[2];
        w[0] = cam->v[0] - o->pos60[0];
        sum = w[2] * w[2] + w[0] * w[0];
        dist = sub_001A3F50(sum);
        sub_001AD7E0(w, w);
        d = sub_001AD9D0(v, w);
        r = sub_001A3F50((1.0f - d * d) * sum - m1_minBossCam319D28[c->kindD4].v[4] * m1_minBossCam319D28[c->kindD4].v[4]);
        a = d * dist;
        m = a - r;
        if (a + r > m)
            m = a + r;
        m = m * -1.0f;
        switch (c->mode14C) {
        case 0: case 1:
            val = ((float)sub_001C7EE1() * 3.0518509e-05f * 40.0f + 50.0f) * -1.0f;
            break;
        case 2: case 3:
            val = ((float)sub_001C7EE1() * 3.0518509e-05f * 40.0f + 90.0f) * -1.0f;
            break;
        default:
            val = m;
            break;
        }
        if (c->kindD4 == 2) {
            g = -25.0f;
            t = 7.5f;
        } else {
            g = -40.0f;
            t = 20.0f;
        }
        o->f10C = t;
        c->vel15C[0] = g * -8.0f / (k * k);
        c->vel15C[1] = m1_frameRate42C85C * 0.0f;
        inv = 1.0f / k;
        c->vel15C[2] = inv * g * 4.0f;
        if (m > val)
            val = m;
        c->vel15C[3] = inv * val;
        sub_000F3DA0(o, 0x21, 0, 0);
        c->f68 = 0.0f;
        return;
    case 0x21:
        if (c->f68 >= 0.6f) {
            o->f10C = 0.0f;
            sub_000F3DA0(o, 0x22, 0, 0);
        }
        return;
    case 0x22:
        if (c->vel15C[2] > 0.0f && (o->flags128 & 0x18)) {
            c->vel15C[0] = m1_frameRate42C85C * 0.0f;
            c->vel15C[1] = m1_frameRate42C85C * 0.0f;
            c->vel15C[2] = m1_frameRate42C85C * 0.0f;
            c->vel15C[3] = m1_frameRate42C85C * 0.0f;
            c->ready17C = 1;
            c->ready180 = 1;
            if (m1_rumbleOn413142)
                sub_0005EB10(0, 0xD);
            a1b_SetPair(_mm_cvtt_ss2si(_mm_div_ss(_mm_set_ss(20.0f), _mm_load_ss(&m1_frameTime42C858))), 4.0f);
            sub_000F3B30(o, 4);
            sub_000F3B30(c->partnerC8, 4);
        }
        if (sub_001AEE90(o->anim30->ctl14, 0) & 2)
            sub_0010FD50(o);
        return;
    }
}

/* 0x001100A0: mini-boss turn.  Animations 3/4: within 2 degrees of facing the
   player clear flag 4 on both bosses and send kind 5 event 0x0E; otherwise
   play 3 (player to the left) or 4 and turn by the yaw clamped to 4.5 degrees,
   wrapping into -pi..pi.  Animation 0x14: when the clip ends play 3 or 4 by
   side, set speed 0.75 and clear +0x68. */
void m1_MinBossTurn1100A0(M1MinBoss *o, M1MinBossComp *c)
{
    int anim = o->anim30->cur08;
    float r, w;

    if (anim < 3)
        return;
    if (anim > 4) {
        if (anim == 0x14 && (sub_001AEE90(o->anim30->ctl14, 0) & 2)) {
            r = _mm_cvtss_f32(sub_0010A140(o, g_playerObj->pos60));
            sub_000F3DA0(o, _mm_comige_ss(_mm_set_ss(r), _mm_setzero_ps()) ? 3 : 4, 0, 0);
            sub_000F3F00(o, 0.75f);
            c->f68 = 0.0f;
        }
        return;
    }
    r = _mm_cvtss_f32(sub_0010A140(o, g_playerObj->pos60));
    if (_mm_comigt_ss(_mm_set_ss(r), _mm_set_ss(-0.034906585f)) && _mm_comigt_ss(_mm_set_ss(0.034906585f), _mm_set_ss(r))) {
        sub_000F3B30(o, 4);
        sub_000F3B30(c->partnerC8, 4);
        sub_000F3D10(o, sub_0001D960(o, 5), 0xE);
        return;
    }
    sub_000F3DA0(o, _mm_comige_ss(_mm_set_ss(r), _mm_setzero_ps()) ? 3 : 4, 0, 0);
    if (_mm_comige_ss(_mm_set_ss(r), _mm_set_ss(0.07853982f)))
        r = 0.07853982f;
    else if (_mm_comige_ss(_mm_set_ss(-0.07853982f), _mm_set_ss(r)))
        r = -0.07853982f;
    o->rot50[1] = o->rot50[1] + r;
    if (_mm_comigt_ss(_mm_load_ss(&o->rot50[1]), _mm_set_ss(3.1415927f))) {
        w = o->rot50[1];
        do w -= 6.2831855f; while (_mm_comigt_ss(_mm_set_ss(w), _mm_set_ss(3.1415927f)));
        o->rot50[1] = w;
    }
    if (_mm_comigt_ss(_mm_set_ss(-3.1415927f), _mm_load_ss(&o->rot50[1]))) {
        w = o->rot50[1];
        do w += 6.2831855f; while (_mm_comigt_ss(_mm_set_ss(-3.1415927f), _mm_set_ss(w)));
        o->rot50[1] = w;
    }

}

typedef struct M1Snd554 { uint8_t unk00[0xE4]; int32_t sndE4; } M1Snd554;
void m1_SndStop048250(int32_t h);
void sub_0010FD50(M1MinBoss *o);   /* regargs: o=EAX */

/* 0x00110730: track the player: hang until both pointers are set, band the
   squared ground distance (50/90/130 units -> 0..3), turn the yaw toward the
   player by at most half a degree and wrap it to [-pi, pi].  Once timer +0x68
   reaches 8 or the band changed, stop the kind-5 voice and hand off to
   0x10FD50. */
void m1_MinBossTrack110730(M1MinBoss *o, M1MinBossComp *c)
{
    __m128 dx, dz, d;
    float r, w;
    int band;
    M1Snd554 *s;

    if (!o || !c)
        for (;;)
            ;
    dx = _mm_sub_ss(_mm_load_ss(&o->pos60[0]), _mm_load_ss(&g_playerObj->pos60[0]));
    dz = _mm_sub_ss(_mm_load_ss(&o->pos60[2]), _mm_load_ss(&g_playerObj->pos60[2]));
    d = _mm_add_ss(_mm_mul_ss(dz, dz), _mm_mul_ss(dx, dx));
    if (_mm_comigt_ss(_mm_set_ss(2500.0f), d))
        band = 0;
    else if (_mm_comigt_ss(_mm_set_ss(8100.0f), d))
        band = 1;
    else {
        band = 2;
        if (!_mm_comigt_ss(_mm_set_ss(16900.0f), d))
            band = 3;
    }
    r = _mm_cvtss_f32(sub_0010A140(o, g_playerObj->pos60));
    if (_mm_comige_ss(_mm_set_ss(r), _mm_set_ss(0.0087266462f)))
        r = 0.0087266462f;
    else if (_mm_comige_ss(_mm_set_ss(-0.0087266462f), _mm_set_ss(r)))
        r = -0.0087266462f;
    o->rot50[1] = o->rot50[1] + r;
    if (_mm_comigt_ss(_mm_load_ss(&o->rot50[1]), _mm_set_ss(3.1415927f))) {
        w = o->rot50[1];
        do w -= 6.2831855f; while (_mm_comigt_ss(_mm_set_ss(w), _mm_set_ss(3.1415927f)));
        o->rot50[1] = w;
    }
    if (_mm_comigt_ss(_mm_set_ss(-3.1415927f), _mm_load_ss(&o->rot50[1]))) {
        w = o->rot50[1];
        do w += 6.2831855f; while (_mm_comigt_ss(_mm_set_ss(-3.1415927f), _mm_set_ss(w)));
        o->rot50[1] = w;
    }
    if (_mm_comige_ss(_mm_load_ss(&c->f68), _mm_set_ss(8.0f)) || c->band188 != band) {
        s = (M1Snd554 *)sub_0001D960(o, 5);
        if (s->sndE4 >= 0) {
            m1_SndStop048250(s->sndE4);
            s->sndE4 = -1;
        }
        sub_0010FD50(o);
    }
}
