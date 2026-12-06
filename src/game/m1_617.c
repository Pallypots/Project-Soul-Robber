/* Area m1, file 617: apply a value to a part and its chain (0x0005AB70). Names inferred. */
#include <stdint.h>

typedef struct M1Part617 {
    uint8_t  unk00[4];
    int32_t  kind04;
    uint8_t  unk08[0x30 - 8];
    void    *node30;           /* +0x30 */
    uint8_t  unk34[0x3C - 0x34];
    struct M1Part617 *next3C;  /* +0x3C chained part */
} M1Part617;

void sub_000832D0(void *node, int v);

/* 0x0005AB70: apply v to p's node, and for kinds 12..13 to every part
   chained after it too. A volatile kind keeps the two-sided range test
   (cl would fold it into one unsigned compare). */
void m1_PartApply5AB70(M1Part617 *p, int v)
{
    volatile int32_t k;
    volatile int chain;     /* one call site for the first apply (cl would duplicate it per path) */
    M1Part617 *n;
    chain = 0;
    if (p != 0) {
        k = p->kind04;
        if (k >= 12 && k <= 13)
            chain = 1;
    }
    sub_000832D0(p->node30, v);
    if (chain) {
        for (n = p->next3C; n != 0; n = n->next3C)
            sub_000832D0(n->node30, v);
    }
}
