/* Area m1, group 303: enter-attack states. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct {
    uint8_t _0[4]; uint32_t f4; uint8_t _8[4]; uint32_t fc; uint8_t _10[0x20 - 0x10]; float v20[4]; float v30[4]; float v40[4];
    float f50, f54, f58, f5c, f60, f64, f68, f6c; uint8_t _70[4]; float f74, f78;
    float f7c; uint8_t _80[4]; float f84; uint8_t _88[0xB8 - 0x88]; float mb8[16]; float mf8[16];
    union { uint8_t b138[0x40]; struct { uint8_t _p138[0x2C]; float f164, f168, f16c, f170; int32_t i174; }; };
    int32_t f178; float f17c, f180; uint8_t _184[0x348 - 0x184]; int32_t f348;
} M1As303;
typedef struct { uint8_t _0[0x20]; uint8_t b20; uint8_t _21[0x4C - 0x21]; uint32_t f4c; uint8_t _50[8]; int32_t st58; uint8_t _5c[0x88 - 0x5C]; float v88[4]; uint8_t _98[0xF8 - 0x98]; int32_t ff8; uint8_t _fc[0x104 - 0xFC]; float v104[4]; uint8_t _114[0x278 - 0x114]; union { M1As303 *s278; struct M1At303 *t278; }; } M1Aa303;
typedef struct { float r0[4], r1[4], r2[4]; } M1Mat303;
typedef struct { uint8_t _0[0xC]; uint32_t fc; uint32_t f10; uint8_t _14[0x20 - 0x14]; M1Mat303 *m20; uint8_t _24[0x60 - 0x24]; uint8_t pos60[0x10]; uint8_t _70[0xF4 - 0x70]; int32_t ff4; uint8_t _f8[0x120 - 0xF8]; int32_t f120; } M1Ao303;

extern float m1_frameTime42C858, m1_frameRate42C85C, m1_fps42C964;
int  m1_AiSetState1456E0(M1Ao303 *o, M1Aa303 *a, int st, int f);
void sub_000F5D40(float *d, const float *s);
void sub_001ADA40(float *d, const float *m);
void sub_0011F640(int k, uint8_t *p);                       /* regargs: k=EAX p=ESI */
void sub_000414A0(int v);
int  sub_000494D0(int id, void *p, int f);
int  sub_00036750(M1Ao303 *o, int k);
int  sub_00036750w(M1Ao303 *o, int k);
int  sub_00036750b(M1Ao303 *o, int k);
int  b4c_Enter1456E0d(M1Ao303 *o, M1Aa303 *a, int st, int f);
int  b4c_Enter1456E0f(M1Ao303 *o, M1Aa303 *a, int st, int f);
int  b4c_Enter1456E0i(M1Ao303 *o, M1Aa303 *a, int st, int f);

/* 0x001233D0: enter the spin attack (move 0x14): reset the move blend,
   rise at 10/s with gravity -17.5, spin once around in 1/6 s (hangs if the
   frame rate makes that impossible), and start the 0.1 s pose blend. */
void m1_EnterSpin1233D0(M1Ao303 *o, M1Aa303 *a)
{
    M1As303 *s;
    float x, q, y;

    m1_AiSetState1456E0(o, a, 0x14, 0);
    s = a->s278;
    x = m1_frameTime42C858 * (1.0f / 30.0f);
    sub_000F5D40(s->v40, s->v30);
    s->f58 = 0.0f; s->f54 = 0.0f; s->f50 = 0.0f;
    s->f5c = 1.0f;
    s->f60 = (x != 1.0f) ? 0.0f : 1.0f;
    s->f64 = x;
    s = a->s278;
    s->f6c = m1_frameRate42C85C * 10.0f;
    s->f68 = -17.5f;
    s->f4 |= 1;
    s = a->s278;
    q = 6.28318548f / (m1_fps42C964 * 6.0f);
    if (!(6.28318548f >= q)) for (;;) ;
    s->f78 = q;
    s->f74 = 5.0f;
    s->f4 |= 2;
    s = a->s278;
    y = m1_frameTime42C858 * 0.1f;
    s->f4 |= 4;
    sub_001ADA40(s->mf8, s->mb8);
    sub_0011F640(1, s->b138);
    s->f17c = 0.0f;
    s->f178 = 1;
    s->f180 = y;
    o->f10 |= 0x20;
    a->f4c |= 0x70;
    sub_000414A0(1);
}

