/* Area m1: mini-boss controller hit by 0x0010CF60 and its kind-5 component. Names inferred. */
#ifndef M1_MINBOSS_H
#define M1_MINBOSS_H
#include <stdint.h>

typedef struct M1MinBossFlags {
    uint8_t  unk000[0x414];
    int32_t  down414;                 /* +0x414 */
} M1MinBossFlags;

typedef struct M1MinBossAnim {
    uint8_t  unk00[8];
    int32_t  cur08;                   /* +0x08 current animation */
    uint8_t  unk0C[0x14 - 0x0C];
    void    *ctl14;                   /* +0x14 controller */
} M1MinBossAnim;

struct M1MinBoss;
typedef struct M1MinBossComp {
    uint8_t  unk000[0x54];
    float    life54;                  /* +0x054 */
    uint8_t  unk058[0x64 - 0x58];
    M1MinBossFlags *flags64;          /* +0x064 */
    float    f68;                     /* +0x068 */
    uint8_t  unk06C[0x80 - 0x6C];
    int32_t  step80;                  /* +0x080 intro step */
    uint8_t  unk084[4];
    float    timer88;                 /* +0x088 */
    uint8_t  unk08C[0xC8 - 0x8C];
    struct M1MinBoss *partnerC8;      /* +0x0C8 */
    uint8_t  unk0CC[0xD4 - 0xCC];
    int32_t  kindD4;                  /* +0x0D4 */
    uint8_t  unk0D8[0x14C - 0xD8];
    int32_t  mode14C;                 /* +0x14C */
    uint8_t  unk150[0x15C - 0x150];
    float    vel15C[4];               /* +0x15C jump velocity */
    float    comboTime16C;            /* +0x16C */
    int32_t  combo170;                /* +0x170 */
    uint8_t  unk174[0x17C - 0x174];
    int32_t  ready17C;                /* +0x17C set with ready180 when the fight starts */
    int32_t  ready180;                /* +0x180 */
    float    rate184;                 /* +0x184 */
    int32_t  band188;                 /* +0x188 player distance band 0-3 */
} M1MinBossComp;

typedef struct M1MinBoss {
    uint8_t  unk000[4];
    int32_t  model04;                 /* +0x004 */
    int32_t  part08;                  /* +0x008 */
    uint32_t flags0C;                 /* +0x00C */
    uint8_t  unk010[0x30 - 0x10];
    M1MinBossAnim *anim30;            /* +0x030 */
    uint8_t  unk034[0x50 - 0x34];
    float    rot50[3];                /* +0x050 */
    uint8_t  unk05C[4];
    float    pos60[3];                /* +0x060 */
    uint8_t  unk06C[0xC8 - 0x6C];
    struct M1MinBoss *partnerC8;      /* +0x0C8 */
    uint8_t  unk0CC[0x10C - 0xCC];
    float    f10C;                    /* +0x10C */
    uint8_t  unk110[0x128 - 0x110];
    uint8_t  flags128;                /* +0x128 */
} M1MinBoss;

#endif
