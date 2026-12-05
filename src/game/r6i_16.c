/* Area r6i: title screen-adjust page step (r6i_16). Names inferred. */
#include "r6i.h"

void r4e_SetBrightness(int x);   /* 0x001A76A0 alias keeps the two moves apart */

/* 0x00071940: one frame of the screen-adjust page (step in page byte 2). Step 0 moves the
   picture by 5 with 0x8000 (left, down to -75) / 0x2000 (right, up to 75), confirm queues
   page 4 step 0x10 keeping the setting (flag 1, sound 1), cancel queues it restoring the
   saved setting (flag 0, sound 2), 0x800 centres it; steps 0x10/0x11 fade in over 30
   frames; steps 0x20/0x21 fade out, wait for the record count, restore the saved setting
   when cancelled, release the title textures and tail-call 0x0006DD40. */
void r6i_ScreenAdjustStep(void)
{
    uint32_t pressed, dir;
    volatile uint8_t *pg = r6g_b428F80;        /* byte stores kept separate, as in the original */
    R6iScreenCfg *volatile sv;                 /* keeps the saved block's base address */

    sub_0004ECD0(0);
    pressed = sub_0004ECE0(0);
    dir = sub_0004ECF0(0);
    sub_0004ED00(0);
    pressed |= sub_0004ED20(0);
    dir |= sub_0004ED40(0);

    switch (r6g_b428F80[2]) {
    case 0:
        if (dir & 0x8000) {
            if (r6i_cfg413140.x <= -75)
                break;
            r6i_cfg413140.x -= 5;
            r4e_SetBrightness(r6i_cfg413140.x);
            sub_00048AF0(0);
            break;
        }
        if (dir & 0x2000) {
            if (r6i_cfg413140.x >= 75)
                break;
            r6i_cfg413140.x += 5;
            sub_001A76A0(r6i_cfg413140.x);
            sub_00048AF0(0);
            break;
        }
        if (r1e_padMasks2C4AE8[0] & pressed) {
            pg[4] = 4;
            pg[5] = 0;
            pg[6] = 0x10;
            pg[7] = 0;
            pg[2] = 0x20;
            pg[3] = 1;
            sub_00048AF0(1);
            break;
        }
        if (r1e_padMasks2C4AE8[1] & pressed) {
            pg[4] = 4;
            pg[5] = 0;
            pg[6] = 0x10;
            pg[7] = 0;
            pg[2] = 0x20;
            pg[3] = 0;
            sub_00048AF0(2);
            break;
        }
        if (pressed & 0x800) {
            r6i_cfg413140.x = 0;
            sub_001A76A0(0);
            sub_00048AF0(1);
        }
        break;
    case 0x10:
        r6g_b428F80[2]++;
        r6i_timer42AC80 = 30.0f;
        r6i_alpha42AC84 = 0;
        /* fall through */
    case 0x11:
        a60_StepByFrame(&r6i_timer42AC80, 0);
        r6i_alpha42AC84 = (uint8_t)(int)((30.0f - r6i_timer42AC80) * 4.266667f);
        if (r6i_timer42AC80 <= 0.0f) {
            r6g_b428F80[2] = 0;
            r6i_alpha42AC85 = 0x80;
        }
        break;
    case 0x20:
        r6g_b428F80[2]++;
        r6i_timer42AC80 = 30.0f;
        r6i_alpha42AC84 = 0x80;
        /* fall through */
    case 0x21:
        a60_StepByFrame(&r6i_timer42AC80, 0);
        r6i_alpha42AC84 = (uint8_t)(int)(r6i_timer42AC80 * 4.266667f);
        if (r6i_timer42AC80 <= 0.0f) {
            r6i_alpha42AC84 = 0;
            if (sub_00053C90() != 0)
                break;
            if (r6g_b428F80[3] == 0) {
                sv = &a60_work42C5E8->savedCfg;
                r6i_cfg413140 = *(const R6iScreenCfg *)sv;
                sub_001A76A0(r6i_cfg413140.x);
            }
            r6i_TitleReleaseTextures();
            r6g_b428F80[0] = r6g_b428F80[4];
            r6g_b428F80[1] = r6g_b428F80[5];
            r6g_b428F80[2] = r6g_b428F80[6];
            r6g_b428F80[3] = r6g_b428F80[7];
            sub_0006DD40();
        }
        break;
    }
}
