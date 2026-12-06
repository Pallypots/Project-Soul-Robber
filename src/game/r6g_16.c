/* Area r6g: menu page 2 step (r6g_16). Names inferred. */
#include "r6g.h"

/* Pad bit masks of the menu (pointer at 0x002C4AE8): [0] confirm, [1] back. */
extern uint32_t *a3c_g2C4AE8;
extern uint8_t  r6d_b428F84;            /* 0x00428F84 */
extern uint8_t  m1_b428F85;             /* 0x00428F85 */
extern uint8_t  m1_b428F86;             /* 0x00428F86 */
extern uint8_t  m1_b428F87;             /* 0x00428F87 */
extern float    r6g_fade42A020;         /* 0x0042A020 fade timer */
extern uint8_t  a60_b42A024;            /* 0x0042A024 fade alpha */
extern uint8_t  a60_b42A025;            /* 0x0042A025 fade alpha */
extern uint32_t a60_flags413428;        /* 0x00413428 */
extern uint32_t r6g_flags41342C;        /* 0x0041342C */
extern int32_t  r6h_g42A01C;            /* 0x0042A01C */
uint32_t m1_PadHeld04ECD0(int pad);
uint32_t sub_0004ECF0(int pad);
uint32_t sub_0004ED00(int pad);
uint32_t sub_0004ED20(int pad);
uint32_t sub_0004ED40(int pad);
int   sub_000CF790(void *p, int n);
void  a60_StepByFrame(float *v, int dir);
int   a50_RecsCount(void);
int   sub_00084C00(const void *p, int a);
int   sub_001B9FC0(int handle);

/* 0x00063E00: one step of menu page 2 (phase byte r6g_b428F80[2]). Phase 0 moves the
   cursor over the four items (skipping items whose stat 8+i is negative) or leaves with button 1;
   0x10/0x11 and 0x20/0x21 fade in and out; 0x30..0x33 swap in the images of the newly
   selected item and fade them back in. */
