/* Area m1, file 688: physics body world step (0x0001CA10). Names inferred. */
#include <stdint.h>

/* Body as used by the world step (view; see R1iBodyInit in r1i.h for set-up). */
typedef struct M1Body688 M1Body688;
typedef struct M1BodyModel688 { uint8_t unk00[0x30]; float pos30[4]; } M1BodyModel688;
struct M1Body688 {
    uint8_t  unk000[0x0C];
    uint32_t flags0C;           /* +0x0C 1 live, 0x20 solid, 0x40 ground test, 0x80 wall test,
                                          0x100 matrix model, 0x200 no model update */
    uint8_t  unk010[0x10];
    M1BodyModel688 *model20;    /* +0x20 */
    uint8_t  unk024[0x2C];
    float    rot50[4];          /* +0x50 spin angles, wrapped to +-pi */
    float    pos60[4];          /* +0x60 */
    float    scale70[4];        /* +0x70 */
    uint8_t  unk080[0x20];
    float    ofsA0[4];          /* +0xA0 */
    float    sizeB0;            /* +0xB0 */
    uint8_t  unkB4[4];
    float    centerB8[4];       /* +0xB8 */
    uint8_t  unkC8[8];
    int32_t  kindD0;            /* +0xD0 1 = box, >1 = pair-tested shapes */
    uint8_t  unkD4[4];
    float    groundD8[3];       /* +0xD8 */
    uint8_t  unkE4[8];
    int32_t  groundFnEC;        /* +0xEC */
    uint8_t  unkF0[8];
    float    wallA_F8[4];       /* +0xF8 */
    float    wallB108[4];       /* +0x108 */
    int32_t  wallFn118;         /* +0x118 */
    uint8_t  unk11C[8];
    int32_t  updFn124;          /* +0x124 */
    uint32_t flags128;          /* +0x128 1 touched, 2/4 ground enter/stay, 8/0x10 wall enter/stay,
                                          0x80000000 pushed */
};
typedef struct M1BodyNode688 {
    struct M1BodyNode688 *next00;
    uint8_t  unk04[8];
    M1Body688 *body0C;
} M1BodyNode688;
typedef struct M1Box688 { float c[8][4]; float center[4]; float radius; } M1Box688;
typedef struct M1Contact688 { int32_t count; uint8_t unk04[0x3FC]; } M1Contact688;

typedef void (*M1PairFn688)(M1Body688 *a, M1Body688 *b);
typedef void (*M1UpdFn688)(M1Body688 *b, M1Contact688 **c);
typedef int  (*M1GroundFn688)(M1Body688 *b, float *p, M1Contact688 **c);
typedef int  (*M1WallFn688)(M1Body688 *b, float *p, float *q, M1Contact688 **c);

extern M1BodyNode688 *m1_bodies37C46C;           /* 0x0037C46C */
extern M1PairFn688   m1_pairFns2807A4[];         /* 0x002807A4 by the lower kind */
extern M1UpdFn688    m1_updFns2807E0[];          /* 0x002807E0 */
extern M1GroundFn688 m1_groundFns2807F4[];       /* 0x002807F4 */
extern M1WallFn688   m1_wallFns280800[];         /* 0x00280800 */
void a4c_ListRemove(M1BodyNode688 *n);           /* 0x0003D8C0 */
void a3c_Clear16(M1BodyNode688 *n);              /* 0x0003D860 */
void r1i_BoxBuild(const M1Body688 *o, M1Box688 *b);                  /* 0x0001B4D0 */
void r1i_BodyPushOut(M1Body688 *a, M1Body688 *b, const M1Box688 *box); /* regargs a=ESI b=EDI */
void sub_001AD940(float (*m)[4]);                /* identity */
void m1_MatMul1AD7C0(void *d, float (*m)[4], void *s);
void sub_001ADBF0(void *d, float (*m)[4], const float *v);
void sub_000F5D40(void *d, const void *s);

/* 0x0001CA10: step every body: drop dead ones, wrap spin angles; build a box
   for each solid box body and push other solid shapes out of it; run the
   pair handler for each pair of solid shapes; then per body run its update,
   ground and wall tests (tracking enter/stay flags), rebuild its model
   matrix and its world-space centre. */
