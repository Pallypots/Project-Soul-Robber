/* Area m1, group 511: idle bone sway (0x000CE1C0). Names inferred. */
#include <stdint.h>

typedef struct M1Sway511 {
    uint8_t unk00[0xC];
    int32_t state0C;          /* +0x0C */
    int32_t rounds10;         /* +0x10 */
    float   speed14;          /* +0x14 */
    float   weight18;         /* +0x18 */
    float   t1C;              /* +0x1C blend 0..1 */
    float   rate20;           /* +0x20 */
    float   timer24;          /* +0x24 */
    void   *list28;           /* +0x28 bone list */
    void   *other2C;          /* +0x2C */
} M1Sway511;

extern float m1_frameUnits42C858;     /* 0x0042C858 */
int  sub_001C7EE1(void);              /* rand */
void m1_BonesBlend0CDD30(void *list, M1Sway511 *e, void *other, float w);  /* regarg list=EAX */
void m1_BonesBlend0CDEC0(void *list, M1Sway511 *e, void *other);           /* regarg list=EAX */

/* 0x000CE1C0: idle sway. 8..0x21 blend the bones in and out with a 4 s
   hold at each end (weight 1.0, or 0.8 two times in three); after two
   rounds, half the time 0x30..0x32 blend toward the shared pose instead,
   holding 4-21 s. regarg e=ESI */
void m1_SwayStep0CE1C0(M1Sway511 *e)
{
    /* one volatile copy per call site keeps cl from tail-merging the four
       identical 0xCDD30 calls (and the three 0xCDEC0 calls) into one (batch 15 precedent) */
    M1Sway511 *volatile e1 = e, *volatile e2 = e, *volatile e3 = e;
    switch (e->state0C) {
    case 0:
        e->t1C = 0.0f;
        e->state0C = 8;
    case 8:
        e->timer24 = 4.0f;
        if (e->rounds10 >= 2 && !(sub_001C7EE1() & 1)) {
            e->state0C = 0x30;
            return;
        }
        e->weight18 = 1.0f;
        if (sub_001C7EE1() % 3) e->weight18 = 0.8f;
        e->state0C++;
    case 9:
        e->timer24 = e->timer24 - m1_frameUnits42C858;
        if (0.0f > e->timer24) e->state0C = 0x10;
        m1_BonesBlend0CDD30(e->list28, e, e->other2C, e->weight18);
        return;
    case 0x10:
        e->t1C = 0.0f;
        e->state0C = 0x11;
    case 0x11:
        e->t1C = e->rate20 * e->speed14 * m1_frameUnits42C858 + e->t1C;
        if (e->t1C > 1.0f) {
            e->t1C = 1.0f;
            e->state0C = 0x18;
        }
        m1_BonesBlend0CDD30(e1->list28, e1, e1->other2C, e1->weight18);
        return;
    case 0x18:
        e->timer24 = 4.0f;
        e->state0C = 0x19;
    case 0x19:
        e->timer24 = e->timer24 - m1_frameUnits42C858;
        if (0.0f > e->timer24) e->state0C = 0x20;
        m1_BonesBlend0CDD30(e2->list28, e2, e2->other2C, e2->weight18);
        return;
    case 0x20:
        e->t1C = 1.0f;
        e->state0C = 0x21;
    case 0x21:
        e->t1C = e->t1C - e->rate20 * e->speed14 * m1_frameUnits42C858;
        if (0.0f > e->t1C) {
            e->rounds10++;
            e->t1C = 0.0f;
            e->state0C = 8;
        }
        m1_BonesBlend0CDD30(e3->list28, e3, e3->other2C, e3->weight18);
        return;
    case 0x30:
        if ((e->t1C = (float)(e->rate20 * 0.5 * m1_frameUnits42C858 + e->t1C)) > 1.0f) {
            e->state0C++;
            e->timer24 = (float)(sub_001C7EE1() % 18) + e->timer24;
            e->t1C = 1.0f;
        }
        m1_BonesBlend0CDEC0(e->list28, e, e->other2C);
        return;
    case 0x31:
        e->timer24 = e->timer24 - m1_frameUnits42C858;
        if (0.0f > e->timer24) e->state0C = 0x32;
        m1_BonesBlend0CDEC0(e1->list28, e1, e1->other2C);
        return;
    case 0x32:
        e->t1C = e->t1C - e->rate20 * m1_frameUnits42C858;
        if (0.0f > e->t1C) {
            e->t1C = 0.0f;
            e->state0C = 0x10;
            e->rounds10 = 0;
        }
        m1_BonesBlend0CDEC0(e2->list28, e2, e2->other2C);
        return;
    }
}
