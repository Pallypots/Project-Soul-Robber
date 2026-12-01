/* Area m1: motion block driven by 0xC9840 (and reset by 0xC7340). m1_223.c (M1Mot223)
   still carries a per-file copy to merge. Names inferred. */
#ifndef M1_MOTBLK_H
#define M1_MOTBLK_H
#include <stdint.h>

typedef struct M1MotNode { uint8_t unk00[0x20]; void *model20; } M1MotNode;
typedef struct M1MotBlock {
    uint32_t flags0;          /* +0x00 bit 0x40000000: finished */
    float    t4;              /* +0x04 timer */
    uint8_t  unk08[8];
    int32_t  phase10;         /* +0x10 0 count down, 8 start, 9 run */
    float    pos14[4];        /* +0x14 */
    uint8_t  unk24[0xE8 - 0x24];
    M1MotNode *ndE8;          /* +0xE8 */
} M1MotBlock;

#endif
