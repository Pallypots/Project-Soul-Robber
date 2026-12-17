/* Area m1, file 740: emitter range check (0x001B6B70). Names inferred. */
#include <stdint.h>

typedef struct M1EmCam740 {
    uint8_t unk000[0x230];
    float   box230[4];          /* +0x230 centre (w = half size) */
    uint8_t unk240[0x270 - 0x240];
    float   pos270[4];          /* +0x270 */
    uint8_t unk280[0x294 - 0x280];
    float   r294;               /* +0x294 */
} M1EmCam740;
typedef struct M1Em740 {
    uint8_t  unk00[0x70];
    float    pos70[4];          /* +0x70 */
    uint8_t  unk80[0xB8 - 0x80];
    uint32_t flagsB8;           /* +0xB8 */
} M1Em740;

extern M1EmCam740 *m1_g40F334;

void  sub_001AD9B0(float *dst, const float *a, const float *b);   /* 4-wide a - b */
void  sub_001AD9F0(float *dst, const float *a, const float *b);   /* a - b */
float m1_Sqrtf1A3F50(float x);
void  r4_EmitStart(M1Em740 *e);

/* 0x001B6B70: if emitter e lies inside the camera's box and within twice
   its radius of the camera, starts it and returns 0; otherwise clears its
   0x100 flag and returns 1. */
int m1_EmitInRange1B6B70(M1Em740 *e)
{
    float b[4], d[4];
    float r, nr;

    sub_001AD9B0(b, m1_g40F334->box230, e->pos70);
    r = b[3];
    if (0.0f > r) {
        r = 0.0f - r;
        b[3] = r;
    }
    nr = 0.0f - r;
    if (nr > b[0] || b[0] > r || nr > b[1] || b[1] > r || nr > b[2] || b[2] > r)
        goto out;
    sub_001AD9F0(d, m1_g40F334->pos270, e->pos70);
    if (m1_Sqrtf1A3F50((float)((double)d[2] * d[2] + (double)d[1] * d[1] + (double)d[0] * d[0]))
            > m1_g40F334->r294 + m1_g40F334->r294)
        goto out;
    r4_EmitStart(e);
    return 0;
out:
    e->flagsB8 &= ~0x100u;
    return 1;
}
