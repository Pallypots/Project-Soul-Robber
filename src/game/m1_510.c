/* Area m1, group 510: enemy per-frame update (0x00119B20). Names inferred. */
#include <stdint.h>

typedef struct M1Ref510 { uint8_t unk00[0x60]; float pos60[4]; } M1Ref510;
typedef struct M1Work510 {
    uint8_t  unk00[4];
    uint32_t flags04;         /* +0x04 */
    void    *snd08;           /* +0x08 3D sound voice */
    float    v0C[4];          /* +0x0C */
    uint8_t  unk1C[0x30 - 0x1C];
    float    fall30;          /* +0x30 */
    uint8_t  unk34[0x48 - 0x34];
    float    t48;             /* +0x48 */
    float    t4C;             /* +0x4C */
    int32_t  max50;           /* +0x50 */
} M1Work510;
typedef struct M1Act510 {
    uint8_t  unk00[0xF8];
    int32_t  targetF8;        /* +0xF8 1: follow ref104, 2: fixed point pos104 */
    uint8_t  unkFC[0x104 - 0xFC];
    union { M1Ref510 *ref104; float pos104[4]; }; /* +0x104 */
    uint8_t  unk114[0x278 - 0x114];
    M1Work510 *work278;       /* +0x278 */
} M1Act510;
typedef struct M1Obj510 {
    uint8_t  unk00[0x20];
    float   *mtx20;           /* +0x20 */
    uint8_t  unk24[0x60 - 0x24];
    float    pos60[4];        /* +0x60 */
    uint8_t  unk70[0x128 - 0x70];
    uint8_t  flags128;        /* +0x128 */
} M1Obj510;

extern float m1_frameRate42C85C;     /* 0x0042C85C */
void m1_Upright145F70(float *d, const float *s);
void sub_00166200(void *v, const float *p, int slot);
void sub_00166750(void *v);
void sub_00166260(void *v, float *out, int slot);
int  sub_001662C0(void *v, uint32_t mask);
void sub_00114E90(M1Obj510 *o);       /* regarg ESI */
int  sub_001153A0(void);
void m1_Summon1199C0(M1Obj510 *o, M1Act510 *a);
void sub_00115440(M1Act510 *a);       /* regarg EAX */

/* 0x00119B20: keep the frame upright, place the 3D voice at the target and
   at the body, read its velocity, track the 0x10000 flag, update shapes,
   apply gravity (294 * dt^2, accumulated unless flagged 0x18) when not
   resting, run down the two timers, summon more while under max50, then
   refresh the free slots. */
void m1_EnemyTick119B20(M1Obj510 *o, M1Act510 *a)
{
    M1Work510 *w = a->work278;
    uint32_t fl;
    volatile uint32_t vfl;   /* keeps the two bit tests apart */
    float g, t;
    m1_Upright145F70(o->mtx20, o->mtx20);
    w->flags04 &= ~0x80u;
    if (a->targetF8 == 1)
        sub_00166200(w->snd08, a->ref104->pos60, 0);
    else if (a->targetF8 == 2)
        sub_00166200(w->snd08, a->pos104, 0);
    sub_00166200(w->snd08, o->pos60, 2);
    sub_00166750(w->snd08);
    sub_00166260(w->snd08, w->v0C, 1);
    if (sub_001662C0(w->snd08, 0x10000) == 1)
        w->flags04 |= 0x40000;
    else
        w->flags04 &= ~0x40000u;
    sub_00114E90(o);
    fl = w->flags04;
    if (!(fl & 1)) {
        if (fl & 2) {
            w->flags04 = fl & ~2u;
        } else {
            g = m1_frameRate42C85C;
            t = g * g * 294.0f;
            if (!(o->flags128 & 0x18)) t += w->fall30;
            w->fall30 = t;
        }
    }
    w->t48 -= m1_frameRate42C85C;
    if (0.0f > w->t48) w->t48 = 0.0f;
    w->t4C -= m1_frameRate42C85C;
    if (0.0f > w->t4C) {
        w->t4C = 0.0f;
        w->flags04 &= ~0x80000u;
    }
    vfl = w->flags04;
    if (!(vfl & 0x10) && !(vfl & 0x100) && sub_001153A0() < w->max50)
        m1_Summon1199C0(o, a);
    sub_00115440(a);
}
