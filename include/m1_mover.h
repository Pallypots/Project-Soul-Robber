#ifndef M1_MOVER_H
#define M1_MOVER_H
/* Movement controller (the second argument of 0xF0C80, passed in EBP by 0xF2000's routine).
   Names inferred; which object owns it is not known yet. */
#include <stdint.h>

typedef struct M1Mover {
    uint8_t  unk000[0x64];
    void    *owner;         /* +0x64 */
    uint8_t  unk068[0xA4 - 0x68];
    float    yaw;           /* +0xA4 */
    uint8_t  unk0A8[0xF0 - 0xA8];
    float    vel[4];        /* +0xF0 */
    uint8_t  unk100[0x110 - 0x100];
    int32_t  turnState;     /* +0x110 */
    float    targetYaw;     /* +0x114 */
} M1Mover;

#endif