void r6g_MenuPage2Step(void)
{
    uint32_t held, rep;
    int32_t old;

    m1_PadHeld04ECD0(0);
    held = sub_0004ECE0(0);
    rep = sub_0004ECF0(0);
    sub_0004ED00(0);
    held |= sub_0004ED20(0);
    rep |= sub_0004ED40(0);
    switch (r6g_b428F80[2]) {
    case 0:
        if (rep & 0x1000) {
            old = r6g_menuItem42A018;
            do {
                r6g_menuItem42A018 = (uint32_t)r6g_menuItem42A018 > 0 ? r6g_menuItem42A018 - 1 : 3;
            } while (sub_000CF790(&g_stats, r6g_menuItem42A018 + 8) < 0);
            if (old == r6g_menuItem42A018) return;
            sub_00048AF0(0);
            r6g_b428F80[2] = 0x30;
            return;
        }
        if (rep & 0x4000) {
            old = r6g_menuItem42A018;
            do {
                r6g_menuItem42A018 = (uint32_t)r6g_menuItem42A018 < 3 ? r6g_menuItem42A018 + 1 : 0;
            } while (sub_000CF790(&g_stats, r6g_menuItem42A018 + 8) < 0);
            if (old == r6g_menuItem42A018) return;
            r6g_b428F80[2] = 0x30;
            sub_00048AF0(0);
            return;
        }
        if (a3c_g2C4AE8[0] & held) return;
        if (!(a3c_g2C4AE8[1] & held)) return;
        r6d_b428F84 = 2;
        m1_b428F85 = 0;
        m1_b428F86 = 0x10;
        m1_b428F87 = 0;
        r6g_b428F80[2] = 0x20;
        sub_00048AF0(2);
        return;
    case 0x10:
        r6g_fade42A020 = 30.0f;
        a60_b42A025 = 0;
        a60_b42A024 = 0;
        r6g_b428F80[2]++;
    case 0x11:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A025 = a60_b42A024 = (uint8_t)(int)(__int64)((30.0f - r6g_fade42A020) * 4.2666667f);
        if (r6g_fade42A020 <= 0.0f) {
            r6g_b428F80[2] = 0;
            a60_b42A025 = 0x80;
            a60_b42A024 = 0x80;
        }
        return;
    case 0x20:
        a60_b42A025 = 0x80;
        a60_b42A024 = 0x80;
        r6g_b428F80[2]++;
        r6g_fade42A020 = 30.0f;
    case 0x21:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A025 = a60_b42A024 = (uint8_t)(int)(__int64)(r6g_fade42A020 * 4.2666667f);
        if (r6g_fade42A020 <= 0.0f) {
            r6g_flags41342C |= a60_flags413428 & 0x1E00;
            a60_b42A025 = 0;
            a60_b42A024 = 0;
            r6g_g428F20 = 3;
        }
        return;
    case 0x30:
        r6g_menuBuf42A028 = 1 - r6g_menuBuf42A028;
        sub_00053E20(r6g_menuImgs2DDB08.name2[r6g_menuItem42A018],
                     a60_work42C5E8 + r6g_menuBuf42A028 * 0x10080 + 0x93280);
        sub_00053ED0(r6g_menuImgs2DDB08.pic2[r6g_menuItem42A018],
                     a60_work42C5E8 + r6g_menuBuf42A028 * 0x10080 + 0xB3380);
        r6g_b428F80[2]++;
        r6g_fade42A020 = 10.0f;
    case 0x31:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A025 = (uint8_t)(int)(__int64)(r6g_fade42A020 * 12.8f);
        if (r6g_fade42A020 <= 0.0f) {
            r6g_b428F80[2]++;
            a60_b42A025 = 0;
        }
        return;
    case 0x32:
        if (a50_RecsCount()) return;
        r6g_b428F80[2]++;
        r6g_fade42A020 = 10.0f;
        r6h_g42A01C = r6g_menuItem42A018;
        sub_001B9720();
        if (a60_hD3E64EC[1] != -1) {
            sub_001B9FC0(a60_hD3E64EC[1]);
            a60_hD3E64EC[1] = -1;
        }
        if (a60_hD3E64EC[2] != -1) {
            sub_001B9FC0(a60_hD3E64EC[2]);
            a60_hD3E64EC[2] = -1;
        }
        a60_hD3E64EC[1] = sub_00084C00(a60_work42C5E8 + r6g_menuBuf42A028 * 0x10080 + 0x93280, 0);
        a60_hD3E64EC[2] = sub_00084C00(a60_work42C5E8 + r6g_menuBuf42A028 * 0x10080 + 0xB3380, 0);
        r6g_menuSpr42A3D4[6].base = a60_hD3E64EC[1];
        r6g_menuSpr42A3D4[6].tex[0] = a60_hD3E64EC[2];
        return;
    case 0x33:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A025 = (uint8_t)(int)(__int64)((10.0f - r6g_fade42A020) * 12.8f);
        if (r6g_fade42A020 <= 0.0f) {
            a60_b42A025 = 0x80;
            r6g_b428F80[2] = 0;
        }
        return;
    }
}

/* 0x000642A0: one step of menu page 3 (two items, no stat check); the rest as page 2
   with flag mask 0x6000 and the page 3 images and handles. */
