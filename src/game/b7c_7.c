/* Area b7c, file 7: spawn height offset (0x00172650). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct B7cSpawn7 {      /* 0x14-byte spawn table row */
    int32_t unk00;
    int32_t part04;             /* +0x04 model part index */
    int32_t unk08[2];
    float   lift10;             /* +0x10 extra height (x10) */
} B7cSpawn7;
typedef struct B7cModel7 { uint8_t unk00[0xC4]; uint8_t *parts0C4; } B7cModel7;   /* 0x180-byte parts */
typedef struct B7cAct7 {
    uint8_t    unk00[8];
    int32_t    row08;           /* +0x08 spawn table row */
    uint8_t    unk0C[0x20 - 0x0C];
    B7cModel7 *model20;         /* +0x20 */
    uint8_t    unk24[0x6C - 0x24];
    float      f6C;             /* +0x6C */
    float      scale70;         /* +0x70 */
    uint8_t    unk74[0xB4 - 0x74];
    float      yOff0B4;         /* +0xB4 */
} B7cAct7;

extern B7cSpawn7 m1_spawnTbl279B60[];

/* 0x00172650: height offset of the actor = its row's part height (part y
   +0x74) minus the model's own y, plus the row's lift * 10 * scale; also
   resets +0x6C to 1. */
void b7c_SpawnHeight172650(B7cAct7 *a)
{
    B7cModel7 *m = a->model20;
    int k = a->row08;
    int part = m1_spawnTbl279B60[k].part04;
    B7cSpawn7 * volatile row;   /* the original computes the row address and drops it */

    __m128 lift, y;             /* SSE intrinsics: plain floats here make cl use x87 */

    lift = _mm_mul_ss(_mm_load_ss(&m1_spawnTbl279B60[k].lift10), _mm_set_ss(10.0f));
    lift = _mm_mul_ss(lift, _mm_load_ss(&a->scale70));
    y = _mm_sub_ss(_mm_load_ss((float *)(m->parts0C4 + part * 0x180 + 0x74)),
                   _mm_load_ss((float *)((uint8_t *)m + 0x74)));
    _mm_store_ss(&a->yOff0B4, _mm_add_ss(y, lift));
    row = &m1_spawnTbl279B60[k];
    a->f6C = 1.0f;
    (void)row;
}
