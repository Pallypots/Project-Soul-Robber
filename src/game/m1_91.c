/* Area m1, file 91: sway variants. Names inferred. */
#include <stdint.h>

typedef struct M1Rig91 {
    uint8_t unk00[4];
    float   f04;               /* +0x04 */
    float   f08;               /* +0x08 */
    float   rate0C;            /* +0x0C */
    float   f10;               /* +0x10 */
    uint8_t unk14[0x24 - 0x14];
    float   q24[4];            /* +0x24 */
    uint8_t unk34[0x38 - 0x34];
    struct M1Obj91 *tgt38;     /* +0x38 */
    uint8_t unk3C[0x40 - 0x3C];
    uint32_t flags40;          /* +0x40 */
    uint8_t unk44[0x50 - 0x44];
    float   f50;               /* +0x50 */
    float   f54;               /* +0x54 */
    uint8_t unk58[0x64 - 0x58];
    float   v64[4];            /* +0x64 */
} M1Rig91;
typedef struct M1Step91 {
    uint8_t  unk000[0x20];
    uint32_t flags20;          /* +0x20 */
    uint8_t  unk024[0x4C - 0x24];
    uint32_t flags4C;          /* +0x4C */
    uint8_t  unk050[0x58 - 0x50];
    int32_t  near58;           /* +0x58 */
    uint8_t  unk05C[0xF8 - 0x5C];
    int32_t  iF8;              /* +0xF8 */
    uint8_t  unkFC[0x104 - 0xFC];
    void    *watch104;         /* +0x104 */
    uint8_t  unk108[0x278 - 0x108];
    M1Rig91 *rig278;           /* +0x278 */
} M1Step91;
typedef struct M1Obj91 { uint8_t unk00[0x10]; uint32_t flags10; uint8_t unk14[0x60 - 0x14]; float pos60[4]; } M1Obj91;
typedef struct M1Cmd91 { uint8_t unk00[0x10]; float f10, f14, f18, f1C; } M1Cmd91;
extern float m1_frameTime42C858;
extern float m1_frameRate42C85C;
int  sub_001456E0(void *o, void *h, int a, int b);
float sub_001B2770(const float *a, const float *b);  /* distance */
int   sub_001561F0(void *o, void *h, float *v, int a);
void  sub_00147FD0(struct M1Obj91 *o, int a);
extern uint8_t *g_playerObj;           /* 0x00420E98 Jack's model node (+0x60 position) */
M1Cmd91 *sub_00113400(void *h, int v);

/* 0x00156C10: enter state 3, rig quaternion z = 30 * frameRate, rig +0xC = frameTime * 0.005,
 * o flag 0x20, h +0x4C |= 0x70, rig flag 0x200, +-30 degree sway at 2 degrees/frame. */
void m1_Sway156C10(M1Obj91 *o, M1Step91 *h)
{
    M1Rig91 *r = h->rig278;
    M1Cmd91 *c;
    float t;
    sub_001456E0(o, h, 3, 0);
    r->q24[1] = 0.0f;
    r->q24[0] = 0.0f;
    r->f10 = 0.0f;
    r->rate0C = m1_frameTime42C858 * 0.005f;
    r->q24[2] = 0.0f - m1_frameRate42C85C * -30.0f;
    r->q24[3] = 1.0f;
    o->flags10 |= 0x20;
    h->flags4C |= 0x70;
    r->flags40 |= 0x200;
    t = m1_frameTime42C858 * 0.034906585f;
    c = sub_00113400(h, 1);
    c->f10 = 0.52359879f;
    c->f14 = -0.52359879f;
    if (t != -1.0f)
        c->f18 = t;
    c->f1C = 0.0f;
}


/* 0x00156B10: enter state 2, rig quaternion z = 70 * frameRate, rig +0x50 =
 * 300, rig +0xC = frameTime * 0.005, o flag 0x20, h +0x4C |= 0x70, rig flag
 * 0x200, +-10 degree sway at 4 degrees/frame. */
