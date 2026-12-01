/* Area m1: collision body shared by the body-contact routines. Names inferred. */
#ifndef M1_BODY_H
#define M1_BODY_H
#include <stdint.h>

typedef struct M1Body M1Body;
typedef void (*M1BodyHitFn)(M1Body *self, M1Body *other, int pushed);
struct M1Body {
    uint8_t unk00[0xC];
    uint32_t flagsC;          /* +0x0C bit 0x400: never pushed */
    uint8_t unk10[0x50];
    float pos60[4];           /* +0x60 */
    uint8_t unk70[0x30];
    float offA0[3];           /* +0xA0 centre offset */
    uint8_t unkAC[4];
    float rB0;                /* +0xB0 radius */
    float hB4;                /* +0xB4 height */
    uint8_t unkB8[0x18];
    int32_t kindD0;           /* +0xD0 */
    M1BodyHitFn onHitD4;      /* +0xD4 */
    uint8_t unkD8[0x50];
    uint32_t flags128;        /* +0x128 bit 0: touched this frame */
};

#endif
