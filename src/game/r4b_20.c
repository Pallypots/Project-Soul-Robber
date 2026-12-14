/* Area r4b, file 20: one-register GIF tag (0x001B8870). Names inferred. */
#include <stdint.h>

/* GIF tag (two 64-bit words); same layout as R4GifTag in r4_15.c. */
typedef struct R4bGifTag20 {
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
    uint64_t regs;
} R4bGifTag20;

/* 0x1B8870: fill tag t for n loops of primitive prim with the single
   register 4 (the second argument is unused). */
void r4b_GifTag1Set1B8870(R4bGifTag20 *tag, int unused, uint32_t n, uint32_t prim)
{
    volatile R4bGifTag20 *t = tag;   /* every field store is kept */
    t->tag.q = n & 0x7FFF;
    t->tag.f.eop = 1;
    t->tag.f.pre = 1;
    t->tag.f.prim = prim;
    t->tag.f.flg = 0;
    t->tag.f.nreg = 1;
    t->regs = 4;
}
