/* Area m1: kind-5 component of the guarded boss hit by 0x000F0750. Names inferred. */
#ifndef M1_BOSSHIT_H
#define M1_BOSSHIT_H
#include <stdint.h>

typedef struct M1BossHitComp {
    uint8_t  unk000[0x54];
    float    life54;                  /* +0x054 */
    uint8_t  unk058[0x64 - 0x58];
    void    *cam64;                   /* +0x064 */
    uint8_t  unk068[0x8C - 0x68];
    int32_t  counter8C;               /* +0x08C may counter a guarded hit */
    uint8_t  unk090[0xC8 - 0x90];
    float    shakeC8;                 /* +0x0C8 */
    float    shakeCC;                 /* +0x0CC */
    uint8_t  unk0D0[0xE0 - 0xD0];
    float    timeE0;                  /* +0x0E0 */
    uint8_t  unk0E4[0x100 - 0xE4];
    int32_t  guard100;                /* +0x100 guarding */
    int32_t  blocks104;               /* +0x104 hits blocked */
} M1BossHitComp;

typedef struct M1BossHitObj {
    uint8_t  unk00[0x60];
    float    pos60[4];                /* +0x60 */
} M1BossHitObj;

#endif