/* 0x00127AF0: enter the guard (move 0x15): reset the move blend and start the
   1/8 s pose blend; a pending counter flag (0x1000000) jumps to phase 30,
   otherwise in stance 0x24 the guard meter is refilled by 40 (0..200) and
   phase 10 starts. Waits while the body is locked (flag 8) and busy (0x20). */
void m1_EnterGuard127AF0(M1Ao303 *o, M1Aa303 *a)
{
    M1As303 *t = a->s278;
    M1As303 *s;
    float x, y, v;
    uint32_t f;

    m1_AiSetState1456E0(o, a, 0x15, 0);
    s = a->s278;
    x = m1_frameTime42C858 * (1.0f / 30.0f);
    sub_000F5D40(s->v40, s->v30);
    s->f58 = 0.0f; s->f54 = 0.0f; s->f50 = 0.0f;
    s->f5c = 1.0f;
    s->f60 = (x != 1.0f) ? 0.0f : 1.0f;
    s->f64 = x;
    y = m1_frameTime42C858 * 0.125f;
    s = a->s278;
    s->f4 |= 4;
    sub_001ADA40(s->mf8, s->mb8);
    sub_0011F640(1, s->b138);
    s->f17c = 0.0f;
    s->f178 = 1;
    s->f180 = y;
    o->f10 |= 0x20;
    a->f4c &= ~0x70u;
    sub_000414A0(1);
    if (t->f4 & 0x1000000) {
        t->f4 &= ~0x1000000u;
        a->st58 = 0x1E;
    } else if (t->f348 == 0x24) {
        t->f84 = 0.0f;
        s = a->s278;
        v = s->f7c + 40.0f;
        s->f7c = v;
        if (0.0f > v)
            s->f7c = 0.0f;
        else if (v > 200.0f)
            s->f7c = 200.0f;
        a->st58 = 10;
    }
    f = o->f10 & 8;
    while (f && (*(volatile uint32_t *)&t->f4 & 0x20)) ;
}

/* 0x00127300: enter the hop-back (move 0x15): slide back at 5/s, rise at
   20/s with gravity -12.5, 1/8 s pose blend. */
void m1_EnterHopBack127300(M1Ao303 *o, M1Aa303 *a)
{
    M1As303 *s;
    float x, z, y;

    b4c_Enter1456E0d(o, a, 0x15, 0);
    s = a->s278;
    x = m1_frameTime42C858 * (1.0f / 30.0f);
    z = m1_frameRate42C85C * -5.0f;
    sub_000F5D40(s->v40, s->v30);
    s->f58 = 0.0f - z;
    s->f54 = 0.0f; s->f50 = 0.0f;
    s->f5c = 1.0f;
    s->f60 = (x != 1.0f) ? 0.0f : 1.0f;
    s->f64 = x;
    s = a->s278;
    s->f6c = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(m1_frameRate42C85C * 10.0f), _mm_set_ss(2.0f)));
    s->f68 = -12.5f;
    s->f4 |= 1;
    s = a->s278;
    y = m1_frameTime42C858 * 0.125f;
    s->f4 |= 4;
    sub_001ADA40(s->mf8, s->mb8);
    sub_0011F640(1, s->b138);
    s->f17c = 0.0f;
    s->f178 = 1;
    s->f180 = y;
    o->f10 |= 0x20;
    a->f4c &= ~0x70u;
    sub_000414A0(1);
}

/* 0x0012BA30: enter the pounce (move 5): rise at 10/s with gravity -20,
   short pose blend, play sound 0xF6 and the attack voice (2 or 1 by side). */
