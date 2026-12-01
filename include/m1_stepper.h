#ifndef M1_STEPPER_H
#define M1_STEPPER_H
/* A phase/timer controller used by area m1 routines at 0x16D5E0, 0x170750 and 0x170F60 (the second
   argument; r3_SetState16C820 reads its +0x74 block). Names inferred. */
#include <stdint.h>

typedef struct M1Stepper {
    uint8_t  unk00[0x4C];
    uint8_t  flags4C;       /* +0x4C bit 0: timed (0x170C70) */
    uint8_t  unk4D[3];
    int32_t  kind;          /* +0x50 handler index (table 0x31F540) */
    int32_t  phase;         /* +0x54 */
    float    progress;      /* +0x58  (0x170750 waits for it to pass 1) */
    union {                 /* +0x5C */
        float timer;        /* counts down (0x16D5E0) */
        float vec[4];       /* reset to (0, 0, 0, 1) by 0x170750 */
    };
    uint8_t  unk6C[0x70 - 0x6C];
    float    timeLeft;      /* +0x70 */
    void    *block;         /* +0x74 */
} M1Stepper;

/* Part slot table (pointer at 0x003F92EC, 12 slots of 0x150 bytes in 0x16FBC0).
   m1_228.c (M1Slot228) still carries a per-file copy to merge. */
typedef struct M1PartSlot {
    uint8_t  unk00[4];
    int32_t  mode;          /* +0x04  8 = numbered part, 9 = special */
    int32_t  id;            /* +0x08 */
    uint8_t  unk0C[0x150 - 0x0C];
} M1PartSlot;

extern M1PartSlot *m1_parts3F92EC;

#endif
