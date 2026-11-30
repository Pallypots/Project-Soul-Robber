/* Area r4e, /GS file 1: brightness gamma ramp (0x001A76A0). Names inferred. */
#include <stdint.h>

/* D3DGAMMARAMP: one 256-entry byte table per colour channel. */
typedef struct R4eGammaRamp {
    uint8_t red[256];
    uint8_t green[256];
    uint8_t blue[256];
} R4eGammaRamp;

void sub_001D2C60(int flags, const R4eGammaRamp *ramp);   /* 0x001D2C60 statically linked D3D SetGammaRamp */

/* 0x001A76A0: build a linear gamma ramp for brightness b (-255..255) and apply it with
   flags 2: positive b lifts the black level to b and keeps white at 255, negative b keeps
   black at 0 and lowers white to 255+b. Same value on all three channels. */
void r4e_SetBrightness(int b)
{
    R4eGammaRamp ramp;
    float volatile base, scale;   /* volatile: the original keeps both in memory for the x87 loop */
    float s;
    int i;
    if (b >= 0) {
        base = (float)b;
        s = (float)(255 - b);
    } else {
        base = 0.0f;
        s = (float)(b + 255);
    }
    scale = s * (1.0f / 255.0f);
    for (i = 0; i < 256; i++) {
        uint8_t v = (uint8_t)(int)((double)i * scale + base);
        ramp.red[i] = v;
        ramp.green[i] = v;
        ramp.blue[i] = v;
    }
    sub_001D2C60(2, &ramp);
}
