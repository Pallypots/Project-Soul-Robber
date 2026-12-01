/* Area m1: state block of the quarter-turn enemy (ai +0x278), used by 0x180E00 and 0x1814C0.
   m1_270.c (M1Q270) still carries a per-file copy to merge. Names inferred. */
#ifndef M1_QUARTER_H
#define M1_QUARTER_H
#include <stdint.h>

typedef struct M1QuarterModel {
    uint8_t unk00[0x40];
    float   mat40[12];        /* +0x40 world matrix rows 0-2 */
    float   pos70[4];         /* +0x70 matrix row 3 (position) */
} M1QuarterModel;

typedef struct M1QuarterBody {
    uint8_t unk00[0x54];
    float   yaw54;            /* +0x54 */
} M1QuarterBody;

typedef struct M1QuarterState {
    M1QuarterBody *body0;     /* +0x00 */
    uint8_t unk04[4];
    int32_t quad8;            /* +0x08 */
    int16_t hitC;             /* +0x0C nonzero while hit */
    uint8_t unkE[2];
    float   t10;              /* +0x10 time in the state */
    uint8_t unk14[4];
    float   cool18;           /* +0x18 steering pause */
    float   shotT1C;          /* +0x1C time since the last shot */
    float   limit20;          /* +0x20 state length */
    float   vel24[4];         /* +0x24 (aim point in 0x180EF0) */
    M1QuarterModel *gun34;    /* +0x34 */
    float   pitch38;          /* +0x38 */
} M1QuarterState;

typedef struct M1QuarterAi { uint8_t unk000[0x278]; M1QuarterState *st; } M1QuarterAi;

#endif
