/* Area m2, file 27: gather a triangle strip's hits along a segment (0x000845D0). Names inferred. */
#include <stdint.h>

typedef struct M2Vtx27 { float x, y, z; uint32_t flags; } M2Vtx27;   /* flags bit 15: emit the triangle ending here */
typedef struct M2Strip27 { int32_t n0; uint8_t unk04[0xC]; M2Vtx27 v[1]; } M2Strip27;
typedef struct M2Item27 { float pts[5][4]; uint8_t unk50[0x10]; } M2Item27;   /* 0x60 bytes */
typedef struct M2Out27 { uint32_t cap; uint32_t n4; uint8_t unk08[4]; M2Item27 *itemsC; } M2Out27;

void a3c_VecCopy(float *d, const float *s);
int  sub_00080470(float *a, float *b, float *c, const float *p0, const float *p1, float *hit, float *nrm);

/* 0x000845D0: for each triangle k of the strip whose last vertex has flag
   bit 15, while out has room: copy it into the next free item (winding
   flipped on odd k, w = 1) and keep it if it is hit by the segment p0..p1
   (0x80470). Returns the number of items added; out->n4 is left to the
   caller. Bit 15 is tested as the sign of the low half (test ch,ch). */
uint32_t sub_000845D0(M2Out27 *out, M2Strip27 *s, const float *p0, const float *p1)
{
    M2Item27 *it;
    M2Vtx27 *v;
    uint32_t n;
    int k, o;

    n = out->n4;
    it = &out->itemsC[n];
    v = s->v;
    for (k = 0; k < s->n0 - 2; k++, v++) {
        if (n >= out->cap)
            break;
        if ((int16_t)v[2].flags < 0) {
            a3c_VecCopy(it->pts[0], &v[0].x);
            o = k & 1;
            a3c_VecCopy(it->pts[1], &v[o + 1].x);
            a3c_VecCopy(it->pts[2], &v[2 - o].x);
            it->pts[2][3] = 1.0f;
            it->pts[1][3] = 1.0f;
            it->pts[0][3] = 1.0f;
            if (sub_00080470(it->pts[0], it->pts[1], it->pts[2], p0, p1, it->pts[3], it->pts[4]) == 1) {
                it++;
                n++;
            }
        }
    }
    return n - out->n4;
}
