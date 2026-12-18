/* Shared animated-sprite record for area m1 (0x9C bytes, set up by 0x14D00; same layout as
   R1iSprite / R6gSprite of other areas). Names inferred. */
#ifndef M1_SPRITE_H
#define M1_SPRITE_H
#include <stdint.h>

typedef struct M1Sprite {
    float    x, y;              /* +0x00 */
    int32_t  track;             /* +0x08 */
    int32_t  key;               /* +0x0C */
    float    time;              /* +0x10 frames left on the current key */
    float    rot;               /* +0x14 */
    int32_t  z;                 /* +0x18 */
    float    sx, sy;            /* +0x1C */
    uint32_t flags;             /* +0x24 1 done, 2 loop, 4 hold, 8 paused, 0x80 ended */
    int32_t  changed;           /* +0x28 */
    int32_t  value;             /* +0x2C */
    int32_t  i30;               /* +0x30 */
    float    rate;              /* +0x34 */
    float    span;              /* +0x38 */
    void    *data;              /* +0x3C */
    int32_t  u40;
    int32_t  tex[6];            /* +0x44 extra texture handles */
    uint8_t  u5C[0x80 - 0x5C];
    union {
        float    f80;           /* +0x80 */
        int32_t  blend80;       /* +0x80 used as an int blend mode by 0xE7640 */
    };
    uint8_t  u84[4];
    float    speed;             /* +0x88 */
    uint32_t color;             /* +0x8C */
    uint8_t  u90[0x0C];
} M1Sprite;                     /* 0x9C bytes */

void sub_00014D00(M1Sprite *s, void *bank, int tex);   /* set up from a bank */
void sub_00014E30(M1Sprite *s, int a, int b, int c, int d);
void sub_000150B0(M1Sprite *s, int frame);

#endif
