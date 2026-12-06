/* Area m1, file 555: spin-throw turn twins (0x000F0D80, 0x000F1A40) and the leap
   throw (0x000F2620). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Ctl555 { uint8_t unk00[0xC4]; float lenC4; uint8_t unkC8[0x10]; float timeD8; } M1Ctl555;
typedef struct M1Anim555 { uint8_t unk00[0x14]; M1Ctl555 *ctl14; } M1Anim555;
typedef struct M1Rig555 { uint8_t unk00[0x30]; float m30[4]; uint8_t unk40[0x30]; float m70[4]; } M1Rig555;
typedef struct M1Act555 {
    uint8_t    unk000[0x20];
    M1Rig555  *rig20;            /* +0x020 */
    uint8_t    unk024[0x0C];
    M1Anim555 *anim30;           /* +0x030 */
    uint8_t    unk034[0x20];
    float      yaw54;            /* +0x054 */
    uint8_t    unk058[8];
    float      pos60[4];         /* +0x060 */
    uint8_t    unk070[0x10C - 0x70];
    float      f10C;             /* +0x10C */
    uint8_t    unk110[0x128 - 0x110];
    uint8_t    flags128;         /* +0x128 */
    uint8_t    unk129[0x14C - 0x129];
    int32_t    i14C;             /* +0x14C */
} M1Act555;
typedef struct M1Spin555 {
    uint8_t    unk000[0x68];
    float      f68;              /* +0x068 */
    uint8_t    unk06C[0x8C - 0x6C];
    M1Act555  *held8C;           /* +0x08C */
    float      v90[4];           /* +0x090 */
    uint8_t    unk0A0[4];
    float      turnA4;           /* +0x0A4 */
    uint8_t    unk0A8[0xF8 - 0xA8];
    float      fallF8;           /* +0x0F8 */
    uint8_t    unk0FC[0x110 - 0xFC];
    int32_t    step110;          /* +0x110 (leap throw) */
    float      aim114;           /* +0x114 */
} M1Spin555;

extern float m1_frameRate42C85C;                         /* 0x0042C85C */
extern float m1_origin318BD0[4];                         /* 0x00318BD0 */
extern float m1_origin318C14[4];                         /* 0x00318C14 */
extern float m1_jump318C2C[3];                           /* 0x00318C2C time, height, distance */
extern float m1_origin318C38[4];                         /* 0x00318C38 */
extern float m1_origin318BE0[4];                         /* 0x00318BE0 */
extern void *m1_scene42C8E4;

M1Act555 *sub_000A42A0(int a);
void   sub_001B2080(M1Rig555 *r);
void  *sub_0001D0F0(M1Act555 *o, int part);
void   sub_001B2020(void *part, M1Rig555 *r);
float  m1_Sinf1A3ED0(float x);
float  m1_Cosf1A3EE0(float x);
void   sub_000F5D40(float *dst, const float *src);
__m128 sub_0010A140(M1Act555 *o, const float *p);        /* regargs: o=ESI p=EAX; signed yaw to p in XMM0 */
int    sub_001AEE90(M1Ctl555 *c, int b);
void  *sub_0001D960(M1Act555 *o, int kind);
void   sub_000F3D10(M1Act555 *o, void *c, int v);
void   sub_000F3DA0(M1Act555 *o, int anim, int a, int b);
void   sub_001AEDD0(M1Ctl555 *c, float v);
void   r2_SetBallistic(M1Spin555 *obj, float t, float h, float d);  /* regargs: obj=EAX */
void   r2_CheckStateE3380(M1Act555 *obj, int v);                /* regargs: obj=EAX; v is read by the tail-called 0x0BCA50 */
void   r2_ClearVel(M1Spin555 *obj);                             /* regargs: obj=EAX */
void   r2_ActorCallComp5(M1Act555 *obj, int arg);               /* regargs: obj=ESI */
void   sub_0001E9B0(void *scene, M1Act555 *o, int32_t a, int32_t b, int32_t c);

#define LD(x) _mm_load_ss(&(x))
#define PI_F 3.1415927f

/* Spin throw: past frame 100 hold +0x10C at 5.  Between 50 and 100 (on the
   ground, nothing held yet) grab a new object, turn it by its own yaw around
   the origin, copy the result into the actor, its rig and +0x90, then face the
   given point.  During frames 0-23 ease the turn +0xA4 toward +0x114; during
   152-188 aim at -pi/2 and ease again.  When the clip ends, reset kind 5. */
