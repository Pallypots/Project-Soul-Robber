/* Area r4g, file 18: tint all four corners of a screen quad (0x001A4190). Names inferred. */
#include <stdint.h>

typedef struct R4gColor18 { float v[4]; } R4gColor18;
typedef struct R4gQuad18 {
    uint8_t    unk00[0x10];
    R4gColor18 c10;            /* +0x10 */
    uint8_t    unk20[0x20];
    R4gColor18 c40;            /* +0x40 */
    uint8_t    unk50[0x20];
    R4gColor18 c70;            /* +0x70 */
    uint8_t    unk80[0x20];
    R4gColor18 cA0;            /* +0xA0 */
} R4gQuad18;

/* 0x001A4190 (regargs q=EAX r=XMM0): give every corner of q the colour
   (r, g, b, a). */
void r4g_QuadTint1A4190(R4gQuad18 *q, float r, float g, float b, float a)
{
    R4gColor18 c;

    c.v[0] = r;
    c.v[1] = g;
    c.v[2] = b;
    c.v[3] = a;
    q->cA0 = c;
    q->c70 = c;
    q->c40 = c;
    q->c10 = c;
}
