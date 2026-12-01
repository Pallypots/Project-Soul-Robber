/* Area m1: player-side actor block used by the input reactions (0xCC510, 0xCC840...).
   m1_21.c still carries a per-file copy (M1Act150) to merge. Names inferred. */
#ifndef M1_ACT150_H
#define M1_ACT150_H
#include <stdint.h>

typedef struct M1ActIn {
    uint8_t  unk000[0xD4];
    int32_t  modeD4;           /* +0x0D4 */
    uint8_t  unk0D8[0xEC - 0xD8];
    uint32_t stateEC;          /* +0x0EC action bits */
    float    holdF0;           /* +0x0F0 */
    uint8_t  unk0F4[0x150 - 0xF4];
    uint32_t flags150;         /* +0x150 */
    uint8_t  unk154[0x204 - 0x154];
    int32_t  armed204;         /* +0x204 */
    uint8_t  unk208[0x5F0 - 0x208];
    int32_t  voice5F0;         /* +0x5F0 sound handle, < 0 none */
    uint8_t  unk5F4[0x600 - 0x5F4];
    int32_t  fx600;            /* +0x600 held effect */
} M1ActIn;

#endif
