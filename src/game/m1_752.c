/* Area m1, file 752: enter a turn move chosen by which side the player is on (0x129210).
   Same state-block layout as m1_337. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct {
    uint8_t _0[4]; uint32_t f4; uint8_t _8[0x20 - 8]; float v20[4]; float v30[4]; float v40[4];
    float f50, f54, f58, f5c, f60, f64, f68, f6c; uint8_t _70[0xC]; float f7c;
    uint8_t _80[0xB8 - 0x80]; float mb8[16]; float mf8[16]; uint8_t b138[0x40];
    int32_t f178; float f17c, f180; uint8_t _184[0x348 - 0x184];
    int32_t f348; uint8_t _34c[4]; int32_t f350;
} M1As752;
typedef struct { void *p0; uint8_t _4[0xC]; float f10, f14, f18, f1c; } M1Ap752;
typedef struct { uint8_t _0[0x20]; uint8_t f20; uint8_t _21[0x4C - 0x21]; uint32_t f4c; uint8_t _50[0x278 - 0x50]; M1As752 *s278; } M1Aa752;
typedef struct { uint8_t _0[0x10]; uint32_t f10; uint8_t _14[0x20 - 0x14]; float *m20; uint8_t _24[0x60 - 0x24]; float pos60[4]; float f70; } M1Ao752;

extern float m1_frameTime42C858, m1_frameRate42C85C;
extern uint8_t *g_playerObj;
int   m1_AiSetState1456E0(void *o, void *a, int st, int f);
void  sub_000F5D40(float *d, const float *s);
void  sub_001ADA40(float *d, const float *m);
void  sub_0011F640(int k, uint8_t *p);                       /* regargs: k=EAX p=ESI */
void  sub_001AD9F0(float *d, const void *a, const void *b);  /* d = a - b */
void  sub_001AD7E0(float *d, const float *s);                /* normalise */
void  sub_001ADBA0(float *d, const float *s, float k);       /* d = s * k */
float sub_001AD9D0(const float *a, const float *b);          /* dot3 */
void  sub_001ADA60(float *d, const float *a, const float *b);/* cross */
M1Ap752 *m1_Quest113400(void *a, int slot);
int   sub_000494D0(int id, void *pos, int c);
void *sub_00036750(void *o, int a);
void  r2_BodySetMotionL(void *s, float a, int32_t b, int32_t c, float t);   /* 0x11F480 regargs: s=EAX */

/* 0x129210: face the player (flat). If the model already looks the other way (dot 0 means
   use the reverse of its forward), then choose: player in front -> state 0x37, rise
   20/s and fall back 100/s, look away, spin speed -30; behind -> state 0x34, push forward,
   face him, spin speed -15 (both kept in 0..200). Then rebuild the upright frame, flip the
   side speed if the player is 10 units above, start the 1/8 s pose blend, and handle the
   block's pending flags (0x80000000 grab, 0x10 stagger, 0x20 hit effect 0xF7). */
