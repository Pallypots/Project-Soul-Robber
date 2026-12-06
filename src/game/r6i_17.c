/* Area r6i, group 17: title sound options page step 0x00071400.
   Names inferred. */
#include "r6i.h"

/* Volume sprites, 0x9C bytes each, entries 1..8 used. */
extern uint8_t r6i_bgmSpr42B2A0[][0x9C];   /* 0x0042B2A0 */
extern uint8_t r6i_seSpr42B780[][0x9C];    /* 0x0042B780 */
extern int8_t  r6i_opt413147;              /* 0x00413147 */
extern int8_t  r6i_bgm413148;              /* 0x00413148 music volume 0..8 */
extern int8_t  r6i_se413149;               /* 0x00413149 effect volume 0..8 */
extern uint32_t r6g_g42AC78;               /* 0x0042AC78 cursor row */

void   sub_000150B0(void *spr, int a);
void   sub_000150E0(void *spr, int a);
void   sub_00048620(int vol);
void   sub_00048620b(int vol);
void   sub_000486F0(int vol);
void   sub_000486F0b(int vol);
int8_t sub_001AB610(void);
void   sub_000479E0(int a);
int    sub_00048AF0b(int k);

/* 0x00071400: one frame of the sound options page (page bytes at
   0x00428F80, step in byte 2). Step 0 moves the cursor, changes the music
   or effect volume, confirms, cancels or resets; 0x10/0x11 fade in;
   0x20/0x21 fade out, restore the saved settings when cancelled, release
   the title textures, take the queued page and tail-call 0x0006DD40. */
void r6i_SoundOptionsStep71400(void)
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
            if (r6g_g42AC78 > 0) {
                r6g_g42AC78--;
                sub_00048AF0(0);
                return;
            }
            r6g_g42AC78 = 1;
            sub_00048AF0b(0);
            return;
        }
        if (held & 0x4000) {
            if (r6g_g42AC78 < 1) {
                r6g_g42AC78++;
                sub_00048AF0(0);
                return;
            }
            r6g_g42AC78 = 0;
            sub_00048AF0b(0);
            return;
        }
        if (held & 0x8000) {
            if (r6g_g42AC78 == 0) {
                if (r6i_bgm413148 <= 0)
                    return;
                sub_000150B0(r6i_bgmSpr42B2A0[r6i_bgm413148], 3);
                sub_000150E0(r6i_bgmSpr42B2A0[r6i_bgm413148], 0);
                r6i_bgm413148--;
                sub_00048620(r6i_bgm413148 * 0x7FF);
                sub_00048AF0(0);
                return;
            }
            if (r6i_se413149 <= 0)
                return;
            sub_000150B0(r6i_seSpr42B780[r6i_se413149], 3);
            sub_000150E0(r6i_seSpr42B780[r6i_se413149], 0);
            r6i_se413149--;
            goto se_vol;
        }
        if (held & 0x2000) {
            if (r6g_g42AC78 == 0) {
                if (r6i_bgm413148 >= 8)
                    return;
                r6i_bgm413148++;
                sub_000150B0(r6i_bgmSpr42B2A0[r6i_bgm413148], 2);
                sub_000150E0(r6i_bgmSpr42B2A0[r6i_bgm413148], 0);
                sub_00048620b(r6i_bgm413148 * 0x7FF);
                sub_00048AF0(0);
                return;
            }
            if (r6i_se413149 >= 8)
                return;
            r6i_se413149++;
            sub_000150B0(r6i_seSpr42B780[r6i_se413149], 2);
            sub_000150E0(r6i_seSpr42B780[r6i_se413149], 0);
        se_vol:
            sub_000486F0(r6i_se413149 * 0x7FF);
            sub_00048AF0(0);
            return;
        }
        if (r1e_padMasks2C4AE8[14] & pressed)
            return;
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
            uint8_t (*p)[0x9C];
            int8_t v;
            for (p = &r6i_seSpr42B780[1]; p < &r6i_seSpr42B780[9]; p++) {
                sub_000150B0(p - 8, 0);
                sub_000150B0(p, 0);
            }
            v = sub_001AB610();
            r6i_opt413147 = v;
            r6i_bgm413148 = 8;
            r6i_se413149 = 8;
            sub_000479E0(v);
            sub_00048620(r6i_bgm413148 * 0x7FF);
            sub_000486F0b(r6i_se413149 * 0x7FF);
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
                sub_000479E0(((volatile R6iScreenCfg *)&r6i_cfg413140)->b >> 24);
                sub_00048620(r6i_bgm413148 * 0x7FF);
                sub_000486F0b(r6i_se413149 * 0x7FF);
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
