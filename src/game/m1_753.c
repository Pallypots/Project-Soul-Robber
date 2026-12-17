/* Area m1, file 753: enemy circling step that picks its next attack (0x1218F0).
   Same state-block layout as m1_337/m1_752. Names inferred. */
#include <stdint.h>

typedef struct {
    uint8_t _0[4]; uint32_t f4; uint8_t _8[0x30 - 8]; float v30[4]; float v40[4];
    float f50, f54, f58, f5c, f60, f64; uint8_t _68[0x7C - 0x68]; float f7c;
    uint8_t _80[8]; float f88, f8c; uint8_t _90[0x178 - 0x90]; int32_t f178;
} M1As753;
typedef struct { uint8_t _0[0x20]; uint8_t f20; uint8_t _21[0x58 - 0x21]; int32_t f58; uint8_t _5c[0x74 - 0x5C]; float f74; uint8_t _78[0x278 - 0x78]; M1As753 *s278; } M1Aa753;
typedef struct { uint8_t _0[0x60]; float pos60[4]; } M1Ao753;

extern float m1_frameTime42C858;
extern uint8_t *g_playerObj;
int   aab_Rand(void);
float m1_Sinf1A3ED0(float x);
void  sub_000F5D40(float *d, const float *s);
float sub_001B2770(const float *a, const float *b);          /* distance */
int   sub_0011EDE0(int id, void *o, void *b);   /* regargs: id=EAX o=EBX b=EDI */
void  sub_0011F2B0(M1Ao753 *obj, int k, M1Aa753 *a);   /* regargs: obj=EDI k=EBX */
void  sub_0011FA60(M1Aa753 *a, int k, float t);        /* regargs: a=EAX k=EBX */

#define M1_PI2_753 6.28318548f

/* 0x1218F0: flag 0x8000 or a hit/blocked check (0..2) -> move 0x11; check 0x18 -> 0x14;
   check 3 -> 5. Step 0 waits out a random 5..7.5 s; step 1 sways round the player along
   a sine path (angle +0.6 deg per frame unit), picks the facing pose (6..9) from which
   twelfth of the circle it is in, raises the urge to attack by 0.25 per unit (0..200), and
   when the wait is over picks a lunge (0x12), close swipe (4) or far dash (1, within 40). */
