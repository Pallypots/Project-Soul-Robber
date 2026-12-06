/* Area m1, file 613: player charge counter drain (0x000D2C40, 0x000D2CC0). Names inferred. */
#include <stdint.h>

typedef struct M1Pl613 {
    uint8_t unk000[0xD98];
    float   tD98;              /* +0xD98 drain timer */
    uint8_t unkD9C[0xE04 - 0xD9C];
    int32_t chargeE04;         /* +0xE04 */
} M1Pl613;

extern uint8_t m1_stats41FEC0[];                 /* 0x0041FEC0 player stats */
int sub_000D9A70(int flag);                      /* event flag test */
int sub_00171CD0(void *s);                       /* charge capacity (in tens) */
int sub_00171CD0b(void *s);                      /* alias: keeps the two capacity calls apart */

/* 0x000D2C40: unless flag 0xF8 is set (which zeroes the timer), once the
   timer reaches 8 drop the charge by 1 (kept within 0..capacity * 10) and
   restart the timer. The original keeps an always-true null test on the
   counter's address; a volatile pointer keeps it. */
void m1_ChargeTickD2C40(M1Pl613 *p)
{
    int32_t *volatile c;
    int n, m;
    if (sub_000D9A70(0xF8))
        p->tD98 = 0.0f;
    if (!(p->tD98 >= 8.0f))
        return;
    n = p->chargeE04;
    c = &p->chargeE04;
    m = sub_00171CD0(m1_stats41FEC0) * 10;
    n = n - 1;
    if (n >= m)
        n = m;
    if (n <= 0)
        n = 0;
    if (c)
        *c = n;
    p->tD98 = 0.0f;
}

/* 0x000D2CC0: unless flag 0xF8 is set, drop the charge by 10 (big) or 1,
   kept within 0..capacity * 10. */
void m1_ChargeDropD2CC0(M1Pl613 *p, int small)
{
    int32_t *volatile c;
    int n, m;
    volatile int k;         /* keeps n - 10 a sub (cl would use lea n-10) */
    if (sub_000D9A70(0xF8))
        return;
    n = p->chargeE04;
    c = &p->chargeE04;
    if (small == 0) {
        m = sub_00171CD0(m1_stats41FEC0) * 10;
        n = n - (k = 10, k);
    } else {
        m = sub_00171CD0b(m1_stats41FEC0) * 10;
        n = n - 1;
    }
    if (n >= m)
        n = m;
    if (n <= 0)
        n = 0;
    if (c)
        *c = n;
}
