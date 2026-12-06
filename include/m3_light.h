#ifndef M3_LIGHT_H
#define M3_LIGHT_H
#include <stdint.h>

/* Area m3: scene light and the light command parsed from the CODE/PARAM text (0xD5CA0).
   Names inferred. */

/* Eight light parameters (+0x00..+0x0F colour, +0x10..+0x1F second colour). */
typedef union M3W8_23 { uint32_t w[8]; float f[8]; } M3W8_23;

typedef struct M3Lt23 {
    uint32_t f0; uint8_t unk04[8]; int32_t iC; float f10; uint8_t unk14[0x10]; M3W8_23 cur24; uint8_t unk44[0x354];
    float f398; uint8_t unk39C[0x1C]; float f3B8; uint32_t f3BC; float f3C0, f3C4, f3C8, f3CC; M3W8_23 prev3D0; M3W8_23 src3F0; float f410; float f414;
} M3Lt23;

/* Light command (applied by 0xD5B80). */
typedef struct M3LtCmd23 {
    uint8_t unk00[0x10];
    M3W8_23 v10;        /* +0x10 PARAM values */
    int32_t i30;        /* +0x30 1 SHOT, 2 FIX, 4 RELEASE */
    float   f34, f38;   /* +0x34 */
    M3Lt23 *lt3C;       /* +0x3C */
    int32_t i40;        /* +0x40 TOP */
    uint32_t f44;       /* +0x44 bit 0 DISP_OFF */
    float   f48;        /* +0x48 DELAY (blend time) */
} M3LtCmd23;

#endif
