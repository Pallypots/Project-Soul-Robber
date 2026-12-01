/* Area r4d: screen state block (0x88 bytes) saved and set around the border draw, and the
   filled rectangle passed to 0x1A5F50. Names inferred. */
#ifndef R4D_BORDER_H
#define R4D_BORDER_H
#include <stdint.h>

typedef struct R4dScreenState {
    int32_t mode;             /* +0x00 */
    int32_t x, y, z;          /* +0x04 */
    int32_t w, h;             /* +0x10 */
    int32_t rest[28];         /* +0x18 */
} R4dScreenState;

typedef struct R4dFillRect {
    uint8_t  c[4];            /* +0x00 colour (c[0] not set by the border draw) */
    uint8_t  alpha;           /* +0x04 */
    uint8_t  unk05[7];
    uint32_t depth;           /* +0x0C */
    int16_t  x, y, w, h;      /* +0x10 */
} R4dFillRect;

#endif
