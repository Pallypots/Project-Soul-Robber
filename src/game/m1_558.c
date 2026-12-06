/* Area m1, file 558: carried/ridden actor update (0x000EEFB0). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Rig558 { float m00[4], m10[4], m20[4], m30[4]; uint8_t unk40[0x30]; float m70[4];
                         uint8_t unk80[0x44]; uint8_t *bonesC4; } M1Rig558;
typedef struct M1Host558 { uint8_t unk00[0x70]; float pos70[4]; } M1Host558;
typedef struct M1Act558 {
    uint8_t    unk000[0x20];
    M1Rig558  *rig20;            /* +0x020 */
    uint8_t    unk024[0x10];
    M1Host558 *host34;           /* +0x034 */
    uint8_t    unk038[0x1C];
    float      yaw54;            /* +0x054 */
    uint8_t    unk058[8];
    float      pos60[4];         /* +0x060 */
    float      scale70[4];       /* +0x070 */
    float      q80[4];           /* +0x080 */
    uint8_t    unk090[0x10];
    float      offA0;            /* +0x0A0 */
    uint8_t    unk0A4[4];
    float      offA8;            /* +0x0A8 */
    uint8_t    unk0AC[0x2C];
    float      offD8;            /* +0x0D8 */
    uint8_t    unk0DC[4];
    float      offE0;            /* +0x0E0 */
    uint8_t    unk0E4[0x128 - 0xE4];
    uint8_t    flags128;         /* +0x128 */
} M1Act558;
typedef struct M1Carry558 {
    uint8_t  unk00[0x8C];
    void    *held8C;             /* +0x08C */
    float    v90[4];             /* +0x090 */
    uint8_t  unkA0[0x18];
    float    bB8[4];             /* +0x0B8 */
    uint8_t  unkC8[0x28];
    float    dF0, dF4;           /* +0x0F0 */
    float    fallF8, fFC;        /* +0x0F8 */
} M1Carry558;
typedef struct M1Part558 { uint8_t unk00[0x70]; float pos70[4]; } M1Part558;

M1Carry558 *sub_0001D960(M1Act558 *o, int kind);
void   sub_000F5D40(float *dst, const float *src);
void   sub_000F5D40b(float *dst, const float *src);           /* same function; alias keeps the two branch copies apart */
float  m1_Sinf1A3ED0(float x);
float  m1_Cosf1A3EE0(float x);
void   sub_001AD940(float *m);                                 /* identity */
void   sub_001AD8E0(float *dst, const float *src, float a);    /* rotate about Y */
void   sub_001AD9B0(float *dst, const float *m, const float *v); /* transform */
void   sub_001ADAF0(float *dst, const float *a, const float *b); /* add */
M1Part558 *sub_0001D0F0(M1Act558 *o, int part);
void   sub_001AD9F0(float *dst, const float *a, const float *b); /* subtract */

#define LD(x) _mm_load_ss(&(x))
#define PI_F 3.1415927f
#define WRAP_YAW(o) do { \
    float w_; \
    if (_mm_comigt_ss(LD((o)->yaw54), _mm_set_ss(PI_F))) { \
        w_ = (o)->yaw54; \
        do w_ -= 2.0f * PI_F; while (_mm_comigt_ss(_mm_set_ss(w_), _mm_set_ss(PI_F))); \
        (o)->yaw54 = w_; \
    } \
    if (_mm_comigt_ss(_mm_set_ss(-PI_F), LD((o)->yaw54))) { \
        w_ = (o)->yaw54; \
        do w_ += 2.0f * PI_F; while (_mm_comigt_ss(_mm_set_ss(-PI_F), _mm_set_ss(w_))); \
        (o)->yaw54 = w_; \
    } \
} while (0)

/* 0x000EEFB0: per-frame update of an actor tied to its host (+0x34).  Landing
   clears the fall speed.  While holding (+0x8C) the actor snaps to the rig,
   rolls (distance travelled around a 540-unit wheel turns the yaw) and swings
   +0x90 by that turn; otherwise it rides the host: its offset (0, +0xF8, +0xFC)
   is turned by the yaw and added to the position.  Both rebuild the rig from
   scale and yaw; finally the 0x1B0 bone takes +0xB8 and the part-0 offset is
   stored at +0xD8/+0xA0 and +0xE0/+0xA8.  regargs: o=ESI. */
