/* Area r4d, file 20: seal and write a save slot (0x001A9CE0). Names inferred. */
#include "r4d.h"

int m1_SaveWrite1A9790(const void *name, const void *data, uint32_t size);   /* 0x001A9790 */

/* 0x001A9CE0: seal the save buffer with two weighted byte sums (sum of
   byte[j-1] * j, stored inverted in the last dword: first over the header
   length, then over header + body) and write it to slot k. Volatile
   count-down counters keep each sum a single loop (cl would unroll it by
   two). */
void r4d_SaveSeal1A9CE0(int k)
{
    uint8_t *b;
    uint32_t n, j, s;
    volatile uint32_t c;    /* count-down counter, as in the original (cl would unroll by two) */
    volatile uint32_t zero; /* n > zero gives the unsigned jbe guard */
    b = r4d_saveBuf40BF24 + r4d_saveOff40C03C;
    n = (uint32_t)r4d_saveLen40BF20;
    zero = 0;
    s = 0;
    *(uint32_t *)(b + n - 4) = 0;
    if (n > zero) {
        c = n;
        j = 1;
        do {
            s += b[j - 1] * j;
            j++;
        } while (--c != 0);
    }
    *(uint32_t *)(b + n - 4) = ~s;
    n = r4d_saveLen40C028 + n;
    s = 0;
    *(uint32_t *)(b + n - 4) = 0;
    if (n > zero) {
        c = n;
        j = 1;
        do {
            s += b[j - 1] * j;
            j++;
        } while (--c != 0);
    }
    *(uint32_t *)(b + n - 4) = ~s;
    m1_SaveWrite1A9790(&r4d_saveSlots3650E0[k], b, n);
}
