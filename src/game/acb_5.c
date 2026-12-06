/* Area acb, file 5: boss takes a hit (0x000F4B40). Names inferred. */
#include <stdint.h>

typedef struct AcbBody5 { uint8_t unk00[0x10]; uint32_t flags10; uint8_t unk14[0x1C]; void *anim30; } AcbBody5;
typedef struct AcbMgr5 {
    uint8_t   unk00[0x54];
    float     hp54;           /* +0x54 */
    float     max58;          /* +0x58 */
    uint8_t   unk5C[0x8C - 0x5C];
    AcbBody5 *sub8C;          /* +0x8C */
    uint8_t   unk90[4];
    void     *fx94;           /* +0x94 */
    int16_t   w98;            /* +0x98 */
    uint8_t   unk9A[0x100 - 0x9A];
    int32_t   v100;           /* +0x100 */
    int32_t   v104;           /* +0x104 hits taken: 0, 1, 2 */
} AcbMgr5;

extern AcbMgr5 *g_acb_bossMgr;       /* 0x003F610C */
extern uint8_t  g_stats[];           /* 0x0041FEC0 */
extern float    m1_frameTime42C858;  /* 0x0042C858 */
void  sub_000F3C40(AcbBody5 *b);
void  sub_000F3BF0(AcbBody5 *b, float k, int32_t f);
float sub_000F3C70(AcbBody5 *b);
void  sub_000253D0(int kind, int amount);
void  sub_000832D0(void *anim, int32_t id);
void  sub_00192380(int32_t slot, int32_t id);
void  sub_00033A70(void *fx);
void  sub_000CFF90(void *stats, int32_t n, float t);
void  sub_000E63A0(int32_t mode);
void  sub_000414A0(int32_t n);

/* 0x000F4B40: body o of boss h is hit: flash it (half strength before the
   first hit), take the pending damage off h's health (not below 0), score
   it, switch to the hurt pose (motion 0x18 on the body and both slots),
   drop the effect, and on the second hit start the 36000-frame timer and
   mode 6. Counts the hit (0 -> 1 -> 2) and calls 0x414A0(1). */
void acb_BossHitF4B40(AcbBody5 *o, AcbMgr5 *h)
{
    AcbMgr5 *m = g_acb_bossMgr;
    AcbMgr5 *p;
    AcbBody5 *b;
    int dmg;

    sub_000F3C40(o);
    if (m->v104 == 0)
        sub_000F3BF0(o, h->max58 * 0.5f, 1);
    else
        sub_000F3BF0(o, h->max58, 1);
    dmg = (int)sub_000F3C70(o);
    sub_000253D0(2, dmg);
    h->hp54 -= (float)dmg;
    if (0.0f > h->hp54)
        h->hp54 = 0.0f;
    m->v100 = 5;
    m->w98 = 0;
    p = g_acb_bossMgr;
    if (p == 0)
        for (;;);
    b = p->sub8C;
    if (b == 0)
        for (;;);
    sub_000832D0(b->anim30, 0x18);
    sub_00192380(0, 0x18);
    sub_00192380(1, 0x18);
    if (m->fx94 != 0) {
        sub_00033A70(m->fx94);
        m->fx94 = 0;
    }
    if (m->v104 == 1) {
        o->flags10 |= 0x4D;
        sub_000CFF90(g_stats, 1, 36000.0f / m1_frameTime42C858);
        sub_000E63A0(6);
    }
    p = g_acb_bossMgr;
    if (p->v104 == 0) {
        p->v104 = 1;
        sub_000414A0(1);
        return;
    }
    if (p->v104 == 1)
        p->v104 = 2;
    sub_000414A0(1);
}
