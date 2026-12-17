/* Area m1, file 503: enemy turn-and-fly state entry. Names inferred. */
#include <stdint.h>

typedef struct M1Tgt503 { uint8_t _0[0x60]; float pos60[4]; } M1Tgt503;
typedef struct M1Rig503 {
    uint8_t   _0[0x38];
    M1Tgt503 *tgt38;            /* +0x38 current target (0 = none) */
    uint8_t   _3c[0x50 - 0x3C];
    uint32_t  flags50;          /* +0x50 */
    uint8_t   _54[0x78 - 0x54];
    float     v78[4];           /* +0x78 */
} M1Rig503;
typedef struct M1Step503 {
    uint8_t   _0[0x20];
    uint8_t   flags20;          /* +0x20 bit 0 */
    uint8_t   _21[0x4C - 0x21];
    uint32_t  flags4C;          /* +0x4C */
    uint8_t   _50[0x278 - 0x50];
    M1Rig503 *rig278;           /* +0x278 */
} M1Step503;
typedef struct M1Obj503 { uint8_t _0[0x10]; uint32_t flags10; } M1Obj503;
typedef struct M1Cmd503 { uint8_t _0[0x10]; float f10, f14, f18, f1C; } M1Cmd503;

extern float m1_frameTime42C858, m1_frameRate42C85C;
int  sub_001456E0(M1Obj503 *o, M1Step503 *h, int st, int f);
void sub_00156180(M1Rig503 *r, float a, int b, int c, float t);
void sub_001561D0(M1Rig503 *r, float a, float b);
int  sub_001561F0(M1Obj503 *o, M1Step503 *h, float *v, const float *to);
M1Cmd503 *sub_00113400(M1Step503 *h, int k);

/* 0x00149150: enter state 2 (flag 0x20.0 set: faster climb, double turn
   rate) or 1, set the rig motion and a -12 dip, turn toward the target
   (or straight on with none), clear or set rig flag 1 by the result, then
   node 3 with the turn speed (55 with a target, 41 without) and rate. */
void m1_EnterFly149150(M1Obj503 *o, M1Step503 *h)
{
    M1Rig503 *r = h->rig278;
    M1Cmd503 *c;
    float y, z;

    if (h->flags20 & 1) {
        sub_001456E0(o, h, 2, 0);
        sub_00156180(r, m1_frameRate42C85C * 16.0f * 1.39999998f, 0, 0,
                     m1_frameTime42C858 * 0.003f);
        y = m1_frameTime42C858 * 0.0418879054f * 2.0f;
    } else {
        sub_001456E0(o, h, 1, 0);
        sub_00156180(r, m1_frameRate42C85C * 16.0f, 0, 0,
                     m1_frameTime42C858 * 0.003f);
        y = m1_frameTime42C858 * 0.0418879054f;
    }
    sub_001561D0(r, -12.0f, m1_frameRate42C85C * 10.0f);
    z = (r->tgt38 != 0) ? 55.0f : 41.0f;
    h->flags4C |= 0x10;
    o->flags10 |= 0x20;
    r->flags50 |= 0x100;
    if (sub_001561F0(o, h, r->v78, r->tgt38 != 0 ? r->tgt38->pos60 : 0))
        r->flags50 &= ~1u;
    else
        r->flags50 |= 1;
    c = sub_00113400(h, 3);
    if (z != -1.0f)
        c->f10 = z;
    if (y != -1.0f)
        c->f14 = y;
    c->f18 = 0.0f;
    c->f1C = 0.0f;
}

