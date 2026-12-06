/* Area m1, file 616: rebuild a rig's scaled matrix and place it (0x00188D00). Names inferred. */
#include <stdint.h>

typedef struct M1Rig616 {
    uint8_t unk00[8];
    int32_t own08;             /* +0x08 0: follow the object's model */
    uint8_t unk0C[0x14 - 0xC];
    float   scale14;           /* +0x14 */
    uint8_t unk18[0x24 - 0x18];
    float   axis24[3];         /* +0x24 per-row scale */
    uint8_t unk30[4];
    float   spin34[4];         /* +0x34 */
    float (*m44)[4];           /* +0x44 4x4 matrix */
    float  *out48;             /* +0x48 12 floats cleared */
} M1Rig616;

typedef struct M1Obj616 {
    uint8_t  unk00[0x20];
    uint8_t *model20;          /* +0x20 (matrix row 3 at +0x30) */
    uint8_t  unk24[0x60 - 0x24];
    float    pos60[4];
} M1Obj616;

typedef struct M1Step616 {
    uint8_t   unk000[0x278];
    M1Rig616 *rig278;
} M1Step616;

void sub_001AD940(float *m);                                  /* identity */
void sub_001ADBA0(float *d, const float *s, float k);         /* d = s * k */
void sub_000F6450(M1Obj616 *o, const float *spin);
void sub_000F5D40(void *d, const void *s);                    /* 16-byte copy */

/* 0x00188D00: reset the rig matrix to identity, scale its three rows by
   axis24[i] * scale14, apply the spin to o and move o's position into the
   rig's own matrix or o's model matrix; then clear the 12-float output.
   A volatile row count keeps the loop (cl would unroll it). */
void m1_RigRebuild188D00(M1Obj616 *o, M1Step616 *h)
{
    M1Rig616 *r = h->rig278;
    float (*m)[4];
    float *row;
    float *out;
    int i;
    volatile int rows;
    if (o == 0)
        return;
    m = r->m44;
    sub_001AD940(m[0]);
    rows = 3;
    i = 0;
    row = m[0];
    do {
        sub_001ADBA0(row, row, r->axis24[i] * r->scale14);
        i++;
        row += 4;
    } while (i < rows);
    sub_000F6450(o, r->spin34);
    if (r->own08 == 0)
        sub_000F5D40(o->model20 + 0x30, o->pos60);
    else
        sub_000F5D40(m[3], o->pos60);
    out = r->out48;
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = 0.0f;
    out[4] = 0.0f;
    out[5] = 0.0f;
    out[6] = 0.0f;
    out[7] = 0.0f;
    out[8] = 0.0f;
    out[9] = 0.0f;
    out[10] = 0.0f;
    out[11] = 0.0f;
}
