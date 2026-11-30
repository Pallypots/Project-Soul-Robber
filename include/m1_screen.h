#ifndef M1_SCREEN_H
#define M1_SCREEN_H
/* Shared screen/frame-loop types for area m1. Names inferred. m1_142.c still carries a
   per-file copy of the screen slot (M1Scr142) to merge. */
#include <stdint.h>

/* One screen command-buffer slot (m1_scrTbl42CAC8, indexed by m1_scrIdx42CAC0). */
typedef struct M1ScreenSlot {
    void    *top;           /* +0x00  current write position */
    int32_t  a;             /* +0x04 */
    int32_t  b;             /* +0x08 */
} M1ScreenSlot;

/* A colour tint: four bytes plus a level (seen at 0x3DE6B0 and 0x3DE7A0). */
typedef struct M1Tint {
    uint8_t  c[4];          /* +0x00 */
    float    level;         /* +0x04 */
} M1Tint;

extern int32_t      m1_scrIdx42CAC0;
extern M1ScreenSlot m1_scrTbl42CAC8[];

#endif