void m1_EnterPounce12BA30(M1Ao303 *o, M1Aa303 *a)
{
    M1As303 *s;
    float x, y;

    b4c_Enter1456E0f(o, a, 5, 0);
    s = a->s278;
    x = m1_frameTime42C858 * (1.0f / 30.0f);
    sub_000F5D40(s->v40, s->v30);
    s->f58 = 0.0f; s->f54 = 0.0f; s->f50 = 0.0f;
    s->f5c = 1.0f;
    s->f60 = (x != 1.0f) ? 0.0f : 1.0f;
    s->f64 = x;
    s = a->s278;
    s->f6c = m1_frameRate42C85C * 10.0f;
    s->f68 = -20.0f;
    s->f4 |= 1;
    y = m1_frameTime42C858 * 0.008f;
    s = a->s278;
    s->f4 |= 4;
    sub_001ADA40(s->mf8, s->mb8);
    sub_0011F640(1, s->b138);
    s->f17c = 0.0f;
    s->f178 = 1;
    s->f180 = y;
    o->f10 |= 5;
    a->f4c = (a->f4c & ~0x70u) | 0x1000000;
    sub_000494D0(0xF6, o->pos60, 0);
    sub_00036750(o, 5);
    if (a->b20 & 1)
        sub_00036750w(o, 2);
    else
        sub_00036750b(o, 1);
}

/* 0x00125AC0: enter the leap (move 6): as 0x12BA30 with sound 0xF7 and voice
   0xF or 6, clearing the pounce flag. */
void m1_EnterLeap125AC0(M1Ao303 *o, M1Aa303 *a)
{
    M1As303 *s;
    float x, y;

    b4c_Enter1456E0i(o, a, 6, 0);
    s = a->s278;
    x = m1_frameTime42C858 * (1.0f / 30.0f);
    sub_000F5D40(s->v40, s->v30);
    s->f58 = 0.0f; s->f54 = 0.0f; s->f50 = 0.0f;
    s->f5c = 1.0f;
    s->f60 = (x != 1.0f) ? 0.0f : 1.0f;
    s->f64 = x;
    s = a->s278;
    s->f6c = m1_frameRate42C85C * 10.0f;
    s->f68 = -20.0f;
    s->f4 |= 1;
    y = m1_frameTime42C858 * 0.008f;
    s = a->s278;
    s->f4 |= 4;
    sub_001ADA40(s->mf8, s->mb8);
    sub_0011F640(1, s->b138);
    s->f17c = 0.0f;
    s->f178 = 1;
    s->f180 = y;
    o->f10 |= 5;
    a->f4c &= ~0x1000070u;
    sub_000494D0(0xF7, o->pos60, 0);
    if (a->b20 & 1)
        sub_00036750w(o, 0xF);
    else
        sub_00036750b(o, 6);
}

/* 0x0012A7C0: enter the knock-back (move 0x37): slide back at 70/s, rise at
   -40/s, 24-frame pose blend, bump the hit counter and wait while locked. */
void m1_EnterKnock12A7C0(M1Ao303 *o, M1Aa303 *a)
{
    M1As303 *t = a->s278;
    M1As303 *s;
    float x, z1, z2, w;
    uint32_t f, g;

    m1_AiSetState1456E0(o, a, 0x37, 0);
    s = a->s278;
    x = m1_frameTime42C858 * (1.0f / 30.0f);
    z1 = m1_frameRate42C85C * -40.0f;
    z2 = m1_frameRate42C85C * 70.0f;
    sub_000F5D40(s->v40, s->v30);
    s->f58 = 0.0f - z2;
    s->f54 = z1;
    s->f50 = 0.0f;
    s->f5c = 1.0f;
    s->f60 = (x != 1.0f) ? 0.0f : 1.0f;
    s->f64 = x;
    s = a->s278;
    w = m1_frameTime42C858 * 0.125f;
    s->f4 |= 4;
    sub_001ADA40(s->mf8, s->mb8);
    sub_0011F640(0x18, s->b138);
    s->f17c = 0.0f;
    s->f180 = w;
    s->f178 = 0x18;
    o->f10 |= 0x20;
    a->f4c &= ~0x70u;
    g = t->f4 | 8;
    t->f4 = g;
    t->f84 = t->f84 + 1.0f;
    f = o->f10 & 8;
    if (f && (g & 0x20)) for (;;) ;
}

