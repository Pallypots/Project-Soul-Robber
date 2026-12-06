/* Area a60: title screen state, sprites and layout tables. Names inferred. */
#ifndef A60_TITLE_H
#define A60_TITLE_H
#include <stdint.h>

typedef struct A60Sprite {      /* animated sprite, 0x9C bytes (set up by 0x00014D00) */
    uint8_t  u00[0x44];
    int32_t  tex[3];            /* +0x44 extra texture layers */
    uint8_t  u50[0x9C - 0x50];
} A60Sprite;

typedef struct A60TitleState {  /* 0x00428F80 */
    uint8_t  page[4];           /* +0x00 page, sub page, two option bytes */
    uint8_t  u04[4];
    int32_t  mode08;            /* +0x08 */
    int32_t  cursor0C;          /* +0x0C */
    int32_t  item10;            /* +0x10 */
    uint8_t  u14[4];
    uint8_t  alpha[3];          /* +0x18 */
    uint8_t  u1B[0x28 - 0x1B];
    uint8_t  b28;               /* +0x28 */
    uint8_t  u29[0x30 - 0x29];
    int32_t  swap30;            /* +0x30 */
} A60TitleState;

typedef union A60Pair { struct { float x, y; }; struct { int32_t bx, by; }; } A60Pair;   /* position or scale (copied as raw dwords) */
typedef struct A60LayoutEnt { A60Pair p, q; } A60LayoutEnt;   /* 16 bytes */
typedef struct A60Layout { A60LayoutEnt e[5]; } A60Layout;    /* 0x50 bytes */

typedef struct A60TitleWork {   /* block at a60_work42C5E8 */
    uint8_t  u00000[0xF8880];
    uint8_t  anim[0xF91E8 - 0xF8880];   /* +0xF8880 */
    uint8_t  owner[0x20];               /* +0xF91E8 */
    int32_t  h9208;                     /* +0xF9208 */
    int32_t  h920C;                     /* +0xF920C */
} A60TitleWork;

#endif