void m1_CirclePick1218F0(M1Ao753 *o, M1Aa753 *a)
{
    M1As753 *s = a->s278;
    M1As753 *b;
    float ang, a2, c1, c2, x, y, t, v, d;
    int k;
    volatile int hitv;

    hitv = ((int8_t *)&s->f4)[1] < 0 ||
           (!(s->f4 & 0x10000000) &&
            (sub_0011EDE0(0, o, a) || sub_0011EDE0(1, o, a) || sub_0011EDE0(2, o, a)));
    if (hitv) {                           /* volatile keeps this exit inline */
        sub_0011F2B0(o, 0x11, a);
        return;
    }
    if (sub_0011EDE0(0x18, o, a)) {
        sub_0011F2B0(o, 0x14, a);
        return;
    }
    if (sub_0011EDE0(3, o, a)) {
        sub_0011F2B0(o, 5, a);
        return;
    }
    switch (a->f58) {
    case 0:
        if (0.0f >= a->f74) {
            a->f74 = (float)aab_Rand() * 3.05185094e-05f * 2.5f + 5.0f;
            s->f4 |= 8;
            a->f58++;
        }
        break;
    case 1:
        ang = s->f88;
        a2 = ang * 2.0f;
        if (a2 > M1_PI2_753)
            a2 -= M1_PI2_753;
        c1 = m1_Sinf1A3ED0(ang);
        c2 = m1_Sinf1A3ED0(a2);
        v = s->f88 = m1_frameTime42C858 * 0.0104719754f + s->f88;
        if (v > M1_PI2_753)
            s->f88 = v - M1_PI2_753;
        ang = s->f88;
        a2 = ang * 2.0f;
        if (a2 > M1_PI2_753)
            a2 -= M1_PI2_753;
        x = (m1_Sinf1A3ED0(ang) - c1) * 30.0f;
        y = (m1_Sinf1A3ED0(a2) - c2) * 15.0f;
        if (y > 0.0f)
            y = y * 1.5f;
        b = a->s278;
        t = m1_frameTime42C858 * (1.0f / 30.0f);
        sub_000F5D40(b->v40, b->v30);
        b->f58 = 0.0f - y;
        b->f50 = x;
        b->f54 = 0.0f;
        b->f5c = 1.0f;
        b->f60 = (t != 1.0f) ? 0.0f : 1.0f;
        b->f64 = t;
        if (s->f88 >= -0.261799395f && 0.523598790f > s->f88)
            goto k7;
        if (s->f88 >= 0.523598790f && 1.30899692f > s->f88)
            k = 9;
        else if (s->f88 >= 1.30899692f && 2.09439516f > s->f88)
            k = 8;
        else if (s->f88 >= 2.09439516f && 2.87979341f > s->f88)
            k = 6;
        else if (s->f88 >= 2.87979341f && 3.66519165f > s->f88)
            k = 6;
        else if (s->f88 >= 3.66519165f && 4.45058966f > s->f88)
            k = 8;
        else if (s->f88 >= 4.45058966f && 5.23598766f > s->f88)
            k = 9;
        else if (s->f88 >= 5.23598766f && 6.02138615f > s->f88) {
        k7:
            k = 7;
        } else
            goto urge;
        if (s->f178 != k)
            sub_0011FA60(a, k, m1_frameTime42C858 * 0.008f);
    urge:
        b = a->s278;
        v = b->f7c = m1_frameTime42C858 * 0.25f + b->f7c;
        if (0.0f > v)
            b->f7c = 0.0f;
        else if (v > 200.0f)
            b->f7c = 200.0f;
        if (0.0f >= a->f74) {
            if (!(a->f20 & 1) && !(aab_Rand() & 3) && s->f7c >= 150.0f && !(s->f4 & 0x40000)) {
                sub_0011F2B0(o, 0x12, a);
                return;
            }
            d = sub_001B2770(o->pos60, g_playerObj + 0x60);
            if (40.0f < d) {
                sub_0011F2B0(o, 1, a);
                s->f8c = 2.0f;
                return;
            }
            sub_0011F2B0(o, 4, a);
            return;
        }
        break;
    }
}

/* 0x124E20 helpers and layout (state block as above, plus the dash fields). */
typedef struct {
    uint8_t _0[4]; uint32_t f4; uint8_t _8[0x20 - 8]; float v20[3]; float f2c;
    uint8_t _30[0x58 - 0x30]; float f58; uint8_t _5c[0x68 - 0x5C]; float f68, f6c;
    uint8_t _70[4]; float f74, f78; uint8_t _7c[0x8C - 0x7C]; float f8c, f90;
    uint8_t _94[0x17C - 0x94]; float f17c;
} M1Bs753;
typedef struct { uint8_t _0[4]; int32_t f4, f8; uint8_t fc; uint8_t _d[0x60 - 0xD]; float pos60[4]; } M1Tg753;
typedef struct {
    uint8_t _0[0x4C]; uint32_t f4c; uint8_t _50[8]; int32_t f58; uint8_t _5c[0xF8 - 0x5C];
    int32_t ff8; uint8_t _fc[8]; M1Tg753 *p104; uint8_t _108[0x278 - 0x108]; M1Bs753 *s278;
} M1Ba753;
typedef struct { uint8_t _0[0x30]; void *f30; uint8_t _34[0x60 - 0x34]; float pos60[4]; } M1Bo753;

