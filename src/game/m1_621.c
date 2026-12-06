/* Area m1, file 621: clear a pad's stick-rotation slot (0x000CCC50). Names inferred. */
#include <stdint.h>

typedef struct M1Stick621 {    /* 0x8C bytes per pad */
    int32_t i00, i04, i08;
    int32_t hit0C[16];         /* +0x0C */
    float   ang4C[16];         /* +0x4C */
} M1Stick621;

typedef struct M1Pads621 {
    uint8_t    unk000[0x200];
    M1Stick621 stick200[4];    /* +0x200 */
} M1Pads621;

/* 0x000CCC50: zero pad i's stick slot. The original walks the 16 entries
   with a pointer at ang4C (hit0C reached at -0x40) and a count-down
   counter; volatile copies of both keep that loop (cl would rotate it). */
void m1_StickClearCCC50(M1Pads621 *p, int i)
{
    M1Stick621 *volatile sv;    /* keeps the slot pointer (cl would fold it into each address) */
    M1Stick621 *s;
    float *volatile w;
    float *a;
    volatile int c;
    sv = &p->stick200[i];
    s = sv;
    s->i00 = 0;
    s->i04 = 0;
    s->i08 = 0;
    w = s->ang4C;
    c = 16;
    do {
        a = w;
        *(int32_t *)(a - 16) = 0;       /* hit0C[k] */
        *a = 0.0f;                      /* ang4C[k] */
        w = a + 1;
    } while (--c != 0);
}
