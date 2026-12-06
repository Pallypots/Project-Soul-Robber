/* Area m1, file 565: six-step rise sequence (0x00136950). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Rise565 {
    uint8_t  unk000[8];
    uint32_t flags08;            /* +0x008 */
    float    a0C[7];             /* +0x00C curve x */
    float    a28[7];             /* +0x028 curve y */
    float    a44[7];             /* +0x044 curve z */
    float    t60;                /* +0x060 0..1 */
    float    rate64;             /* +0x064 */
    uint8_t  unk068[0x160 - 0x68];
    float    v160[3];            /* +0x160 */
    float    f16C;               /* +0x16C */
    int32_t  i170, i174;         /* +0x170 */
    float    f178;               /* +0x178 */
} M1Rise565;
typedef struct M1Ai565 {
    uint8_t    unk000[0x58];
    int32_t    step58;           /* +0x058 */
    uint8_t    unk05C[0x278 - 0x5C];
    M1Rise565 *w278;             /* +0x278 */
} M1Ai565;
typedef struct M1Ob565 {
    uint8_t  unk00[0x30];
    void    *anim30;             /* +0x30 */
    uint8_t  unk34[0x2C];
    float    pos60[3];           /* +0x60 */
} M1Ob565;
typedef struct M1Turn565 { uint8_t unk00[0x10]; float min10, max14, rate18, f1C; } M1Turn565;

extern float m1_frameTime42C858;
int   sub_000833E0(void *anim);
void  sub_00113480(M1Ai565 *a, int k);
int   m1_AiSetState1456E0(M1Ob565 *o, M1Ai565 *a, int s, int f);
void  sub_0001D4E0(M1Ob565 *o);
void  sub_00083420(void *anim, int s, int f);
M1Turn565 *m1_Quest113400(M1Ai565 *a, int k);
int   aab_Rand(void);
void  r3_SetStateB2(int s);
float sub_00062080(const float *curve, float t);

/* 0x00136950: rise sequence. Step 0 waits for the animation, then steps 1-3
   play states 0x11/0x12 and set a turn limit of +/-10 degrees; step 4 waits
   again and step 5 picks the next state (12 one time in eight, else 3).
   During steps 1-4 the rise fraction advances and o follows the curves. */
void sub_00136950(M1Ob565 *o, M1Ai565 *a)
{
    M1Rise565 *w = a->w278;
    M1Rise565 *r;
    M1Turn565 *q;
    float t;
    volatile int n;              /* keeps the signed 1..4 range test */

    switch (a->step58) {
    case 0:
        if (sub_000833E0(o->anim30)) {
            sub_00113480(a, 1);
            a->step58++;
        }
        break;
    case 1:
        if (m1_AiSetState1456E0(o, a, 0x11, 0) == 1)
            sub_0001D4E0(o);
        r = a->w278;
        r->v160[2] = 0.0f;
        r->v160[1] = 0.0f;
        r->v160[0] = 0.0f;
        r->f16C = 1.0f;
        a->step58++;
        /* fall through */
    case 2:
        if (w->t60 >= 1.0f)
            a->step58++;
        break;
    case 3:
        if (m1_AiSetState1456E0(o, a, 0x12, 0) == 1)
            sub_0001D4E0(o);
        sub_00083420(o->anim30, 0x12, 0);
        r = a->w278;
        r->v160[2] = 0.0f;
        r->v160[1] = 0.0f;
        r->v160[0] = 0.0f;
        r->f16C = 1.0f;
        w->flags08 &= ~2;
        t = m1_frameTime42C858 * 0.15707964f;
        q = m1_Quest113400(a, 1);
        q->min10 = 0.17453294f;
        q->max14 = -0.17453294f;
        if (t != -1.0f)
            q->rate18 = t;
        q->f1C = 0.0f;
        a->step58++;
        break;
    case 4:
        if (sub_000833E0(o->anim30))
            a->step58++;
        break;
    case 5:
        w->i170 = w->i174;
        w->f178 = 5.0f;
        r3_SetStateB2((aab_Rand() & 7) ? 3 : 12);
        break;
    }
    n = a->step58;
    if (n >= 1 && n <= 4) {
        w->t60 = w->rate64 + w->t60;
        if (w->t60 > 1.0f)
            w->t60 = 1.0f;
        o->pos60[0] = sub_00062080(w->a0C, w->t60);
        o->pos60[1] = sub_00062080(w->a28, w->t60);
        o->pos60[2] = sub_00062080(w->a44, w->t60);
    }
}