void m1_Sway156B10(M1Obj91 *o, M1Step91 *h)
{
    M1Rig91 *r = h->rig278;
    M1Cmd91 *c;
    float t;
    volatile float two;     /* keeps x * 2.0 a multiply (cl would emit x + x) */
    sub_001456E0(o, h, 2, 0);
    two = 2.0f;
    r->q24[1] = 0.0f;
    r->q24[0] = 0.0f;
    r->f10 = 0.0f;
    r->f50 = 300.0f;
    r->rate0C = m1_frameTime42C858 * 0.005f;
    r->q24[2] = 0.0f - m1_frameRate42C85C * 35.0f * two;
    r->q24[3] = 1.0f;
    o->flags10 |= 0x20;
    h->flags4C |= 0x70;
    r->flags40 |= 0x200;
    t = m1_frameTime42C858 * 0.034906585f * two;
    c = sub_00113400(h, 1);
    c->f10 = 0.174532935f;
    c->f14 = -0.174532935f;
    if (t != -1.0f)
        c->f18 = t;
    c->f1C = 0.0f;
}

/* 0x00156F90: enter state 4, rig quaternion z = 60 * frameRate, rig +0xC =
 * frameTime * 0.005, o flag 0x20, h +0x4C bits 0x70 cleared, rig flag
 * 0x200, +-20 degree sway at 4 degrees/frame. */
void m1_Sway156F90(M1Obj91 *o, M1Step91 *h)
{
    M1Rig91 *r = h->rig278;
    M1Cmd91 *c;
    float t;
    volatile float two;     /* keeps x * 2.0 a multiply (cl would emit x + x) */
    sub_001456E0(o, h, 4, 0);
    two = 2.0f;
    r->q24[1] = 0.0f;
    r->q24[0] = 0.0f;
    r->f10 = 0.0f;
    r->rate0C = m1_frameTime42C858 * 0.005f;
    r->q24[2] = 0.0f - m1_frameRate42C85C * -30.0f * two;
    r->q24[3] = 1.0f;
    o->flags10 |= 0x20;
    h->flags4C &= ~0x70u;
    r->flags40 |= 0x200;
    t = m1_frameTime42C858 * 0.034906585f * two;
    c = sub_00113400(h, 1);
    c->f10 = 0.34906587f;
    c->f14 = -0.34906587f;
    if (t != -1.0f)
        c->f18 = t;
    c->f1C = 0.0f;
}

/* 0x00156770: enter state 0 (still pose, rig +0xC = frameTime * 0.005, flags
 * as 0x156C10, +-5 degree sway at 2 degrees/frame) and set h +0x58 when the
 * rig's target is no closer to o than Jack is and is within 40 units. */
void m1_Sway156770(M1Obj91 *o, M1Step91 *h)
{
    M1Rig91 *r = h->rig278;
    M1Cmd91 *c;
    float t, dj, dt;
    sub_001456E0(o, h, 0, 0);
    r->q24[2] = 0.0f;
    r->q24[1] = 0.0f;
    r->q24[0] = 0.0f;
    r->f10 = 0.0f;
    r->q24[3] = 1.0f;
    r->rate0C = m1_frameTime42C858 * 0.005f;
    o->flags10 |= 0x20;
    h->flags4C |= 0x70;
    r->flags40 |= 0x200;
    t = m1_frameTime42C858 * 0.034906585f;
    c = sub_00113400(h, 1);
    c->f10 = 0.0872664675f;
    c->f14 = -0.0872664675f;
    if (t != -1.0f)
        c->f18 = t;
    c->f1C = 0.0f;
    dj = sub_001B2770(o->pos60, (float *)(g_playerObj + 0x60));
    if (r->tgt38 != 0)
        dt = sub_001B2770(o->pos60, r->tgt38->pos60);
    else
        dt = 3.40282347e+38f;
    if (dj >= dt && 40.0f >= dt)
        h->near58 = 1;
    else
        h->near58 = 0;
}