extern float m1_frameRate42C85C, m1_fps42C964, m1_g3F7504;
void  r2_BodySetMotionL(void *s, float a, int32_t b, int32_t c, float t);   /* 0x11F480 regargs: s=EAX */
void  sub_0011FA60b(M1Ba753 *a, int k, float t);       /* 0x11FA60 regargs: a=EAX k=EBX */
void  sub_00113480(void *a, int32_t k);
int   sub_00145780(void *o, float frame);
void *sub_00036750(void *o, int a);
int   sub_000833E0(void *p);
int   r2_PlayerOutOfReachB(M1Ba753 *a, M1Bo753 *o);     /* 0x120820 regargs: a=EAX o=ESI */
void  sub_0011F2B0b(M1Bo753 *obj, int k, M1Ba753 *a);  /* 0x11F2B0 regargs: obj=EDI k=EBX */

/* Pinned target: the player when the lock (0xF8 == 1) is on a live, shown, near target. */
#define M1_LOCK753(a) ((a)->ff8 == 1 && ((a)->p104->fc & 1) && (a)->p104->f4 == 1 && (a)->p104->f8 < 3)

/* 0x124E20: a two-stage leap. Step 0/10 wait for the take-off pose, then (1/11) jump
   (60 or 40 forward, gravity -10, one spin per 1/4 s), remember the take-off point and
   how far the leap may carry (distance to the player or target + 5). Steps 2/12 stop
   when the frame 38 pose is reached or the leap distance is used up, and move to 99 when
   the motion ends. Step 99 picks what comes next: out of reach -> 0x11, blocked -> 7,
   locked target -> close attack 6 (within 30) or dash 1, else 0x15. */
void m1_LeapStep124E20(M1Bo753 *o, M1Ba753 *a)
{
    M1Bs753 *s0 = a->s278;
    M1Bs753 *s;
    float q, d;
    float *tg;

    switch (a->f58) {
    case 0:
        if (1.0f > s0->f17c)
            return;
        a->f58 = 1;
    case 1:
        r2_BodySetMotionL(a, m1_frameRate42C85C * 60.0f, 0, 0, m1_frameTime42C858 * 0.0833333358f);
        s = a->s278;
        s->f6c = m1_frameRate42C85C * 10.0f;
        s->f68 = -10.0f;
        s->f4 |= 1;
        s = a->s278;
        q = M1_PI2_753 / (m1_fps42C964 * 4.0f);
        if (!(M1_PI2_753 >= q)) for (;;) ;
        s->f78 = q;
        s->f4 |= 2;
        s->f74 = 2.5f;
        sub_0011FA60b(a, 0x10, m1_frameTime42C858 * 0.008f);
        sub_00113480(a, 1);
        sub_000F5D40(s0->v20, o->pos60);
        s0->f2c = sub_001B2770(o->pos60, g_playerObj + 0x60) + 5.0f;
        a->f58++;
        return;
    case 10:
        if (1.0f > s0->f17c)
            return;
        a->f58 = 0xB;
    case 11:
        r2_BodySetMotionL(a, m1_frameRate42C85C * 40.0f, 0, 0, m1_frameTime42C858 * 0.0625f);
        s = a->s278;
        s->f6c = m1_frameRate42C85C * 10.0f;
        s->f68 = -10.0f;
        s->f4 |= 1;
        s = a->s278;
        q = M1_PI2_753 / (m1_fps42C964 * 4.0f);
        if (!(M1_PI2_753 >= q)) for (;;) ;
        s->f4 |= 2;
        s->f74 = 2.5f;
        s->f78 = q;
        sub_00113480(a, 1);
        sub_000F5D40(s0->v20, o->pos60);
        if (M1_LOCK753(a))
            tg = (float *)(g_playerObj + 0x60);
        else
            tg = a->p104->pos60;
        d = sub_001B2770(o->pos60, tg);
        s0->f2c = d + 5.0f;
        a->f58++;
        return;
    case 2: case 12:
        if (sub_00145780(o, 38.0f)) {
            r2_BodySetMotionL(a, 0, 0, 0, m1_frameTime42C858 * (1.0f / 30.0f));
            sub_0011FA60b(a, 1, m1_frameTime42C858 * 0.008f);
        }
        if (s0->f58 != 0.0f && !(a->f4c & 0x100) &&
            sub_001B2770(o->pos60, s0->v20) >= s0->f2c)
            r2_BodySetMotionL(a, 0, 0, 0, m1_frameTime42C858 * (1.0f / 30.0f));
        if (sub_000833E0(o->f30))
            a->f58 = 0x63;
        return;
    case 99:
        if (r2_PlayerOutOfReachB(a, o)) {
            sub_0011F2B0b(o, 0x11, a);
            return;
        }
        if (a->f4c & 0x100) {
            m1_g3F7504 = 6.0f;
            sub_0011F2B0b(o, 7, a);
            return;
        }
        if (M1_LOCK753(a)) {
            m1_g3F7504 = 1.0f;
            if (30.0f > sub_001B2770(o->pos60, g_playerObj + 0x60)) {
                s0->f90 = (float)aab_Rand() * 3.05185094e-05f * 1.5f + 1.0f;
                sub_0011F2B0b(o, 6, a);
                return;
            }
            sub_0011F2B0b(o, 1, a);
            s0->f8c = 1.0f;
            return;
        }
        sub_0011F2B0b(o, 0x15, a);
        return;
    }
}

