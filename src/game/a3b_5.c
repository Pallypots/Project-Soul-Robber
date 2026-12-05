/* Area a3b, file 5: timed effect emitter create at 0x00034390. Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct A3bEmit {
    uint8_t unk00[0x20];
    float   pos20[4];                 /* +0x20 */
    float   dir30[4];                 /* +0x30 */
    uint8_t unk40[0x50 - 0x40];
    float   f50;                      /* +0x50 */
    int32_t motion54;                 /* +0x54 */
    uint8_t unk58[0x5C - 0x58];
    float   f5C;                      /* +0x5C */
    int32_t frames60;                 /* +0x60 */
    int32_t steps64;                  /* +0x64 */
    float   scale68;                  /* +0x68 */
    uint8_t unk6C[0x74 - 0x6C];
    int32_t start74;                  /* +0x74 random start frame */
} A3bEmit;
A3bEmit *sub_00033410(int k);
void sub_000F5D40(float *dst, const float *src);
int  sub_001C7EE1(void);              /* rand */
int  r1e_MotionFrame(int a, int b, int c);

/* 0x00034390: claim an emitter, set its position, direction and two parameters, 4 frames per step, scale 1,
   a random start frame within frames*steps, and its motion from (a, b, c). Returns the emitter or 0. */
A3bEmit *a3b_EmitNew(int a, int b, int c, const float *pos, const float *dir, float f50, float f5C)
{
    A3bEmit *e = sub_00033410(1);
    if (e == 0)
        return 0;
    sub_000F5D40(e->pos20, pos);
    sub_000F5D40(e->dir30, dir);
    e->f50 = f50;
    e->f5C = f5C;
    e->frames60 = 4;
    e->scale68 = 1.0f;
    e->start74 = _mm_cvtt_ss2si(_mm_set_ss((float)sub_001C7EE1() * 3.0518509e-05f * (float)(e->steps64 * e->frames60)));
    e->motion54 = r1e_MotionFrame(a, b, c);
    return e;
}