void r6g_MenuPage3Step(void)
{
    uint32_t held, rep;

    m1_PadHeld04ECD0(0);
    held = sub_0004ECE0(0);
    rep = sub_0004ECF0(0);
    sub_0004ED00(0);
    held |= sub_0004ED20(0);
    rep |= sub_0004ED40(0);
    switch (r6g_b428F80[2]) {
    case 0:
        if (rep & 0x1000) {
            r6g_menuItem42A018 = (uint32_t)r6g_menuItem42A018 > 0 ? r6g_menuItem42A018 - 1 : 1;
        } else if (rep & 0x4000) {
            r6g_menuItem42A018 = (uint32_t)r6g_menuItem42A018 < 1 ? r6g_menuItem42A018 + 1 : 0;
        } else {
            if (a3c_g2C4AE8[0] & held) return;
            if (!(a3c_g2C4AE8[1] & held)) return;
            r6d_b428F84 = 2;
            m1_b428F85 = 0;
            m1_b428F86 = 0x10;
            m1_b428F87 = 0;
            r6g_b428F80[2] = 0x20;
            sub_00048AF0(2);
            return;
        }
        r6g_b428F80[2] = 0x30;
        sub_00048AF0(0);
        return;
    case 0x10:
        r6g_fade42A020 = 30.0f;
        a60_b42A025 = 0;
        a60_b42A024 = 0;
        r6g_b428F80[2]++;
    case 0x11:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A025 = a60_b42A024 = (uint8_t)(int)(__int64)((30.0f - r6g_fade42A020) * 4.2666667f);
        if (r6g_fade42A020 <= 0.0f) {
            r6g_b428F80[2] = 0;
            a60_b42A025 = 0x80;
            a60_b42A024 = 0x80;
        }
        return;
    case 0x20:
        a60_b42A025 = 0x80;
        a60_b42A024 = 0x80;
        r6g_b428F80[2]++;
        r6g_fade42A020 = 30.0f;
    case 0x21:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A025 = a60_b42A024 = (uint8_t)(int)(__int64)(r6g_fade42A020 * 4.2666667f);
        if (r6g_fade42A020 <= 0.0f) {
            r6g_flags41342C |= a60_flags413428 & 0x6000;
            a60_b42A025 = 0;
            a60_b42A024 = 0;
            r6g_g428F20 = 3;
        }
        return;
    case 0x30:
        r6g_menuBuf42A028 = 1 - r6g_menuBuf42A028;
        sub_00053E20(r6g_menuImgs2DDB08.name3[r6g_menuItem42A018],
                     a60_work42C5E8 + r6g_menuBuf42A028 * 0x10080 + 0x93280);
        sub_00053ED0(r6g_menuImgs2DDB08.pic3[r6g_menuItem42A018],
                     a60_work42C5E8 + r6g_menuBuf42A028 * 0x10080 + 0xB3380);
        r6g_b428F80[2]++;
        r6g_fade42A020 = 10.0f;
    case 0x31:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A025 = (uint8_t)(int)(__int64)(r6g_fade42A020 * 12.8f);
        if (r6g_fade42A020 <= 0.0f) {
            r6g_b428F80[2]++;
            a60_b42A025 = 0;
        }
        return;
    case 0x32:
        if (a50_RecsCount()) return;
        r6g_b428F80[2]++;
        r6g_fade42A020 = 10.0f;
        r6h_g42A01C = r6g_menuItem42A018;
        sub_001B9720();
        if (a60_hC3E64E0[1] != -1) {
            sub_001B9FC0(a60_hC3E64E0[1]);
            a60_hC3E64E0[1] = -1;
        }
        if (a60_hC3E64E0[2] != -1) {
            sub_001B9FC0(a60_hC3E64E0[2]);
            a60_hC3E64E0[2] = -1;
        }
        a60_hC3E64E0[1] = sub_00084C00(a60_work42C5E8 + r6g_menuBuf42A028 * 0x10080 + 0x93280, 0);
        a60_hC3E64E0[2] = sub_00084C00(a60_work42C5E8 + r6g_menuBuf42A028 * 0x10080 + 0xB3380, 0);
        r6g_menuSpr42A3D4[6].base = a60_hC3E64E0[1];
        r6g_menuSpr42A3D4[6].tex[0] = a60_hC3E64E0[2];
        return;
    case 0x33:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A025 = (uint8_t)(int)(__int64)((10.0f - r6g_fade42A020) * 12.8f);
        if (r6g_fade42A020 <= 0.0f) {
            a60_b42A025 = 0x80;
            r6g_b428F80[2] = 0;
        }
        return;
    }
}

/* 0x000639A0: one step of menu page 1 (nine items; the cursor skips items whose bit
   in a60_flags413428 is clear); the rest as page 2 with flag mask 0x1FF and the page 1
   images and handles. */