/* 0x14C850 layout. */
typedef struct { uint32_t f0; uint8_t _4[0x50 - 4]; uint32_t f50; } M1Cs753;
typedef struct {
    uint8_t _0[0x20]; uint8_t f20; uint8_t _21[0x4C - 0x21]; uint32_t f4c; uint8_t _50[4];
    int32_t f54; uint8_t _58[0x6C - 0x58]; int32_t f6c; void *f70; uint8_t _74[0x278 - 0x74]; M1Cs753 *s278;
} M1Ca753;
typedef struct {
    uint8_t _0[0xC]; uint32_t fc, f10; uint8_t _14[0x30 - 0x14]; void *f30; uint8_t _34[0x60 - 0x34]; float pos60[4];
    uint8_t _70[0x13C - 0x70]; int32_t f13c;
} M1Co753;

int   sub_00147270(int k, void *e);              /* regargs: k=EAX e=EDI */
void  sub_00147580(M1Co753 *o, int32_t st, M1Ca753 *a);   /* regargs: st=EBX a=ESI */
float rfl_PickDistance(const float *pos, const float *to, void *list, void *work, void *out);
void  m1_AiReset1134B0(void *e);
void  m1_AiSway1561D0(void *r, float a, float b);
void  sub_00113AA0(void *o, void *h);
void  sub_00113190(void *o, void *a, int k);
void  m1_SndStop048250(int h);
void  m1_SndStop048250b(int h);
void  m1_ObjSnd05BE30(int h);
void  sub_00033A70(void *fx);
void  m1_AiGoto113040(void *o, void *e, int st);

/* Drop out of the current hold: reset the AI, show the model, clear the grab bits,
   sway back (-10 at 10/s), let go of anything held, stop its sound and effect, go to st. */
#define M1_LETGO753(st, mask)                                   \
    do {                                                        \
        M1_LETGO_HEAD753(mask);                                 \
        M1_LETGO_TAIL753(st);                                   \
    } while (0)
#define M1_LETGO_HEAD753(mask)                                  \
    do {                                                        \
        s = a->s278;                                            \
        m1_AiReset1134B0(a);                                    \
        o->fc |= 0xE0;                                          \
        o->f10 &= 0xFFFFFEC8;                                   \
        a->f4c &= ~0x100u;                                      \
        s->f0 &= ~0x17u;                                        \
        s->f50 &= (mask);                                       \
        m1_AiSway1561D0(s, -10.0f, m1_frameRate42C85C * 10.0f); \
        if (s->f50 & 0x10000) {                                 \
            sub_00113AA0(o, a);                                 \
            a->f4c |= 0x200;                                    \
            s->f50 &= ~0x10000u;                                \
        }                                                       \
        if (s->f50 & 0x100000) {                                \
            s->f50 &= ~0x100000u;                               \
            sub_00113190(o, a, 1);                              \
        }                                                       \
        if (a->f6c != -1) {                                     \
            m1_SndStop048250(a->f6c);                           \
            a->f6c = -1;                                        \
        }                                                       \
    } while (0)