/* Second view for the swoop entry at 0x00154370. */
typedef struct M1Wk503 {
    uint32_t  flags00;          /* +0x00 */
    uint8_t   _04[0x50 - 0x04];
    uint32_t  flags50;          /* +0x50 */
    uint8_t   _54[0x74 - 0x54];
    int32_t   key74;            /* +0x74 */
    uint8_t   _78[0x88 - 0x78];
    uint8_t   curve88[3][0x1C]; /* +0x88 swoop path curves for x, y, z (read by 0x62080) */
    float     tDC;              /* +0xDC */
    float     rateE0;           /* +0xE0 */
} M1Wk503;
typedef struct M1Act503 {
    uint8_t   _0[0x20];
    uint8_t   flags20;          /* +0x20 bit 0 picks the mirrored states */
    uint8_t   _21[0x4C - 0x21];
    uint32_t  flags4C;          /* +0x4C */
    uint8_t   _50[0x58 - 0x50];
    int32_t   phase58;          /* +0x58 */
    uint8_t   _5c[0x6C - 0x5C];
    int32_t   snd6C;            /* +0x6C sound handle, -1 = none */
    void     *fx70;             /* +0x70 */
    uint8_t   _74[0xF8 - 0x74];
    int32_t   modeF8;           /* +0xF8 */
    uint8_t   _fc[0x104 - 0xFC];
    float     aim104[4];        /* +0x104 */
    uint8_t   _114[0x278 - 0x114];
    union {
        M1Wk503  *wk278;        /* +0x278 */
        struct M1Wk503b *wkb278;
    };
} M1Act503;
typedef struct M1Body503 {
    uint8_t   _0[0xC];
    uint32_t  flagsC;           /* +0x0C */
    uint32_t  flags10;          /* +0x10 */
    uint8_t   _14[0x20 - 0x14];
    float   (*mtx20)[4];        /* +0x20 rows side, up, forward */
    uint8_t   _24[0x30 - 0x24];
    void     *anim30;           /* +0x30 */
    uint8_t   _34[0x60 - 0x34];
    float     pos60[4];         /* +0x60 */
    uint8_t   _70[0x13C - 0x70];
    int32_t   snd13C;           /* +0x13C */
} M1Body503;

extern float   m1_swoopDir3E12F0[4];     /* 0x003E12F0 */
extern float   m1_swoopBase3E1300[4];    /* 0x003E1300 */
extern int32_t rbh_g3E14EC;              /* 0x003E14EC */
int   m1_AiSetStateB(M1Body503 *o, M1Act503 *a, int st, int f);
void  m1_MotionSetB(M1Wk503 *r, int a, int b, int c, float t);
M1Cmd503 *m1_NodeGetB(M1Act503 *a, int k);
void  sub_001AD7E0(float *d, const float *s);
void  sub_001ADBA0(float *d, const float *s, float k);
void  sub_001ADAF0(float *d, const float *a, const float *b);
void  sub_001ADA60(float *d, const float *a, const float *b);
void  sub_001ADC60(float *d, const float *a, const float *b, float t);
float sub_001AD9D0(const float *a, const float *b);
void  sub_000F5D40(float *d, const float *s);
void  rbi_Curves147E90(M1Act503 *act, const float *a, const float *b, float *c);  /* regargs: act=EAX b=EBX c=EDI, a on the stack */
void  rbi_Curves155E70(M1Act503 *act, const float *a, const float *b, float *c);  /* regargs: act=EAX b=EBX c=EDI, a on the stack */

/* 0x00154370: enter state 6 (swoop): stop the rig motion, set o and a flags,
   a +-5 degree sway node 9, then aim from 12.5 units along the swoop
   direction above the base (lowered by 15), shifted 3 units sideways, half
   way toward o; curve it via 0x147E90 and store the aim at +0x104, mode 2. */
