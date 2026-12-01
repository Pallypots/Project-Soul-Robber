#ifndef M1_GAME_H
#define M1_GAME_H
/* Game state record returned by 0x000E0770 in area m1. Names inferred. m1_116.c (M1Mode116)
   and m1_280.c (M1Gm280) still carry per-file copies to merge. */
#include <stdint.h>

typedef struct M1GameState {
    uint8_t  unk000[0x324];
    int32_t  mode;          /* +0x324 */
    uint8_t  unk328[4];
    int32_t  f32C;          /* +0x32C */
} M1GameState;

M1GameState *sub_000E0770(void);
int32_t      acb_Get3F0A7C(void);   /* 0x000E3380 */

#endif
