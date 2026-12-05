/* Shared types for the m1 effect callbacks run by 0x189DA0 (stack args o, a). Names inferred. */
#ifndef M1_FXCTL_H
#define M1_FXCTL_H
#include <stdint.h>

/* Effect controller (second argument of the effect step callbacks; same object as R4iActor). */
typedef struct M1FxCtl {
    uint8_t  unk00[0x60];
    int32_t  step;          /* +0x60 */
    uint8_t  unk64[0x6C - 0x64];
    float    time;          /* +0x6C time in the step */
    float    timer;         /* +0x70 time left */
    void    *work;          /* +0x74 per-effect work block */
} M1FxCtl;

/* Work block of the soul-drain orb effects (0x1991F0 family). */
typedef struct M1OrbWork {
    void    *owner;         /* +0x00 */
    void    *chain;         /* +0x04 attached effect chain, 0 = none */
    uint32_t flags;         /* +0x08 bit 0 = burst done */
    uint8_t  unk0C[0x18 - 0x0C];
    float    drain;         /* +0x18 */
} M1OrbWork;

/* Joint record returned by 0x1D0F0 (only the field used here). */
typedef struct M1Joint {
    uint8_t  unk00[0x38];
    float    f38;           /* +0x38 */
} M1Joint;

void sub_00189DA0(void *o, M1FxCtl *a, int step);   /* switch the effect step */

#endif
