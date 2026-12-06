/* Area aab, file 5: count live records of the boss-part kinds (0x000A81C0). Names inferred. */
#include <stdint.h>

typedef struct AabRec5 {       /* 0xDC bytes (view of the records at 0x00420F20) */
    uint32_t flags;            /* bit 0: live */
    int32_t  kind04;
    uint8_t  unk08[0xDC - 8];
} AabRec5;

extern AabRec5 aab_recDC[56];                    /* 0x00420F20 */

/* one record of the unrolled walk: kinds 0x18..0x1B and 0x47..0x4A count.
   p points at the kind of record 1 of the current group of four. */
#define AAB_COUNT(fo, ko)                                               \
    if (*(uint8_t *)(p + (fo)) & 1) {                                   \
        k = *(int32_t *)(p + (ko));                                     \
        if (k == 0x18 || k == 0x19 || k == 0x1A || k == 0x1B ||         \
            k == 0x47 || k == 0x48 || k == 0x49 || k == 0x4A)           \
            n++;                                                        \
    }

/* 0x000A81C0: how many of the 56 records are live with one of the eight
   kinds. The original unrolls the walk by four with a pointer biased to
   record 1's kind; a volatile walk pointer keeps the bias and a volatile
   kind keeps the equality chain. */
int aab_CountA81C0(void)
{
    uint8_t *volatile w;
    uint8_t *p;
    volatile int32_t k;
    int n = 0;
    for (w = (uint8_t *)&aab_recDC[1].kind04; (intptr_t)w < (intptr_t)(uint8_t *)&aab_recDC[57].kind04;
         w += 4 * sizeof(AabRec5)) {
        p = w;
        AAB_COUNT(-0xE0, -0xDC)
        AAB_COUNT(-0x04, 0x00)
        AAB_COUNT(0xD8, 0xDC)
        AAB_COUNT(0x1B4, 0x1B8)
    }
    return n;
}