/* 0x00156CF0: enter state 1: o flag 0x20, h +0x4C |= 0x70, rig flag 0x200;
 * rig quaternion z = 25 * frameRate scaled by rig +0x54 around 100
 * (0.25% per unit above, 0.5% below), rig +0xC = frameTime * 0.005; rig
 * flag 1 set unless 0x1561F0 answers; sway limit 50 (40 below 100) at
 * 3 degrees/frame. */
void m1_Sway156CF0(M1Obj91 *o, M1Step91 *h)
{
    M1Rig91 *r = h->rig278;
    M1Cmd91 *c;
    float v, a, t;
    sub_001456E0(o, h, 1, 0);
    o->flags10 |= 0x20;
    h->flags4C |= 0x70;
    r->flags40 |= 0x200;
    v = h->rig278->f54 - 100.0f;
    if (v >= 0.0f)
        v *= 0.0025f;
    else
        v *= 0.005f;
    r->q24[2] = 0.0f - m1_frameRate42C85C * 25.0f * (v + 1.0f);
    r->q24[1] = 0.0f;
    r->q24[0] = 0.0f;
    r->q24[3] = 1.0f;
    r->f10 = 0.0f;
    r->rate0C = m1_frameTime42C858 * 0.005f;
    if (sub_001561F0(o, h, r->v64, 0) == 0)
        r->flags40 |= 1;
    else
        r->flags40 &= ~1u;
    a = (r->f54 >= 100.0f) ? 50.0f : 40.0f;
    t = m1_frameTime42C858 * 0.052359879f;
    c = sub_00113400(h, 2);
    if (a != -1.0f)
        c->f10 = a;
    if (t != -1.0f)
        c->f14 = t;
    c->f18 = 0.0f;
    c->f1C = 0.0f;
}

/* 0x00156E50: as 0x156CF0 in state 2 at double rate, limit always 50. */
void m1_Sway156E50(M1Obj91 *o, M1Step91 *h)
{
    M1Rig91 *r = h->rig278;
    M1Cmd91 *c;
    float v, t;
    volatile float two;     /* keeps x * 2.0 a multiply (cl would emit x + x) */
    sub_001456E0(o, h, 2, 0);
    two = 2.0f;
    o->flags10 |= 0x20;
    h->flags4C |= 0x70;
    r->flags40 |= 0x200;
    v = h->rig278->f54 - 100.0f;
    if (v >= 0.0f)
        v *= 0.0025f;
    else
        v *= 0.005f;
    r->q24[2] = 0.0f - m1_frameRate42C85C * 25.0f * two * (v + 1.0f);
    r->q24[1] = 0.0f;
    r->q24[0] = 0.0f;
    r->q24[3] = 1.0f;
    r->f10 = 0.0f;
    r->rate0C = m1_frameTime42C858 * 0.005f;
    if (sub_001561F0(o, h, r->v64, 0) == 0)
        r->flags40 |= 1;
    else
        r->flags40 &= ~1u;
    t = m1_frameTime42C858 * 0.052359879f * two;
    c = sub_00113400(h, 2);
    c->f10 = 50.0f;
    if (t != -1.0f)
        c->f14 = t;
    c->f18 = 0.0f;
    c->f1C = 0.0f;
}

/* 0x00157880: enter state 2 (flag 1 of h +0x20, double rate) or 1: rig
 * quaternion z = 35 * frameRate, +-5 degree sway, rig +0x50 = 300, watch
 * Jack (h +0x104, h +0xF8 = 1), rig flag 0x80; a pending rig flag 0x1000
 * is cleared and its target told 3. */
