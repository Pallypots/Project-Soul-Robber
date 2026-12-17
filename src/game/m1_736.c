/* Area m1, file 736: grab-throw enemy state entry (0x00157A30). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1GExt736 {
    uint8_t  unk00[0xC];
    float    rateC;             /* +0x0C */
    float    f10;               /* +0x10 */
    uint8_t  unk14[0x24 - 0x14];
    float    f24, f28, f2C, f30;/* +0x24 */
    uint8_t  unk34[0x40 - 0x34];
    uint32_t flags40;           /* +0x40 */
} M1GExt736;
typedef struct M1GMdl736 { uint8_t unk00[0xC]; uint32_t flagsC; uint32_t flags10; } M1GMdl736;
typedef struct M1GAct736 {
    uint8_t    unk000[0x20];
    uint8_t    b020;            /* +0x020 */
    uint8_t    unk021[0x4C - 0x21];
    uint32_t   flags04C;        /* +0x04C */
    uint8_t    unk050[0xF8 - 0x50];
    int32_t    iF8;             /* +0x0F8 */
    uint8_t    unk0FC[8];
    void      *target104;       /* +0x104 */
    uint8_t    unk108[0x278 - 0x108];
    M1GExt736 *ext278;          /* +0x278 */
} M1GAct736;
typedef struct M1GNode736 { uint8_t unk00[0x10]; float f10, f14, f18, f1C; } M1GNode736;

extern float m1_frameTime42C858;
extern float b16_frameDelta;                /* 0x0042C85C */
extern void *g_playerObj;                   /* 0x00420E98 */

void m1_AiSetState1456E0(M1GMdl736 *m, M1GAct736 *a, int st, int b);
M1GNode736 *m1_Quest113400(M1GAct736 *a, int k);

/* 0x00157A30: enters state 2 (flagged: doubled speeds) or 1, resets the
   swing values, sets node 1's spin (+-5 degrees, turn rate unless -1),
   targets the player and marks the actor busy. */
void m1_GrabEnter157A30(M1GMdl736 *m, M1GAct736 *a)
{
    M1GExt736 *e = a->ext278;
    M1GNode736 *n;
    __m128 two = _mm_set_ss(2.0f);  /* intrinsics keep the * 2.0 multiplies */
    float v;

    if (a->b020 & 1) {
        m1_AiSetState1456E0(m, a, 2, 0);
        e->f28 = 0.0f;
        e->f24 = 0.0f;
        e->f10 = 0.0f;
        _mm_store_ss(&e->f2C, _mm_sub_ss(_mm_setzero_ps(),
            _mm_mul_ss(_mm_mul_ss(_mm_load_ss(&b16_frameDelta), _mm_set_ss(40.0f)), two)));
        e->f30 = 1.0f;
        e->rateC = m1_frameTime42C858 * 0.005f;
        _mm_store_ss(&v, _mm_mul_ss(_mm_mul_ss(_mm_load_ss(&m1_frameTime42C858), _mm_set_ss(0.05235988f)), two));
    } else {
        m1_AiSetState1456E0(m, a, 1, 0);
        e->f28 = 0.0f;
        e->f24 = 0.0f;
        e->f10 = 0.0f;
        e->f2C = 0.0f - b16_frameDelta * 40.0f;
        e->f30 = 1.0f;
        e->rateC = m1_frameTime42C858 * 0.005f;
        v = m1_frameTime42C858 * 0.05235988f;
    }
    n = m1_Quest113400(a, 1);
    n->f10 = 0.08726647f;
    n->f14 = -0.08726647f;
    if (v != -1.0f)
        n->f18 = v;
    n->f1C = 0.0f;
    m->flagsC &= ~0xE0u;
    m->flags10 |= 0x105;
    a->flags04C |= 0x70;
    a->target104 = g_playerObj;
    a->iF8 = 1;
    e->flags40 |= 0x80;
}
