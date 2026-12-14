/* Area r4b, file 19: full-screen blend pass packet (0x001B7C30). Names inferred. */
#include <stdint.h>

typedef struct R4bTex19 { uint8_t unk00[0x28]; uint64_t q28; } R4bTex19;
R4bTex19 *sub_001B9650(int idx);
void sub_000F5D40(void *dst, const void *src);

/* 0x1B7C30: write the header of a blend pass for the current render target
   into packet p (ESI input; the chained address in EAX, both written as
   parameters): mode 0 subtracts at half alpha, mode 1 multiplies by alpha,
   mode 2 subtracts at zero alpha (FBA, ALPHA, TEST, FRAME registers), then
   the VU colour scale (-1 for the subtracting modes, else 1) and the
   closing call tag. Returns the packet end. */
uint32_t *r4b_BlendPass1B7C30(uint8_t alpha, int mode, uint32_t *p, uint32_t next)
{
    R4bTex19 *t;
    float v[4];
    float f;

    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x11000000;
    p[4] = 0x10000005;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0x50000005;
    t = sub_001B9650(-1);
    p[10] = 0xE;
    p[11] = 0;
    p[8] = 0x8004;
    p[9] = 0x10000000;
    f = 1.0f;
    switch (mode) {
    case 0:
        f = -1.0f;
        *(uint64_t *)(p + 14) = 1;
        *(uint64_t *)(p + 12) = 0x80000000u;
        *(uint64_t *)(p + 18) = 0x42;
        *(uint64_t *)(p + 16) = 0x4A;
        *(uint64_t *)(p + 22) = 0x47;
        *(uint64_t *)(p + 20) = 0x50000;
        *(uint64_t *)(p + 26) = 0x4C;
        *(uint64_t *)(p + 24) = ((t->q28 >> 5) & 0x1FF) | 0x7FFFFFFF00080000ull;
        break;
    case 1:
        *(uint64_t *)(p + 12) = (int64_t)(int)alpha << 24;
        *(uint64_t *)(p + 14) = 1;
        *(uint64_t *)(p + 18) = 0x42;
        *(uint64_t *)(p + 16) = 0x4A;
        *(uint64_t *)(p + 22) = 0x47;
        *(uint64_t *)(p + 20) = 0x54000;
        *(uint64_t *)(p + 26) = 0x4C;
        *(uint64_t *)(p + 24) = ((t->q28 >> 5) & 0x1FF) | 0x80FFFFFF00080000ull;
        break;
    case 2:
        f = -1.0f;
        *(uint64_t *)(p + 14) = 1;
        *(uint64_t *)(p + 12) = 0;
        *(uint64_t *)(p + 18) = 0x42;
        *(uint64_t *)(p + 16) = 0x4A;
        *(uint64_t *)(p + 22) = 0x47;
        *(uint64_t *)(p + 20) = 0x50000;
        *(uint64_t *)(p + 26) = 0x4C;
        *(uint64_t *)(p + 24) = ((t->q28 >> 5) & 0x1FF) | 0x7FFFFFFF00080000ull;
        break;
    }
    p[31] = 0x6C01000E;
    p[30] = 0x1000101;
    p[29] = 0;
    p[28] = 0x10000001;
    v[3] = f;
    v[2] = f;
    v[1] = f;
    v[0] = f;
    sub_000F5D40(p + 32, v);
    p[37] = 0;
    p[38] = 0;
    p[42] = 0;
    p[43] = 0;
    p[41] = next & 0xFFFFFFF;
    p[36] = 0x10000000;
    p[39] = 0x11000000;
    p[40] = 0x50000000;
    return p + 44;
}

typedef struct R4bFrame19 { uint8_t unk00[0x18]; uint32_t a, b, c; } R4bFrame19;   /* +0x18 */
R4bFrame19 *sub_001BB230(void);
uint32_t    sub_001BB240(uint32_t c, uint32_t a, uint32_t b);

/* One A+D register write: 64-bit data then the register number. */
#define R4B_AD(q, data, reg) (*(uint64_t *)(q) = (data), (q)[2] = (reg), (q)[3] = 0, (q) += 4)

/* 0x1B7FF0: build a DMA packet at p that fills the current render target
   with colour (r, g, b, a): frame/alpha/test/colour/texture registers, 16
   vertical strip sprites 0x400 apart, then the frame and blend state
   restored. Returns the address of the closing RET tag. */
