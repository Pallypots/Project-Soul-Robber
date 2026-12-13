/* Area m1, file 690: attach a slot's effect. Names inferred. */
#include <stdint.h>

typedef struct M1Fx690 { uint8_t unk00[0x20]; uint8_t *mdl20; uint8_t unk24[0x18]; struct M1Fx690 *next3C;
    uint8_t unk40[0x20]; float pos60; float t64; } M1Fx690;
typedef struct M1Slot690 {      /* 40-byte slot record */
    M1Fx690 *fx;                /* +0x00 effect chain */
    int32_t  rec;               /* +0x04 */
    uint8_t  unk08[0x10];
    float    t;                 /* +0x18 */
    uint8_t  unk1C[0x0C];
} M1Slot690;
typedef struct M1Own690 { uint8_t unk00[0x86C]; M1Slot690 slot[1]; } M1Own690;
typedef struct M1Scene690 { uint8_t unk00[0x1E8]; void *p1E8; } M1Scene690;
extern M1Scene690 *m1_scene42C8E4;
extern void *m1_flag3F1B20;
extern float m1_fxTimeAdd317D7C;
extern float m1_fxOfs317D80[4];
extern float m1_fxB317D90[4];
extern float m1_fxA317DA0[4];
int   sub_000E2420(void *s);
void *sub_0001D080(void *list, int32_t a, int32_t b);
void *m1_AiFxStart1890F0(int a, const float *p, const float *q, float r);
void  sub_00188C00(void *fx, void *pos);
void  sub_0001D7F0(void *fx, int a, int b);
void  sub_000F5D40(void *d, const void *s);

/* 0x000E4690: if slot i of s holds an effect chain: look up its record
   (type 3, the owner's code), start the shared effect (stored at
   0x003F1B20) on the first effect's position with timer t884 + 24, select
   resource chain 0 of the first effect, then copy the offset vector into
   every effect's model (+0xD0). */
void m1_SlotFxAttachE4690(M1Own690 *s, int i)
{
    M1Slot690 *sl = &s->slot[i];
    M1Fx690 *fx = sl->fx;
    M1Fx690 *c;
    if (fx == 0)
        return;
    s->slot[i].rec = (int32_t)sub_0001D080(m1_scene42C8E4->p1E8, 3, sub_000E2420(s));
    fx->t64 = sl->t;
    m1_flag3F1B20 = m1_AiFxStart1890F0(1, m1_fxA317DA0, m1_fxB317D90, 118.0f);
    sub_00188C00(m1_flag3F1B20, &fx->pos60);
    fx->t64 = sl->t + m1_fxTimeAdd317D7C;
    c = sl->fx;
    if (c)
        sub_0001D7F0(c, 0, 1);
    do {
        sub_000F5D40(fx->mdl20 + 0xD0, m1_fxOfs317D80);
        fx = fx->next3C;
    } while (fx);
}
