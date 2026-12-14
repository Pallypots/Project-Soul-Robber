/* Area r4b, file 18: mip level base registers (0x001B9750). Names inferred. */
#include <stdint.h>

/* GS MIPTBP1/MIPTBP2 layout: three (base, width) pairs on a 64-bit word. */
typedef struct R4bMipTbp18 {
    uint64_t tbpA : 14;
    uint64_t tbwA : 6;
    uint64_t tbpB : 14;
    uint64_t tbwB : 6;
    uint64_t tbpC : 14;
    uint64_t tbwC : 6;
    uint64_t rest : 4;
} R4bMipTbp18;

/* 0x1B9750: store mip level `level` (1..6) at block base with buffer width
   tbw: levels 1-3 go to MIPTBP1 (lo), levels 4-6 to MIPTBP2 (hi); a missing
   register is skipped. Inputs hi=ECX, level=DX, base=EAX and the two stack
   arguments, written as ordinary parameters. */
void r4b_MipTbpSet1B9750(volatile R4bMipTbp18 *hi, uint16_t level, volatile R4bMipTbp18 *lo,
                         uint8_t tbw, int base)
{
    switch (level) {
    case 1:
        if (lo) {
            lo->tbpA = base;
            lo->tbwA = tbw;
        }
        break;
    case 2:
        if (lo) {
            lo->tbpB = base;
            lo->tbwB = tbw;
        }
        break;
    case 3:
        if (lo) {
            lo->tbpC = base;
            lo->tbwC = tbw;
        }
        break;
    case 4:
        if (hi) {
            hi->tbpA = base;
            hi->tbwA = tbw;
        }
        break;
    case 5:
        if (hi) {
            hi->tbpB = base;
            hi->tbwB = tbw;
        }
        break;
    case 6:
        if (hi) {
            hi->tbpC = base;
            hi->tbwC = tbw;
        }
        break;
    }
}
