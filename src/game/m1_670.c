/* Area m1, file 670: thrown-and-landed recovery sequence (0x001286B0), twin of the
   knock-back sequence 0x001296D0. Names inferred. */
#include <stdint.h>

typedef struct M1TlT670 {
    uint8_t  unk00[4];
    uint32_t flags04;       /* +0x04 */
    uint8_t  unk08[0x50 - 0x08];
    float    sc50[3];       /* +0x50 */
    uint8_t  unk5C[0x90 - 0x5C];
    float    speed90;       /* +0x90 */
    uint8_t  unk94[0x17C - 0x94];
    float    land17C;       /* +0x17C landing progress */
} M1TlT670;
typedef struct M1TlB670 {
    uint8_t   unk00[0x20];
    uint8_t   b20;          /* +0x20 */
    uint8_t   unk21[0x58 - 0x21];
    int32_t   step58;       /* +0x58 */
    uint8_t   unk5C[8];
    int32_t   act64;        /* +0x64 */
    uint8_t   unk68[0x278 - 0x68];
    M1TlT670 *t278;         /* +0x278 */
} M1TlB670;
typedef struct M1TlO670 {
    uint8_t  unk00[0x10];
    uint32_t flags10;       /* +0x10 */
    uint8_t  unk14[0x30 - 0x14];
    void    *anim30;        /* +0x30 */
} M1TlO670;
extern float m1_frameUnits42C858, m1_frameRate42C85C;
void  sub_000ED780(void *o);
int   sub_000833E0(void *anim);
void  sub_001456E0(M1TlO670 *o, M1TlB670 *b, int st, int k);
void  b4c_Enter1456E0(M1TlO670 *o, M1TlB670 *b, int st, int k);   /* same function; second name keeps cl from merging the two act calls */
void  r2_BodyResetMat(M1TlB670 *b, int kind, float f);              /* regargs: b=EAX kind=EBX */
void  r2_BodySetMotionC(M1TlB670 *b, int a, float c, int d, float t); /* regargs: b=EAX */
int   aab_Rand(void);
void  sub_0011F2B0(M1TlO670 *obj, int k, M1TlB670 *a);              /* regargs: obj=EDI k=EBX */
int   r2_PlayerOutOfReach(M1TlB670 *act, M1TlO670 *self);            /* regargs: act=EAX self=ESI */

/* 0x001286B0: o was thrown: after the hit animation play the fall act (0x34/0x37 -> +1)
   with body pose 0x13/0x16, wait until the landing progress reaches 1, after the next
   animation play the get-up act (+1 again, pose 0x14/0x17) and reset the motion, then
   pick a speed of 1..2.5 and the next state (0x2F when flagged, 0x11 out of reach, 7 when
   held, 1). While falling the body squashes flat. A flagged body is simply destroyed. */
void m1_Thrown1286B0(M1TlO670 *o, M1TlB670 *b)
{
    M1TlT670 *t = b->t278;
    int st, k;

    if (t->flags04 & 0x400) {
        sub_000ED780(o);
        return;
    }
    switch (b->step58) {
    case 0:
        if (!sub_000833E0(o->anim30))
            break;
        b->step58++;
    case 1:
        if (b->act64 == 0x34) {
            sub_001456E0(o, b, 0x35, 0);
            k = 0x13;
        } else if (b->act64 == 0x37) {
            b4c_Enter1456E0(o, b, 0x38, 0);
            k = 0x16;
        } else {
            for (;;);
        }
        r2_BodyResetMat(b, k, m1_frameUnits42C858 * 0.0199999996f);
        b->step58++;
    case 2:
        if (t->land17C >= 1.0f)
            b->step58++;
        break;
    case 3:
        if (!sub_000833E0(o->anim30))
            break;
        b->step58++;
    case 4:
        if (b->act64 == 0x35) {
            sub_001456E0(o, b, 0x36, 0);
            k = 0x14;
        } else if (b->act64 == 0x38) {
            b4c_Enter1456E0(o, b, 0x39, 0);
            k = 0x17;
        } else {
            for (;;);
        }
        r2_BodyResetMat(b, k, m1_frameUnits42C858 * 0.100000001f);
        r2_BodySetMotionC(b, 0, 0.0f, 0, m1_frameUnits42C858 * 0.0333333351f);
        o->flags10 &= ~0x10u;
        t->flags04 &= ~8u;
        b->step58++;
        break;
    case 5:
        if (!sub_000833E0(o->anim30))
            break;
        b->step58++;
    case 6:
        t->speed90 = (float)aab_Rand() * 3.05185094e-05f * 1.5f + 1.0f;
        if (t->flags04 & 0x20) {
            sub_0011F2B0(o, 0x2F, b);
            return;
        }
        if (r2_PlayerOutOfReach(b, o)) {
            sub_0011F2B0(o, 0x11, b);
            return;
        }
        st = 1;
        if (b->b20 & 1)
            st = 7;
        sub_0011F2B0(o, st, b);
        return;
    }
    if (b->step58 <= 3) {
        t->sc50[0] = (1.0f - m1_frameUnits42C858 * 0.0500000007f) * t->sc50[0];
        t->sc50[2] = (1.0f - m1_frameUnits42C858 * 0.0500000007f) * t->sc50[2];
        t->sc50[1] += m1_frameRate42C85C * m1_frameRate42C85C * 147.0f;
    }
}
