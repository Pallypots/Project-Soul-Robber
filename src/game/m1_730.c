/* Area m1, file 730: follow-the-holder step for a carried object (0x001724E0). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct M1Sp730 { float f00; int32_t bone04; float f08, f0C, height10; } M1Sp730;   /* 0x14 bytes */
typedef struct M1Bone730 { uint8_t unk00[0x74]; float y74; uint8_t unk78[0x180 - 0x78]; } M1Bone730;
typedef struct M1Hold730 { uint8_t unk00[0x74]; float y74; uint8_t unk78[0xC4 - 0x78]; M1Bone730 *bonesC4; } M1Hold730;
typedef struct M1Src730 { uint8_t unk00[0x70]; float off70[4]; } M1Src730;
typedef struct M1Obj730 {
    uint8_t    unk000[8];
    int32_t    kind08;          /* +0x008 */
    uint8_t    unk00C[0x20 - 0xC];
    M1Hold730 *holder20;        /* +0x020 */
    uint8_t    unk024[0x34 - 0x24];
    M1Src730  *src34;           /* +0x034 */
    uint8_t    unk038[0x54 - 0x38];
    float      yaw54;           /* +0x054 */
    uint8_t    unk058[0x60 - 0x58];
    float      pos60[4];        /* +0x060 */
    float      scale70;         /* +0x070 */
    uint8_t    unk074[0x80 - 0x74];
    float      push80[4];       /* +0x080 */
    uint8_t    unk090[0xB4 - 0x90];
    float      heightB4;        /* +0x0B4 */
    uint8_t    unk0B8[0x128 - 0xB8];
    uint8_t    b128;            /* +0x128 */
} M1Obj730;
typedef struct M1Mv730 { uint8_t unk00[0x94]; float vel94[3]; } M1Mv730;

extern const M1Sp730 m1_spawnTbl279B60[];
extern float m1_frameTime42C858;

void sub_001AD940(float *m);
void sub_001AD8E0(float *dst, const float *m, float yaw);
void m1_VecXform1AD9B0(float *dst, const float *m, const float *v);
void sub_001ADAF0(float *dst, const float *a, const float *b);

/* 0x001724E0: keeps the object at its holder's bone height (plus the
   kind's offset), moves it by the holder-relative offset turned by its
   yaw, by the damped velocity (gravity on y unless flags 0x18) and by
   the pending push, which is then cleared. */
void m1_CarryStep1724E0(M1Obj730 *o, M1Mv730 *mv)
{
    float off[4];
    float m[16];
    const M1Sp730 *volatile sp;     /* volatile: keeps the record lea */
    float *volatile push;           /* volatile: one base for the push vector */
    int k = o->kind08;
    M1Hold730 *h = o->holder20;
    int bone = m1_spawnTbl279B60[k].bone04;

    __m128 lift, y;             /* SSE intrinsics, as the sibling 0x00172650 */

    lift = _mm_mul_ss(_mm_load_ss(&m1_spawnTbl279B60[k].height10), _mm_set_ss(10.0f));
    lift = _mm_mul_ss(lift, _mm_load_ss(&o->scale70));
    y = _mm_sub_ss(_mm_load_ss(&h->bonesC4[bone].y74), _mm_load_ss(&h->y74));
    _mm_store_ss(&o->heightB4, _mm_add_ss(y, lift));
    sp = &m1_spawnTbl279B60[k];
    sub_001AD940(m);
    sub_001AD8E0(m, m, o->yaw54);
    m1_VecXform1AD9B0(off, m, o->src34->off70);
    sub_001ADAF0(o->pos60, o->pos60, off);
    mv->vel94[1] += m1_frameTime42C858 * 0.06f;
    mv->vel94[0] *= 1.0f - m1_frameTime42C858 * 0.1f;
    mv->vel94[2] *= 1.0f - m1_frameTime42C858 * 0.1f;
    sub_001ADAF0(o->pos60, o->pos60, mv->vel94);
    if (o->b128 & 0x18)
        mv->vel94[1] = 0.0f;
    push = o->push80;
    sub_001ADAF0(o->pos60, o->pos60, push);
    push[0] = 0.0f;
    push[1] = 0.0f;
    push[2] = 0.0f;
    push[3] = 1.0f;
    o->pos60[3] = 1.0f;
}
