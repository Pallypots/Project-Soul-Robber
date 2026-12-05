/* Shared types for the message window driven by 0x3FCE0 (area m1). Names inferred. */
#ifndef M1_MSGWIN_H
#define M1_MSGWIN_H
#include <stdint.h>

/* Text cursor object (same layout as A60Text / R6cText, more fields named). */
typedef struct M1Text {
    uint8_t  unk00[0x1C];
    float    shown;         /* +0x1C characters revealed, -1 = whole page */
    int32_t  sel;           /* +0x20 highlighted choice */
    int32_t  count;         /* +0x24 number of choices */
    int32_t  len;           /* +0x28 */
    char     buf[0x800];    /* +0x2C */
    int32_t  pos;           /* +0x82C start of the current page */
} M1Text;

/* Message window controller. */
typedef struct M1MsgWin {
    uint32_t flags;         /* +0x00 1 type out, 2 choices, 4 no cancel, 0x20 left/right, 0x40 sounds */
    int32_t  state;         /* +0x04 1 typing, 2 waiting, 3 next page, 4 fast typing */
    M1Text  *text;          /* +0x08 */
    float    speed;         /* +0x0C characters per frame unit */
    float    wait;          /* +0x10 auto-advance countdown */
    float    delay;         /* +0x14 auto-advance time, 0 = off */
    int32_t  choice;        /* +0x18 1-based pick, 0 = cancelled */
} M1MsgWin;

#endif