void m1_EnterSideTurn129210(M1Ao752 *o, int unused, M1Aa752 *a)
{
    M1As752 *s0 = a->s278;
    M1As752 *s;
    M1Ap752 *p;
    float d[4], fw[4];
    float t, dot, v;
    float *m;

    sub_001AD9F0(d, o->pos60, g_playerObj + 0x60);
    d[1] = 0.0f;
    sub_001AD7E0(d, d);
    sub_001ADBA0(fw, o->m20 + 8, -1.0f);
    fw[1] = 0.0f;
    sub_001AD7E0(fw, fw);
    dot = sub_001AD9D0(fw, d);
    if (dot == 0.0f)
        sub_001ADBA0(d, fw, -1.0f);
    if (dot > 0.0f) {
        m1_AiSetState1456E0(o, a, 0x37, 0);
        s = a->s278;
        t = m1_frameTime42C858 * (1.0f / 30.0f);
        sub_000F5D40(s->v40, s->v30);
        s->f58 = 0.0f - m1_frameRate42C85C * 100.0f;
        s->f54 = m1_frameRate42C85C * 20.0f;
        s->f50 = 0.0f;
        s->f5c = 1.0f;
        s->f60 = (t != 1.0f) ? 0.0f : 1.0f;
        s->f64 = t;
        sub_001ADBA0(o->m20 + 8, d, -1.0f);
        s = a->s278;
        v = s->f7c = s->f7c - 30.0f;
        if (0.0f > v)
            s->f7c = 0.0f;
        else if (v > 200.0f)
            s->f7c = 200.0f;
    } else {
        m1_AiSetState1456E0(o, a, 0x34, 0);
        t = m1_frameTime42C858 * (1.0f / 30.0f);
        s = a->s278;
        sub_000F5D40(s->v40, s->v30);
        s->f58 = 0.0f - (0.0f - m1_frameRate42C85C * 100.0f);
        s->f54 = m1_frameRate42C85C * 20.0f;
        s->f50 = 0.0f;
        s->f5c = 1.0f;
        s->f60 = (t != 1.0f) ? 0.0f : 1.0f;
        s->f64 = t;
        sub_000F5D40(o->m20 + 8, d);
        s = a->s278;
        v = s->f7c = s->f7c - 15.0f;
        if (0.0f > v)
            s->f7c = 0.0f;
        else if (v > 200.0f)
            s->f7c = 200.0f;
    }
    o->m20[7] = 0.0f;
    o->m20[6] = 0.0f;
    o->m20[4] = 0.0f;
    o->m20[5] = 1.0f;
    m = o->m20;
    sub_001ADA60(m, m + 4, m + 8);
    if (*(float *)(g_playerObj + 0x64) - 10.0f >= o->pos60[1])
        s0->f54 = 0.0f - s0->f54;
    s = a->s278;
    t = m1_frameTime42C858 * 0.125f;
    s->f4 |= 4;
    sub_001ADA40(s->mf8, s->mb8);
    sub_0011F640(1, s->b138);
    s->f17c = 0.0f;
    s->f178 = 1;
    s->f180 = t;
    a->f4c &= ~0x70u;
    o->f10 |= 4;
    s0->f4 |= 8;
    sub_000F5D40(s0->v20, o->pos60);
    if ((int32_t)s0->f4 < 0) {
        s0->f4 &= 0x7FFFFFFF;
        o->f10 |= 4;
        p = m1_Quest113400(a, 8);
        p->f10 = 0.0833333358f;
        p->f14 = 0.0f; p->f18 = 0.0f; p->f1c = 0.0f;
    }
    if (s0->f4 & 0x10) {
        s0->f4 &= ~0x10u;
        p = m1_Quest113400(a, 5);
        p->f10 = 0.1f;
        p->f14 = 0.0f; p->f18 = 0.0f;
        if (p->p0)
            p->p0 = (void *)2;
    }
    if (s0->f4 & 0x20) {
        sub_000494D0(0xF7, o->pos60, 0);
        sub_00036750(o, (a->f20 & 1) ? 0xE : 0);
        o->f10 |= 0xD;
        a->f4c &= 0xFEFFFF8F;
        p = m1_Quest113400(a, 6);
        p->f10 = 1.0f;
        p->f14 = 0.0f; p->f18 = 0.0f; p->f1c = 0.0f;
        if (p->p0)
            p->p0 = (void *)2;
    }
}

/* 0x128960: like 0x129210 but the dash is flat: player in front -> state 0x37 and back off
   at 50/s, behind -> state 0x34 and close in at 50/s. A block in pose 5 with a target set
   instead hands the move to the body motion helper (side speed x1.5 or x-1.5). */
