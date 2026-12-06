/* Area m1, file 623: effect message handler (0x0018D770). Names inferred. */
#include <stdint.h>

typedef struct M1E623 { uint32_t flags0; uint8_t unk04[4]; float f8; } M1E623;
typedef struct M1A623 { uint8_t unk00[0x74]; M1E623 *e74; } M1A623;
typedef struct M1O623 { uint8_t unk00[0xC]; uint32_t flagsC; uint8_t unk10[0x70]; float v80[4]; } M1O623;
typedef struct M1M623 { int32_t kind; uint8_t unk04[0x1C]; float v20[4]; } M1M623;
extern float m1_frameTime42C858;
void sub_00189DA0(M1O623 *o, M1A623 *a, int32_t st);
void sub_001AD7E0(float *out, const float *in);
void sub_001ADBA0(float *out, const float *in, float k);

/* 0x0018D770: message m for effect a on object o. Once the effect is live
   (flag 2): message 12 moves it to step 1, message 26 marks both finished,
   message 42 (unless already pushed, flag 0x20) sets o's velocity from the
   message scaled by 0.75 per frame and moves to step 4; returns 0. Before
   that, the message kind picks step 1, 2 (kind 5, also sets flag 0x20) or 3
   and returns 1, or 0 for kinds with no step. */
int m1_EffMsg18D770(M1O623 *o, M1A623 *a, M1M623 *m)
{
    M1E623 *e = a->e74;
    uint32_t f = e->flags0;
    int st;
    int r = 0;
    volatile int rv;

    if (f & 2) {
        if (m->kind == 12) {
            st = 1;
        } else if (m->kind == 26) {
            o->flagsC |= 0x40;
            e->flags0 |= 0x10;
            e->f8 = 0.0f;
            return 0;
        } else if (m->kind == 42 && !(f & 0x20)) {
            sub_001AD7E0(o->v80, m->v20);
            sub_001ADBA0(o->v80, o->v80, m1_frameTime42C858 * 0.75f);
            st = 4;
        } else {
            return 0;
        }
        rv = st;
        sub_00189DA0(o, a, rv);
        return 0;
    }
    switch (m->kind) {
    case 1: case 2: case 3: case 6: case 7: case 8: case 9: case 10: case 11:
    case 32: case 34: case 35:
        st = 1;
        break;
    case 14: case 24: case 25: case 28:
        st = 3;
        break;
    case 5:
        e->flags0 = f | 0x20;
        st = 2;
        break;
    default:
        return 0;
    }
    r = 1;
    sub_00189DA0(o, a, st);
    return r;
}
