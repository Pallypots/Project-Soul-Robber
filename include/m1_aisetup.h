/* Area m1: enemy body and AI block filled in by the set-up at 0x001453B0. Names inferred. */
#ifndef M1_AISETUP_H
#define M1_AISETUP_H
#include <stdint.h>

typedef struct M1AiBody {
    uint8_t  unk000[4];
    int32_t  kind04;                  /* +0x004 */
    int32_t  sub08;                   /* +0x008 */
    uint8_t  unk00C[4];
    uint32_t flags10;                 /* +0x010 */
    uint8_t  unk014[0x70 - 0x14];
    float    scale70[3];              /* +0x070 */
    float    alpha7C;                 /* +0x07C */
    uint8_t  unk080[0xB0 - 0x80];
    float    reachB0;                 /* +0x0B0 */
    uint8_t  unk0B4[0xD0 - 0xB4];
    int32_t  shadowD0;                /* +0x0D0 */
    uint8_t  unk0D4[0xDC - 0xD4];
    float    floorDC;                 /* +0x0DC */
    uint8_t  unk0E0[0xE8 - 0xE0];
    float    senseE8;                 /* +0x0E8 */
    uint8_t  unk0EC[4];
    int32_t  modeF0;                  /* +0x0F0 */
    int32_t  modeF4;                  /* +0x0F4 */
    uint8_t  unk0F8[4];
    float    floorFC;                 /* +0x0FC */
    uint8_t  unk100[0x118 - 0x100];
    int32_t  mode118;                 /* +0x118 */
    int32_t  mode11C;                 /* +0x11C */
    int32_t  mode120;                 /* +0x120 */
    int32_t  mode124;                 /* +0x124 */
} M1AiBody;

typedef struct M1AiRig {
    uint8_t  unk00[8];
    int32_t  joint08;                 /* +0x08 */
    int32_t  joint0C;                 /* +0x0C */
    float    lift10;                  /* +0x10 */
    float    range14;                 /* +0x14 */
    float    time18;                  /* +0x18 */
    int32_t  count1C;                 /* +0x1C */
} M1AiRig;

typedef void (*M1AiFn)(void);

typedef struct M1AiHost {
    uint8_t  unk000[0x24];
    int32_t  mode24;                  /* +0x024 */
    float    near28;                  /* +0x028 */
    float    far2C;                   /* +0x02C */
    const void *moves30;              /* +0x030 */
    uint8_t  unk034[0x40 - 0x34];
    M1AiFn   hook40;                  /* +0x040 */
    uint8_t  unk044[0x4C - 0x44];
    uint32_t flags4C;                 /* +0x04C */
    uint8_t  unk050[0x270 - 0x50];
    float    height270;               /* +0x270 */
    float    height274;               /* +0x274 */
    M1AiRig *rig278;                  /* +0x278 */
    M1AiFn   tick27C;                 /* +0x27C */
    uint8_t  unk280[0x288 - 0x280];
    M1AiFn   hit288;                  /* +0x288 */
    const void *tblA28C;              /* +0x28C */
    const void *tblB290;              /* +0x290 */
    const void *tblC294;              /* +0x294 */
    M1AiFn   step298;                 /* +0x298 */
    M1AiFn   end29C;                  /* +0x29C */
} M1AiHost;

#endif