void m1_EnterSwoop154370(M1Body503 *o, M1Act503 *a)
{
    M1Wk503 *s = a->wk278;
    M1Cmd503 *c;
    float up[4], side[4], aim[4], off[4], dir[4], start[4], pos[4], mid[4];
    float y;

    up[0] = 0.0f;
    up[1] = 1.0f;
    up[2] = 0.0f;
    up[3] = 0.0f;
    m1_AiSetStateB(o, a, 6, 0);
    m1_MotionSetB(s, 0, 0, 0, m1_frameTime42C858 * 0.003f);
    o->flags10 |= 0x105;
    o->flagsC &= ~0xE0u;
    a->flags4C = (a->flags4C & ~0x70u) | 0x1000000u;
    s->flags00 |= 3;
    y = m1_frameTime42C858 * 0.0872664675f;
    c = m1_NodeGetB(a, 9);
    c->f10 = 0.0872664675f;
    c->f14 = -0.0872664675f;
    if (y != -1.0f)
        c->f18 = y;
    c->f1C = 0.0f;
    sub_001AD7E0(dir, m1_swoopDir3E12F0);
    sub_001ADBA0(off, dir, 12.5f);
    off[1] = off[1] - 15.0f;
    sub_001ADAF0(start, m1_swoopBase3E1300, off);
    sub_000F5D40(aim, start);
    sub_000F5D40(side, m1_swoopDir3E12F0);
    side[1] = 0.0f;
    sub_001AD7E0(side, side);
    if (0.0f >= sub_001AD9D0(side, side))
        side[0] = 1.0f;
    sub_001ADA60(off, side, up);
    sub_001ADBA0(off, off, -3.0f);
    sub_001ADAF0(aim, aim, off);
    sub_000F5D40(pos, o->pos60);
    sub_001ADC60(mid, aim, pos, 0.5f);
    rbi_Curves147E90(a, pos, mid, aim);
    s->tDC = 0.0f;
    s->rateE0 = m1_frameTime42C858 * 0.0111111114f;
    sub_000F5D40(a->aim104, aim);
    a->modeF8 = 2;
    s->flags50 |= 0x40;
    s->key74 = rbh_g3E14EC;
}

/* Work block of the second swooping enemy (0x00159EF0). */
typedef struct M1Wk503b {
    uint32_t  flags00;          /* +0x00 */
    uint8_t   _04[0x0C - 0x04];
    float     rateC;            /* +0x0C */
    float     f10;              /* +0x10 */
    uint8_t   _14[0x24 - 0x14];
    float     f24, f28, f2C, f30;
    uint8_t   _34[0x40 - 0x34];
    uint32_t  flags40;          /* +0x40 */
    uint8_t   _44[0x5C - 0x44];
    int32_t   key5C;            /* +0x5C */
    uint8_t   _60[0xD8 - 0x60];
    float     tD8;              /* +0xD8 */
    float     rateDC;           /* +0xDC */
} M1Wk503b;

/* 0x00159EF0: enter state 6 (swoop) for the second swooping enemy: reset
   the rig motion inline, set flags, a +-5 degree sway node 8 at 4 degrees a
   frame, then the same aim as 0x154370 but shifted 3 units to the other
   side; store the aim at +0x104, mode 2. */
void m1_EnterSwoopB159EF0(M1Body503 *o, M1Act503 *a)
{
    M1Wk503b *s = a->wkb278;
    M1Cmd503 *c;
    float up[4], side[4], aim[4], off[4], dir[4], start[4], pos[4], mid[4];
    float y;

    up[0] = 0.0f;
    up[1] = 1.0f;
    up[2] = 0.0f;
    up[3] = 0.0f;
    m1_AiSetStateB(o, a, 6, 0);
    s->f2C = 0.0f;
    s->f28 = 0.0f;
    s->f24 = 0.0f;
    s->f10 = 0.0f;
    s->f30 = 1.0f;
    s->rateC = m1_frameTime42C858 * 0.00499999989f;
    o->flags10 |= 0x105;
    o->flagsC &= ~0xE0u;
    a->flags4C = (a->flags4C & ~0x70u) | 0x1000000u;
    s->flags00 |= 3;
    y = m1_frameTime42C858 * 0.0698131695f;
    c = m1_NodeGetB(a, 8);
    c->f10 = 0.0872664675f;
    c->f14 = -0.0872664675f;
    if (y != -1.0f)
        c->f18 = y;
    c->f1C = 0.0f;
    sub_001AD7E0(dir, m1_swoopDir3E12F0);
    sub_001ADBA0(off, dir, 12.5f);
    off[1] = off[1] - 15.0f;
    sub_001ADAF0(start, m1_swoopBase3E1300, off);
    sub_000F5D40(aim, start);
    sub_000F5D40(side, m1_swoopDir3E12F0);
    side[1] = 0.0f;
    sub_001AD7E0(side, side);
    if (0.0f >= sub_001AD9D0(side, side))
        side[0] = 1.0f;
    sub_001ADA60(off, side, up);
    sub_001ADBA0(off, off, 3.0f);
    sub_001ADAF0(aim, aim, off);
    sub_000F5D40(pos, o->pos60);
    sub_001ADC60(mid, aim, pos, 0.5f);
    rbi_Curves155E70(a, pos, mid, aim);
    s->tD8 = 0.0f;
    s->rateDC = m1_frameTime42C858 * 0.00666666683f;
    sub_000F5D40(a->aim104, aim);
    a->modeF8 = 2;
    s->flags40 |= 0x80;
    s->key5C = rbh_g3E14EC;
}