void r6g_MenuPage1Step(void)
{
    uint32_t held, rep, f;
    uint32_t k;

    m1_PadHeld04ECD0(0);
    held = sub_0004ECE0(0);
    rep = sub_0004ECF0(0);
    sub_0004ED00(0);
    held |= sub_0004ED20(0);
    rep |= sub_0004ED40(0);
    switch (r6g_b428F80[2]) {
    case 0:
        if (rep & 0x1000) {
            f = a60_flags413428;
            k = r6g_menuItem42A018;
            do {
                k = k > 0 ? k - 1 : 8;
            } while (!(f & (1 << k)));
        } else if (rep & 0x4000) {
            f = a60_flags413428;
            k = r6g_menuItem42A018;
            do {
                k = k < 8 ? k + 1 : 0;
            } while (!(f & (1 << k)));
        } else {
            if (a3c_g2C4AE8[0] & held) return;
            if (!(a3c_g2C4AE8[1] & held)) return;
            r6d_b428F84 = 2;
            m1_b428F85 = 0;
            m1_b428F86 = 0x10;
            m1_b428F87 = 0;
            r6g_b428F80[2] = 0x20;
            sub_00048AF0(2);
            return;
        }
        r6g_menuItem42A018 = k;
        r6g_b428F80[2] = 0x30;
        sub_00048AF0(0);
        return;
    case 0x10:
        r6g_fade42A020 = 30.0f;
        a60_b42A025 = 0;
        a60_b42A024 = 0;
        r6g_b428F80[2]++;
    case 0x11:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A025 = a60_b42A024 = (uint8_t)(int)(__int64)((30.0f - r6g_fade42A020) * 4.2666667f);
        if (r6g_fade42A020 <= 0.0f) {
            r6g_b428F80[2] = 0;
            a60_b42A025 = 0x80;
            a60_b42A024 = 0x80;
        }
        return;
    case 0x20:
        a60_b42A025 = 0x80;
        a60_b42A024 = 0x80;
        r6g_b428F80[2]++;
        r6g_fade42A020 = 30.0f;
    case 0x21:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A025 = a60_b42A024 = (uint8_t)(int)(__int64)(r6g_fade42A020 * 4.2666667f);
        if (r6g_fade42A020 <= 0.0f) {
            r6g_flags41342C |= a60_flags413428 & 0x1FF;
            a60_b42A025 = 0;
            a60_b42A024 = 0;
            r6g_g428F20 = 3;
        }
        return;
    case 0x30:
        r6g_menuBuf42A028 = 1 - r6g_menuBuf42A028;
        sub_00053E20(r6g_menuImgs2DDB08.name1[r6g_menuItem42A018],
                     a60_work42C5E8 + r6g_menuBuf42A028 * 0x10080 + 0xA7300);
        sub_00053ED0(r6g_menuImgs2DDB08.pic1[r6g_menuItem42A018],
                     a60_work42C5E8 + r6g_menuBuf42A028 * 0x10080 + 0xC7400);
        r6g_b428F80[2]++;
        r6g_fade42A020 = 10.0f;
    case 0x31:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A025 = (uint8_t)(int)(__int64)(r6g_fade42A020 * 12.8f);
        if (r6g_fade42A020 <= 0.0f) {
            r6g_b428F80[2]++;
            a60_b42A025 = 0;
        }
        return;
    case 0x32:
        if (a50_RecsCount()) return;
        r6g_b428F80[2]++;
        r6g_fade42A020 = 10.0f;
        r6h_g42A01C = r6g_menuItem42A018;
        sub_001B9720();
        if (a60_hB3E64D0[1] != -1) {
            sub_001B9FC0(a60_hB3E64D0[1]);
            a60_hB3E64D0[1] = -1;
        }
        if (a60_hB3E64D0[2] != -1) {
            sub_001B9FC0(a60_hB3E64D0[2]);
            a60_hB3E64D0[2] = -1;
        }
        a60_hB3E64D0[1] = sub_00084C00(a60_work42C5E8 + r6g_menuBuf42A028 * 0x10080 + 0xA7300, 0);
        a60_hB3E64D0[2] = sub_00084C00(a60_work42C5E8 + r6g_menuBuf42A028 * 0x10080 + 0xC7400, 0);
        r6g_menuSpr42A3D4[6].base = a60_hB3E64D0[1];
        r6g_menuSpr42A3D4[6].tex[0] = a60_hB3E64D0[2];
        return;
    case 0x33:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A025 = (uint8_t)(int)(__int64)((10.0f - r6g_fade42A020) * 12.8f);
        if (r6g_fade42A020 <= 0.0f) {
            a60_b42A025 = 0x80;
            r6g_b428F80[2] = 0;
        }
        return;
    }
}