/* 0x001255C0: enter move 0x18: reset the move blend over 1/30 s, start the
   pose blend (0.008 * frame time) and set o flag 0x20. */
void m1_Enter18_1255C0(M1Ao303 *o, M1Aa303 *a)
{
    M1As303 *s;
    float x, y;

    m1_AiSetState1456E0(o, a, 0x18, 0);
    s = a->s278;
    x = m1_frameTime42C858 * (1.0f / 30.0f);
    sub_000F5D40(s->v40, s->v30);
    s->f58 = 0.0f; s->f54 = 0.0f; s->f50 = 0.0f;
    s->f5c = 1.0f;
    s->f60 = (x != 1.0f) ? 0.0f : 1.0f;
    s->f64 = x;
    s = a->s278;
    y = m1_frameTime42C858 * 0.00800000038f;
    s->f4 |= 4;
    sub_001ADA40(s->mf8, s->mb8);
    sub_0011F640(1, s->b138);
    s->f17c = 0.0f;
    s->f178 = 1;
    s->f180 = y;
    o->f10 |= 0x20;
}

/* 0x00124280: enter move 0x22: reset the move blend over 1/30 s, rise at
   10/s with gravity -15, start the pose blend (0.008 * frame time),
   then swap state bits 0x00C00000 for 0x00200800. */
void m1_Enter22_124280(M1Ao303 *o, M1Aa303 *a)
{
    M1As303 *r = a->s278;
    M1As303 *s;
    float x, y;

    m1_AiSetState1456E0(o, a, 0x22, 0);
    s = a->s278;
    x = m1_frameTime42C858 * (1.0f / 30.0f);
    sub_000F5D40(s->v40, s->v30);
    s->f58 = 0.0f; s->f54 = 0.0f; s->f50 = 0.0f;
    s->f5c = 1.0f;
    s->f60 = (x != 1.0f) ? 0.0f : 1.0f;
    s->f64 = x;
    s = a->s278;
    s->f6c = m1_frameRate42C85C * 10.0f;
    s->f68 = -15.0f;
    s->f4 |= 1;
    s = a->s278;
    y = m1_frameTime42C858 * 0.00800000038f;
    s->f4 |= 4;
    sub_001ADA40(s->mf8, s->mb8);
    sub_0011F640(1, s->b138);
    s->f17c = 0.0f;
    s->f178 = 1;
    s->f180 = y;
    r->f4 = (r->f4 & 0xFF3FFFFFu) | 0x200800u;
}

/* 0x0012AD40: enter move 0x42: reset the move blend over 1/30 s, start the
   1/8 s pose blend, clear a's 0x70 bits and o flag 0x20 (+0x0C), set both o
   modes (+0xF4, +0x120) to 2, then wait while the body is locked (o flag 8)
   and busy (0x20). */
void m1_Enter42_12AD40(M1Ao303 *o, M1Aa303 *a)
{
    M1As303 *t = a->s278;
    M1As303 *s;
    float x, y;
    uint32_t f;

    m1_AiSetState1456E0(o, a, 0x42, 0);
    s = a->s278;
    x = m1_frameTime42C858 * (1.0f / 30.0f);
    sub_000F5D40(s->v40, s->v30);
    s->f58 = 0.0f; s->f54 = 0.0f; s->f50 = 0.0f;
    s->f5c = 1.0f;
    s->f60 = (x != 1.0f) ? 0.0f : 1.0f;
    s->f64 = x;
    y = m1_frameTime42C858 * 0.125f;
    s = a->s278;
    s->f4 |= 4;
    sub_001ADA40(s->mf8, s->mb8);
    sub_0011F640(1, s->b138);
    s->f17c = 0.0f;
    s->f178 = 1;
    s->f180 = y;
    a->f4c &= ~0x70u;
    o->ff4 = 2;
    o->f120 = 2;
    o->fc &= ~0x20u;
    f = o->f10 & 8;
    while (f && (*(volatile uint32_t *)&t->f4 & 0x20)) ;
}

