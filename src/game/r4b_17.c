/* Area r4b, file 17: texture register setup over mip levels (0x001B9EC0). Names inferred. */
#include <stdint.h>

/* GS TEX0 register layout used for v28 (bitfields on a 64-bit word). */
typedef struct R4bTex0_17 {
    uint64_t tbp0 : 14;     /* base block */
    uint64_t tbw  : 6;      /* buffer width */
    uint64_t psm  : 6;      /* pixel format */
    uint64_t tw   : 4;      /* log2 width */
    uint64_t th   : 4;      /* log2 height */
    uint64_t rest : 30;
} R4bTex0_17;
/* Per-file view of R4bTexEnt (r4b.h). */
typedef struct R4bTexEnt17 {
    uint8_t    unk00[0x1C];
    uint16_t   blocks1C;    /* +0x1C */
    uint8_t    unk1E[0x28 - 0x1E];
    R4bTex0_17 tex0_28;     /* +0x28 */
    uint8_t    v30[8];
    uint8_t    v38[8];      /* +0x38 */
    uint8_t    v40[0x10];   /* +0x40 */
} R4bTexEnt17;
typedef struct R4bImg17 {
    uint8_t  unk00[0x0C];
    uint16_t w0C;           /* +0x0C */
    uint8_t  unk0E[2];
    uint16_t h10;           /* +0x10 */
    uint8_t  unk12[0x1C - 0x12];
    uint32_t levels1C;      /* +0x1C */
} R4bImg17;

/* Register inputs (AX/DX/ECX, EDX/ECX/EAX) written as ordinary parameters. */
void sub_001B9510(int w, int h, int fmt, int *blocks, uint8_t *tbw);
void sub_001B9750(void *mip40, int level, void *mip38, int tbw, int base);

/* 0x1B9EC0: lay out the mip levels of image img for texture entry e (ESI
   input, written as a parameter) from block base: level 0 goes into the TEX0
   register (base, width, format 0, log sizes 1), later levels into the
   MIPTBP registers. Stores the total block count. */
void r4b_TexSetLevels1B9EC0(R4bImg17 *img, int base, R4bTexEnt17 *e)
{
    int blocks;
    uint8_t tbw;
    uint32_t i;
    int p = base;

    for (i = 0; i < img->levels1C; i++) {
        sub_001B9510(img->w0C, img->h10, 0, &blocks, &tbw);
        if (i == 0) {
            volatile R4bTex0_17 *t = &e->tex0_28;   /* each field stored in turn */
            t->tbp0 = p;
            t->tbw = tbw;
            t->psm = 0;
            t->tw = 1;
            t->th = 1;
        } else {
            sub_001B9750(e->v40, i, e->v38, tbw, p);
        }
        p += blocks;
    }
    e->blocks1C = (uint16_t)(p - base);
}
