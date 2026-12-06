/* Area m3, file 45: effect pool release (0x000C9310). Names inferred. */
#include <stdint.h>

typedef struct M3Fx45 { uint8_t unk00[0xC]; uint32_t flagsC; } M3Fx45;
typedef struct M3PC45 { uint32_t f0; float f4, f8; int fC, f10; float f14; float v18[4]; float v28[4]; float s38[4]; float z48[4]; M3Fx45 *p58; } M3PC45;
extern M3PC45 m3_fxPool41CD40[4];      /* 0x0041CD40 */
void sub_0001EB80(M3Fx45 *o);

/* 0x000C9310: release every live record of the effect pool at 0x41CD40
   (detach its effect object) and reset it to defaults (scale 0.01, w 1);
   same reset as 0xC93D0. The walk pointer is biased to +8 as in the orig. */
void m3_FxPoolFreeC9310(void)
{
    uint8_t *q;
    for (q = (uint8_t *)&m3_fxPool41CD40[0] + 8; (int32_t)q < (int32_t)((uint8_t *)&m3_fxPool41CD40[4] + 8); q += sizeof(M3PC45)) {
        uint8_t *volatile vq = q;
        M3PC45 *e = (M3PC45 *)(vq - 8);
        if (!(e->f0 & 1))
            continue;
        e->p58->flagsC &= ~1u;
        sub_0001EB80(e->p58);
        e->f4 = 0.0f; e->f8 = 0.0f;
        e->v18[2] = 0.0f; e->v18[1] = 0.0f; e->v18[0] = 0.0f;
        e->v28[2] = 0.0f; e->v28[1] = 0.0f; e->v28[0] = 0.0f;
        e->z48[3] = 0.0f; e->z48[2] = 0.0f; e->z48[1] = 0.0f; e->z48[0] = 0.0f;
        e->f0 = 0;
        e->fC = 0; e->f10 = 0;
        e->s38[3] = 0.01f; e->s38[2] = 0.01f; e->s38[1] = 0.01f; e->s38[0] = 0.01f;
        e->v28[3] = 1.0f; e->v18[3] = 1.0f;
        e->p58 = 0;
    }
}