typedef struct { float v[3][4]; int32_t key30[2]; } M1Pt303;   /* 0x38-byte aim point (r2 R2PtRec) */
extern M1Pt303 m1_pts31C538[];
typedef struct { uint8_t _0[0x10]; float f10, f14, f18, f1C; } M1Cmd303;
void m2_NodeMask1D4E0(M1Ao303 *o);
void sub_001ADC60(float *d, const float *a, const float *b, float t);
void rbi_Curves12E390(M1Aa303 *act, float *c, float *a, float *b);  /* regargs: act=EAX a=EBX c=EDI, b on the stack */
M1Cmd303 *sub_00113400(M1Aa303 *a, int k);

/* 0x0012EA90: enter move 0x10 (lunge): apply the clip node mask on a fresh
   entry, reset the turn blend, set o flags, aim 70% of the way from the
   current point (by +0x178) to o's position, lowered by 30, store the aim
   at +0x104 with mode 2, then a +-0.1 degree sway at 30 degrees/frame. */
void m1_EnterLunge12EA90(M1Ao303 *o, M1Aa303 *a)
{
    M1As303 *t = a->s278;
    M1As303 *s;
    M1Cmd303 *c;
    float pos[4], pt[4], mid[4];
    float y;

    if (m1_AiSetState1456E0(o, a, 0x10, 0) == 1)
        m2_NodeMask1D4E0(o);
    s = a->s278;
    s->f16c = 0.0f;
    s->f168 = 0.0f;
    s->f164 = 0.0f;
    s->f170 = 1.0f;
    o->f10 |= 0x105;
    o->fc &= ~0xE0u;
    a->f4c |= 0x70;
    t->fc |= 4;
    sub_000F5D40(pos, (const float *)o->pos60);
    sub_000F5D40(pt, m1_pts31C538[t->f178].v[0]);
    sub_001ADC60(mid, pt, pos, 0.699999988f);
    mid[1] = mid[1] - 30.0f;
    rbi_Curves12E390(a, pt, pos, mid);
    sub_000F5D40(a->v104, pt);
    a->ff8 = 2;
    t->fc |= 2;
    y = m1_frameTime42C858 * 0.52359879f;
    c = sub_00113400(a, 1);
    c->f10 = 0.00174532935f;
    c->f14 = -0.00174532935f;
    if (y != -1.0f)
        c->f18 = y;
    c->f1C = 0.0f;
}

/* 0x0012CD60: enter move 0 with a spin: reset the move blend over 1/30 s,
   rise at 10/s with gravity -15, spin once in 1/6 s (hangs if the frame
   rate makes that impossible), start the pose blend (0.008 * frame time),
   set o flags 5 and swap a's 0x70 bits for 0x1000000. */