int   sub_00147270(int k, M1Act503 *a);                 /* regargs: k=EAX a=EDI */
void  sub_00147580(M1Body503 *o, int st, M1Act503 *a);  /* regargs: st=EBX a=ESI */
int   sub_000833E0(void *anim);
void  m1_AiReset1134B0(M1Act503 *a);
void  sub_00113AA0(M1Body503 *o, M1Act503 *a);
void  sub_00113190(M1Body503 *o, M1Act503 *a, int k);
int   sub_000494D0(int id, const float *pos, int k);
void  m1_ObjSnd05BE30(int h);
void  sub_00033A70(void *fx);
int   m1_AiGoto113040(M1Body503 *o, M1Act503 *a, int st);
void  m1_AiSway1561D0(M1Wk503 *s, float a, float b);
void  rfl_MtxRotateAxis(float *d, const float *s, const float *axis, float ang);
float m1_CurveEval62080(const void *curve, float t);
void  sub_000F5D40b(float *d, const float *s);    /* same 0x0F5D40; own name stops cl merging the branch tails */

/* Follow the swoop curves: spin about the forward axis (by k per unit of progress) while the
   test allows it, advance the progress (at most 1) and place the body on the curves. */
#define M1_SWOOP503_STEP(spinTest, k)                                                \
    if (spinTest)                                                                    \
        rfl_MtxRotateAxis(o->mtx20[0], o->mtx20[0], o->mtx20[2], s->rateE0 * (k));   \
    s->tDC = s->rateE0 + s->tDC;                                                     \
    if (s->tDC > 1.0f)                                                               \
        s->tDC = 1.0f;                                                               \
    o->pos60[0] = m1_CurveEval62080(s->curve88[0], s->tDC);                          \
    o->pos60[1] = m1_CurveEval62080(s->curve88[1], s->tDC);                          \
    o->pos60[2] = m1_CurveEval62080(s->curve88[2], s->tDC)

/* 0x00154600: swoop states of the first swooping enemy (twin of 0x165660). Condition lists
   0-2 send it to state 0xC. A changed swoop key marks the swoop as interrupted (flag
   0x20000). Phases: 0 wait for the animation, 1 pick the take-off state, 2 swoop in
   (spinning in the second half), 10 aim the next pass (from the body when interrupted, else
   from the swoop base, shifted the other way), 11 swoop again, 20 pick the landing state,
   21 wait for the animation, 30 stand up into state 0x11 with sound 0x10F. */