void m1_Sway157880(M1Obj91 *o, M1Step91 *h)
{
    M1Rig91 *r = h->rig278;
    M1Cmd91 *c;
    float t;
    volatile float two;     /* keeps x * 2.0 a multiply (cl would emit x + x) */
    if (h->flags20 & 1) {
        sub_001456E0(o, h, 2, 0);
        two = 2.0f;
        r->q24[1] = 0.0f;
        r->q24[0] = 0.0f;
        r->f10 = 0.0f;
        r->q24[2] = 0.0f - m1_frameRate42C85C * 35.0f * two;
        r->q24[3] = 1.0f;
        r->rate0C = m1_frameTime42C858 * 0.005f;
        t = m1_frameTime42C858 * 0.034906585f * two;
    } else {
        sub_001456E0(o, h, 1, 0);
        r->q24[1] = 0.0f;
        r->q24[0] = 0.0f;
        r->f10 = 0.0f;
        r->q24[2] = 0.0f - m1_frameRate42C85C * 35.0f;
        r->q24[3] = 1.0f;
        r->rate0C = m1_frameTime42C858 * 0.005f;
        t = m1_frameTime42C858 * 0.034906585f;
    }
    c = sub_00113400(h, 1);
    c->f10 = 0.0872664675f;
    c->f14 = -0.0872664675f;
    if (t != -1.0f)
        c->f18 = t;
    c->f1C = 0.0f;
    o->flags10 |= 0x20;
    h->flags4C |= 0x70;
    r->flags40 |= 0x200;
    r->f50 = 300.0f;
    h->watch104 = g_playerObj;
    h->iF8 = 1;
    r->flags40 |= 0x80;
    if (r->flags40 & 0x1000) {
        r->flags40 &= ~0x1000u;
        sub_00147FD0(r->tgt38, 3);
    }
}

/* 0x00157F80: as 0x157880 in state 0x41 with rig +4 = -5, rig +8 = 10 *
 * frameRate, quaternion z = 45 * frameRate and 3 degrees/frame. */
void m1_Sway157F80(M1Obj91 *o, M1Step91 *h)
{
    M1Rig91 *r = h->rig278;
    M1Cmd91 *c;
    float t;
    volatile float two;     /* keeps x * 2.0 a multiply (cl would emit x + x) */
    sub_001456E0(o, h, 0x41, 0);
    r->f04 = -5.0f;
    r->f08 = m1_frameRate42C85C * 10.0f;
    if (h->flags20 & 1) {
        two = 2.0f;
        r->q24[1] = 0.0f;
        r->q24[0] = 0.0f;
        r->f10 = 0.0f;
        r->q24[2] = 0.0f - m1_frameRate42C85C * 45.0f * two;
        r->q24[3] = 1.0f;
        r->rate0C = m1_frameTime42C858 * 0.005f;
        t = m1_frameTime42C858 * 0.052359879f * two;
    } else {
        r->q24[1] = 0.0f;
        r->q24[0] = 0.0f;
        r->f10 = 0.0f;
        r->q24[2] = 0.0f - m1_frameRate42C85C * 45.0f;
        r->q24[3] = 1.0f;
        r->rate0C = m1_frameTime42C858 * 0.005f;
        t = m1_frameTime42C858 * 0.052359879f;
    }
    c = sub_00113400(h, 1);
    c->f10 = 0.0872664675f;
    c->f14 = -0.0872664675f;
    if (t != -1.0f)
        c->f18 = t;
    c->f1C = 0.0f;
    o->flags10 |= 0x20;
    h->flags4C |= 0x70;
    r->flags40 |= 0x200;
    r->f50 = 300.0f;
    h->watch104 = g_playerObj;
    h->iF8 = 1;
    r->flags40 |= 0x80;
    if (r->flags40 & 0x1000) {
        r->flags40 &= ~0x1000u;
        sub_00147FD0(r->tgt38, 3);
    }
}

