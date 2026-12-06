/* Area r1c: the HUD state block at 0x0037C4F8 (health gauge part). Names inferred. */
#ifndef R1C_HUD_H
#define R1C_HUD_H
#include <stdint.h>

typedef struct R1cSprite {      /* animated sprite, 0x9C bytes (same layout as R1kSprite) */
    float    x, y;              /* +0x00 */
    uint8_t  u08[0x1C - 0x08];
    float    sx, sy;            /* +0x1C scale */
    uint8_t  u24[0x80 - 0x24];
    int32_t  mode;              /* +0x80 */
    uint8_t  u84[0x8C - 0x84];
    uint32_t color;             /* +0x8C */
    uint8_t  u90[0x9C - 0x90];
} R1cSprite;

typedef struct R1cTrack {       /* 0x44-byte track record (run by 0x000184D0) */
    uint8_t  u00[0x2C];
    int16_t  x, y;              /* +0x2C */
    uint8_t  u30[0x44 - 0x30];
} R1cTrack;

typedef struct R1cHudPt { int16_t x, y; } R1cHudPt;

typedef struct R1cHud {
    uint32_t  flags;            /* +0x000 */
    int16_t   baseX, baseY;     /* +0x004 gauge origin */
    int16_t   barX, barY;       /* +0x008 bar offset */
    R1cHudPt  pips[15];         /* +0x00C pip offsets */
    uint8_t   flags48;          /* +0x048 bit 0: gauge shown */
    uint8_t   u049[3];
    int32_t   mode;             /* +0x04C */
    uint8_t   u050[0x74 - 0x50];
    uint8_t   alpha;            /* +0x074 */
    uint8_t   u075;
    int16_t   shake;            /* +0x076 */
    int32_t   hpMax;            /* +0x078 */
    int32_t   hp;               /* +0x07C */
    uint8_t   u080[8];
    uint16_t  popMask;          /* +0x088 pips whose pop track is running */
    uint16_t  popCap;           /* +0x08A cap pop track running */
    uint8_t   u08C[4];
    R1cSprite pip[15];          /* +0x090 */
    R1cSprite cap;              /* +0x9B4 */
    R1cSprite bar;              /* +0xA50 */
    R1cTrack  pipTrk[15];       /* +0xAEC */
    R1cTrack  capTrk;           /* +0xEE8 */
} R1cHud;
extern R1cHud r1c_hud37C4F8;    /* 0x0037C4F8 */

#endif
