/* Area m1: mini-boss controller hit by 0x0010CF60 and its kind-5 component. Names inferred. */
#ifndef M1_MINBOSS_H
#define M1_MINBOSS_H
#include <stdint.h>

typedef struct M1MinBossFlags {
    uint8_t  unk000[0x414];
    int32_t  down414;                 /* +0x414 */
} M1MinBossFlags;

typedef struct M1MinBossComp {
    uint8_t  unk000[0x54];
    float    life54;                  /* +0x054 */
    uint8_t  unk058[0x64 - 0x58];
    M1MinBossFlags *flags64;          /* +0x064 */
    uint8_t  unk068[0x80 - 0x68];
    int32_t  step80;                  /* +0x080 intro step */
    uint8_t  unk084[4];
    float    timer88;                 /* +0x088 */
    uint8_t  unk08C[0xD4 - 0x8C];
    int32_t  kindD4;                  /* +0x0D4 */
    uint8_t  unk0D8[0x16C - 0xD8];
    float    comboTime16C;            /* +0x16C */
    int32_t  combo170;                /* +0x170 */
    uint8_t  unk174[0x17C - 0x174];
    int32_t  ready17C;                /* +0x17C set with ready180 when the fight starts */
    int32_t  ready180;                /* +0x180 */
    float    rate184;                 /* +0x184 */
} M1MinBossComp;

typedef struct M1MinBoss {
    uint8_t  unk000[4];
    int32_t  model04;                 /* +0x004 */
    int32_t  part08;                  /* +0x008 */
    uint32_t flags0C;                 /* +0x00C */
    uint8_t  unk010[0x50 - 0x10];
    float    rot50[3];                /* +0x050 */
    uint8_t  unk05C[4];
    float    pos60[3];                /* +0x060 */
    uint8_t  unk06C[0xC8 - 0x6C];
    struct M1MinBoss *partnerC8;      /* +0x0C8 */
} M1MinBoss;

#endif
