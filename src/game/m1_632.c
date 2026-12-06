/* Area m1, file 632: paired throw sequence (0x00182310). Names inferred. */
#include <stdint.h>

typedef struct M1Obj632 { uint8_t unk00[0x30]; void *anim30; } M1Obj632;
typedef struct M1Seq632 {
    uint8_t   unk00[4];
    M1Obj632 *other4;         /* +0x04 partner */
    uint8_t   unk08[4];
    uint32_t  flagsC;         /* bit 0: left-handed pose */
    uint16_t  step10;         /* +0x10 */
} M1Seq632;
typedef struct M1Ai632 { uint8_t unk00[0x278]; M1Seq632 *seq278; } M1Ai632;
void m2_AnimSet832D0(void *anim, int32_t id);
int  sub_000F5D00(M1Obj632 *o);
void m1_AiGoto113040(M1Obj632 *o, M1Ai632 *a, int32_t st);

/* 0x00182310: step the paired sequence of o and its partner: start the
   throw pose (6 or 7) with the partner's pose 2, wait for the partner, then
   for o (pose 2), then play pose 3 on both and return o's AI to state 0. */
void m1_PairThrow182310(M1Obj632 *o, M1Ai632 *a)
{
    M1Seq632 *s = a->seq278;
    M1Obj632 *p = s->other4;
    volatile int six = 6;     /* keeps both pose constants (cl if-converts 6/7) */

    switch (s->step10) {
    case 0:
        m2_AnimSet832D0(o->anim30, (s->flagsC & 1) ? six : 7);
        m2_AnimSet832D0(p->anim30, 2);
        s->step10++;
        return;
    case 1:
        if (sub_000F5D00(p))
            s->step10++;
        return;
    case 2:
        if (sub_000F5D00(o)) {
            m2_AnimSet832D0(o->anim30, 2);
            s->step10++;
        }
        return;
    case 3:
        if (sub_000F5D00(o)) {
            m2_AnimSet832D0(o->anim30, 3);
            m2_AnimSet832D0(p->anim30, 3);
            m1_AiGoto113040(o, a, 0);
        }
        return;
    }
}