#define M1_LETGO_TAIL753(st)                                    \
        m1_ObjSnd05BE30(o->f13c);                               \
        if (a->f70 != 0) {                                      \
            sub_00033A70(a->f70);                               \
            a->f70 = 0;                                         \
        }                                                       \
        m1_AiGoto113040(o, a, (st))

/* 0x14C850: a held/hanging enemy checks whether to drop. Checks 0..2 -> move 0xC. Within
   60 of the player, cast down from 15 below the player toward the enemy; when nothing is
   in the way (-1), let go: pose 0x2D picks 7/9 (flag 1, 1 in 4 is 9) or 6/5 at random,
   any other pose goes to 6. */
void m1_HangDrop14C850(M1Co753 *o, M1Ca753 *a)
{
    M1Cs753 *s;
    float p1[4], p2[4];
    int32_t pair[2];
    float d;
    volatile int hitv;

    hitv = sub_00147270(0, a) || sub_00147270(1, a) || sub_00147270(2, a);
    if (hitv) {                           /* volatile keeps this exit inline */
        sub_00147580(o, 0xC, a);
        return;
    }
    d = sub_001B2770(o->pos60, g_playerObj + 0x60);
    if (!(60.0f >= d))
        return;
    sub_000F5D40(p1, (float *)(g_playerObj + 0x60));
    sub_000F5D40(p2, o->pos60);
    pair[0] = 2;
    pair[1] = 2;
    p1[1] = p1[1] - 15.0f;
    if (rfl_PickDistance(p1, p2, 0, pair, 0) != -1.0f)
        return;
    if (a->f54 == 0x2D) {
        if (a->f20 & 1) {
            if (!(aab_Rand() & 3))
                M1_LETGO753(9, 0xFFDBEEBF);
            else
                M1_LETGO753(7, 0xFFDBFEBF);
            return;
        }
        if (aab_Rand() & 1) {
#define m1_SndStop048250 m1_SndStop048250b   /* own copy: the original joins only from the 0x5BE30 call */
            M1_LETGO_HEAD753(0xFFDBEEBF);
#undef m1_SndStop048250
            goto tail6;
        }
        M1_LETGO753(5, 0xFFDBEEBF);
        return;
    }
    M1_LETGO_HEAD753(0xFFDBEEBF);
tail6:
    M1_LETGO_TAIL753(6);
}

/* 0x15D4B0 layout. */
typedef struct {
    uint32_t f0; float f4, f8, fc, f10; uint8_t _14[0x24 - 0x14]; float f24, f28, f2c, f30;
    uint8_t _34[0x40 - 0x34]; uint32_t f40; uint8_t _44[0x54 - 0x44]; float f54;
} M1Ds753;
typedef struct {
    uint8_t _0[0x4C]; uint32_t f4c; uint8_t _50[8]; int32_t f58; uint8_t _5c[0x6C - 0x5C];
    int32_t f6c; void *f70; uint8_t _74[0x278 - 0x74]; M1Ds753 *s278;
} M1Da753;
typedef struct { float f0, f4, f8, fc, f10, f14, f18, f1c; } M1Dq753;

int   r3_CheckConds1558F0(int table, void *a, void *b);      /* regargs: table=EAX a=EBX b=EDI */
void  sub_0015A270(void *o, int anim);                       /* regargs: a=ESI */
int   sub_00156040(void *o);                                 /* regargs: o=ESI */
int   m1_AiSetState1456E0(void *o, void *a, int st, int f);
M1Dq753 *m1_Quest113400b(void *a, int slot);

