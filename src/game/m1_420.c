/* Area m1, file 420: HUD frame draw. Names inferred. */
#include <stdint.h>
#include "m1_hud.h"

extern float   m1_hudTrack37FAA0[2];
extern int32_t a1b_i37FA9C;
/* Each draw step takes the display-list write position and returns the new one. Several
   take it in a register (0x28360 EAX, 0x28460 EDI, 0x22E70 EAX, others unconfirmed);
   written here as ordinary parameters. */
void *sub_000233D0(void *dl);
void *sub_00023970(void *dl);
void *sub_00028080(void *dl);
void *m1_HudSprite27A70(void *dl, float x, float y, float z, uint32_t col, int32_t e);
void *m1_KeyPrompt28360(void *dl);
void *m1_HeadCounter28460(void *dl);
void *sub_00023330(void *dl);
void *sub_00023020(void *dl);
void *r1i_HudOrbitDraw(void *dl);
int   sub_0019BE60(uint32_t mask);
void *r1d_TrackApplyC(void *dl, void *t);
void  r1i_SeqPlayUpdate(void *spr);
void *sub_00027130(void *dl);
void *sub_000229B0(void *dl);
void *sub_00027C90(void *dl);

/* 0x0002C4E0: draw one HUD frame: the fixed layers, the visible item sprite (alpha over its
   colour at its x/y), key prompt, head counter, orbit; unless input 0x4001 is held, the
   mode-1 marker track at (219, 192); then the closing layers. */
void *m1_HudFrame2C4E0(void *dl)
{
    M1HudItem *it = &m1_hudItem37DA98;
    dl = sub_000233D0(dl);
    dl = sub_00023970(dl);
    dl = sub_00028080(dl);
    if (it->flags & 1)
        dl = m1_HudSprite27A70(dl, (float)it->x, (float)it->y, 1.0f,
                               (uint32_t)it->alpha << 24 | it->colour, it->sprite);
    dl = m1_KeyPrompt28360(dl);
    dl = m1_HeadCounter28460(dl);
    dl = sub_00023330(dl);
    dl = sub_00023020(dl);
    dl = r1i_HudOrbitDraw(dl);
    if (sub_0019BE60(0x4001) != 1 && a1b_i37FA9C == 1) {
        m1_hudTrack37FAA0[0] = 219.0f;
        m1_hudTrack37FAA0[1] = 192.0f;
        dl = r1d_TrackApplyC(dl, m1_hudTrack37FAA0);
        r1i_SeqPlayUpdate(m1_hudTrack37FAA0);
    }
    dl = sub_00027130(dl);
    dl = sub_000229B0(dl);
    return sub_00027C90(dl);
}
