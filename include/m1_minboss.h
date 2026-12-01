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
    uint8_t  unk068[0xD4 - 0x68];
    int32_t  kindD4;                  /* +0x0D4 */
    uint8_t  unk0D8[0x16C - 0xD8];
    float    comboTime16C;            /* +0x16C */
    int32_t  combo170;                /* +0x170 */
} M1MinBossComp;

typedef struct M1MinBoss {
    uint8_t  unk000[0xC8];
    struct M1MinBoss *partnerC8;      /* +0x0C8 */
} M1MinBoss;

#endif