void m1_BodyWorldStep01CA10(void)
{
    M1Contact688 buf;
    M1Contact688 *cur;
    float t[4], u[4];
    float m[4][4];
    M1Box688 box;
    M1BodyNode688 *n, *nx, *n2;
    M1Body688 *b, *o, *lo, *hi;
    uint32_t f, hit;

    cur = &buf;
    for (n = m1_bodies37C46C; n != 0; ) {
        b = n->body0C;
        if (!(b->flags0C & 1)) {
            nx = n->next00;
            a4c_ListRemove(n);
            a3c_Clear16(n);
            n = nx;
            continue;
        }
        b->flags128 &= ~1u;
        if (!(b->flags0C & 0x100)) {
            if (b->rot50[0] > 3.14159274f)
                b->rot50[0] -= 6.28318548f;
            if (-3.14159274f > b->rot50[0])
                b->rot50[0] += 6.28318548f;
            if (b->rot50[1] > 3.14159274f)
                b->rot50[1] -= 6.28318548f;
            if (-3.14159274f > b->rot50[1])
                b->rot50[1] += 6.28318548f;
            if (b->rot50[2] > 3.14159274f)
                b->rot50[2] -= 6.28318548f;
            if (-3.14159274f > b->rot50[2])
                b->rot50[2] += 6.28318548f;
        }
        n = n->next00;
    }
    for (n = m1_bodies37C46C; n != 0; n = n->next00) {
        b = n->body0C;
        if ((b->flags0C & 0x20) && b->kindD0 == 1) {
            r1i_BoxBuild(b, &box);
            for (n2 = m1_bodies37C46C; n2 != 0; n2 = n2->next00) {
                o = n2->body0C;
                if ((o->flags0C & 0x40) && o->kindD0 > 1)
                    r1i_BodyPushOut(o, b, &box);
            }
        }
    }
    for (n = m1_bodies37C46C; n != 0; n = n->next00) {
        b = n->body0C;
        if ((b->flags0C & 0x20) && b->kindD0 > 1 && b->sizeB0 > 0.0f) {
            for (n2 = n->next00; n2 != 0; n2 = n2->next00) {
                o = n2->body0C;
                if ((o->flags0C & 0x20) && o->kindD0 > 1 && o->sizeB0 > 0.0f) {
                    if (b->kindD0 > o->kindD0) {
                        lo = o;
                        hi = b;
                    } else {
                        lo = b;
                        hi = o;
                    }
                    m1_pairFns2807A4[lo->kindD0](lo, hi);
                }
            }
        }
        cur->count = 0;
        m1_updFns2807E0[b->updFn124](b, &cur);
        hit = 0;
        if (b->flags0C & 0x40) {
            t[0] = b->groundD8[0] + b->pos60[0];
            t[1] = b->groundD8[1] + b->pos60[1];
            t[2] = b->groundD8[2] + b->pos60[2];
            t[3] = b->pos60[3];
            hit = m1_groundFns2807F4[b->groundFnEC](b, t, &cur);
        }
        f = b->flags128;
        hit |= f & 0x80000000;
        f &= 0x7FFFFFFF;
        b->flags128 = f;
        if (hit) {
            if (f & 2)
                b->flags128 = (f & ~2u) | 4;
            else if (!(f & 4))
                b->flags128 = f | 2;
        } else {
            b->flags128 = f & ~6u;
        }
        if ((int8_t)b->flags0C < 0) {
            t[0] = b->pos60[0] + b->wallA_F8[0];
            t[1] = b->pos60[1] + b->wallA_F8[1];
            t[2] = b->pos60[2] + b->wallA_F8[2];
            t[3] = b->pos60[3];
            u[0] = b->pos60[0] + b->wallB108[0];
            u[1] = b->pos60[1] + b->wallB108[1];
            u[2] = b->pos60[2] + b->wallB108[2];
            u[3] = b->pos60[3];
            if (m1_wallFns280800[b->wallFn118](b, t, u, &cur) != 0) {
                f = b->flags128;
                if (f & 8)
                    b->flags128 = (f & ~8u) | 0x10;
                else if (!(f & 0x10))
                    b->flags128 = f | 8;
                goto walled;
            }
        }
        b->flags128 &= ~0x18u;
walled:
        b->pos60[3] = 1.0f;
        if (!(b->flags0C & 0x200)) {
            sub_001AD940(m);
            m[0][0] = b->scale70[0];
            m[1][1] = b->scale70[1];
            m[2][2] = b->scale70[2];
            if (b->flags0C & 0x100)
                m1_MatMul1AD7C0(b->model20, m, b->model20);
            else
                sub_001ADBF0(b->model20, m, b->rot50);
            sub_000F5D40(b->model20->pos30, b->pos60);
        }
        if ((b->flags0C & 0x20) && b->kindD0 > 1) {
            b->centerB8[0] = b->pos60[0] + b->ofsA0[0];
            b->centerB8[1] = b->pos60[1] + b->ofsA0[1];
            b->centerB8[2] = b->pos60[2] + b->ofsA0[2];
            b->centerB8[3] = b->pos60[3];
        }
    }
}
