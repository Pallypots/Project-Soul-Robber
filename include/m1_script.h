#ifndef M1_SCRIPT_H
#define M1_SCRIPT_H
/* Scene script record for area m1 (pointer at 0x003F6130, 0x314 bytes). Names inferred.
   m1_104.c (M1Scr104) and m1_107.c (M1Scr107) still carry per-file copies to merge. */
#include <stdint.h>

typedef struct M1Script {
    uint8_t  unk000[0x8C];
    void    *cam;           /* +0x8C  scripted camera actor */
    uint8_t  unk090[0x98 - 0x90];
    int32_t  busy;          /* +0x98  set while a throw lands (0x103C40) */
    uint8_t  unk09C[0x198 - 0x9C];
    float    home[4];       /* +0x198 point the carried distance is measured from */
    int16_t  phase;         /* +0x1A8 */
    uint8_t  unk1AA[2];
    float    timer;         /* +0x1AC */
    float    shake;         /* +0x1B0  4.2 on landing (inferred) */
    uint8_t  unk1B4[0x1C0 - 0x1B4];
    int32_t  camTaken;      /* +0x1C0 */
    int32_t  caught;        /* +0x1C4 */
    int32_t  done;          /* +0x1C8  1 = finish with script step 3 */
    int32_t  dir;           /* +0x1CC */
    float    vel[3];        /* +0x1D0  thrown-body velocity */
    uint8_t  unk1DC[4];
    float    grav;          /* +0x1E0  subtracted from vel[1] each frame */
    float    dist;          /* +0x1E4  distance carried so far */
    uint8_t  unk1E8[0x208 - 0x1E8];
    float    limit;         /* +0x208 */
    int32_t  paired;        /* +0x20C */
    int32_t  probed;        /* +0x210 */
    float    aim[4];        /* +0x214  point the thrower turns toward */
    uint8_t  unk224[0x314 - 0x224];
} M1Script;

extern M1Script *m1_scr3F6130;

#endif