#define DEF_SPIN(NAME, ORIGIN) \
void NAME(M1Act555 *o, M1Spin555 *c) \
{ \
    M1Ctl555 *ctl = o->anim30->ctl14; \
    float t = ctl->timeD8 / ctl->lenC4; \
    float v[4], s, cs, a, step, w; \
    if (_mm_comigt_ss(_mm_set_ss(t), _mm_set_ss(100.0f))) { \
        o->f10C = 5.0f; \
    } else if (_mm_comigt_ss(_mm_set_ss(t), _mm_set_ss(50.0f)) && (o->flags128 & 0x18) && !c->held8C) { \
        c->held8C = sub_000A42A0(0); \
        if (c->held8C) { \
            sub_001B2080(o->rig20); \
            sub_001B2020(sub_0001D0F0(c->held8C, 1), o->rig20); \
            s = m1_Sinf1A3ED0(c->held8C->yaw54); \
            cs = m1_Cosf1A3EE0(c->held8C->yaw54); \
            v[1] = o->pos60[1]; \
            v[3] = 1.0f; \
            v[0] = cs * o->pos60[0] - s * o->pos60[2]; \
            v[2] = cs * o->pos60[2] + s * o->pos60[0]; \
            sub_000F5D40(o->pos60, v); \
            sub_000F5D40(o->rig20->m30, v); \
            sub_000F5D40(o->rig20->m70, v); \
            sub_000F5D40(c->v90, v); \
            o->yaw54 = _mm_cvtss_f32(_mm_add_ss(_mm_add_ss(sub_0010A140(o, ORIGIN), LD(o->yaw54)), _mm_set_ss(PI_F))); \
            c->turnA4 = 0.0f; \
            o->f10C = 0.0f; \
        } \
    } \
    if (_mm_comige_ss(_mm_set_ss(t), _mm_setzero_ps()) && _mm_comigt_ss(_mm_set_ss(23.0f), _mm_set_ss(t))) { \
        a = c->aim114 - c->turnA4; \
        while (_mm_comigt_ss(_mm_set_ss(a), _mm_set_ss(PI_F))) \
            a -= 2.0f * PI_F; \
        while (_mm_comigt_ss(_mm_set_ss(-PI_F), _mm_set_ss(a))) \
            a += 2.0f * PI_F; \
        step = m1_frameRate42C85C * a / ((23.0f - t) * 0.016666668f); \
        o->yaw54 = step + o->yaw54; \
        c->turnA4 = c->turnA4 + step; \
        if (_mm_comigt_ss(LD(c->turnA4), _mm_set_ss(PI_F))) { \
            w = c->turnA4; \
            do w -= 2.0f * PI_F; while (_mm_comigt_ss(_mm_set_ss(w), _mm_set_ss(PI_F))); \
            c->turnA4 = w; \
        } \
        if (_mm_comigt_ss(_mm_set_ss(-PI_F), LD(c->turnA4))) { \
            w = c->turnA4; \
            do w += 2.0f * PI_F; while (_mm_comigt_ss(_mm_set_ss(-PI_F), _mm_set_ss(w))); \
            c->turnA4 = w; \
        } \
    } \
    if (_mm_comige_ss(_mm_set_ss(t), _mm_set_ss(152.0f)) && _mm_comigt_ss(_mm_set_ss(188.0f), _mm_set_ss(t))) { \
        c->aim114 = -1.5707964f; \
        a = c->aim114 - c->turnA4; \
        while (_mm_comigt_ss(_mm_set_ss(a), _mm_set_ss(PI_F))) \
            a -= 2.0f * PI_F; \
        while (_mm_comigt_ss(_mm_set_ss(-PI_F), _mm_set_ss(a))) \
            a += 2.0f * PI_F; \
        step = m1_frameRate42C85C * a / ((188.0f - t) * 0.016666668f); \
        o->yaw54 = step + o->yaw54; \
        c->turnA4 = c->turnA4 + step; \
        if (_mm_comigt_ss(LD(c->turnA4), _mm_set_ss(PI_F))) { \
            w = c->turnA4; \
            do w -= 2.0f * PI_F; while (_mm_comigt_ss(_mm_set_ss(w), _mm_set_ss(PI_F))); \
            c->turnA4 = w; \
        } \
        if (_mm_comigt_ss(_mm_set_ss(-PI_F), LD(c->turnA4))) { \
            w = c->turnA4; \
            do w += 2.0f * PI_F; while (_mm_comigt_ss(_mm_set_ss(-PI_F), _mm_set_ss(w))); \
            c->turnA4 = w; \
        } \
    } \
    if (sub_001AEE90(o->anim30->ctl14, 0) & 2) \
        sub_000F3D10(o, sub_0001D960(o, 5), 0); \
}

/* 0x000F0D80: spin throw facing the first origin point. */
DEF_SPIN(m1_SpinThrow0F0D80, m1_origin318BD0)
/* 0x000F1A40: the same facing the second origin point. */
DEF_SPIN(m1_SpinThrow0F1A40, m1_origin318C14)

/* 0x000F2620: leap throw.  Step 0 plays animation 3; 1 when it ends plays 4,
   sets the clip speed and a ballistic jump from 0x318C2C, posts 3 and goes to
   2; 2 on landing plays 5; 3 on the ground stops, grabs a new object, turns
   it by its yaw around the origin into the actor and rig and faces 0x318C38;
   when the clip ends calls kind 5 with 0x21. */
