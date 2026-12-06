/* Area m1, file 624: effect message handler (0x00194100). Names inferred. */
#include <stdint.h>

typedef struct M1E624 { uint32_t flags0; } M1E624;
typedef struct M1A624 { uint8_t unk00[0x60]; int32_t n60; uint8_t unk64[0x10]; M1E624 *e74; } M1A624;
typedef struct M1O624 {
    uint8_t  unk00[0xC];
    uint32_t flagsC;              /* +0x0C */
    uint8_t  unk10[0x70];
    float    v80[4];              /* +0x80 velocity */
    uint8_t  unk90[0x60];
    uint32_t flagsF0;             /* +0xF0 */
} M1O624;
typedef struct M1M624 { int32_t kind; uint8_t unk04[0x1C]; float v20[4]; } M1M624;
extern float a50_frameSeconds;
void sub_00189DA0(M1O624 *o, M1A624 *a, int32_t st);
/* the same function under alias names (stop cl merging the per-case calls) */
void sub_00189DA0b(M1O624 *o, M1A624 *a, int32_t st);
void sub_00189DA0l(M1O624 *o, M1A624 *a, int32_t st);
void sub_00189DA0m(M1O624 *o, M1A624 *a, int32_t st);
void sub_00189DA0o(M1O624 *o, M1A624 *a, int32_t st);
void sub_00189DA0s(M1O624 *o, M1A624 *a, int32_t st);
void sub_001AD7E0(float *out, const float *in);
void sub_001ADBA0(float *out, const float *in, float k);

/* 0x00194100: message m for effect a on object o. Once the effect is live
   (flag 2): message 12 moves it to step 2, message 26 marks it finished
   (o flags 0x40 and +0xF0 bit 0, effect flag 4), message 42 (unless already
   pushed, flag 0x20) sets o's velocity from the message scaled by 90 per
   second and moves to step 6; returns 0. Before that, the message kind picks
   step 3, 2, 5, or for kind 5 step 3 (a->n60 == 1) or 4 (also sets flag 0x20)
   and returns 1, or 0 for kinds with no step. */
int m1_EffMsg194100(M1O624 *o, M1A624 *a, M1M624 *m)
{
    M1E624 *e = a->e74;
    uint32_t f = e->flags0;
    int st;
    volatile int rv;

    if (f & 2) {
        if (m->kind == 12) {
            st = 2;
        } else if (m->kind == 26) {
            o->flagsC |= 0x40;
            e->flags0 |= 4;
            o->flagsF0 |= 1;
            return 0;
        } else if (m->kind == 42 && !(f & 0x20)) {
            o->flagsC |= 0x40;
            sub_001AD7E0(o->v80, m->v20);
            sub_001ADBA0(o->v80, o->v80, a50_frameSeconds * 90.0f);
            st = 6;
        } else {
            return 0;
        }
        rv = st;
        sub_00189DA0(o, a, rv);
        return 0;
    }
    switch (m->kind) {
    case 1: case 2: case 3: case 6: case 7: case 8: case 9: case 10: case 11:
        sub_00189DA0b(o, a, 3);
        return 1;
    case 32: case 34: case 35:
        sub_00189DA0l(o, a, 2);
        return 1;
    case 14:
        sub_00189DA0m(o, a, 5);
        return 1;
    case 5:
        if (a->n60 == 1) {
            sub_00189DA0o(o, a, 3);
            return 1;
        }
        e->flags0 = f | 0x20;
        sub_00189DA0s(o, a, 4);
        return 1;
    }
    return 0;
}