extern uint8_t  a60_b42A026;            /* 0x0042A026 bit i: column i of page 0 open */
extern int32_t  r6h_g42A014;            /* 0x0042A014 column of page 0 */
void  sub_000150E0(R6gSprite *s, int k);
void  sub_00064CE0(int page);
void  r6e_SetView3(int a, int b, int c);

/* 0x00064FC0: one step of menu page 0 (three columns, open ones flagged in byte
   0x0042A026). Moving the cursor resets sprites 0 and 2; button 0 decodes the images
   of the chosen column's page and fades out to it (0x20/0x21); button 1 leaves through
   0x6C720 (0x30..0x32); 0x10/0x11 fade in. */
void r6g_MenuPage0Step(void)
{
    uint32_t held, rep, f;
    uint32_t k, old;
    uint8_t c;

    m1_PadHeld04ECD0(0);
    held = sub_0004ECE0(0);
    rep = sub_0004ECF0(0);
    sub_0004ED00(0);
    held |= sub_0004ED20(0);
    rep |= sub_0004ED40(0);
    switch (r6g_b428F80[2]) {
    case 0:
        if (rep & 0x1000) {
            k = r6h_g42A014;
            f = a60_b42A026;
            old = k;
            do {
                k = k > 0 ? k - 1 : 2;
            } while (!(f & (1 << k)));
        } else if (rep & 0x4000) {
            k = r6h_g42A014;
            f = a60_b42A026;
            old = k;
            do {
                k = k < 2 ? k + 1 : 0;
            } while (!(f & (1 << k)));
        } else {
            if (a3c_g2C4AE8[0] & held) {
                c = (uint8_t)(r6h_g42A014 + 1);
                r6g_menuItem42A018 = 0;
                r6h_g42A01C = 0;
                r6d_b428F84 = 2;
                m1_b428F85 = c;
                m1_b428F86 = 0x10;
                m1_b428F87 = 0;
                r6g_b428F80[2] = 0x20;
                r6g_menuBuf42A028 = 0;
                sub_00064CE0(c);
                sub_00048AF0(1);
                return;
            }
            if (!(a3c_g2C4AE8[1] & held)) return;
            r6d_b428F84 = 0;
            m1_b428F85 = 0;
            m1_b428F86 = 0x10;
            m1_b428F87 = 0;
            r6g_b428F80[2] = 0x30;
            r6e_SetView3(2, 1, 0);
            sub_00048AF0(2);
            return;
        }
        r6h_g42A014 = k;
        if (old == k) return;
        sub_000150E0(&r6g_menuSpr42A3D4[0], 0);
        sub_000150E0(&r6g_menuSpr42A3D4[2], 0);
        sub_00048AF0(0);
        return;
    case 0x10:
        r6g_b428F80[2]++;
        r6g_fade42A020 = 40.0f;
        a60_b42A024 = 0;
    case 0x11:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A024 = (uint8_t)(int)(__int64)((40.0f - r6g_fade42A020) * 3.2f);
        if (r6g_fade42A020 <= 0.0f) {
            r6g_b428F80[2] = 0;
            a60_b42A024 = 0x80;
        }
        return;
    case 0x20:
        r6g_b428F80[2]++;
        r6g_fade42A020 = 30.0f;
        a60_b42A024 = 0x80;
    case 0x21:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A024 = (uint8_t)(int)(__int64)(r6g_fade42A020 * 4.2666667f);
        if (r6g_fade42A020 <= 0.0f) {
            a60_b42A024 = 0;
            r6g_g428F20 = 3;
        }
        return;
    case 0x30:
        r6g_b428F80[2]++;
        r6g_fade42A020 = 70.0f;
        a60_b42A024 = 0x80;
    case 0x31:
        a60_StepByFrame(&r6g_fade42A020, 0);
        a60_b42A024 = (uint8_t)(int)(__int64)((r6g_fade42A020 - 30.0f) * 3.2f);
        if (r6g_fade42A020 <= 30.0f) {
            r6g_b428F80[2]++;
            a60_b42A024 = 0;
        }
        return;
    case 0x32:
        a60_StepByFrame(&r6g_fade42A020, 0);
        if (r6g_fade42A020 <= 0.0f) r6g_g428F20 = 3;
        return;
    }
}
