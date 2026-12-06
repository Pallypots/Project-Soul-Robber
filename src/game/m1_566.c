/* Area m1, file 566: six-step rise sequence, second variant (0x00131E40). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Rise566 {
    uint8_t  unk000[0x0C];
    uint32_t flags0C;            /* +0x00C */
    float    a10[7];             /* +0x010 curve x */
    float    a2C[7];             /* +0x02C curve y */
    float    a48[7];             /* +0x048 curve z */
    float    t64;                /* +0x064 0..1 */
    float    rate68;             /* +0x068 */
    uint8_t  unk06C[0x164 - 0x6C];
    float    v164[3];            /* +0x164 */
    float    f170;               /* +0x170 */
    int32_t  i174, i178;         /* +0x174 */
    float    f17C;               /* +0x17C */
} M1Rise566;
typedef struct M1Ai566 {
    uint8_t    unk000[0x58];
    int32_t    step58;           /* +0x058 */
    uint8_t    unk05C[0x278 - 0x5C];
    M1Rise566 *w278;             /* +0x278 */
} M1Ai566;
typedef struct M1Ob566 {
    uint8_t  unk00[0x30];
    void    *anim30;             /* +0x30 */
    uint8_t  unk34[0x2C];
    float    pos60[3];           /* +0x60 */
} M1Ob566;
typedef struct M1Turn566 { uint8_t unk00[0x10]; float min10, max14, rate18, f1C; } M1Turn566;

extern float m1_frameTime42C858;
int   sub_000833E0(void *anim);
void  sub_00113480(M1Ai566 *a, int k);
int   m1_AiSetState1456E0(M1Ob566 *o, M1Ai566 *a, int s, int f);
void  sub_0001D4E0(M1Ob566 *o);
void  sub_00083420(void *anim, int s, int f);
M1Turn566 *m1_Quest113400(M1Ai566 *a, int k);
int   aab_Rand(void);
void  sub_00131310(int next);
float sub_00062080(const float *curve, float t);

/* 0x00131E40: rise sequence. Step 0 waits for the animation, then steps 1-3
   play states 0x11/0x12 and set a turn limit of +/-10 degrees; step 4 waits
   again and step 5 picks the next state (0x12 one time in eight, else 1).
   During steps 1-4 the rise fraction advances and o follows the curves. */
void sub_00131E40(M1Ob566 *o, M1Ai566 *a)
{
    M1Rise566 *w = a->w278;
    M1Rise566 *r;
    M1Turn566 *q;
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
        r->v164[2] = 0.0f;
        r->v164[1] = 0.0f;
        r->v164[0] = 0.0f;
        r->f170 = 1.0f;
        a->step58++;
        /* fall through */
    case 2:
        if (w->t64 >= 1.0f)
            a->step58++;
        break;
    case 3:
        if (m1_AiSetState1456E0(o, a, 0x12, 0) == 1)
            sub_0001D4E0(o);
        sub_00083420(o->anim30, 0x12, 0);
        r = a->w278;
        r->v164[2] = 0.0f;
        r->v164[1] = 0.0f;
        r->v164[0] = 0.0f;
        r->f170 = 1.0f;
        w->flags0C &= ~2;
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
        w->i174 = w->i178;
        w->f17C = 5.0f;
        sub_00131310((aab_Rand() & 7) ? 1 : 0x12);
        break;
    }
    n = a->step58;
    if (n >= 1 && n <= 4) {
        w->t64 = w->rate68 + w->t64;
        if (w->t64 > 1.0f)
            w->t64 = 1.0f;
        o->pos60[0] = sub_00062080(w->a10, w->t64);
        o->pos60[1] = sub_00062080(w->a2C, w->t64);
        o->pos60[2] = sub_00062080(w->a48, w->t64);
    }
}
