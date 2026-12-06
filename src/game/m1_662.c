/* Area m1, file 662: run an AI effect script step (0x001892E0). Names inferred. */
#include <stdint.h>

typedef struct M1AsStep662 {   /* 0x10 bytes */
    float   at00;           /* start time */
    float   dur04;          /* seconds */
    float  *pos08;
    int32_t kind0C;         /* 1 grow, 2 hold, 4 end */
} M1AsStep662;
typedef struct M1AsAct662 { uint8_t unk00[0x54]; int32_t mode54; } M1AsAct662;
typedef struct M1AsSlot662 {   /* 0x4C bytes */
    void       *e00;
    M1AsAct662 *act04;
    uint8_t     unk08[8];
    int32_t     mode10;     /* +0x10 */
    float       scale14;    /* +0x14 */
    float       acc18;      /* +0x18 */
    float       vel1C;      /* +0x1C */
    float       frames20;   /* +0x20 */
    float       axis24[3];  /* +0x24 */
    uint8_t     unk30[4];
    float       pos34[4];   /* +0x34 */
    float      *m44;        /* +0x44 */
    float      *p48;        /* +0x48 */
} M1AsSlot662;
typedef struct M1AsTime662 {   /* 0x10 bytes */
    int32_t      used0;
    float        t4;
    M1AsStep662 *step8;
    M1AsSlot662 *slotC;
} M1AsTime662;
extern float m1_fps42C964;
extern float m1_frameRate42C85C;
void sub_000ED780(void *o);
void sub_00113040(void *e, M1AsAct662 *a, int mode);
void sub_000F5D40(void *d, const void *s);
void sub_001AD940(float *m);
void sub_001ADBA0(float *d, const float *s, float k);
void r3_Clear188C80(M1AsTime662 *t);    /* regargs: t=EAX */

/* 0x001892E0: advance timer t (state 2) through its script: when a step
   is due, kind 1 starts the grow (scale 0, accel and speed for the step
   length), kind 2 holds at full scale; both copy the step position and reset
   the effect matrix to the scaled axes. Kind 4 destroys the effect and
   clears the timer; a lost effect or actor clears it at once. */
void m1_AiFxStep1892E0(M1AsTime662 *t)
{
    M1AsSlot662 *q;
    M1AsStep662 *s;
    float *m;
    float d, d2, a;
    int i;
    volatile int three = 3;   /* keeps the axis loops (cl unrolls them) */

    if (t == 0 || t->used0 != 2)
        return;
    q = t->slotC;
    if (q == 0 || q->e00 == 0)
        goto clear;
    if (q->act04 != 0) {
        if (t->t4 >= t->step8->at00) {
            m = q->m44;
            if (t->step8->kind0C == 1) {
                if (q->act04->mode54 != 1) {
                    q->scale14 = 0.0f;
                    d = t->step8->dur04 * m1_fps42C964;
                    q->frames20 = d;
                    d2 = d * 2.0f;
                    a = 2.0f / d2 * 2.0f;
                    q->acc18 = (1.0f - a * d2 * 0.5f) * 8.0f / (d2 * d2);
                    q->vel1C = a;
                    sub_00113040(q->e00, q->act04, 1);
                    q->mode10 = 1;
                    if (t->step8->pos08 != 0)
                        sub_000F5D40(q->pos34, t->step8->pos08);
                    sub_001AD940(m);
                    i = 0;
                    do {
                        sub_001ADBA0(m, m, q->axis24[i] * q->scale14);
                        m += 4;
                    } while (++i < three);
                }
            } else if (t->step8->kind0C == 2 && q->act04->mode54 != 2) {
                sub_00113040(q->e00, q->act04, 2);
                q->mode10 = 2;
                q->scale14 = 1.0f;
                q->frames20 = t->step8->dur04 * m1_fps42C964;
                if (t->step8->pos08 != 0)
                    sub_000F5D40(q->pos34, t->step8->pos08);
                sub_001AD940(m);
                i = 0;
                do {
                    sub_001ADBA0(m, m, q->axis24[i] * q->scale14);
                    m += 4;
                } while (++i < three);
            }
            s = t->step8;
            if (s->kind0C == 4) {
                if (q->e00 != 0)
                    sub_000ED780(q->e00);
                r3_Clear188C80(t);
                return;
            }
            t->step8 = s + 1;
        }
        t->t4 += m1_frameRate42C85C;
        return;
    }
    sub_000ED780(q->e00);
clear:
    t->used0 = 0;
    t->step8 = 0;
    t->slotC = 0;
    t->t4 = 0.0f;
}