void m1_LeapThrow0F2620(M1Act555 *o, M1Spin555 *c)
{
    float v[4], s, cs;

    switch (c->step110) {
    case 0:
        sub_000F3DA0(o, 3, 0, 0);
        c->step110 = 1;
        return;
    case 1:
        if (!(sub_001AEE90(o->anim30->ctl14, 0) & 2))
            return;
        sub_000F3DA0(o, 4, 0, 0);
        sub_001AEDD0(o->anim30->ctl14, 0.31666666f / m1_jump318C2C[0]);
        r2_SetBallistic(c, m1_jump318C2C[0], m1_jump318C2C[1], m1_jump318C2C[2]);
        r2_CheckStateE3380(o, 3);
        c->f68 = 0.0f;
        c->step110 = 2;
        return;
    case 2:
        if (_mm_comigt_ss(LD(c->fallF8), _mm_setzero_ps()) && (o->flags128 & 0x18)) {
            sub_000F3DA0(o, 5, 0, 0);
            c->step110 = 3;
        }
        return;
    case 3:
        if (_mm_comigt_ss(LD(c->fallF8), _mm_setzero_ps()) && (o->flags128 & 0x18)) {
            r2_ClearVel(c);
            if (!c->held8C && (c->held8C = sub_000A42A0(0)) != 0) {
                sub_001B2080(o->rig20);
                sub_001B2020(sub_0001D0F0(c->held8C, 1), o->rig20);
                s = m1_Sinf1A3ED0(c->held8C->yaw54);
                cs = m1_Cosf1A3EE0(c->held8C->yaw54);
                v[1] = o->pos60[1];
                v[3] = 1.0f;
                v[0] = cs * o->pos60[0] - s * o->pos60[2];
                v[2] = cs * o->pos60[2] + s * o->pos60[0];
                sub_000F5D40(o->pos60, v);
                sub_000F5D40(o->rig20->m30, v);
                sub_000F5D40(o->rig20->m70, v);
                o->yaw54 = _mm_cvtss_f32(_mm_add_ss(_mm_add_ss(sub_0010A140(o, m1_origin318C38), LD(o->yaw54)), _mm_set_ss(PI_F)));
            }
        }
        if (sub_001AEE90(o->anim30->ctl14, 0) & 2)
            r2_ActorCallComp5(o, 0x21);
        return;
    }
}

/* 0x000F11F0: spin release.  Past frame 93 drop the actor to (0, -12.5, 0);
   between 50 and 93 let go of the held object once, re-link the model, face
   0x318BE0 and clear the turn; during frames 152-188 spin the yaw and the turn
   +0xA4 by -5.236 rad/s (turn wrapped to [-pi, pi]); when the clip ends,
   restart kind 5. */
void m1_SpinRelease0F11F0(M1Act555 *o, M1Spin555 *c)
{
    M1Ctl555 *ctl = o->anim30->ctl14;
    float t = ctl->timeD8 / ctl->lenC4;
    float step, w;

    if (_mm_comigt_ss(_mm_set_ss(t), _mm_set_ss(93.0f))) {
        o->pos60[0] = 0.0f;
        o->pos60[1] = 0.0f;
        o->pos60[2] = 0.0f;
        o->pos60[3] = 1.0f;
        o->pos60[1] = -12.5f;
    } else if (_mm_comigt_ss(_mm_set_ss(t), _mm_set_ss(50.0f)) && c->held8C) {
        c->held8C = 0;
        sub_001B2080(o->rig20);
        sub_0001E9B0(m1_scene42C8E4, o, o->i14C, 5, 0x11);
        o->yaw54 = _mm_cvtss_f32(_mm_add_ss(sub_0010A140(o, m1_origin318BE0), LD(o->yaw54)));
        c->turnA4 = 0.0f;
        r2_CheckStateE3380(o, 0);
    }
    ctl = o->anim30->ctl14;
    t = ctl->timeD8 / ctl->lenC4;
    if (_mm_comige_ss(_mm_set_ss(t), _mm_set_ss(152.0f)) && _mm_comigt_ss(_mm_set_ss(188.0f), _mm_set_ss(t))) {
        step = m1_frameRate42C85C * -5.2359877f;
        o->yaw54 = step + o->yaw54;
        c->turnA4 = c->turnA4 + step;
        if (_mm_comigt_ss(LD(c->turnA4), _mm_set_ss(PI_F))) {
            w = c->turnA4;
            do w -= 2.0f * PI_F; while (_mm_comigt_ss(_mm_set_ss(w), _mm_set_ss(PI_F)));
            c->turnA4 = w;
        }
        if (_mm_comigt_ss(_mm_set_ss(-PI_F), LD(c->turnA4))) {
            w = c->turnA4;
            do w += 2.0f * PI_F; while (_mm_comigt_ss(_mm_set_ss(-PI_F), _mm_set_ss(w)));
            c->turnA4 = w;
        }
    }
    if (sub_001AEE90(o->anim30->ctl14, 0) & 2)
        sub_000F3D10(o, sub_0001D960(o, 5), 0);
}
