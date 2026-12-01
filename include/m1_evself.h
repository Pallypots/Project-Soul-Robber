/* Area m1: receiver of the pickup/hit event handler 0xC64D0 and the message it gets.
   Names inferred. */
#ifndef M1_EVSELF_H
#define M1_EVSELF_H
#include <stdint.h>

typedef struct M1EvSelf {
    uint8_t  unk000[0xD4];
    uint32_t hitCountD4;      /* +0x0D4 */
    uint8_t  unkD8[0x1B8 - 0xD8];
    int32_t  item1B8;         /* +0x1B8 carried item (0 = none) */
} M1EvSelf;

typedef struct M1EvMsg { int32_t f0; int32_t kind; } M1EvMsg;

#endif
