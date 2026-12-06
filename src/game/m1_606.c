/* Area m1, file 606: fill a draw slot from its source record (0x000EAB00). Names inferred. */
#include <stdint.h>

typedef struct M1Slot606 {     /* 0x30 bytes */
    float   f00;
    float   f04;
    int32_t w08, w0C, w10, w14, w18;
    float   f1C;
    int32_t w20, w24, w28;
    float   f2C;
} M1Slot606;

typedef struct M1Rec606 {      /* 0x28 bytes */
    int32_t w00, w04, w08, w0C, w10;
    uint8_t unk14[4];
    int32_t w18, w1C, w20;
    uint8_t unk24[4];
} M1Rec606;

typedef struct M1Set606 {
    uint8_t   unk000[0x6D4];
    M1Slot606 slot6D4[4];       /* +0x6D4 */
    uint8_t   unk794[0x7B0 - 0x794];
    M1Rec606  rec7B0[4];        /* +0x7B0 */
} M1Set606;

typedef struct M1Src606 {
    uint8_t unk00[0xC];
    uint8_t idx0C;
    uint8_t unk0D[3];
    int32_t i10;
} M1Src606;

/* 0x000EAB00: copy source record idx0C into draw slot idx0C, size from
   i10 * 0.001, both weights 1. The original addresses two fields as
   (i * 3 + 0x6F) * 16 and (i + 0x32) * 40 from the set base; volatile
   locals keep those forms (cl would fold them into the slot/record or
   rewrite i * 3 + 0x6F as (i + 0x25) * 3). */
void m1_SlotFill0EAB00(M1Set606 *a, M1Src606 *b)
{
    M1Slot606 *s;
    uint32_t i;
    volatile uint32_t v;
    if (a == 0 || b == 0)
        return;
    i = b->idx0C;
    s = &a->slot6D4[i];
    s->f00 = b->i10 * 0.001f;
    s->f04 = b->i10 * 0.001f;
    s->w08 = a->rec7B0[b->idx0C].w00;
    s->w0C = a->rec7B0[b->idx0C].w04;
    s->w10 = a->rec7B0[b->idx0C].w08;
    s->w14 = a->rec7B0[b->idx0C].w0C;
    s->w18 = a->rec7B0[b->idx0C].w10;
    v = i * 3;
    *(float *)((uint8_t *)a + ((v + 0x6F) << 4)) = 1.0f;
    s->w20 = a->rec7B0[b->idx0C].w18;
    s->w24 = a->rec7B0[b->idx0C].w1C;
    v = b->idx0C + 0x32;
    s->w28 = *(int32_t *)((uint8_t *)a + v * 40);
    s->f2C = 1.0f;
}

/* 0x000E16E0: as 0x000EAB00 for slot i with size f; here the record field
   +0x20 is addressed as (i * 5 + 0xFA) * 8. */
void m1_SlotFill0E16E0(M1Set606 *a, int i, float f)
{
    M1Slot606 *s;
    M1Rec606 *r;
    volatile uint32_t v;
    if (a == 0)
        return;
    s = &a->slot6D4[i];
    r = &a->rec7B0[i];
    s->w08 = r->w00;
    s->w0C = r->w04;
    s->w10 = r->w08;
    s->w14 = r->w0C;
    s->w18 = r->w10;
    s->f00 = f;
    s->f04 = f;
    v = i * 3;
    v = (v + 0x6F) << 4;
    *(float *)((uint8_t *)a + v) = 1.0f;
    s->w20 = r->w18;
    s->w24 = r->w1C;
    v = i * 5;
    v = v + 0xFA;
    s->w28 = *(int32_t *)((uint8_t *)a + v * 8);
    s->f2C = 1.0f;
}
