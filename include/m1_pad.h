#ifndef M1_PAD_H
#define M1_PAD_H
/* Controller state for area m1: two pads of 0x4C bytes at 0x0042CA20. Names inferred. */
#include <stdint.h>

typedef struct M1Pad {
    int32_t  frame00;       /* +0x00  polls since start */
    uint32_t state04;      /* +0x04  0 none, 0x32..0x34 / 0x64..0x66 connect steps, 999 ready */
    int32_t  type08;        /* +0x08  controller type reported on connect */
    int32_t  present0C;     /* +0x0C  presence code (2 or 6 = usable) */
    uint8_t  deadZone[4];   /* +0x10  per stick axis, 40 by default */
    uint32_t btn14;         /* +0x14  buttons held (active high) */
    uint32_t btnNew18;      /* +0x18  buttons pressed this poll */
    int32_t  f1C, f20, f24;
    uint32_t dirs28;        /* +0x28  stick directions as d-pad bits */
    uint32_t dirsNew2C;     /* +0x2C  directions newly pressed */
    int32_t  f30, f34, f38;
    uint8_t  analog[16];    /* +0x3C  sticks after dead zone (0x7F = centre), then 12 raw bytes */
} M1Pad;

extern uint8_t m1_padPair3E05F0[2][2];     /* per pad, cleared on reset */

extern M1Pad m1_pads42CA20[2];

/* Last rumble levels sent per pad, 6-byte records at 0x003E0800. */
typedef struct M1PadRumble { uint8_t left, right; uint8_t unk02[4]; } M1PadRumble;
extern M1PadRumble m1_padRumble3E0800[2];

/* Raw controller report read by 0x001A9220, at 0x003E080C. */
typedef struct M1PadRaw {
    uint16_t packet00;
    uint8_t  btnHi02, btnLo03;  /* buttons, active low, big-endian */
    uint8_t  stick04[4];
    uint8_t  rest08[12];
} M1PadRaw;
extern M1PadRaw m1_padRaw3E080C;

#endif
