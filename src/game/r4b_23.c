/* Area r4b, file 23: animation key stepper (0x001B05E0). Names inferred.
   Advances an animation's clock and walks its key list forward or back so
   the current/next key pointers bracket the clock. Keys are 16-byte rows,
   `stride` rows per key; the first field is the key length (16 or 32 bits). */
#include <stdint.h>

typedef struct R4bTrack23 {
    uint8_t  _0[4];
    int32_t  count;              /* +0x04 keys */
    uint32_t flags;              /* +0x08 bit 4: 16-bit lengths; bits 0-3 pick the stride */
} R4bTrack23;
typedef struct R4bAnimDef23 {
    uint8_t  _00[0xB8];
    uint32_t lock;               /* +0xB8 bit 1: frozen, bits 0-1: no pose update */
    uint32_t mode;               /* +0xBC bit 1: second track on, bits 2+: which clocks it drives */
} R4bAnimDef23;
typedef struct R4bAnim23 {
    uint8_t       _00[0xB4];
    R4bAnimDef23 *def;           /* +0xB4 */
    uint32_t      flags;         /* +0xB8 bit 0 loop A, bit 2 loop B, bit 8 hold, 16-19 wrapped/ended */
    uint8_t      *keys;          /* +0xBC */
    R4bTrack23   *trk;           /* +0xC0 */
    uint8_t      *cur;           /* +0xC4 */
    uint8_t      *next;          /* +0xC8 */
    int32_t       idx;           /* +0xCC */
    float         time;          /* +0xD0 */
    uint8_t      *keys2;         /* +0xD4 */
    R4bTrack23   *trk2;          /* +0xD8 */
    uint8_t      *cur2;          /* +0xDC */
    uint8_t      *next2;         /* +0xE0 */
    int32_t       idx2;          /* +0xE4 */
    float         time2;         /* +0xE8 */
} R4bAnim23;

float r4b_GetFactor(void);
void  sub_001AFFF0(R4bAnim23 *a);

/* key rows per key: 1 for 16-bit tracks, else 1 + (bit0|bit1) + bit2 + bit3 */
#define R4B_STRIDE23(fl, wide, st) do { \
        st = 1; \
        if (!wide) { \
            if ((fl & 1) || (fl & 2)) st = 2; \
            if (fl & 4) st++; \
            if (fl & 8) st++; \
        } } while (0)
/* key length of key i as a float (unsigned convert) */
#define R4B_LEN23(base, i, st, wide, p, t) ( \
        p = base + (i) * (st) * 16, \
        v = wide ? *(uint16_t *)p : *(uint32_t *)p, \
        t = (float)v)

static __forceinline void r4b_StepMain23(R4bAnim23 *a, uint8_t *keys)
{
    volatile uint32_t v;                 /* unsigned converts keep test+jge */
    R4bTrack23 *trk;
    uint32_t fl, wide;
    int st, i;
    uint8_t *p;
    float t;

    if (keys == 0 || (a->def->lock & 2))
        return;
    trk = a->trk;
    fl = trk->flags;
    wide = fl & 0x10;
    R4B_STRIDE23(fl, wide, st);
    R4B_LEN23(keys, a->idx, st, wide, p, t);
    while (a->time >= t) {
        a->time -= t;
        i = a->idx + 1;
        if (i >= trk->count - 1) {
            if (!(a->def->mode & 2))
                a->flags |= 2;
            if (a->flags & 1) {
                a->flags |= 0x10000;
                a->idx = 0;
            } else {
                a->time = t - 0.00100000005f;
                a->flags |= 0x40000;
            }
        } else {
            a->idx = i;
        }
        R4B_LEN23(keys, a->idx, st, wide, p, t);
    }
    a->cur = p;
    if (trk->count == 1)
        a->next = keys + a->idx * st * 16;
    else
        a->next = keys + (a->idx + 1) * st * 16;
    while (0.0f > a->time) {
        if (a->idx == 0) {
            if (!(a->def->mode & 2))
                a->flags |= 2;
            if (a->flags & 1) {
                a->idx = trk->count - 2;
                a->flags |= 0x10000;
                a->time = R4B_LEN23(keys, a->idx, st, wide, p, t) + a->time;
            } else {
                a->flags |= 0x40000;
                a->time = 0.0f;
            }
        } else {
            a->idx--;
            a->time = R4B_LEN23(keys, a->idx, st, wide, p, t) + a->time;
        }
    }
    a->flags &= ~0x100u;
}

void r4b_AnimStep1B05E0(R4bAnim23 *a, float dt)
{
    volatile uint32_t v;
    R4bAnimDef23 *def;
    R4bTrack23 *trk;
    uint32_t fl, wide, mode;
    uint8_t *keys, *keys2, *p;
    int st, i;
    float t;

    dt = r4b_GetFactor() * dt;
    a->flags &= 0xFFF0FFFF;
    keys = a->keys;
    r4b_StepMain23(a, keys);
    def = a->def;
    if (!(def->lock & 3) && !(a->flags & 0x100) && ((def->mode & 2) | (keys != 0)))
        sub_001AFFF0(a);
    def = a->def;
    mode = def->mode;
    if ((mode & 2) && (keys2 = a->keys2) != 0 && !(def->lock & 2)) {
        trk = a->trk2;
        fl = trk->flags;
        wide = fl & 0x10;
        R4B_STRIDE23(fl, wide, st);
        i = a->idx2;
        p = keys2 + i * st * 16;
        switch (mode & ~3u) {
        case 8:
            a->time += dt;
            break;
        case 0x10:
            a->time2 += dt;
            break;
        case 0x20:
            a->time += dt;
            a->time2 += dt;
            break;
        }
        v = wide ? *(uint16_t *)p : *(uint32_t *)p;
        t = (float)v;
        while (a->time2 >= t) {
            a->time2 -= t;
            i = a->idx2 + 1;
            if (i >= a->trk2->count - 1) {
                if (a->flags & 4) {
                    a->flags |= 0x20000;
                    a->idx2 = 0;
                } else {
                    a->time2 = t - 0.00100000005f;
                    a->flags |= 0x80000;
                }
            } else {
                a->idx2 = i;
            }
            R4B_LEN23(keys2, a->idx2, st, wide, p, t);
        }
        a->cur2 = p;
        if (a->trk->count == 1)
            a->next2 = keys2 + a->idx2 * st * 16;
        else
            a->next2 = keys2 + (a->idx2 + 1) * st * 16;
        while (0.0f > a->time2) {
            if (a->idx2 == 0) {
                if (a->flags & 4) {
                    a->idx2 = a->trk2->count - 2;
                    a->flags |= 0x20000;
                } else {
                    a->flags |= 0x80000;
                    a->time2 = 0.0f;
                }
            } else {
                a->idx2--;
                a->time2 = R4B_LEN23(keys2, a->idx2, st, wide, p, t) + a->time2;
            }
        }
    } else {
        a->time += dt;
    }
    a->flags &= 0xFFF0FFFF;
    r4b_StepMain23(a, a->keys);
}