void m1_EnterSideDash128960(M1Ao752 *o, M1Aa752 *a)
{
    M1As752 *s0 = a->s278;
    M1As752 *s;
    M1Ap752 *p;
    float d[4], fw[4];
    float t, r, dot, v;
    float *m;

    sub_001AD9F0(d, o->pos60, g_playerObj + 0x60);
    d[1] = 0.0f;
    sub_001AD7E0(d, d);
    sub_001ADBA0(fw, o->m20 + 8, -1.0f);
    fw[1] = 0.0f;
    sub_001AD7E0(fw, fw);
    dot = sub_001AD9D0(fw, d);
    if (dot == 0.0f)
        sub_001ADBA0(d, fw, -1.0f);
    if (dot > 0.0f) {
        m1_AiSetState1456E0(o, a, 0x37, 0);
        if (s0->f348 == 5 && s0->f350) {
            r2_BodySetMotionL(a, m1_frameRate42C85C * 50.0f * 1.5f, 0, 0, m1_frameTime42C858 * 0.1f);
        } else {
            s = a->s278;
            t = m1_frameTime42C858 * 0.1f;
            r = m1_frameRate42C85C * 50.0f;
            sub_000F5D40(s->v40, s->v30);
            s->f58 = 0.0f - r;
            s->f54 = 0.0f;
            s->f50 = 0.0f;
            s->f5c = 1.0f;
            s->f60 = (t != 1.0f) ? 0.0f : 1.0f;
            s->f64 = t;
        }
        sub_001ADBA0(o->m20 + 8, d, -1.0f);
        s = a->s278;
        v = s->f7c = s->f7c - 30.0f;
        if (0.0f > v)
            s->f7c = 0.0f;
        else if (v > 200.0f)
            s->f7c = 200.0f;
    } else {
        m1_AiSetState1456E0(o, a, 0x34, 0);
        if (s0->f348 == 5 && s0->f350) {
            r2_BodySetMotionL(a, m1_frameRate42C85C * 50.0f * -1.5f, 0, 0, m1_frameTime42C858 * 0.1f);
        } else {
            s = a->s278;
            t = m1_frameTime42C858 * 0.1f;
            r = 0.0f - m1_frameRate42C85C * 50.0f;
            sub_000F5D40(s->v40, s->v30);
            s->f58 = 0.0f - r;
            s->f54 = 0.0f;
            s->f50 = 0.0f;
            s->f5c = 1.0f;
            s->f60 = (t != 1.0f) ? 0.0f : 1.0f;
            s->f64 = t;
        }
        sub_000F5D40(o->m20 + 8, d);
        s = a->s278;
        v = s->f7c = s->f7c - 15.0f;
        if (0.0f > v)
            s->f7c = 0.0f;
        else if (v > 200.0f)
            s->f7c = 200.0f;
    }
    o->m20[7] = 0.0f;
    o->m20[6] = 0.0f;
    o->m20[4] = 0.0f;
    o->m20[5] = 1.0f;
    m = o->m20;
    sub_001ADA60(m, m + 4, m + 8);
    s = a->s278;
    t = m1_frameTime42C858 * 0.125f;
    s->f4 |= 4;
    sub_001ADA40(s->mf8, s->mb8);
    sub_0011F640(1, s->b138);
    s->f17c = 0.0f;
    s->f178 = 1;
    s->f180 = t;
    a->f4c &= ~0x70u;
    s0->f4 |= 8;
    if ((int32_t)s0->f4 < 0) {
        s0->f4 &= 0x7FFFFFFF;
        o->f10 |= 4;
        p = m1_Quest113400(a, 8);
        p->f10 = 0.0833333358f;
        p->f14 = 0.0f; p->f18 = 0.0f; p->f1c = 0.0f;
    }
    if (s0->f4 & 0x20) {
        sub_000494D0(0xF7, o->pos60, 0);
        sub_00036750(o, (a->f20 & 1) ? 0xE : 0);
        o->f10 |= 0xD;
        a->f4c &= 0xFEFFFF8F;
        p = m1_Quest113400(a, 6);
        p->f10 = 1.0f;
        p->f14 = 0.0f; p->f18 = 0.0f; p->f1c = 0.0f;
        if (p->p0)
            p->p0 = (void *)2;
    }
}