/* Get up: reset the AI, show the model, clear the knock-down bits, sway back, let go
   of anything held, stop its sound and effect, go to st. */
#define M1_GETUP753(st)                                         \
    do {                                                        \
        s = a->s278;                                            \
        m1_AiReset1134B0(a);                                    \
        o->fc |= 0xE0;                                          \
        o->f10 &= 0xFFFFFECA;                                   \
        a->f4c &= ~0x100u;                                      \
        s->f40 &= 0xFFFBF579;                                   \
        s->f0 &= ~0x17u;                                        \
        s->f4 = -10.0f;                                         \
        s->f8 = m1_frameRate42C85C * 10.0f;                     \
        if (s->f40 & 0x4000) {                                  \
            sub_00113AA0(o, a);                                 \
            a->f4c |= 0x200;                                    \
            s->f40 &= ~0x4000u;                                 \
        }                                                       \
        if (a->f6c != -1) {                                     \
            m1_SndStop048250(a->f6c);                           \
            a->f6c = -1;                                        \
        }                                                       \
        m1_ObjSnd05BE30(o->f13c);                               \
        if (a->f70 != 0) {                                      \
            sub_00033A70(a->f70);                               \
            a->f70 = 0;                                         \
        }                                                       \
        m1_AiGoto113040(o, a, (st));                            \
    } while (0)

/* 0x15D4B0: knocked-down step. Wake checks 0..2 -> 0x18. Step 0 waits for the fall
   motion to end; 10 starts the lying pose 0x20 (slide back at 20/s, 1/200 s blend,
   head tilt +-5 deg); 11 plays the get-up (sound at frame 15, effect at 17.5) and when
   it ends goes to 0x18 (special stand), 0xF (blocked: rage +10, 0..200) or 0x11. */
void m1_DownStep15D4B0(M1Co753 *o, M1Da753 *a)
{
    M1Ds753 *s0 = a->s278;
    M1Ds753 *s;
    M1Dq753 *p;
    float t, v;
    volatile int r;

    r = r3_CheckConds1558F0(0, o, a) || r3_CheckConds1558F0(1, o, a) ||
        r3_CheckConds1558F0(2, o, a);
    if (r) {
        sub_0015A270(o, 0x18);
        return;
    }
    switch (a->f58) {
    case 0:
        if (sub_000833E0(o->f30))
            a->f58 = 0xA;
        break;
    case 10:
        m1_AiSetState1456E0(o, a, 0x20, 0);
        s0->f28 = 0.0f;
        s0->f24 = 0.0f;
        s0->f10 = 0.0f;
        s0->f2c = 0.0f - m1_frameRate42C85C * 20.0f;
        s0->f30 = 1.0f;
        s0->fc = m1_frameTime42C858 * 0.005f;
        t = m1_frameTime42C858 * 0.0174532924f;
        p = m1_Quest113400b(a, 1);
        p->f10 = 0.0872664675f;
        p->f14 = -0.0872664675f;
        if (t != -1.0f)
            p->f18 = t;
        p->f1c = 0.0f;
        p = m1_Quest113400b(a, 3);
        p->f10 = 0.0f; p->f14 = 0.0f; p->f18 = 0.0f; p->f1c = 0.0f;
        a->f58++;
        break;
    case 11:
        if (sub_00145780(o, 15.0f))
            sub_00113480(a, 1);
        if (sub_00145780(o, 17.5f))
            sub_00036750(o, 2);
        if (!sub_000833E0(o->f30))
            break;
        if (sub_00156040(o)) {
            M1_GETUP753(0x18);
            return;
        }
        if (a->f4c & 0x100) {
            m1_g3F7504 = 3.0f;
            s = a->s278;
            v = s->f54 = s->f54 + 10.0f;
            if (0.0f > v)
                s->f54 = 0.0f;
            else if (v > 200.0f)
                s->f54 = 200.0f;
            M1_GETUP753(0xF);
            return;
        }
        M1_GETUP753(0x11);
        return;
    }
}
