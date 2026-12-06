/* Area m1, file 680: enemy hit-reaction step picker (0x120FC0). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

/* Per-file views. */
typedef struct M1Rec680 {
    uint8_t  unk00[4];
    uint32_t flags04;       /* +0x04 bit 0x2000 stunned, 0x8000 forced, 0x10000000 */
    uint8_t  unk08[0x7C - 0x08];
    float    stun7C;        /* +0x7C stun gauge, 0..200 */
    uint8_t  unk80[0x8C - 0x80];
    float    cool8C;        /* +0x8C cool-down seconds */
} M1Rec680;
typedef struct M1Ent680 {
    uint8_t   unk000[0x278];
    M1Rec680 *rec278;       /* +0x278 */
} M1Ent680;

extern float m1_frameRate42C85C;          /* 0x0042C85C seconds per frame */
extern float m1_frameUnits42C858;         /* 0x0042C858 */
/* regargs: idx=EAX a=EBX b=EDI */
int  r2_RunSteps31C110(int idx, void *a, M1Ent680 *b);
/* regargs: mask=EAX self=ECX */
int  r2_AnyFlagKinds(uint32_t mask, void *self);
/* regargs: a=EDI step=EBX, b on the stack */
void sub_0011F2B0(void *a, int step, M1Ent680 *b);
void sub_0011F2B0b(void *a, int step, M1Ent680 *b);
/* regargs: id=EAX */
void m1_Signal11FBC0(int id, void *self, int ev, int a, int b, int pa, int pb);
int  r3_Count135E10(void);
int  aab_Rand(void);

/* 0x00120FC0: choose entity b's reaction step after a hit: forced (0x8000)
   or step-table checks 0/1/2 give 0x11, 0x18 gives 0x14, 0x10 goes
   straight to step 8; otherwise, unless stunned or cooling down, the
   remaining checks pick a step (some at random). Leaving a stun signals
   kinds 5 and 15. With no step the cool-down runs down and the stun gauge
   drains (faster when not stunned), clamped to 0..200. */
void m1_HitStep120FC0(void *a, M1Ent680 *b)
{
    M1Rec680 *r = b->rec278;
    M1Rec680 *q;
    float v;
    int st;

    if ((int8_t)(r->flags04 >> 8) < 0) {   /* bit 0x8000 */
        st = 0x11;
        goto apply;
    }
    if (!(r->flags04 & 0x10000000)) {
        if (r2_RunSteps31C110(0, a, b) || r2_RunSteps31C110(1, a, b) || r2_RunSteps31C110(2, a, b)) {
            st = 0x11;
            goto apply;
        }
    }
    if (r2_RunSteps31C110(0x18, a, b)) {
        st = 0x14;
        goto apply;
    }
    if (r2_RunSteps31C110(0x10, a, b)) {
        sub_0011F2B0(a, 8, b);
        return;
    }
    if (r->flags04 & 0x2000)
        goto decay;
    if (!(0.0f >= r->cool8C))
        goto decay;
    if (r2_RunSteps31C110(0x13, a, b))
        st = 2;
    else if (r2_RunSteps31C110(0x14, a, b))
        st = 6;
    else if (r2_RunSteps31C110(0xF, a, b))
        st = 0xE;
    else if (r2_RunSteps31C110(0xE, a, b))
        st = 7;
    else if (r2_AnyFlagKinds(0x10000, a))
        st = (aab_Rand() & 1) ? 5 : 3;
    else if (r2_RunSteps31C110(0x11, a, b))
        st = 4;
    else if (r2_RunSteps31C110(0x12, a, b))
        st = 3;
    else if (r2_RunSteps31C110(3, a, b))
        st = 5;
    else if (r2_RunSteps31C110(5, a, b))
        st = (aab_Rand() & 1) ? 3 : 10;
    else
        goto decay;
apply:
    if (r->flags04 & 0x2000) {
        r->flags04 &= ~0x2000u;
        m1_Signal11FBC0(5, a, 5, 1, 1, 0, 0);
        m1_Signal11FBC0(0xF, a, 5, 1, 1, 0, 0);
    }
    sub_0011F2B0b(a, st, b);
    return;

decay:
    r->cool8C -= m1_frameRate42C85C;
    if (0.0f > r->cool8C)
        r->cool8C = 0.0f;
    q = b->rec278;
    if (r->flags04 & 0x2000) {
        v = _mm_cvtss_f32(_mm_add_ss(_mm_mul_ss(_mm_load_ss(&m1_frameUnits42C858), _mm_set_ss(-0.08f)),
                                     _mm_load_ss(&q->stun7C)));
        q->stun7C = v;
        if (0.0f > v)
            q->stun7C = 0.0f;
        else if (v > 200.0f)
            q->stun7C = 200.0f;
        if (r3_Count135E10() <= 1) {
            r->flags04 &= ~0x2000u;
            return;
        }
        if (!(0.0f >= r->stun7C))
            return;
        r->flags04 &= ~0x2000u;
        m1_Signal11FBC0(5, a, 5, 1, 1, 0, 0);
        m1_Signal11FBC0(0xF, a, 5, 1, 1, 0, 0);
        return;
    }
    v = _mm_cvtss_f32(_mm_add_ss(_mm_mul_ss(_mm_load_ss(&m1_frameUnits42C858), _mm_set_ss(-0.12f)),
                                 _mm_load_ss(&q->stun7C)));
    q->stun7C = v;
    if (0.0f > v)
        q->stun7C = 0.0f;
    else if (v > 200.0f)
        q->stun7C = 200.0f;
}
