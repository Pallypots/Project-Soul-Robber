/* Area r6i, /GS file 1: shop buy page step (0x000615F0). Names inferred. */
#include "r6i.h"

extern int32_t a60_v3E60F4;                       /* 0x003E60F4 menu argument */
extern int16_t r6h_menuCount3E6112;               /* 0x003E6112 */
extern uint8_t *a60_base3E60C8;                   /* 0x003E60C8 */
extern const char r6i_itemFmt2DD9B4[];            /* 0x002DD9B4 item image path format */
int  r6d_ShopCheck(uint16_t id);                  /* 0x00061500, id in SI */
int  r6d_ItemPrice(int id);                       /* 0x00060B20 */
void r6d_ShopGive(uint16_t id);                   /* 0x000609A0, id in AX */
int  sub_000603C0(int page);                      /* builds the list, returns its size */
void aab_Add24D30(int a, int n);
int  aab_StatD1E10(void *stats, int id, int n);
void af0_SetVar3EDCC8(int v);
int  af0_GetVar3EDCC8(void);
int  a6b_Printf2(char *buf, const char *fmt, ...);
void sub_00053E20(const char *name, void *dst);

/* 0x000615F0: one frame of the shop buy page. 0/1 fade in over 20 frames;
   0x10: up/down move the cursor through the list (sound 0x394), confirm buys
   the item under it (money off, item given, list rebuilt; a refusal shows
   message 5 = too expensive or 4 = not available), the third mask shows the
   item's picture and queues page 3, cancel queues page 4; 0x11-0x14 wait for
   the message box to close; 0x20/0x21 fade out and switch to the queued page. */
void r6i_ShopPageStep(void)
{
    char buf[0x40];
    uint32_t pressed, held;
    int id;

    sub_0004ECD0(0);
    pressed = sub_0004ECE0(0);
    held = sub_0004ECF0(0);
    sub_0004ED00(0);
    pressed |= sub_0004ED20(0);
    held |= sub_0004ED40(0);

    switch (a60_v3E60D8) {
    case 0:
        r6i_alpha3E60FC = 0;
        r6d_timer3E6100 = 20.0f;
        a60_v3E60D8 = 1;
        return;
    case 1:
        a60_StepByFrame(&r6d_timer3E6100, 0);
        r6i_alpha3E60FC = (uint8_t)(int)((20.0f - r6d_timer3E6100) * 6.4f);
        if (r6d_timer3E6100 <= 0.0f) {
            r6i_alpha3E60FC = 0x80;
            a60_v3E60D8 = 0x10;
            return;
        }
        break;
    case 0x10:
        if (held & 0x1000) {
            if (a60_w3E60FA + a60_w3E60F8 <= 0)
                break;
            if (a60_w3E60F8 > 0) {
                a60_w3E60F8--;
                sub_00048AF0(0x394);
                return;
            }
            a60_w3E60FA--;
            sub_00048AF0(0x394);
            return;
        }
        if (held & 0x4000) {
            if (a60_w3E60FA + a60_w3E60F8 >= r6h_menuCount3E6112 - 1)
                break;
            if (a60_w3E60F8 < 2) {
                a60_w3E60F8++;
                sub_00048AF0(0x394);
                return;
            }
            a60_w3E60FA++;
            sub_00048AF0(0x394);
            return;
        }
        if (r1e_padMasks2C4AE8[0] & pressed) {
            id = r6h_menuItems3E6104[a60_w3E60FA + a60_w3E60F8];
            switch (r6d_ShopCheck(id)) {
            case 0:
                aab_Add24D30(3, -r6d_ItemPrice(id));
                aab_StatD1E10(&g_stats, 0xC, -r6d_ItemPrice(id));
                r6d_ShopGive(id);
                if (sub_000603C0(a60_v3E60F4) > 0) {
                    if (a60_w3E60FA + a60_w3E60F8 > r6h_menuCount3E6112 - 1) {
                        if (a60_w3E60F8 > 0)
                            a60_w3E60F8--;
                        else
                            a60_w3E60FA--;
                    }
                    a60_v3E60D8 = 0x11;
                } else {
                    a60_v3E60D8 = 0x13;
                }
                af0_SetVar3EDCC8(3);
                sub_00048AF0(0x395);
                return;
            case 1:
                a60_v3E60D8 = 0x11;
                af0_SetVar3EDCC8(5);
                sub_00048AF0(4);
                return;
            case 2:
                a60_v3E60D8 = 0x11;
                af0_SetVar3EDCC8(4);
                sub_00048AF0(4);
                return;
            }
            break;
        }
        if (r1e_padMasks2C4AE8[0xE] & pressed) {
            r6i_next3E60E4[0] = 3;
            r6i_next3E60E4[1] = 0;
            r6i_next3E60E4[2] = 0;
            r6i_next3E60E4[3] = 0;
            a60_v3E60D8 = 0x20;
            a6b_Printf2(buf, r6i_itemFmt2DD9B4, r6h_menuItems3E6104[a60_w3E60FA + a60_w3E60F8]);
            sub_00053E20(buf, a60_base3E60C8 + 0x49300);
            sub_00048AF0(0x396);
            return;
        }
        if (r1e_padMasks2C4AE8[1] & pressed) {
            r6i_next3E60E4[0] = 4;
            r6i_next3E60E4[1] = 0;
            r6i_next3E60E4[2] = 0;
            r6i_next3E60E4[3] = 0;
            a60_v3E60D8 = 0x20;
            sub_00048AF0(2);
            return;
        }
        break;
    case 0x11:
        a60_v3E60D8 = 0x12;
        /* fall through */
    case 0x12:
        if (af0_GetVar3EDCC8() == 2) {
            a60_v3E60D8 = 0x10;
            return;
        }
        break;
    case 0x13:
        a60_v3E60D8 = 0x14;
        /* fall through */
    case 0x14:
        if (af0_GetVar3EDCC8() == 2) {
            r6i_next3E60E4[1] = 0;
            r6i_next3E60E4[2] = 0;
            r6i_next3E60E4[3] = 0;
            r6i_next3E60E4[0] = 4;
            a60_v3E60D8 = 0x20;
            return;
        }
        break;
    case 0x20:
        r6d_timer3E6100 = 20.0f;
        r6i_alpha3E60FC = 0x80;
        a60_v3E60D8 = 0x21;
        return;
    case 0x21:
        a60_StepByFrame(&r6d_timer3E6100, 0);
        r6i_alpha3E60FC = (uint8_t)(int)(r6d_timer3E6100 * 6.4f);
        sub_00053CA0(1);
        if (r6d_timer3E6100 <= 0.0f) {
            r6i_alpha3E60FC = 0;
            if (!sub_00053C90()) {
                a60_state3E60D4 = r6i_next3E60E4[0];
                a60_v3E60D8 = r6i_next3E60E4[1];
                a60_v3E60DC = r6i_next3E60E4[2];
                a60_v3E60E0 = r6i_next3E60E4[3];
                r6i_pageFns2DDAE0[a60_state3E60D4]();
            }
        }
        break;
    }
}
