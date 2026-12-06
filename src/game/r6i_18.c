/* Area r6i, group 18: title screen-position options page step 0x00071C30.
   Names inferred. */
#include "r6i.h"

void r4e_SetSafeViewport(void);
void r4e_SetDepthRange(float x, float y);

/* 0x00071C30: one frame of the screen-position options page (page bytes at 0x00428F80, step in
   byte 2). Step 0 moves the picture up/down (-8..8) or left/right (-16..16, by 2), confirms,
   cancels or resets, then applies the offset; 0x10/0x11 fade in; 0x20/0x21 fade out, restore
   the saved settings when cancelled, release the title textures, take the queued page and
   tail-call 0x0006DD40. */
void r6i_ScreenPosStep71C30(void)
{
    uint32_t pressed, held;

    sub_0004ECD0(0);
    pressed = sub_0004ECE0(0);
    held = sub_0004ECF0(0);
    sub_0004ED00(0);
    pressed |= sub_0004ED20(0);
    held |= sub_0004ED40(0);

    switch (r6g_b428F80[2]) {
    case 0:
        if (held & 0x1000) {
            if (r6i_cfg413140.y0B > -8) {
                r6i_cfg413140.y0B--;
                r4e_SetSafeViewport();
                sub_00048AF0(0);
            }
        } else if (held & 0x4000) {
            if (r6i_cfg413140.y0B < 8) {
                r6i_cfg413140.y0B++;
                r4e_SetSafeViewport();
                sub_00048AF0(0);
            }
        } else if (held & 0x8000) {
            if (r6i_cfg413140.x0A > -16) {
                r6i_cfg413140.x0A -= 2;
                r4e_SetSafeViewport();
                sub_00048AF0(0);
            }
        } else if (held & 0x2000) {
            if (r6i_cfg413140.x0A < 16) {
                r6i_cfg413140.x0A += 2;
                r4e_SetSafeViewport();
                sub_00048AF0(0);
            }
        } else if (r1e_padMasks2C4AE8[0] & pressed) {
            r6g_b428F80[4] = 4;
            r6g_b428F80[5] = 0;
            r6g_b428F80[6] = 0x10;
            r6g_b428F80[7] = 0;
            r6g_b428F80[2] = 0x20;
            r6g_b428F80[3] = 1;
            sub_00048AF0(1);
        } else if (r1e_padMasks2C4AE8[1] & pressed) {
            r6g_b428F80[4] = 4;
            r6g_b428F80[5] = 0;
            r6g_b428F80[6] = 0x10;
            r6g_b428F80[7] = 0;
            r6g_b428F80[2] = 0x20;
            r6g_b428F80[3] = 0;
            sub_00048AF0(2);
        } else if (pressed & 0x800) {
            r6i_cfg413140.x0A = 0;
            r6i_cfg413140.y0B = 0;
            r4e_SetSafeViewport();
            sub_00048AF0(1);
        }
        r4e_SetDepthRange((float)r6i_cfg413140.x0A, (float)r6i_cfg413140.y0B);
        return;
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
        return;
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
                return;
            if (r6g_b428F80[3] == 0) {
                R6iScreenCfg *c = &a60_work42C5E8->savedCfg;
                r6i_cfg413140 = *c;
                {
                    int32_t v = ((volatile R6iScreenCfg *)&r6i_cfg413140)->c;
                    r4e_SetDepthRange((float)(int8_t)(v >> 16), (float)(v >> 24));
                }
                r4e_SetSafeViewport();
            }
            r6i_TitleReleaseTextures();
            r6g_b428F80[0] = r6g_b428F80[4];
            r6g_b428F80[1] = r6g_b428F80[5];
            r6g_b428F80[2] = r6g_b428F80[6];
            r6g_b428F80[3] = r6g_b428F80[7];
            sub_0006DD40();
        }
        return;
    }
}
