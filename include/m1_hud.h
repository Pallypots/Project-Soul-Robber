/* Area m1: HUD item record at 0x37DA98 as read by the HUD frame draw. The same memory is
   R1dSeqC in r1d.h (flags +0x08), to merge. Names inferred. */
#ifndef M1_HUD_H
#define M1_HUD_H
#include <stdint.h>

typedef struct M1HudItem {
    int16_t  x, y;            /* +0x00 */
    uint8_t  unk04[4];
    uint8_t  flags;           /* +0x08 bit 0: visible */
    uint8_t  unk09[0x38 - 0x09];
    uint8_t  alpha;           /* +0x38 */
    uint8_t  unk39[0x40 - 0x39];
    int32_t  sprite;          /* +0x40 */
    uint8_t  unk44[4];
    uint32_t colour;          /* +0x48 low 24 bits */
} M1HudItem;

extern M1HudItem m1_hudItem37DA98;

#endif