void m1_EnterSpin0_12CD60(M1Ao303 *o, M1Aa303 *a)
{
    M1As303 *s;
    float x, q, y;

    m1_AiSetState1456E0(o, a, 0, 0);
    s = a->s278;
    x = m1_frameTime42C858 * (1.0f / 30.0f);
    sub_000F5D40(s->v40, s->v30);
    s->f58 = 0.0f; s->f54 = 0.0f; s->f50 = 0.0f;
    s->f5c = 1.0f;
    s->f60 = (x != 1.0f) ? 0.0f : 1.0f;
    s->f64 = x;
    s = a->s278;
    s->f6c = m1_frameRate42C85C * 10.0f;
    s->f68 = -15.0f;
    s->f4 |= 1;
    s = a->s278;
    q = 6.28318548f / (m1_fps42C964 * 6.0f);
    if (!(6.28318548f >= q)) for (;;) ;
    s->f78 = q;
    s->f74 = 5.0f;
    s->f4 |= 2;
    s = a->s278;
    y = m1_frameTime42C858 * 0.00800000038f;
    s->f4 |= 4;
    sub_001ADA40(s->mf8, s->mb8);
    sub_0011F640(1, s->b138);
    s->f17c = 0.0f;
    s->f178 = 1;
    s->f180 = y;
    o->f10 |= 5;
    a->f4c = (a->f4c & ~0x70u) | 0x1000000u;
}

/* 0x0012A0F0: enter move 0x15: reset the move blend over 1/30 s, start the
   1/8 s pose blend, rise at 10/s with gravity -15, set o flag 0x20, clear
   a's 0x70 bits, then 0x414A0(1) and wait while the body is locked (o flag
   8) and busy (0x20). */
void m1_Enter15_12A0F0(M1Ao303 *o, M1Aa303 *a)
{
    M1As303 *t = a->s278;
    M1As303 *s;
    float x, y;
    uint32_t f;

    m1_AiSetState1456E0(o, a, 0x15, 0);
    s = a->s278;
    x = m1_frameTime42C858 * (1.0f / 30.0f);
    sub_000F5D40(s->v40, s->v30);
    s->f58 = 0.0f; s->f54 = 0.0f; s->f50 = 0.0f;
    s->f5c = 1.0f;
    s->f60 = (x != 1.0f) ? 0.0f : 1.0f;
    s->f64 = x;
    y = m1_frameTime42C858 * 0.125f;
    s = a->s278;
    s->f4 |= 4;
    sub_001ADA40(s->mf8, s->mb8);
    sub_0011F640(1, s->b138);
    s->f17c = 0.0f;
    s->f180 = y;
    s->f178 = 1;
    s = a->s278;
    s->f68 = -15.0f;
    s->f6c = m1_frameRate42C85C * 10.0f;
    s->f4 |= 1;
    o->f10 |= 0x20;
    a->f4c &= ~0x70u;
    sub_000414A0(1);
    f = o->f10 & 8;
    while (f && (*(volatile uint32_t *)&t->f4 & 0x20)) ;
}

extern M1Ao303 *g_playerObj;
void  sub_001ADBA0(float *d, const float *s, float k);
void  sub_001AD7E0(float *d, const float *s);
void  sub_001ADA60(float *d, const float *a, const float *b);
float sub_001AD9D0(const float *a, const float *b);

/* 0x0012B620: enter move 0x48 (knocked back): start the 1/8 s pose blend,
   set o modes 2, face o against its push direction a+0x88 (flattened; the
   matrix up row becomes (0,1,0)), slide by the push length per frame, aim
   at the player, sway node 8 at 1/12, then wait while the body is
   locked (o flag 8) and busy (0x20). */