uint32_t *r4b_FillPass1B7FF0(uint32_t *p, uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    R4bFrame19 *fr = sub_001BB230();
    R4bTex19 *t;
    uint32_t *hdr, *q;
    uint32_t x;
    int i;
    int volatile strips = 8;   /* keeps the strip loop rolled */

    p[0] = 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x11000000;
    hdr = p + 4;
    q = p + 8;
    t = sub_001B9650(-1);
    q[2] = 0xE;
    q[3] = 0;
    q[0] = 0x8005;
    q[1] = 0x10000000;
    q += 4;
    R4B_AD(q, sub_001BB240(fr->c, fr->a, fr->b) | ((uint64_t)(fr->c | 0x100) << 24), 0x4E);
    R4B_AD(q, 0x54, 0x42);
    R4B_AD(q, 0x30000, 0x47);
    R4B_AD(q, (((((int64_t)(int)a << 8) | (int64_t)(int)b) << 8 | (int64_t)(int)g) << 8) | (int64_t)(int)r, 1);
    R4B_AD(q, (uint64_t)(((uint32_t)t->q28 & 0x3FE0) | 0x1000000) >> 5, 0x4C);
    q[2] = 5;
    q[3] = 0;
    q[0] = 0x8010;
    q[1] = 0x10234000;
    q += 4;
    x = 0x6FFF;
    for (i = strips; i != 0; i--) {
        q[0] = x;
        q[3] = 0;
        q[2] = 0xFFFFFFFF;
        q[1] = 0x71FF;
        q += 4;
        x += 0x400;
        q[3] = 0;
        q[2] = 0xFFFFFFFF;
        q[1] = 0x8DFF;
        q[0] = x;
        q += 4;
    }
    q[2] = 0xE;
    q[3] = 0;
    q[0] = 0x8003;
    q[1] = 0x10000000;
    q += 4;
    R4B_AD(q, sub_001BB240(fr->c, fr->a, fr->b) | ((uint64_t)fr->c << 24), 0x4E);
    R4B_AD(q, 0x44, 0x42);
    R4B_AD(q, 0x50000, 0x47);
    x = (uint32_t)((uint8_t *)q - (uint8_t *)hdr) / 16 - 1;
    hdr[1] = 0;
    hdr[2] = 0;
    hdr[0] = x | 0x10000000;
    hdr[3] = x | 0x50000000;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    q[0] = 0x60000000;
    return q;
}

/* 0x1B7E90: build a DMA packet at p that clears the current frame to black
   with full alpha write (frame, alpha, test, colour registers and one sprite
   with corners 0..0xFFFF). Returns the address of the closing RET tag. */
uint32_t *r4b_ClearPass1B7E90(uint32_t *p)
{
    R4bFrame19 *fr = sub_001BB230();
    uint32_t *hdr, *q;
    uint32_t x;

    p[0] = 0x10000000;
    p[3] = 0x11000000;
    p[1] = 0;
    p[2] = 0;
    hdr = p + 4;
    hdr[6] = 0xE;
    hdr[7] = 0;
    hdr[4] = 0x8004;
    hdr[5] = 0x10000000;
    q = p + 12;
    R4B_AD(q, sub_001BB240(fr->c, fr->a, fr->b) | ((uint64_t)(fr->c | 0x100) << 24), 0x4E);
    R4B_AD(q, 0x4A, 0x42);
    R4B_AD(q, 0x30000, 0x47);
    R4B_AD(q, 0, 1);
    q[2] = 5;
    q[3] = 0;
    q[0] = 0x8004;
    q[1] = 0x10224000;
    q += 4;
    R4B_AD(q, 0, 0xFFFFFFFF);
    R4B_AD(q, 0xFFFF00000000ull, 0xFFFFFFFF);
    R4B_AD(q, 0xFFFF, 0xFFFFFFFF);
    R4B_AD(q, 0xFFFF0000FFFFull, 0xFFFFFFFF);
    x = (uint32_t)((uint8_t *)q - (uint8_t *)hdr) / 16 - 1;
    hdr[1] = 0;
    hdr[2] = 0;
    hdr[3] = x | 0x50000000;
    hdr[0] = x | 0x10000000;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    q[0] = 0x60000000;
    return q;
}
