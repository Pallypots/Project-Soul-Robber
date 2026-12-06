/* Area m1, file 635: HUD item and key sequences, gauge (0x0002C3C0). Names inferred. */
#include <stdint.h>
#include "m1_hud.h"

extern uint32_t r1f_flags37DAA0;        /* 0x0037DAA0 item sequence flags */
extern int32_t  m1_item37DAA4;          /* 0x0037DAA4 item sequence state */
extern uint32_t r1d_seqE37F480;         /* 0x0037F480 key sequence flags */
extern int32_t  m1_sm37F484;            /* 0x0037F484 key sequence state */
extern int32_t  m1_hud37FB70;           /* 0x0037FB70 */
extern uint8_t  r1i_itemA37DAD0;        /* 0x0037DAD0 item alpha */
extern int32_t  r1i_itemV37DAD8;        /* 0x0037DAD8 item label */
extern uint32_t r1i_itemCol37DAE0;      /* 0x0037DAE0 item colour */
void sub_0002C150(void);
void sub_0002C1B0(void);
void sub_00029680(void);
void sub_00029770(void);
void sub_00029850(void);
void sub_000298C0(void);
void sub_0002B140(void);
void sub_0002B230(void);
void sub_0002B310(void);
/* Each draw step takes the display-list write position and returns the new one
   (0x28360 takes it in EAX; written as an ordinary parameter). */
void *m1_HudSprite27A70(void *dl, float x, float y, float z, uint32_t col, int32_t e);
void *m1_KeyPrompt28360(void *dl);
void *sub_00027130(void *dl);
void *sub_000229B0(void *dl);

/* 0x0002C3C0: step the item and key sequences, then draw the visible item
   sprite (its alpha over its colour, at its x/y, label 0x0037DAD8), the key
   prompt and the gauge with 0x0037FB70 set for the duration. */
void m1_HudItemKey2C3C0(void *dl)
{
    sub_0002C150();
    sub_0002C1B0();
    switch (m1_item37DAA4) {
    case 0: r1f_flags37DAA0 &= ~1u; break;
    case 1: sub_00029680(); break;
    case 2: sub_00029770(); break;
    case 3: sub_00029850(); break;
    case 4: sub_000298C0(); break;
    }
    switch (m1_sm37F484) {
    case 0: r1d_seqE37F480 &= ~1u; break;
    case 1: sub_0002B140(); break;
    case 2: sub_0002B230(); break;
    case 3: sub_0002B310(); break;
    }
    m1_hud37FB70 = 1;
    if (m1_hudItem37DA98.flags & 1)
        dl = m1_HudSprite27A70(dl, (float)m1_hudItem37DA98.x, (float)m1_hudItem37DA98.y, 1.0f,
                               ((uint32_t)r1i_itemA37DAD0 << 24) | r1i_itemCol37DAE0, r1i_itemV37DAD8);
    sub_000229B0(sub_00027130(m1_KeyPrompt28360(dl)));
    m1_hud37FB70 = 0;
}