void m1_EnterKnock48_12B620(M1Ao303 *o, M1Aa303 *a)
{
    M1As303 *t = a->s278;
    M1As303 *s;
    M1Mat303 *m;
    M1Cmd303 *c;
    float v[4];
    float y, len, x, k;
    uint32_t f;

    m1_AiSetState1456E0(o, a, 0x48, 0);
    s = a->s278;
    y = m1_frameTime42C858 * 0.125f;
    s->f4 |= 4;
    sub_001ADA40(s->mf8, s->mb8);
    sub_0011F640(1, s->b138);
    s->f17c = 0.0f;
    s->f178 = 1;
    s->f180 = y;
    a->f4c &= ~0x70u;
    t->f4 |= 8;
    o->ff4 = 2;
    o->f120 = 2;
    o->fc &= ~0x20u;
    t->f4 &= ~0x20000000u;
    sub_001ADBA0(v, a->v88, -1.0f);
    v[1] = 0.0f;
    sub_001AD7E0(v, v);
    sub_001ADBA0(o->m20->r2, v, -1.0f);
    m = o->m20; m->r1[3] = 0.0f;
    m = o->m20; m->r1[2] = 0.0f;
    m = o->m20; m->r1[0] = 0.0f;
    m = o->m20; m->r1[1] = 1.0f;
    m = o->m20;
    sub_001ADA60(m->r0, m->r1, m->r2);
    sub_001AD7E0(v, a->v88);
    len = sub_001AD9D0(v, a->v88);
    s = a->s278;
    k = m1_frameTime42C858 * len;
    x = m1_frameTime42C858 * (1.0f / 30.0f);
    sub_000F5D40(s->v40, s->v30);
    s->f58 = k;
    s->f54 = 0.0f;
    s->f50 = 0.0f;
    s->f5c = 1.0f;
    s->f60 = (x != 1.0f) ? 0.0f : 1.0f;
    s->f64 = x;
    sub_000F5D40(t->v20, (const float *)g_playerObj->pos60);
    o->f10 |= 4;
    c = sub_00113400(a, 8);
    c->f10 = 0.0833333358f;
    c->f14 = 0.0f;
    c->f18 = 0.0f;
    c->f1C = 0.0f;
    f = o->f10 & 8;
    while (f && (*(volatile uint32_t *)&t->f4 & 0x20)) ;
}

/* Work block of the second lunging enemy type (0x00136270). */
typedef struct M1At303 {
    uint8_t _0[8]; uint32_t f8; uint8_t _c[0x160 - 0xC];
    float f160, f164, f168, f16c;
    int32_t f170;                   /* aim point index */
    int32_t f174;                   /* aim key */
} M1At303;
extern M1Pt303 m1_pts31C878[];
void sub_00135AC0(M1Aa303 *a, M1Ao303 *o);                            /* regargs: a=EAX */
void rbi_Curves135C60(M1Aa303 *act, float *c, float *a, float *b);   /* regargs: act=EAX a=EBX c=EDI, b on the stack */

/* 0x00136270: enter lunge 0x10 for the second enemy type: prepare via
   0x135AC0, apply the clip node mask on a fresh entry, reset the turn blend,
   set o flags, pick the aim point's second or third vector by key (hangs if
   neither key matches), aim 70% toward o lowered by 30, store it at +0x104
   with mode 2, then a +-0.1 degree sway at 30 degrees. */
void m1_EnterLungeB136270(M1Ao303 *o, M1Aa303 *a)
{
    M1At303 *t = a->t278;
    M1At303 *s;
    M1Pt303 *volatile e;   /* keeps the record pointer, as the original does */
    M1Cmd303 *c;
    float pos[4], pt[4], mid[4];
    int32_t key;

    sub_00135AC0(a, o);
    if (m1_AiSetState1456E0(o, a, 0x10, 0) == 1)
        m2_NodeMask1D4E0(o);
    s = a->t278;
    s->f168 = 0.0f;
    s->f164 = 0.0f;
    s->f160 = 0.0f;
    s->f16c = 1.0f;
    o->f10 |= 0x105;
    o->fc &= ~0xE0u;
    e = &m1_pts31C878[t->f170];
    t->f8 |= 4;
    sub_000F5D40(pos, (const float *)o->pos60);
    key = t->f174;
    if (e->key30[0] == key) {
        sub_000F5D40(pt, e->v[1]);
    } else {
        if (e->key30[1] != key)
            for (;;) ;
        sub_000F5D40(pt, e->v[2]);
    }
    sub_001ADC60(mid, pt, pos, 0.699999988f);
    mid[1] = mid[1] - 30.0f;
    rbi_Curves135C60(a, pt, pos, mid);
    sub_000F5D40(a->v104, pt);
    a->ff8 = 2;
    t->f8 |= 2;
    c = sub_00113400(a, 1);
    c->f10 = 0.00174532935f;
    c->f14 = -0.00174532935f;
    c->f18 = 0.52359879f;
    c->f1C = 0.0f;
}

