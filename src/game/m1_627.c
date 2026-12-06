/* Area m1, file 627: effect message handler (0x0018C7A0). Names inferred. */
#include <stdint.h>

typedef struct M1E627 { uint32_t flags0; } M1E627;
typedef struct M1A627 { uint8_t unk00[0x4C]; float v4C[4]; uint8_t unk5C[0x18]; M1E627 *e74; } M1A627;
typedef struct M1O627 { uint8_t unk00[0xC]; uint32_t flagsC; uint8_t unk10[0x70]; float v80[4]; } M1O627;
typedef struct M1M627 { int32_t kind; uint8_t unk04[0x1C]; float v20[4]; } M1M627;
void sub_000F5D40(void *dst, const void *src);
void sub_00189DA0(M1O627 *o, M1A627 *a, int32_t st);
/* the same function under alias names (stop cl merging the per-case calls) */
void sub_00189DA0b(M1O627 *o, M1A627 *a, int32_t st);
void sub_00189DA0l(M1O627 *o, M1A627 *a, int32_t st);
void sub_00189DA0m(M1O627 *o, M1A627 *a, int32_t st);
void sub_00189DA0o(M1O627 *o, M1A627 *a, int32_t st);

/* 0x0018C7A0: message m for effect a on object o. While the effect is held
   (flag 4): message 26 stops o (velocity 0, w 1) and marks it finished,
   23/42 (unless flag 0x40) take the message position and step 5, 12 steps
   2; a stepped message returns -1. Once not held, kinds 1-3, 6-12, 32, 34,
   35 step 2, kind 5 steps 3 (sets flag 0x40) and 14, 24, 25, 28 step 4,
   returning 1; any other kind applies the step picked above. */
int m1_EffMsg18C7A0(M1O627 *o, M1A627 *a, M1M627 *m)
{
    M1E627 *e = a->e74;
    uint32_t f;
    int r = 0;
    int st = -1;

    if (e->flags0 & 4) {
        switch (m->kind) {
        case 26:
            o->v80[0] = 0.0f;
            o->v80[1] = 0.0f;
            o->v80[2] = 0.0f;
            o->v80[3] = 1.0f;
            o->flagsC |= 0x80;
            e->flags0 |= 0x10;
            break;
        case 23:
        case 42:
            if (e->flags0 & 0x40)
                break;
            sub_000F5D40(a->v4C, m->v20);
            st = 5;
            goto step;
        case 12:
            st = 2;
        step:
            r = -1;
            sub_00189DA0(o, a, st);
            break;
        }
    }
    f = e->flags0;
    if (f & 4)
        return 0;
    switch (m->kind) {
    case 1: case 2: case 3: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
    case 32: case 34: case 35:
        sub_00189DA0b(o, a, 2);
        return 1;
    case 14: case 24: case 25: case 28:
        sub_00189DA0l(o, a, 4);
        return 1;
    case 5:
        e->flags0 = f | 0x40;
        sub_00189DA0m(o, a, 3);
        return 1;
    }
    if (st >= 0)
        sub_00189DA0o(o, a, st);
    return r;
}
