/* Area m1, file 659: start an AI effect slot (0x001890F0). Names inferred. */
#include <stdint.h>

typedef struct M1AfW659 { uint8_t unk00[0xDC]; float sc[3]; float scaleE8; } M1AfW659;
typedef struct M1AfN659 { uint8_t unk00[0xC4]; M1AfW659 *wC4; } M1AfN659;
typedef struct M1AfL3_659 { uint8_t unk00[0x84]; M1AfN659 *n84; } M1AfL3_659;
typedef struct M1AfL2_659 { uint8_t unk00[0x84]; M1AfL3_659 *n84; } M1AfL2_659;
typedef struct M1AfL1_659 { uint8_t unk00[0x88]; M1AfL2_659 *n88; } M1AfL1_659;
typedef struct M1AfM659 { uint8_t unk00[0xE8]; float scaleE8; } M1AfM659;
typedef struct M1AfE659 {
    uint8_t     unk00[0x24];
    float      *m24;        /* +0x24 */
    M1AfL1_659 *n28;        /* +0x28 */
} M1AfE659;
typedef struct M1AfSlot659 {   /* 0x4C bytes */
    M1AfE659 *e00;
    int32_t   i04;
    int32_t   kind08;       /* +0x08 */
    uint8_t   unk0C[0x24 - 0x0C];
    float     pos24[4];     /* +0x24 */
    float     v34[4];       /* +0x34 */
    void     *p44;          /* +0x44 */
    float    *p48;          /* +0x48 */
} M1AfSlot659;
typedef struct M1AfTime659 {   /* 0x10 bytes */
    int32_t      used0;
    float        t4;
    void        *owner8;
    M1AfSlot659 *slotC;
} M1AfTime659;
extern M1AfSlot659 m1_aiSlots3FE988[4];          /* 0x003FE988 */
extern M1AfTime659 m1_aiTimes3FEAD0[4];          /* 0x003FEAD0 */
extern void       *m1_scene42C8E4;
M1AfE659 *sub_000ED630(int kind, int id, const float *pos, const float *rot, int n);
void sub_0001EB80(void *p);
void sub_0001E9B0(void *ctx, void *o, int a, int b, int c);
void sub_000F5D40(void *d, const void *s);
void sub_0001EE80(void *o, void (*cb)(void));
void m1_AiFxCb188DD0(void);

/* 0x001890F0: take a free timer, spawn effect 0x27 for a, find its AI slot
   and set it up at pos: kind 0 slots scale the model directly, others hook
   the callback and scale the effect node (base 128). The timer is marked in
   use for owner b and returned (0 when anything is missing). */
M1AfTime659 *m1_AiFxStart1890F0(int a, void *b, const float *pos, float scale)
{
    M1AfTime659 *t;
    M1AfSlot659 *q;
    M1AfE659 *e;
    M1AfW659 *w;
    float *x;
    int i;

    if (b == 0)
        return 0;
    for (i = 0; i < 4; i++)
        if (m1_aiTimes3FEAD0[i].used0 == 0)
            break;
    t = &m1_aiTimes3FEAD0[i];
    if (i >= 4)
        return 0;
    e = sub_000ED630(4, 0x27, 0, 0, a);
    if (e == 0)
        return 0;
    for (i = 0; i < 4; i++)
        if (m1_aiSlots3FE988[i].e00 == e)
            break;
    q = &m1_aiSlots3FE988[i];
    if (i >= 4)
        return 0;
    sub_0001EB80(e);
    sub_0001E9B0(m1_scene42C8E4, e, 6, 5, 0x11);
    q->pos24[0] = 0.0f;
    q->pos24[1] = 0.0f;
    q->pos24[2] = 0.0f;
    q->pos24[3] = 1.0f;
    sub_000F5D40(q->pos24, pos);
    q->v34[0] = 0.0f;
    q->v34[1] = 0.0f;
    q->v34[2] = 0.0f;
    q->v34[3] = 1.0f;
    if (q->kind08 == 0) {
        q->p44 = e->m24;
        ((M1AfM659 *)e->m24)->scaleE8 = scale;
        x = (float *)e->n28;
    } else {
        q->p44 = e->n28;
        sub_0001EE80(e, m1_AiFxCb188DD0);
        w = e->n28->n88->n84->n84->wC4;
        w->sc[2] = 128.0f;
        w->sc[1] = 128.0f;
        w->sc[0] = 128.0f;
        w->scaleE8 = scale;
        q->pos24[1] = 1.0f;
        x = e->m24;
    }
    q->p48 = x;
    for (i = 0; i < 12; i++)
        x[i] = 0.0f;
    t->slotC = q;
    t->owner8 = b;
    t->t4 = 0.0f;
    t->used0 = 1;
    return t;
}
