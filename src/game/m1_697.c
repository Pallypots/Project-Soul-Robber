/* Area m1, file 697: fill a draw slot's colours from a source (0x000EA9F0). Names inferred. */
#include <stdint.h>

/* Per-file views (same set layout as m1_606.c). */
typedef struct M1Slot697 {     /* 0x30 bytes */
    float   sizeA;             /* +0x00 */
    float   sizeB;             /* +0x04 */
    int32_t w08, w0C;          /* +0x08 */
    float   colA[4];           /* +0x10 rgb, w = 1 */
    float   colB[4];           /* +0x20 rgb, w = 1 */
} M1Slot697;
typedef struct M1Set697 {
    uint8_t   unk000[0x6D4];
    M1Slot697 slot6D4[4];      /* +0x6D4 */
} M1Set697;
typedef struct M1Src697 {
    uint8_t unk00[0xC];
    uint8_t idx0C;             /* +0x0C slot index */
    uint8_t colA0D[3];         /* +0x0D rgb bytes */
    uint8_t colB10[3];         /* +0x10 rgb bytes */
    uint8_t unk13;
    int32_t w14, w18;          /* +0x14 */
    int32_t size1C;            /* +0x1C */
} M1Src697;

/* 0x000EA9F0: fill draw slot idx0C from src: both sizes size*0.001, the two
   words, and both colours from bytes (1/128 scale, w = 1). The original
   addresses the first w as (i * 3 + 0x6F) * 16 from the set base; a
   volatile i * 3 keeps that form (precedent m1_606). */
void m1_SlotColours0EA9F0(M1Set697 *a, M1Src697 *b)
{
    M1Slot697 *s;
    uint32_t i;
    volatile uint32_t v;
    if (a == 0 || b == 0)
        return;
    i = b->idx0C;
    s = &a->slot6D4[i];
    s->sizeA = b->size1C * 0.001f;
    s->sizeB = b->size1C * 0.001f;
    s->w08 = b->w14;
    s->w0C = b->w18;
    s->colA[0] = b->colA0D[0] * 0.0078125f;
    s->colA[1] = b->colA0D[1] * 0.0078125f;
    s->colA[2] = b->colA0D[2] * 0.0078125f;
    v = i * 3;
    *(float *)((uint8_t *)a + ((v + 0x6F) << 4)) = 1.0f;
    s->colB[0] = b->colB10[0] * 0.0078125f;
    s->colB[1] = b->colB10[1] * 0.0078125f;
    s->colB[2] = b->colB10[2] * 0.0078125f;
    s->colB[3] = 1.0f;
}
