#ifndef M1_UNIT_H
#define M1_UNIT_H
#include <stdint.h>

/* Area m1: spawned unit (enemy part) and its slot record. Names inferred. */

/* Model block reached through unit+0x20. */
typedef struct M1Mdl112 {
    uint8_t  unk00[0xC4];
    uint8_t *baseC4;           /* +0xC4 bone/link block */
} M1Mdl112;

typedef struct M1Unit518 {
    uint8_t unk000[4];
    int32_t id04;              /* +0x04 */
    int32_t kind08;            /* +0x08 */
    uint32_t flags0C;          /* +0x0C */
    uint8_t unk010[0x20 - 0x10];
    struct M1Mdl112 *mdl20;    /* +0x20 model */
    uint8_t unk024[0x50 - 0x24];
    float   rowA50[4];         /* +0x50 */
    float   rowB60[4];         /* +0x60 */
    float   scale70[4];        /* +0x70 */
    uint8_t unk080[0xA4 - 0x80];
    float   fA4;               /* +0xA4 */
    uint8_t unk0A8[0xB0 - 0xA8];
    float   fB0, fB4;          /* +0xB0 */
    uint8_t unk0B8[0xD0 - 0xB8];
    int32_t iD0;               /* +0xD0 */
    void  (*onFreeD4)(void);   /* +0xD4 */
    uint8_t unk0D8[0xDC - 0xD8];
    float   fDC;               /* +0xDC */
    uint8_t unk0E0[0xE8 - 0xE0];
    float   fE8;               /* +0xE8 */
    int32_t iEC, iF0, iF4;     /* +0xEC */
    uint8_t unk0F8[0xFC - 0xF8];
    float   fFC;               /* +0xFC */
    uint8_t unk100[0x118 - 0x100];
    int32_t i118, i11C, i120, i124; /* +0x118 */
} M1Unit518;

/* 0x198-byte slot record in the pool at 0x003F6160. */
typedef struct M1Slot112 {
    uint8_t  link00[0x10];     /* +0x00 */
    uint8_t  link10[0x4C - 0x10]; /* +0x10 */
    int32_t  used4C;           /* +0x4C */
    uint8_t  unk50[0x8C - 0x50];
    uint8_t  link8C[0xC8 - 0x8C]; /* +0x8C */
    M1Unit518 *partnerC8;      /* +0xC8 */
    uint8_t  unkCC[0xD8 - 0xCC];
    float    sizeD8;           /* +0xD8 */
    uint8_t  unkDC[0xE8 - 0xDC];
    M1Unit518 *partE8[5];      /* +0xE8 */
    uint8_t  unkFC[0x198 - 0xFC];
} M1Slot112;

#endif