typedef struct M1Rig91C { uint32_t unk00; uint32_t flags04; } M1Rig91C;
typedef struct M1Step91C {
    int32_t kind00;            /* +0x00 */
    uint8_t unk004[0x6C - 4];
    int32_t snd6C;             /* +0x6C */
    uint8_t unk070[0x74 - 0x70];
    float   wait74;            /* +0x74 */
    uint8_t unk078[0x278 - 0x78];
    M1Rig91C *rig278;          /* +0x278 */
} M1Step91C;
typedef struct M1Obj91C { uint8_t unk00[0xC]; uint8_t b0C; uint8_t unk0D[0x60 - 0xD]; float pos60[4]; } M1Obj91C;
M1Obj91C *sub_000EDC20(int a, int b);
M1Step91C *sub_0001D960(void *o, int kind);
void sub_00048250(int snd);
int  sub_00049700(int id, int r, int g, int b, const void *pos, int a, float size, int c);

/* 0x00184040: signal the active kind 4/4 object: mode 0 swaps its sound for 0x326 and adds
 * 5 to its wait, mode 1 starts sound 0x325, mode 2 sets rig flag 4. Spins on a missing or
 * wrong component 6 or rig. */
void m1_Signal184040(int mode)
{
    M1Obj91C *t = sub_000EDC20(4, 4);
    M1Step91C *h;
    M1Rig91C *r;
    if (t == 0 || !(t->b0C & 1))
        return;
    h = sub_0001D960(t, 6);
    if (h == 0)
        for (;;) ;
    if (h->kind00 != 6)
        for (;;) ;
    r = h->rig278;
    if (r == 0)
        for (;;) ;
    switch (mode) {
    case 0:
        sub_00048250(h->snd6C);
        h->snd6C = sub_00049700(0x326, 0x80, 0x80, 0x80, t->pos60, 0, 500.0f, 0);
        h->wait74 += 5.0f;
        break;
    case 1:
        h->snd6C = sub_00049700(0x325, 0x80, 0x80, 0x80, t->pos60, 0, 500.0f, 0);
        break;
    case 2:
        r->flags04 |= 4;
        break;
    }
}

typedef int (*M1Check91)(void *o, void *h, const void *tbl);
extern M1Check91 m1_checkFn31B0C8;
extern const uint8_t m1_checkTbl2795A8[];
typedef struct M1Step91D {
    uint8_t unk000[0x58];
    int32_t phase58;           /* +0x58 */
    uint8_t unk05C[0x68 - 0x5C];
    float   t68;               /* +0x68 */
    uint8_t unk06C[0x74 - 0x6C];
    float   wait74;            /* +0x74 */
    uint8_t unk078[0x278 - 0x78];
    M1Rig91C *rig278;          /* +0x278 */
} M1Step91D;
typedef struct M1Obj91D { uint8_t unk00[0x30]; void *anim30; } M1Obj91D;
int  sub_000833E0(void *a);
void sub_00113040(void *o, void *h, int state);

/* 0x0011D8A0: phase 0 after 38 frames clears rig flag 1 and goes to phase 1; phase 1 on clip
 * end: rig flag 0x10 -> state 5 with no wait, flag 0x40 -> state 4, check 0x31B0C8 -> state
 * 0xF, else state 5 with a 30-frame wait. */
void m1_RigNext11D8A0(M1Obj91D *o, M1Step91D *h)
{
    uint32_t f;
    float w;
    switch (h->phase58) {
    case 0:
        if (h->t68 >= 38.0f / m1_frameTime42C858 * m1_frameRate42C85C) {
            h->rig278->flags04 &= ~1u;
            h->phase58++;
        }
        break;
    case 1:
        if (sub_000833E0(o->anim30)) {
            f = h->rig278->flags04;
            w = 0.0f;
            if (!(f & 0x10)) {
                if (f & 0x40) {
                    sub_00113040(o, h, 4);
                    return;
                }
                if (m1_checkFn31B0C8(o, h, m1_checkTbl2795A8)) {
                    sub_00113040(o, h, 0xF);
                    return;
                }
                w = 30.0f / m1_frameTime42C858 * m1_frameRate42C85C;
            }
            h->wait74 = w;
            sub_00113040(o, h, 5);
        }
        break;
    }
}
