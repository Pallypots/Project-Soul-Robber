/* Area m1, file 631: link beam update (0x000C9790). Names inferred. */
#include <stdint.h>

typedef struct M1Body631 { uint8_t unk00[0x70]; float pos70[4]; } M1Body631;
typedef struct M1Beam631 {
    uint8_t    unk00[0x20];
    M1Body631 *body20;        /* +0x20 */
    uint8_t    unk24[0xA0 - 0x24];
    float      dirA0[4];      /* +0xA0 */
    float      wB0, hB4;      /* +0xB0 */
} M1Beam631;
typedef struct M1Lk631 {
    uint32_t   flags0;        /* bit 0: live */
    uint8_t    unk04[4];
    int32_t    lvl8;          /* +0x08 */
    uint8_t    unk0C[0x34 - 0x0C];
    float      v34[4];        /* +0x34 target */
    uint8_t    unk44[0x64 - 0x44];
    M1Beam631 *beam64;        /* +0x64 */
} M1Lk631;                    /* 0x68 bytes */
/* The same record seen from its +8 field, where the orig's walk pointer sits. */
typedef struct M1LkAt8631 {
    int32_t    lvl;           /* record +0x08 */
    uint8_t    unk04[0x2C - 0x04];
    float      v[4];          /* record +0x34 */
    uint8_t    unk3C[0x5C - 0x3C];
    M1Beam631 *beam;          /* record +0x64 */
} M1LkAt8631;
extern M1Lk631 m1_ents41CEC0[3];       /* 0x0041CEC0 */
void sub_001AD9F0(float *d, const float *a, const float *b);
void sub_000C6D50(M1Lk631 *l);
void sub_000C8990(M1Lk631 *l);

/* 0x000C9790: for each live link beam set the beam width and height to
   (level * 0.35 + 1) * 5, aim it from its body to the target and run the two
   per-beam updates. The walk pointer is biased to +8 as in the orig. */
void sub_000C9790(void)
{
    uint8_t *q;
    for (q = (uint8_t *)&m1_ents41CEC0[0] + 8; (int32_t)q < (int32_t)((uint8_t *)&m1_ents41CEC0[3] + 8); q += sizeof(M1Lk631)) {
        uint8_t *volatile vq = q;
        M1Lk631 *l = (M1Lk631 *)(vq - 8);
        M1LkAt8631 *r = (M1LkAt8631 *)vq;
        M1Beam631 *b;
        if (!(l->flags0 & 1))
            continue;
        b = r->beam;
        b->wB0 = ((float)r->lvl * 0.35f + 1.0f) * 5.0f;
        b->hB4 = ((float)r->lvl * 0.35f + 1.0f) * 5.0f;
        sub_001AD9F0(b->dirA0, r->v, b->body20->pos70);
        sub_000C6D50(l);
        sub_000C8990(l);
    }
}
