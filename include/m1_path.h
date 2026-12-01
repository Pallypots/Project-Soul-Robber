/* Area m1: waypoint nodes and the path pick written by 0x115000 / 0x12E190. Names inferred. */
#ifndef M1_PATH_H
#define M1_PATH_H
#include <stdint.h>

typedef struct M1PathNode2 { float pos[4]; int32_t link[2]; } M1PathNode2;   /* 0x18, ring of 6 at 0x31A3B0 */
typedef struct M1PathNode4 { float pos[4]; int32_t link[4]; } M1PathNode4;   /* 0x20, 8 at 0x31C618 */

typedef struct M1PathState {
    uint8_t unk00[0x3C];
    int32_t from3C;           /* +0x3C nearest node */
    int32_t to40;             /* +0x40 next node */
} M1PathState;

typedef struct M1PathAi { uint8_t unk000[0x278]; M1PathState *st; } M1PathAi;

/* State block of the 8-node user (0x12E190). */
typedef struct M1PathState8 {
    uint8_t  unk00[0xC];
    uint32_t flagsC;          /* +0x0C bit 0 must be clear */
    uint8_t  unk10[0x174 - 0x10];
    int32_t  from174;         /* +0x174 nearest node */
    int32_t  to178;           /* +0x178 next node */
} M1PathState8;
typedef struct M1PathAi8 { uint8_t unk000[0x278]; M1PathState8 *st; } M1PathAi8;

#endif
