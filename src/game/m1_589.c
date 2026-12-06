/* Area m1, file 589: an enemy's leap-and-slam state (0x001243C0). Names inferred. */
#include <stdint.h>

typedef struct M1LB589 { float side00[4]; float up10[4]; float fwd20[4]; } M1LB589;
typedef struct M1LE589 {
    uint8_t  unk00[4];
    uint32_t flags04;            /* +0x04 */
    uint8_t  unk08[0x18];
    float    v20[4];             /* +0x20 slam target (y at +0x24) */
    float    v30[4];             /* +0x30 */
    uint8_t  unk40[0x10];
    float    v50[4];             /* +0x50 (vertical speed at +0x54) */
    uint8_t  unk60[0x2C];
    float    f8C;                /* +0x8C */
    uint8_t  unk90[0x28];
    float    vB8[4];             /* +0xB8 */
} M1LE589;
typedef struct M1LS589 {
    uint8_t  unk00[0x20];
    uint8_t  aiFlags20;          /* +0x20 */
    uint8_t  unk21[0x4C - 0x21];
    uint32_t ctl4C;              /* +0x4C */
    uint8_t  unk50[8];
    int32_t  phase58;            /* +0x58 */
    uint8_t  unk5C[0x18];
    float    timer74;            /* +0x74 */
    uint8_t  unk78[0x278 - 0x78];
    M1LE589 *ext278;             /* +0x278 */
} M1LS589;
typedef struct M1LO589 {
    uint8_t  unk00[0x10];
    uint32_t flags10;            /* +0x10 */
    uint8_t  unk14[0xC];
    M1LB589 *basis20;            /* +0x20 */
    uint8_t  unk24[0xC];
    void    *mdl30;              /* +0x30 */
    uint8_t  unk34[0x2C];
    float    pos60[4];           /* +0x60 */
} M1LO589;
/* the AI argument; its stack slot later keeps a pointer to the slam target */
typedef union M1LArg589 { M1LS589 *s; float *p; } M1LArg589;

extern float m1_frameTime42C858, m1_frameRate42C85C;
extern float m1_gF3F7504;
extern M1LO589 *g_playerObj;
int   sub_000833E0(void *m);
int   sub_001C7EE1(void);                                           /* rand */
void  sub_000F5D40(float *d, const float *s);
void  sub_001AD940(float *v);
void  sub_001AD7E0(float *d, const float *s);
float sub_001B2770(const float *a, const float *b);                 /* flat distance */
int   sub_00145780(M1LO589 *o, float frame);
void  m1_AiSetState1456E0(M1LO589 *o, M1LS589 *s, int st, int k);
void  r2_BodySetMotionL(M1LS589 *s, float a, float b, float c, float t);   /* 0x11F480 regargs: s=EAX */
void  sub_0011FA60(M1LS589 *s, int k, float t);                     /* regargs: s=EAX k=EBX */
int   sub_0011FB90(int mask, M1LO589 *o);                           /* regargs: mask=EAX o=ECX */
void  sub_0011F2B0l(M1LO589 *o, int k, M1LS589 *s);                 /* 0x11F2B0 regargs: o=EDI k=EBX */
int   r2_PlayerOutOfReachL(M1LS589 *s, M1LO589 *o);                 /* 0x120820 regargs: s=EAX o=ESI */
void  sub_00147710(M1LS589 *s, int k, float a, float b, float c, int d);   /* regargs: s=ECX k=EAX */
int   sub_00035D80(M1LO589 *o, int k, int n);
void  sub_00034DD0(int h, float *pos, float *fwd, float *up);

/* 0x001243C0: leap and slam. 0-2: wait for frame 25, start the jump and wait out the
   2 s timer or until the player is 50 units below; 10/11: play the leap animation;
   0x14/0x15: hover 10-15 s, then slam (0x1E) when flagged, or attack; 0x1E: aim at the
   player, move above the target, spawn the shock effect; 0x1F: wait; 0x28/0x29: drop
   with gravity until the ground; 0x2A: pick the next state when the animation ends. */
