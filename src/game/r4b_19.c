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
