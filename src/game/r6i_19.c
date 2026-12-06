/* Area r6i, group 19: title game options page step 0x00070E90.
   Names inferred. */
#include "r6i.h"

extern uint32_t r6g_g42AC78;               /* 0x0042AC78 cursor row 0..4 */
extern int32_t  r6g_g428F20;               /* 0x00428F20 */
extern uint8_t  m1_itemPrev42C144[];       /* 0x0042C144 sprite */
extern uint8_t  m1_itemNext42C1E0[];       /* 0x0042C1E0 sprite */
extern uint8_t  a4c_obj428F40[];           /* 0x00428F40 fade object */
void sub_000150E0(void *spr, int a);
void sub_0005EB40(int on);

/* 0x00070E90: one frame of the game options page (page bytes at 0x00428F80, step in byte 2).
   Step 0 moves the cursor over the five options (wrapping), toggles the option under it (row 2
   also plays a rumble), confirms, cancels or resets them; 0x10/0x11 fade in; 0x20/0x21 fade out,
   restore the saved settings when cancelled, release the title textures, take the queued page
   and tail-call 0x0006DD40. */
void r6i_GameOptionsStep70E90(void)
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
            r6g_g42AC78 = r6g_g42AC78 > 0 ? r6g_g42AC78 - 1 : 4;
            goto moved;
        }
        if (held & 0x4000) {
            r6g_g42AC78 = r6g_g42AC78 < 4 ? r6g_g42AC78 + 1 : 0;
        moved:
            sub_000150E0(m1_itemPrev42C144, 0);
            sub_000150E0(m1_itemNext42C1E0, 0);
            sub_00048AF0(0);
            return;
        }
        if (held & 0xA000) {
            r6i_cfg413140.opt[r6g_g42AC78] = 1 - r6i_cfg413140.opt[r6g_g42AC78];
            sub_0005EB40(r6i_cfg413140.opt[2]);
            sub_00048AF0(0);
            if (r6g_g42AC78 == 2) {
                sub_0005EB10(0, 0x25);
                return;
            }
            if (r6g_g42AC78 == 5) {
                sub_00072F30(a4c_obj428F40, 1, 6.0f, 0, 2);
                r6g_g428F20 = 3;
                r6g_b428F80[4] = 6;
                r6g_b428F80[5] = 0;
                r6g_b428F80[6] = 0;
                r6g_b428F80[7] = 0;
            }
            return;
        }
        if (r1e_padMasks2C4AE8[0] & pressed) {
            r6g_b428F80[4] = 4;
            r6g_b428F80[5] = 0;
            r6g_b428F80[6] = 0x10;
            r6g_b428F80[7] = 0;
            r6g_b428F80[2] = 0x20;
            r6g_b428F80[3] = 1;
            sub_00048AF0(1);
            return;
        }
        if (r1e_padMasks2C4AE8[1] & pressed) {
            r6g_b428F80[4] = 4;
            r6g_b428F80[5] = 0;
            r6g_b428F80[6] = 0x10;
            r6g_b428F80[7] = 0;
            r6g_b428F80[2] = 0x20;
            r6g_b428F80[3] = 0;
            sub_00048AF0(2);
            return;
        }
        if (pressed & 0x800) {
            ((volatile int8_t *)r6i_cfg413140.opt)[0] = 1;
            ((volatile int8_t *)r6i_cfg413140.opt)[1] = 0;
            ((volatile int8_t *)r6i_cfg413140.opt)[2] = 1;
            ((volatile int8_t *)r6i_cfg413140.opt)[3] = 1;
            ((volatile int8_t *)r6i_cfg413140.opt)[4] = 1;
            sub_0005EB40(1);
            sub_00048AF0(1);
        }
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
            r6i_alpha42AC85 = 0x80;
            r6g_b428F80[2] = 0;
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
                sub_0005EB40((int8_t)(((volatile R6iScreenCfg *)&r6i_cfg413140)->a >> 16));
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
