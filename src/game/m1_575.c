/* Area m1, file 575: shuffle the 18-card deck (0x00104070). Names inferred. */
#include <stdint.h>
#include <immintrin.h>

typedef struct M1Four575 { int32_t v[4]; } M1Four575;
typedef struct M1Deck575 {
    uint8_t   unk000[0x1AC];
    float     t1AC;            /* +0x1AC */
    uint8_t   unk1B0[0x240 - 0x1B0];
    int32_t   deck240[18];     /* +0x240 */
    M1Four575 first288;        /* +0x288 first four cards at the halfway point */
    int32_t   pos298;          /* +0x298 */
} M1Deck575;

extern M1Deck575 *m1_scr3F6130;
int sub_001C7EE1(void);        /* rand */

/* 0x00104070: deal pairs 0..8 twice into the deck, swap two random cards 100
   times (keeping a copy of the first four cards after 50 swaps), and reset
   the draw position. */
void m1_DeckShuffle104070(void)
{
    M1Deck575 *d = m1_scr3F6130;
    int32_t *volatile deck = d->deck240;
    M1Four575 *volatile first = &d->first288;
    int i, a, b, t;
    unsigned r;

    d->t1AC = 0.0f;
    for (i = 0; i < 18; ) {
        _udiv64((unsigned)i, 9, &r);            /* real div, as the original */
        i++;
        deck[i - 1] = r;
    }
    for (i = 0; i < 100; i++) {
        if (i == 50)
            *first = *(M1Four575 *)deck;
        _div64(sub_001C7EE1(), 18, &a);         /* real idiv */
        _div64(sub_001C7EE1(), 18, &b);
        t = deck[a];
        deck[a] = deck[b];
        deck[b] = t;
    }
    d->pos298 = 0;
}
