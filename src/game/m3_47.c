/* Area m3: light effect slot spawn (0x000E43D0). Names inferred. */
#include <stdint.h>

typedef union M3Vec47 { float f[4]; int32_t i[4]; } M3Vec47;
typedef struct M3Body47 { uint8_t unk00[0x30]; float pos30[4]; } M3Body47;
typedef struct M3Fx47 {
    uint8_t   unk00[0x20];
    M3Body47 *body20;         /* +0x20 */
    uint8_t   unk24[0x54 - 0x24];
    float     ang54;          /* +0x54 */
    uint8_t   unk58[8];
    float     pos60[4];       /* +0x60 */
    uint8_t   unk70[0x150 - 0x70];
} M3Fx47;
typedef struct M3Pool47 { uint8_t unk00[8]; M3Fx47 *objs8; } M3Pool47;
typedef struct M3Slot47 {
    M3Fx47  *fx;              /* +0x00 (owner +0x86C) */
    void    *rec;             /* +0x04 */
    float    col[4];          /* +0x08 */
    int32_t  id;              /* +0x18 */
    uint8_t  unk1C[0x28 - 0x1C];
} M3Slot47;
typedef struct M3Own47 {
    uint8_t   unk000[0x864];
    M3Pool47 *pool864;        /* +0x864 */
    void     *src868;         /* +0x868 */
    M3Slot47  slot[1];        /* +0x86C, 0x28 bytes each */
} M3Own47;
typedef struct M3Ctx47 { uint8_t unk00[0x1E8]; void *recs1E8; } M3Ctx47;
extern M3Ctx47 *m1_scene42C8E4;        /* 0x0042C8E4 */
extern float    m3_defCol317D18[][4];  /* 0x00317D18 default colour per slot */
void  sub_00022380(M3Fx47 *o, void *src, M3Ctx47 *scene);
void  sub_0001E9B0(M3Ctx47 *scene, M3Fx47 *o, int32_t set, int32_t a, int32_t b);
void  sub_0001EBF0(M3Fx47 *o, int32_t z);
void  sub_000F5D40(void *dst, const void *src);
int   sub_000E2420(M3Own47 *o);
void *sub_0001D080(void *recs, int32_t kind, int32_t id);
void  sub_000E1FD0(M3Own47 *o, int i, float *col);
void  sub_000E1F60(M3Own47 *o, int i, int32_t st);

/* 0x000E43D0: return the effect in o's light slot i, creating it first if
   needed: take pool object i, attach it, place it (and its body) at pos,
   face it 180 degrees, remember pos's second word as the slot id, look up
   its record, set the colour (col, or slot i's default) and start it. */
M3Fx47 *sub_000E43D0(M3Own47 *o, int i, M3Vec47 *pos, float *col)
{
    M3Slot47 *s = &o->slot[i];
    M3Fx47 *fx;
    volatile int v;           /* keeps the orig's (i*5 + 0x10E)*8 slot address */

    if (s->fx != 0)
        return s->fx;
    fx = &o->pool864->objs8[i];
    if (fx == 0)
        for (;;);
    sub_00022380(fx, o->src868, m1_scene42C8E4);
    sub_0001E9B0(m1_scene42C8E4, fx, 8, 5, 0x11);
    sub_0001EBF0(fx, 0);
    sub_000F5D40(fx->pos60, pos);
    sub_000F5D40(fx->body20->pos30, pos);
    fx->ang54 = 3.141593f;
    s->id = pos->i[1];
    s->fx = fx;
    v = i * 5;
    v = v + 0x10E;
    *(void **)((uint8_t *)o + v * 8) = sub_0001D080(m1_scene42C8E4->recs1E8, 3, sub_000E2420(o));
    sub_000F5D40(s->col, col != 0 ? col : m3_defCol317D18[i]);
    sub_000E1FD0(o, i, s->col);
    sub_000E1F60(o, i, 5);
    return fx;
}