/* 0x128290: the leaping version: player in front -> state 0x37 with pose 0x15, rising
   back-flip (rise -20/s, back -100/s); behind -> state 0x34 with pose 0x12, leap toward
   him. No spin speed change; marks the object 0x10 and handles only the 0x20 hit flag. */
void m1_EnterSideLeap128290(M1Ao752 *o, M1Aa752 *a)
{
    M1As752 *s0 = a->s278;
    M1As752 *s;
    M1Ap752 *p;
    float d[4], fw[4];
    float t, t2, dot, up, back;
    float *m;

    sub_001AD9F0(d, o->pos60, g_playerObj + 0x60);
    d[1] = 0.0f;
    sub_001AD7E0(d, d);
    sub_001ADBA0(fw, o->m20 + 8, -1.0f);
    fw[1] = 0.0f;
    sub_001AD7E0(fw, fw);
    dot = sub_001AD9D0(fw, d);
    if (dot == 0.0f)
        sub_001ADBA0(d, fw, -1.0f);
    if (dot > 0.0f) {
        m1_AiSetState1456E0(o, a, 0x37, 0);
        s = a->s278;
        t = m1_frameTime42C858 * (1.0f / 30.0f);
        back = 0.0f - m1_frameRate42C85C * 100.0f;
        up = m1_frameRate42C85C * 20.0f;
        sub_000F5D40(s->v40, s->v30);
        s->f58 = 0.0f - up;
        s->f54 = back;
        s->f50 = 0.0f;
        s->f5c = 1.0f;
        s->f60 = (t != 1.0f) ? 0.0f : 1.0f;
        s->f64 = t;
        s = a->s278;
        t2 = m1_frameTime42C858 * 0.125f;
        s->f4 |= 4;
        sub_001ADA40(s->mf8, s->mb8);
        sub_0011F640(0x15, s->b138);
        s->f17c = 0.0f;
        s->f178 = 0x15;
        s->f180 = t2;
        sub_001ADBA0(o->m20 + 8, d, -1.0f);
    } else {
        m1_AiSetState1456E0(o, a, 0x34, 0);
        t = m1_frameTime42C858 * (1.0f / 30.0f);
        s = a->s278;
        back = 0.0f - m1_frameRate42C85C * 100.0f;
        up = 0.0f - m1_frameRate42C85C * 20.0f;
        sub_000F5D40(s->v40, s->v30);
        s->f58 = 0.0f - up;
        s->f54 = back;
        s->f50 = 0.0f;
        s->f5c = 1.0f;
        s->f60 = (t != 1.0f) ? 0.0f : 1.0f;
        s->f64 = t;
        s = a->s278;
        t2 = m1_frameTime42C858 * 0.125f;
        s->f4 |= 4;
        sub_001ADA40(s->mf8, s->mb8);
        sub_0011F640(0x12, s->b138);
        s->f17c = 0.0f;
        s->f178 = 0x12;
        s->f180 = t2;
        sub_000F5D40(o->m20 + 8, d);
    }
    o->m20[7] = 0.0f;
    o->m20[6] = 0.0f;
    o->m20[4] = 0.0f;
    o->m20[5] = 1.0f;
    m = o->m20;
    sub_001ADA60(m, m + 4, m + 8);
    o->f10 |= 0x10;
    a->f4c &= ~0x70u;
    s0->f4 |= 8;
    if (s0->f4 & 0x20) {
        sub_000494D0(0xF7, o->pos60, 0);
        sub_00036750(o, (a->f20 & 1) ? 0xE : 0);
        o->f10 |= 0xD;
        a->f4c &= 0xFEFFFF8F;
        p = m1_Quest113400(a, 6);
        p->f10 = 1.0f;
        p->f14 = 0.0f; p->f18 = 0.0f; p->f1c = 0.0f;
        if (p->p0)
            p->p0 = (void *)2;
    }
}
