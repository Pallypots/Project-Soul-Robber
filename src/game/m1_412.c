/* Area m1, file 412: shaking enemy per-frame tick. Names inferred. */
#include "m1_enemy.h"
#include "m1_shake.h"

extern float m1_frameRate42C85C;
extern const int32_t m1_shakePart27A78C[];
extern int32_t m1_stage3FE064;
extern float m1_markSize3FE09C[];
extern float m1_markSize3FE0B4;
/* 0x17F990 takes the state in ESI; written as an ordinary parameter. */
void m1_Shake17F990(M1ShakeState *s);
void a3c_ListIdleB(int32_t h);                       /* 0x00033A40 release an effect */
void *aa0_GetSlotObj(int k);                         /* 0x000A42A0 */
uint8_t *r1b_PartItemChecked(void *o, int part);     /* 0x0001D0F0 */
void sub_000F5D40(void *d, const void *s);
void r1h_MarkAdd(float *pos, float y, int a, int b);  /* 0x000264F0 */

/* 0x1806E0: shake, count the effect time down (releasing the effect at 0) and the other two
   timers; follow slot object 0x15's part for this kind; add a ground mark sized for the
   stage when marking. */
void m1_ShakeTick1806E0(M1Actor *o, M1EnemyAi *e)
{
    M1ShakeState *s = (M1ShakeState *)e->st;
    void *p;
    m1_Shake17F990(s);
    if (s->fxTime > 0.0f) {
        s->fxTime -= m1_frameRate42C85C;
    } else if (s->fx) {
        a3c_ListIdleB(s->fx);
        s->fx = 0;
    }
    if (s->t20 > 0.0f)
        s->t20 -= m1_frameRate42C85C;
    if (s->shakeTime > 0.0f)
        s->shakeTime -= m1_frameRate42C85C;
    p = aa0_GetSlotObj(0x15);
    if (p)
        sub_000F5D40(o->pos, r1b_PartItemChecked(p, m1_shakePart27A78C[s->kind]) + 0x70);
    if (s->marking)
        r1h_MarkAdd(o->pos, -30.0f, (int)(double)m1_markSize3FE0B4, (int)(double)m1_markSize3FE09C[m1_stage3FE064]);
}