void m1_LeapSlam1243C0(M1LO589 *o, M1LArg589 a)
{
    M1LS589 *s = a.s;
    M1LE589 *e = s->ext278;
    float A[4], B[4], C[4];
    int h;

    switch (s->phase58) {
    case 0:
        if (!sub_00145780(o, 25.0f))
            return;
        s->phase58++;
        /* fall through */
    case 1:
        e->flags04 &= ~1u;
        r2_BodySetMotionL(s, 0.0f, m1_frameRate42C85C * 120.0f, 0.0f, m1_frameTime42C858 * 0.0833333358f);
        sub_0011FA60(s, 0xE, m1_frameTime42C858 * 0.125f);
        s->timer74 = 2.0f;
        s->phase58++;
        return;
    case 2:
        if (!(0.0f >= s->timer74) && o->pos60[1] - g_playerObj->pos60[1] < 50.0f)
            return;
        s->phase58 = 0xA;
        return;
    case 0xA:
        m1_AiSetState1456E0(o, s, 0x23, 0);
        r2_BodySetMotionL(s, 0.0f, 0.0f, 0.0f, m1_frameTime42C858 * 0.0333333351f);
        o->flags10 |= 5;
        s->phase58++;
        return;
    case 0xB:
        if (!sub_000833E0(o->mdl30))
            return;
        s->phase58 = 0x14;
        return;
    case 0x14:
        e->flags04 = (e->flags04 & ~0x200000u) | 0x400000u;
        s->timer74 = (float)sub_001C7EE1() * 3.05185094e-05f * 5.0f + 10.0f;
        s->phase58++;
        /* fall through */
    case 0x15:
        if (e->flags04 & 0x800000) {
            e->flags04 &= ~0x400000u;
            s->phase58 = 0x1E;
            return;
        }
        if (sub_0011FB90(0x2000, o))
            return;
        sub_0011F2B0l(o, 1, s);
        return;
    case 0x1E:
        sub_000F5D40(A, g_playerObj->pos60);
        sub_000F5D40(a.p = e->v20, A);
        m1_AiSetState1456E0(o, s, 0x24, 0);
        A[1] += 20.0f;
        sub_000F5D40(o->pos60, A);
        sub_001AD940(e->vB8);
        sub_0011FA60(s, 1, m1_frameTime42C858 * 0.00800000038f);
        h = sub_00035D80(o, (s->aiFlags20 & 1) ? 4 : 3, 1);
        if (h) {
            sub_001AD7E0(B, o->basis20->fwd20);
            sub_001AD7E0(C, o->basis20->up10);
            sub_00034DD0(h, a.p, B, C);
        }
        s->timer74 = (float)sub_001C7EE1() * 3.05185094e-05f * 0.0f + 2.0f;
        s->phase58++;
        return;
    case 0x1F:
        if (!(0.0f >= s->timer74))
            return;
        s->phase58 = 0x28;
        return;
    case 0x28:
        m1_AiSetState1456E0(o, s, 0x25, 0);
        r2_BodySetMotionL(s, 0.0f, m1_frameRate42C85C * -250.0f, 0.0f, m1_frameTime42C858 * 0.0333333351f);
        e->flags04 |= 8;
        o->flags10 &= ~5u;
        sub_00147710(s, 2, 2.0f, 0.0f, 1.0f, 0);
        s->phase58++;
        return;
    case 0x29:
        e->v50[1] += m1_frameRate42C85C * m1_frameRate42C85C * 294.0f;
        if (e->v50[1] < 0.0f)
            return;
        if (o->pos60[1] < e->v20[1] - 25.0f)
            return;
        sub_000F5D40(e->v30, e->v50);
        e->flags04 &= ~8u;
        r2_BodySetMotionL(s, 0.0f, 0.0f, 0.0f, m1_frameTime42C858 * 0.100000001f);
        s->phase58++;
        return;
    case 0x2A:
        if (!sub_000833E0(o->mdl30))
            return;
        if (r2_PlayerOutOfReachL(s, o)) {
            sub_0011F2B0l(o, 0x11, s);
            return;
        }
        if (s->ctl4C & 0x100) {
            m1_gF3F7504 = 4.0f;
            sub_0011F2B0l(o, 0xA, s);
            return;
        }
        if (30.0f >= sub_001B2770(o->pos60, g_playerObj->pos60)) {
            sub_0011F2B0l(o, 6, s);
            return;
        }
        sub_0011F2B0l(o, 1, s);
        e->f8C = 1.0f;
        return;
    }
}
