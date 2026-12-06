/* Area r3c, file 7: whether fewer than five of the ten 0x20-byte slots are free (0x0018C6B0). Names inferred. */
#include <stdint.h>

typedef struct R3cSlot7 {      /* 0x20 bytes (view of 0x003FFB38) */
    uint8_t flags00;           /* bit 0: open */
    uint8_t unk01[0xC - 1];
    int32_t users0C;           /* +0x0C */
    uint8_t unk10[0x20 - 0x10];
} R3cSlot7;

extern R3cSlot7 r3c_recs3FFB38[10];              /* 0x003FFB38 */

#define R3C_FREE(i) ((r3c_recs3FFB38[i].flags00 & 1) && r3c_recs3FFB38[i].users0C == 0)

/* 0x0018C6B0: count the open slots with no users; true when fewer than
   five. Written unrolled as in the original; a volatile count stops cl
   re-rolling it and turning the first test into a cmov. */
int r3c_FewFree18C6B0(void)
{
    volatile int n;
    n = 0;
    if (R3C_FREE(0)) n = 1;
    if (R3C_FREE(1)) n++;
    if (R3C_FREE(2)) n++;
    if (R3C_FREE(3)) n++;
    if (R3C_FREE(4)) n++;
    if (R3C_FREE(5)) n++;
    if (R3C_FREE(6)) n++;
    if (R3C_FREE(7)) n++;
    if (R3C_FREE(8)) n++;
    if (R3C_FREE(9)) n++;
    return n < 5;
}