void m1_AiSwoop154600(M1Body503 *o, M1Act503 *a)
{
    M1Wk503 *s = a->wk278;
    int k;
    float up[4], from[4], dir[4], side[4], off[4], mid[4], pos[4], dirN[4], dirS[4];

    up[0] = 0.0f;
    up[1] = 1.0f;
    up[2] = 0.0f;
    up[3] = 0.0f;
    {
        volatile int r;
        r = sub_00147270(0, a) || sub_00147270(1, a) || sub_00147270(2, a);
        if (r) {
            sub_00147580(o, 0xC, a);
            return;
        }
    }
    if (!(s->flags50 & 0x20000) && s->key74 != rbh_g3E14EC)
        s->flags50 |= 0x20000;
    switch (a->phase58) {
    case 0:
        if (sub_000833E0(o->anim30))
            a->phase58++;
        return;
    case 1:
        k = (a->flags20 & 1) ? 2 : 1;
        goto set;
    case 2:
        M1_SWOOP503_STEP(s->tDC >= 0.5f, 6.28318548f);
        if (!(s->tDC >= 1.0f))
            return;
        a->phase58 = 10;
        return;
    case 10:
        m1_AiSetStateB(o, a, 0x11, 0);
        if (s->flags50 & 0x20000) {
            sub_001ADBA0(off, o->mtx20[2], -100.0f);
            sub_001ADAF0(a->aim104, o->pos60, off);
        } else
            sub_000F5D40(a->aim104, m1_swoopBase3E1300);
        a->modeF8 = 2;
        s->flags50 |= 0x40;
        if (s->flags50 & 0x20000) {
            sub_000F5D40(from, o->pos60);
            from[1] = from[1] + 17.0f;
            sub_000F5D40(dir, o->mtx20[2]);
        } else {
            sub_001AD7E0(dirN, m1_swoopDir3E12F0);
            sub_001ADBA0(dirS, dirN, 12.5f);
            sub_001ADAF0(off, m1_swoopBase3E1300, dirS);
            sub_000F5D40(from, off);
            from[1] = from[1] + 2.0f;
            sub_000F5D40b(dir, m1_swoopDir3E12F0);
        }
        dir[1] = 0.0f;
        sub_001AD7E0(dir, dir);
        if (0.0f >= sub_001AD9D0(dir, dir))
            dir[0] = 1.0f;
        sub_001ADA60(side, dir, up);
        sub_001ADBA0(side, side, -3.0f);
        sub_001ADAF0(from, from, side);
        sub_000F5D40(pos, o->pos60);
        sub_001AD7E0(side, side);
        sub_001ADBA0(side, side, 2.0f);
        sub_001ADC60(mid, from, pos, 0.5f);
        sub_001ADAF0(mid, mid, side);
        rbi_Curves147E90(a, pos, mid, from);
        s->tDC = 0.0f;
        s->rateE0 = m1_frameTime42C858 * 0.0166666675f;
        a->phase58++;
        return;
    case 11:
        M1_SWOOP503_STEP(1.0f > s->tDC, 3.14159274f);
        if (!(s->tDC >= 1.0f))
            return;
        a->phase58 = 0x14;
        return;
    case 20:
        k = 0x21 - (a->flags20 & 1);       /* 0x20 when mirrored, else 0x21 */
    set:
        m1_AiSetStateB(o, a, k, 0);
        a->phase58++;
        return;
    case 21:
        if (sub_000833E0(o->anim30))
            a->phase58 = 0x1E;
        return;
    case 30:
        s = a->wk278;
        m1_AiReset1134B0(a);
        o->flagsC |= 0xE0;
        o->flags10 &= 0xFFFFFEC8u;
        a->flags4C &= ~0x100u;
        s->flags00 &= ~0x17u;
        s->flags50 &= 0xFFDBEEBFu;
        m1_AiSway1561D0(s, -10.0f, m1_frameRate42C85C * 10.0f);
        if (s->flags50 & 0x10000) {
            sub_00113AA0(o, a);
            a->flags4C |= 0x200;
            s->flags50 &= ~0x10000u;
        }
        if (s->flags50 & 0x100000) {
            s->flags50 &= ~0x100000u;
            sub_00113190(o, a, 1);
        }
        if (a->snd6C == -1)
            a->snd6C = sub_000494D0(0x10F, o->pos60, 1);
        m1_ObjSnd05BE30(o->snd13C);
        if (a->fx70) {
            sub_00033A70(a->fx70);
            a->fx70 = 0;
        }
        m1_AiGoto113040(o, a, 0x11);
        return;
    }
}
