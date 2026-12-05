/* Joint records shared by m1_249 and m1_496. */
#pragma once
#include <stdint.h>

typedef struct M1JP249 { uint8_t unk00[0x10]; float v10[2]; float f18; uint8_t unk1C[4]; float f20; } M1JP249;
typedef struct M1JM249 { uint8_t unk00[0x30]; float v30[4]; } M1JM249;
typedef struct M1JB249 { M1JM249 m; uint8_t unk40[0x108 - 0x40]; } M1JB249;      /* 0x108-byte bone */
typedef struct M1JS249 { uint8_t unk00[0xC4]; M1JB249 *bonesC4; } M1JS249;
typedef struct M1JH249 { uint8_t unk00[0x20]; M1JS249 *skel20; } M1JH249;
typedef struct M1JO249 {
    uint8_t  unk00[0x24];
    float    rot24[3];                /* +0x24 */
    float    scale30;                 /* +0x30 */
    uint8_t  unk34[0x58 - 0x34];
    M1JP249  joints58[4];             /* +0x58, 0x24 each */
    M1JH249 *hostE8;                  /* +0xE8 */
} M1JO249;