void m1_CarryStep0EEFB0(M1Act558 *o)
{
    M1Carry558 *c = sub_0001D960(o, 5);
    float v[4], m[16];
    float r, s, cs;
    float *p;
    float *volatile h, *volatile pp, *volatile q;

    if (_mm_comigt_ss(LD(c->fallF8), _mm_setzero_ps()) && (o->flags128 & 0x18))
        c->fallF8 = 0.0f;
    if (c->held8C) {
        sub_000F5D40(o->pos60, o->rig20->m70);
        v[0] = 0.0f;
        v[1] = c->fallF8;
        v[2] = c->fFC;
        v[3] = 1.0f;
        c->fallF8 = c->dF0 + c->fallF8;
        c->fFC = c->dF4 + c->fFC;
        v[0] = v[0] - o->host34->pos70[0] * 1.2f;
        v[2] = v[2] - (o->host34->pos70[2] * 1.2f - c->fFC);
        if (_mm_comigt_ss(_mm_setzero_ps(), LD(v[2]))) {
            do v[2] += 540.35394f; while (_mm_comigt_ss(_mm_setzero_ps(), LD(v[2])));
        }
        if (_mm_comigt_ss(LD(v[2]), _mm_set_ss(540.35394f))) {
            do v[2] -= 540.35394f; while (_mm_comigt_ss(LD(v[2]), _mm_set_ss(540.35394f)));
        }
        r = v[2] * 0.011627907f;
        o->yaw54 = o->yaw54 - r;
        WRAP_YAW(o);
        p = c->v90;
        v[0] = c->v90[0];
        v[2] = c->v90[2];
        s = m1_Sinf1A3ED0(r);
        cs = m1_Cosf1A3EE0(r);
        p[0] = cs * v[0] - s * v[2];
        c->v90[1] = c->v90[1] + v[1];
        c->v90[2] = cs * v[2] + s * v[0];
        c->v90[3] = 1.0f;
        sub_001AD940(m);
        m[0] = o->scale70[0];
        m[5] = o->scale70[1];
        m[10] = o->scale70[2];
        sub_001AD8E0(m, m, o->yaw54);
        sub_000F5D40(o->rig20->m00, &m[0]);
        sub_000F5D40(o->rig20->m10, &m[4]);
        sub_000F5D40(o->rig20->m20, &m[8]);
        sub_000F5D40b(o->rig20->m30, p);
    } else {
        v[0] = 0.0f;
        v[1] = c->fallF8;
        v[2] = c->fFC;
        v[3] = 1.0f;
        c->fallF8 = c->dF0 + c->fallF8;
        c->fFC = c->dF4 + c->fFC;
        WRAP_YAW(o);
        sub_001AD940(m);
        m[0] = o->scale70[0];
        m[5] = o->scale70[1];
        m[10] = o->scale70[2];
        sub_001AD8E0(m, m, o->yaw54);
        sub_000F5D40(o->rig20->m00, &m[0]);
        sub_000F5D40(o->rig20->m10, &m[4]);
        sub_000F5D40(o->rig20->m20, &m[8]);
        sub_001AD940(m);
        sub_001AD8E0(m, m, o->yaw54);
        h = o->host34->pos70;
        v[0] = h[0] + v[0];
        v[1] = h[1] + v[1];
        v[2] = h[2] + v[2];
        v[3] = h[3];
        sub_001AD9B0(v, m, v);
        pp = o->pos60;
        pp[0] = pp[0] + v[0];
        pp[1] = pp[1] + v[1];
        pp[2] = pp[2] + v[2];
        pp[3] = pp[3];
        q = o->q80;
        sub_001ADAF0(pp, pp, q);
        q[0] = 0.0f;
        q[1] = 0.0f;
        q[2] = 0.0f;
        q[3] = 1.0f;
        o->pos60[3] = 1.0f;
        sub_000F5D40(o->rig20->m30, o->pos60);
    }
    sub_000F5D40((float *)(o->rig20->bonesC4 + 0x1B0), c->bB8);
    sub_001AD9F0(v, sub_0001D0F0(o, 0)->pos70, o->pos60);
    o->offA0 = o->offD8 = v[0];
    o->offA8 = o->offE0 = v[2];
}
