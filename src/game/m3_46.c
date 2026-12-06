/* Area m3, file 46: effect pool arm (0x000C7CC0). Names inferred. */
#include <stdint.h>

typedef struct M3Body46 { uint8_t unk00[0x60]; float pos60[4]; } M3Body46;
typedef struct M3Owner46 {
    uint8_t   unk000[0xEC];
    uint8_t   bEC;            /* bit 6: big */
    uint8_t   unkED[0xFD8 - 0xED];
    M3Body46 *bodyFD8;        /* +0xFD8 */
} M3Owner46;
typedef struct M3PC46 { uint32_t f0; float f4, f8; int fC, f10; float f14; float v18[4]; float v28[4]; float s38[4]; float z48[4]; void *p58; } M3PC46;
extern M3PC46 m3_fxPool41CD40[4];      /* 0x0041CD40 */
void sub_000F5D40(void *dst, const void *src);

/* 0x000C7CC0: reset all 4 records of the effect pool at 0x41CD40, mark them
   for spawning (bit 31) with their index, place them at o's body and use
   size 0x10 when o is big (flag 0x40). The walk pointer is biased to +8 as
   in the orig. */
void m3_FxPoolArmC7CC0(M3Owner46 *o)
{
    uint8_t *q;
    int i = 0;

    for (q = (uint8_t *)&m3_fxPool41CD40[0] + 8; (int32_t)q < (int32_t)((uint8_t *)&m3_fxPool41CD40[4] + 8); q += sizeof(M3PC46), i++) {
        uint8_t *volatile vq = q;
        M3PC46 *e = (M3PC46 *)(vq - 8);
        e->f4 = 0.0f; e->f8 = 0.0f;
        e->v18[2] = 0.0f; e->v18[1] = 0.0f; e->v18[0] = 0.0f;
        e->v28[2] = 0.0f; e->v28[1] = 0.0f; e->v28[0] = 0.0f;
        e->z48[3] = 0.0f; e->z48[2] = 0.0f; e->z48[1] = 0.0f; e->z48[0] = 0.0f;
        e->f10 = 0;
        e->s38[3] = 0.01f; e->s38[2] = 0.01f; e->s38[1] = 0.01f; e->s38[0] = 0.01f;
        e->v28[3] = 1.0f; e->v18[3] = 1.0f;
        e->p58 = 0;
        e->f0 = 0x80000000u;
        e->fC = i;
        sub_000F5D40(e->v18, o->bodyFD8->pos60);
        if (o->bEC & 0x40)
            e->f10 = 0x10;
    }
}
