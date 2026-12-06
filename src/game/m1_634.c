/* Area m1, file 634: pad state to legacy button bits (0x001A9130). Names inferred. */
#include <stdint.h>

typedef struct M1Pad634 {
    uint16_t btn00;           /* digital buttons */
    uint8_t  an02[8];         /* +0x02 analog button pressures */
    uint8_t  unk0A[0xD0 - 0x0A];
    int32_t  live0D0;         /* +0xD0 */
    uint8_t  unkD4[0x11C - 0xD4];
} M1Pad634;
extern M1Pad634 *r4d_pads40B9A4;       /* 0x0040B9A4 */

/* 0x001A9130: pad i's buttons as an active-low 16-bit word in the old
   console layout (high byte from the digital buttons, low byte from the
   analog pressures above 0x20, or 0x60 for the two triggers); 0 when the
   pad is not connected. The first test of each byte assigns rather than
   clears; volatile copies of 0xEF keep it a branch (cl would use sbb/and). */
uint32_t m1_PadLegacy1A9130(int i)
{
    M1Pad634 *p = &r4d_pads40B9A4[i];
    volatile uint8_t ef = 0xEF; volatile uint8_t ff = 0xFF;
    uint8_t hi, lo;
    uint16_t b;
    volatile union { uint32_t w; struct { uint8_t lo, hi, x2, x3; } b; } r;   /* byte-wise combine as in the orig */

    if (p->live0D0 == 0)
        return 0;
    b = p->btn00;
    lo = ff;
    if (p->an02[3] > 0x20)
        lo = ef;
    if (p->an02[1] > 0x20)
        lo &= 0xDF;
    if (p->an02[0] > 0x20)
        lo &= 0xBF;
    if (p->an02[2] > 0x20)
        lo &= 0x7F;
    if (p->an02[6] > 0x60)
        lo &= 0xFB;
    if (p->an02[7] > 0x60)
        lo &= 0xF7;
    if (p->an02[5] > 0x20)
        lo &= 0xFE;
    if (p->an02[4] > 0x20)
        lo &= 0xFD;
    hi = ff;
    if (b & 1)
        hi = ef;
    if (b & 2)
        hi &= 0xBF;
    if (b & 4)
        hi &= 0x7F;
    if (b & 8)
        hi &= 0xDF;
    if (b & 0x10)
        hi &= 0xF7;
    if (b & 0x20)
        hi &= 0xFE;
    if (b & 0x40)
        hi &= 0xFD;
    if ((int8_t)b < 0)
        hi &= 0xFB;
    r.w = 0;
    r.b.hi = hi;
    r.b.lo = lo;
    return r.w ^ 0xFFFF;
}
