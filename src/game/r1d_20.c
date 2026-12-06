/* Area r1d, file 20: full-screen sprite draw (0x00037910). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>

typedef struct R1dFill20 {
    int32_t  rgba00[4];          /* +0x00 colour, 0..255 ints */
    uint8_t  unk10[0x14];
    int32_t  layer24;            /* +0x24 */
    int32_t  tex28;              /* +0x28 index into r1d_texIds2836EC */
    float    size2C;             /* +0x2C */
    int32_t  mode30;             /* +0x30 1 random offset, 2 given offset */
    int32_t  pulse34;            /* +0x34 */
    float    off38[2];           /* +0x38 */
    float    phase40;            /* +0x40 */
} R1dFill20;

/* screen quad handed to 0x1A5D90 */
typedef struct R1dQuad20 {
    float    rgba[4];            /* +0x00 */
    float    uv0[2];             /* +0x10 */
    float    xy[2];              /* +0x18 */
    float    w;                  /* +0x20 */
    volatile float h;            /* +0x24 */
    float    uv1[2];             /* +0x28 */
    float    z;                  /* +0x30 */
} R1dQuad20;

extern int32_t r1d_texIds2836EC[];               /* 0x002836EC */
void  r4b_Get412F40(void);
int   aab_Rand(void);
float sub_001A3ED0(float a);                     /* sine */
void  sub_001ADBA0(float *d, const float *a, float k);   /* scale */
void *sub_001B9CA0(int a, int layer, int b);
void  sub_001A69C0(int tex, int stage);
void  a1a_Enable_1A6E40(int on);
void  sub_001A6E80(int on);
void  sub_001A5D90(R1dQuad20 *q);

/* 0x00037910 (regargs p=ESI b=EDI): draw p's colour over the whole 640x480
   screen with texture tex28, scrolled by a random (mode 1) or given (mode 2)
   offset; in mode 2 with pulse34 set the colour is scaled by sin(phase * pi). */
void *sub_00037910(R1dFill20 *p, int b, int a)
{
    R1dQuad20 q;
    float c[4];
    float o[2];
    void *h;

    r4b_Get412F40();
    c[0] = (float)p->rgba00[0];
    c[1] = (float)p->rgba00[1];
    c[2] = (float)p->rgba00[2];
    c[3] = (float)p->rgba00[3];
    switch (p->mode30) {
    case 1:
        o[0] = (float)aab_Rand() * 3.0518509e-05f;
        o[1] = (float)aab_Rand() * 3.0518509e-05f;
        break;
    case 2:
        o[0] = p->off38[0];
        o[1] = p->off38[1];
        if (p->pulse34)
            sub_001ADBA0(c, c, sub_001A3ED0(p->phase40 * 3.1415927f));
        break;
    default:
        o[0] = 0.0f;
        o[1] = 0.0f;
        break;
    }
    h = sub_001B9CA0(a, p->layer24, b);
    q.rgba[0] = c[0];
    q.rgba[1] = c[1];
    q.rgba[2] = c[2];
    q.rgba[3] = c[3];
    q.uv0[0] = 0.0f;
    q.uv0[1] = 0.0f;
    q.xy[0] = o[0];
    q.xy[1] = o[1];
    q.w = 640.0f;
    q.h = 480.0f;
    q.uv1[0] = p->size2C + o[0];
    q.uv1[1] = p->size2C * 0.5f + o[1];
    q.z = 16770000.0f;
    sub_001A69C0(r1d_texIds2836EC[p->tex28], 0);
    a1a_Enable_1A6E40(0);
    sub_001A6E80(0);
    if (q.h != 0.0f)
        sub_001A5D90(&q);
    a1a_Enable_1A6E40(1);
    sub_001A6E80(1);
    return h;
}
