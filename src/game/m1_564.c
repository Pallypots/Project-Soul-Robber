/* Area m1, file 564: hit reaction picker (0x0011E020). Names inferred. */
#include <stdint.h>

typedef struct M1Hit564 {
    uint8_t  unk000[4];
    uint32_t flags04;            /* +0x004 bit31 fresh, 0x40/0x20/0x10 reaction modifiers */
    uint8_t  unk008[0x1D8 - 8];
    float    t1D8;               /* +0x1D8 */
    uint8_t  unk1DC[0x348 - 0x1DC];
    int32_t  type348;            /* +0x348 hit type, 1..43 */
    uint8_t  unk34C[4];
    int32_t  heavy350;           /* +0x350 */
    uint8_t  unk354[0x368 - 0x354];
    float    v368[4];            /* +0x368 */
} M1Hit564;
typedef struct M1Ob564 {
    uint8_t   unk000[0x50];
    int32_t   state50;           /* +0x050 current state */
    uint8_t   unk054[0x88 - 0x54];
    float     v88[4];            /* +0x088 */
    uint8_t   unk098[0x278 - 0x98];
    M1Hit564 *hit278;            /* +0x278 */
} M1Ob564;

void sub_000F5D40(float *d, const float *s);

/* 0x0011E020 (regargs o=EBX): clear the fresh bit of o's hit and pick the
   reaction state for its hit type (0x19 by default); flag bit 0x40 forces
   0x19/0x20, bit 0x20 turns the default into 0x2E, and repeating the current
   state (other than 0x1B) falls back to 0x19. Hangs on state 0. */
int m1_HitReaction11E020(M1Ob564 *o)
{
    M1Hit564 *h = o->hit278;
    uint32_t f = h->flags04 & 0x7FFFFFFF;
    int s;
    int n;

    h->flags04 = f;
    switch (h->type348) {
    case 1: case 6: case 29:
        s = 0x20; break;
    case 2:
        s = 0x1A; break;
    case 3:
        s = 0x1F; break;
    case 5:
        s = h->heavy350 ? 0x20 : 0x1B; break;
    case 7: case 9:
        s = 0x1B; break;
    case 34:
        h->flags04 = f | 0x10; s = 0x21; break;
    case 35:
        h->flags04 = f | 0x10; s = 0x22; break;
    case 10:
        h->flags04 = f | 0x80000000; s = 0x20; break;
    case 11:
        h->flags04 = f | 0x80000000; s = 0x22; break;
    case 8:
        s = 0x24; break;
    case 14:
        s = 0x26; break;
    case 15:
        s = 0x27; break;
    case 26:
        s = 0x28; break;
    case 17:
        s = 0x2A; break;
    case 28:
        s = 0x2C; break;
    case 42:
        s = 0x2D;
        sub_000F5D40(o->v88, h->v368);
        break;
    case 16: case 18: case 19: case 20: case 21:
        s = 0x29; break;
    case 13:
        s = 0x2B; break;
    case 36:
        s = 0x1C; break;
    case 30:
        s = 0x1D; break;
    case 31:
        s = 0x1E; break;
    case 32:
        s = 0x23; break;
    case 43:
        n = o->state50;
        if (n >= 0x19) {
            s = 0x19;
            if (n <= 0x2F)
                goto slow;
        }
        s = 0x25;
    slow:
        h->t1D8 = 0.05f;
        break;
    case 12:
        h->flags04 = f | 0x20000000;
        /* fall through */
    default:
        s = 0x19; break;
    }
    f = h->flags04;
    if (f & 0x40)
        s = (f & 0x20) ? 0x20 : 0x19;
    else if (f & 0x20) {
        if (s == 0x19)
            s = 0x2E;
    } else if (s == o->state50 && s != 0x1B)
        s = 0x19;
    if (!s)
        for (;;);
    return s;
}
