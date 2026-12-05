/* Area r4e, /GS file 2: default gamma ramp (0x001A72C0). Names inferred. */
#include <math.h>
#include "oogie.h"
#pragma fenv_access(on)

typedef struct R4eGammaRamp2 {
    uint8_t ch[3][256];        /* red, green, blue */
} R4eGammaRamp2;

void sub_001D2C60(int flags, const R4eGammaRamp2 *ramp);   /* D3D SetGammaRamp */

/* 0x001A72C0: build the default ramp (contrast 1.28 around mid grey, black lift 0.1),
   clamp each channel to 0..1, apply the gamma exponent and set it immediately under
   the render lock. */
void r4e_SetGammaDefault(void)
{
    R4eGammaRamp2 ramp;
    uint8_t *ch[3];
    float c[3];
    uint32_t i;
    uint32_t k;
    ch[0] = ramp.ch[0];
    ch[1] = ramp.ch[1];
    ch[2] = ramp.ch[2];
    for (i = 0; i < 256; i++) {
        float v = (((float)i * 0.003921569f + 0.1f) - 0.5f) * 1.28f + 0.5f;
        c[0] = v;
        c[1] = v;
        c[2] = v;
        for (k = 0; k < 3; k++) {
            if (0.0f > c[k])
                c[k] = 0.0f;
            if (c[k] > 1.0f)
                c[k] = 1.0f;
            ch[k][i] = (uint8_t)(int)(pow(c[k], 1.0) * 255.0f + 0.5f);
        }
    }
    RtlEnterCriticalSection(g_renderLock);
    sub_001D2C60(1, &ramp);
    RtlLeaveCriticalSection(g_renderLock);
}
