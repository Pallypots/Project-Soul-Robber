/* Area a1b, file 7: timed step through a list of 0xB0-byte entries (0x00017E80). Names inferred. */
#include <stdint.h>

typedef struct A1bEnt7 { uint32_t flags; uint8_t unk04[0xB0 - 4]; } A1bEnt7;   /* bit 1 busy, bit 3 done */
typedef struct A1bStep7 { uint32_t unk0; uint32_t wait4; } A1bStep7;          /* 8-byte script step */
typedef struct A1bSeq7 {
    A1bEnt7  *ents00;          /* +0x00 */
    uint32_t  count04;         /* +0x04 */
    uint8_t   unk08[0x34 - 8];
    float     t34;             /* +0x34 time in the current step */
    uint8_t   unk38[4];
    A1bStep7 *prev3C;          /* +0x3C */
    A1bStep7 *step40;          /* +0x40 current step */
} A1bSeq7;

int  sub_0019BE60(int k);
void a60_StepByFrame(float *t, int n);

/* 0x17E80: advance the timer unless key 0x8000 is held (paused). A step
   with a wait of 0 lasts until no entry is busy without being done; a
   timed step lasts until the timer reaches its wait. Then every entry is
   reset to state 1, the timer cleared and the next step taken. */
void a1b_SeqTick17E80(A1bSeq7 *q)
{
    A1bStep7 *st = q->step40;
    float w;
    uint32_t i;

    if (!sub_0019BE60(0x8000))
        a60_StepByFrame(&q->t34, 1);
    w = (float)st->wait4;
    if (w == 0.0f) {
        A1bEnt7 *e = q->ents00;
        for (i = 0; i < q->count04; i++, e++) {
            uint32_t volatile f = e->flags;   /* tested twice, not merged into one mask */
            if (f & 2) {
                if ((f & 8) == 0)
                    return;
            }
        }
    } else if (!(q->t34 >= w))
        return;
    for (i = 0; i < q->count04; i++)
        q->ents00[i].flags = 1;
    q->t34 = 0.0f;
    q->step40++;
    q->prev3C = q->step40;
}