/* 0x001367D0: enter lunge 0x10 (second enemy type, aim index +0x174): apply
   the clip node mask on a fresh entry, reset the turn blend, set o flags,
   aim 70% from the table point toward o lowered by 30, store it at +0x104
   with mode 2, then a +-0.1 degree sway at 30 degrees/frame. */
void m1_EnterLungeC1367D0(M1Ao303 *o, M1Aa303 *a)
{
    M1At303 *t = a->t278;
    M1At303 *s;
    M1Cmd303 *c;
    float pos[4], pt[4], mid[4];
    float y;

    if (m1_AiSetState1456E0(o, a, 0x10, 0) == 1)
        m2_NodeMask1D4E0(o);
    s = a->t278;
    s->f168 = 0.0f;
    s->f164 = 0.0f;
    s->f160 = 0.0f;
    s->f16c = 1.0f;
    o->fc &= ~0xE0u;
    o->f10 |= 0x105;
    t->f8 |= 4;
    sub_000F5D40(pos, (const float *)o->pos60);
    sub_000F5D40(pt, m1_pts31C878[t->f174].v[0]);
    sub_001ADC60(mid, pt, pos, 0.699999988f);
    mid[1] = mid[1] - 30.0f;
    rbi_Curves135C60(a, pt, pos, mid);
    sub_000F5D40(a->v104, pt);
    a->ff8 = 2;
    t->f8 |= 2;
    y = m1_frameTime42C858 * 0.52359879f;
    c = sub_00113400(a, 1);
    c->f10 = 0.00174532935f;
    c->f14 = -0.00174532935f;
    if (y != -1.0f)
        c->f18 = y;
    c->f1C = 0.0f;
}

void sub_0012E040(M1Aa303 *a, M1Ao303 *o);   /* regargs: a=EAX */

/* 0x0012E7B0: enter lunge 0x10 with a keyed aim: prepare via 0x12E040,
   apply the clip node mask on a fresh entry, reset the turn blend, set o
   flags, take the table point (index +0x174)'s second or third vector by
   key +0x178 (hangs if neither matches), aim 70% toward o lowered by 30,
   store it at +0x104 with mode 2, then a +-0.1 degree sway at 30 degrees. */
void m1_EnterLungeK12E7B0(M1Ao303 *o, M1Aa303 *a)
{
    M1As303 *t = a->s278;
    M1As303 *s;
    M1Pt303 *volatile e;   /* keeps the record pointer, as the original does */
    M1Cmd303 *c;
    float pos[4], pt[4], mid[4];
    int32_t key;

    sub_0012E040(a, o);
    if (m1_AiSetState1456E0(o, a, 0x10, 0) == 1)
        m2_NodeMask1D4E0(o);
    s = a->s278;
    s->f16c = 0.0f;
    s->f168 = 0.0f;
    s->f164 = 0.0f;
    s->f170 = 1.0f;
    o->f10 |= 0x105;
    o->fc &= ~0xE0u;
    a->f4c |= 0x70;
    e = &m1_pts31C538[t->i174];
    t->fc |= 4;
    sub_000F5D40(pos, (const float *)o->pos60);
    key = t->f178;
    if (e->key30[0] == key) {
        sub_000F5D40(pt, e->v[1]);
    } else {
        if (e->key30[1] != key)
            for (;;) ;
        sub_000F5D40(pt, e->v[2]);
    }
    sub_001ADC60(mid, pt, pos, 0.699999988f);
    mid[1] = mid[1] - 30.0f;
    rbi_Curves12E390(a, pt, pos, mid);
    sub_000F5D40(a->v104, pt);
    a->ff8 = 2;
    t->fc |= 2;
    c = sub_00113400(a, 1);
    c->f10 = 0.00174532935f;
    c->f14 = -0.00174532935f;
    c->f18 = 0.52359879f;
    c->f1C = 0.0f;
}
