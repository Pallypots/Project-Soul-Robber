#ifndef M1_SCRIPT_H
#define M1_SCRIPT_H
/* Scene script record for area m1 (pointer at 0x003F6130, 0x314 bytes). Names inferred.
   m1_104.c (M1Scr104) and m1_107.c (M1Scr107) still carry per-file copies to merge. */
#include <stdint.h>

typedef struct M1Script {
    uint8_t  unk000[0x8C];
    void    *cam;           /* +0x8C  scripted camera actor */
    uint8_t  unk090[0x1A8 - 0x90];
    int16_t  phase;         /* +0x1A8 */
    uint8_t  unk1AA[2];
    float    timer;         /* +0x1AC */
    uint8_t  unk1B0[0x1C0 - 0x1B0];
    int32_t  camTaken;      /* +0x1C0 */
    uint8_t  unk1C4[0x1CC - 0x1C4];
    int32_t  dir;           /* +0x1CC */
    uint8_t  unk1D0[0x208 - 0x1D0];
    float    limit;         /* +0x208 */
    int32_t  paired;        /* +0x20C */
    int32_t  probed;        /* +0x210 */
    uint8_t  unk214[0x314 - 0x214];
} M1Script;

extern M1Script *m1_scr3F6130;

#endif
