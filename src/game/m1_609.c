/* Area m1, file 609: start a timed combo effect slot (0x000E4950). Names inferred. */
#include <stdint.h>

typedef struct M1Fx609 {       /* 0x18 bytes */
    int32_t used00;
    float   time04;
    float   t08;
    int32_t n0C;
    int32_t kind10;
    int32_t bone14;
} M1Fx609;

typedef struct M1Cmb609 {
    uint8_t unk000[0x934];
    M1Fx609 fx934[4];          /* +0x934 */
} M1Cmb609;

void   *sub_000E2540(M1Cmb609 *c, int kind);          /* object by kind */
uint8_t *sub_0001D0F0(void *o, int32_t bone);         /* joint */
int     sub_000494D0(int id, const void *pos, int c); /* sound */

/* 0x000E4950: take the first free effect slot for f seconds (f > 0, kind
   not -1, n set); for kinds other than 4 and 5 play sound 0x3B0 at the
   kind's object joint. The original addresses bone14 as (i * 3 + 0x129) * 8
   from c; volatile steps keep that form (cl would fold it to +0x948). */
void m1_FxStartE4950(M1Cmb609 *c, float f, int n, int kind, int bone)
{
    M1Fx609 *s;
    int32_t *b;
    int i;
    volatile int v;
    if (!(f > 0.0f) || kind == -1 || n == 0)
        return;
    for (i = 0; i < 4; i++)
        if (c->fx934[i].used00 == 0)
            break;
    if (i >= 4)
        return;
    s = &c->fx934[i];
    v = i * 3;
    v = v + 0x129;
    b = (int32_t *)((uint8_t *)c + v * 8);
    s->n0C = n;
    s->used00 = 1;
    s->time04 = f;
    s->kind10 = kind;
    *b = bone;
    s->t08 = 0.0f;
    if (kind == 4 || kind == 5)
        return;
    sub_000494D0(0x3B0, sub_0001D0F0(sub_000E2540(c, kind), *b) + 0x70, 1);
}
