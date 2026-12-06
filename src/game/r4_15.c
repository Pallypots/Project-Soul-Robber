/* Area r4, file 15: GIF tag setup (0x001B2A30). Names inferred. */
#include "r4.h"

/* PS2-style GIF tag (two 64-bit words). */
typedef struct R4GifTag {
    union {
        uint64_t q;
        struct {
            uint64_t nloop : 15;
            uint64_t eop   : 1;
            uint64_t pad16 : 30;
            uint64_t pre   : 1;
            uint64_t prim  : 11;
            uint64_t flg   : 2;
            uint64_t nreg  : 4;
        } f;
    } tag;
    union {
        uint64_t q;
        struct { uint64_t reg0 : 4, reg1 : 4, reg2 : 4, rest : 52; } f;
    } regs;
} R4GifTag;

/* 0x001B2A30: fill a one-shot GIF tag for n loops of primitive prim (when
   0x0040F328 is set the primitive loses bits 0 and 2 and gains bit 1):
   textured (bit 4) gives three registers, ST or UV (bit 8), RGBAQ, XYZF2;
   otherwise two, RGBAQ and XYZF2. Stack args (t prim n). */
void r4_GifTagSet(R4GifTag *tag, uint32_t prim, uint32_t n)
{
    volatile R4GifTag *t = tag;   /* every field store is kept */
    if (r4_g40F328 != 0)
        prim = (prim & ~5u) | 2;
    t->tag.q = n & 0x7FFF;
    t->tag.f.eop = 1;
    t->tag.f.pre = 1;
    t->tag.f.prim = prim;
    t->tag.f.flg = 0;
    t->regs.q = 0;
    if (prim & 0x10) {
        t->tag.f.nreg = 3;
        t->regs.q = (int32_t)(((prim & 0x100) | 0x200) >> 8);
        t->regs.f.reg1 = 1;
        t->regs.f.reg2 = 4;
    } else {
        t->tag.f.nreg = 2;
        t->regs.q = 0x41;
    }
}
