/* Area m1, file 637: bone blend fade cycle (0x000CE020). Names inferred. */
#include <stdint.h>

/* Same record as M1BE250 in m1_250.c, with the fade fields named. */
typedef struct M1BoneFade {
    uint8_t  unk00[0x0C];
    int32_t  state0C;       /* +0x0C */
    uint8_t  unk10[0x0C];
    float    t1C;           /* +0x1C blend amount 0..1 */
    float    rate20;        /* +0x20 */
    float    wait24;        /* +0x24 */
    void    *bones28;       /* +0x28 */
} M1BoneFade;
extern float m1_frameUnits42C858;       /* 0x0042C858 */
/* regargs: list=EAX */
void m1_BonesBlend0CDBE0(void *list, M1BoneFade *e);

/* 0x000CE020: run the fade cycle of e: wait 200 units, blend in at rate 0.25,
   hold 4 units, blend out, and again; each step re-blends the bones.
   regargs: e=EAX. */
void m1_BoneFadeCE020(M1BoneFade *e)
{
    switch (e->state0C) {
    case 0:
        e->t1C = 0.0f;
        e->rate20 = 0.25f;
        e->state0C = 8;
    case 8:
        e->wait24 = 200.0f;
        e->state0C++;
    case 9:
        e->wait24 -= m1_frameUnits42C858;
        if (0.0f > e->wait24)
            e->state0C = 0x10;
        break;
    case 0x10:
        e->t1C = 0.0f;
        e->state0C = 0x11;
    case 0x11:
        e->t1C += e->rate20 * m1_frameUnits42C858;
        if (e->t1C > 1.0f) {
            e->t1C = 1.0f;
            e->state0C = 0x18;
        }
        break;
    case 0x18:
        e->wait24 = 4.0f;
        e->state0C = 0x19;
    case 0x19:
        e->wait24 -= m1_frameUnits42C858;
        if (0.0f > e->wait24)
            e->state0C = 0x20;
        break;
    case 0x20:
        e->t1C = 1.0f;
        e->state0C = 0x21;
    case 0x21:
        e->t1C -= e->rate20 * m1_frameUnits42C858;
        if (0.0f > e->t1C) {
            e->t1C = 0.0f;
            e->state0C = 8;
        }
        break;
    default:
        return;
    }
    m1_BonesBlend0CDBE0(e->bones28, e);
}
