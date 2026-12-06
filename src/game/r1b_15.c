/* Area r1b, file 15: three-sprite menu screen draw. Names inferred. */
#include <stdint.h>
#include "r1i.h"

extern int32_t    r1b_mode381400;        /* 0x00381400 */
extern int32_t    r1b_flag381420;        /* 0x00381420 */
extern float      r1b_value381428;       /* 0x00381428 */
extern uint8_t    r1b_alpha38142C[8];    /* 0x0038142C */
extern int32_t    r1b_color381434;       /* 0x00381434 */
extern int32_t    r1b_digits381438;      /* 0x00381438 */
extern R1iSprite  r1b_spr381454[3];      /* 0x00381454 */
extern uint8_t   *r1b_buf3816C4;         /* 0x003816C4 */

void  sub_000150B0(R1iSprite *s, int anim);
void *r1d_TrackApplyC(void *p, R1iSprite *s);
void *sub_0002C920(int n, int v, void *p, int a, float y, int b, uint32_t col, int c, int d, int e);   /* n=ECX v=EDX */
void *sub_000720D0(void *p, float x, float y, float w, float h, int col, int a, int b, int c, int d);
void *rtc_ItemTextDraw(void *p, void *item);

/* 0x2CF80: draw the screen: title sprite, the option sprite (anim 5 in mode 2, else 3
   or 4 by the flag), the value sprite (anim 8 when the value is non-zero in mode 1,
   else 7 or 6) and the value digits; mode 1 adds a dimmed full rect and a tinted
   title, mode 2 a second title; then the item text and the fade rect. Stack arg p;
   calls 0x2C920 with n=ECX v=EDX. */
void *r1b_ScreenDraw2CF80(void *p)
{
    uint32_t c;
    r1b_spr381454[0].x = 0.0f;
    r1b_spr381454[0].y = -130.0f;
    r1b_spr381454[0].color = (uint32_t)r1b_alpha38142C[0] << 24 | 0x808080;
    sub_000150B0(&r1b_spr381454[0], 0);
    p = r1d_TrackApplyC(p, &r1b_spr381454[0]);
    r1b_spr381454[1].x = -100.0f;
    r1b_spr381454[1].y = 50.0f;
    r1b_spr381454[1].color = (uint32_t)r1b_alpha38142C[1] << 24 | 0x808080;
    sub_000150B0(&r1b_spr381454[1], r1b_mode381400 == 2 ? 5 : (r1b_flag381420 != 0 ? 3 : 4));
    p = r1d_TrackApplyC(p, &r1b_spr381454[1]);
    r1i_SeqPlayUpdate(&r1b_spr381454[1]);
    r1b_spr381454[2].color = (uint32_t)r1b_alpha38142C[1] << 24 | 0x808080;
    r1b_spr381454[2].x = 100.0f;
    r1b_spr381454[2].y = 50.0f;
    sub_000150B0(&r1b_spr381454[2],
                 (r1b_mode381400 == 1 && r1b_value381428 != 0.0f) ? 8 : (r1b_flag381420 != 1 ? 6 : 7));
    p = r1d_TrackApplyC(p, &r1b_spr381454[2]);
    r1i_SeqPlayUpdate(&r1b_spr381454[2]);
    p = sub_0002C920(4, (int)(__int64)r1b_value381428, p, 0, -40.0f, 0,
                     (uint32_t)r1b_alpha38142C[1] << 24 | 0x808080, r1b_digits381438, r1b_digits381438, 3);
    switch (r1b_mode381400) {
    case 1:
        c = (uint32_t)r1b_alpha38142C[3] << 24;
        p = sub_000720D0(p, -264.0f, -232.0f, 528.0f, 464.0f, 0, c, c, c, c);
        r1b_spr381454[0].x = 0.0f;
        r1b_spr381454[0].y = -40.0f;
        r1b_spr381454[0].color = (uint32_t)r1b_alpha38142C[2] << 24 | 0x19416E;
        sub_000150B0(&r1b_spr381454[0], 2);
        p = r1d_TrackApplyC(p, &r1b_spr381454[0]);
        break;
    case 2:
        r1b_spr381454[0].x = 0.0f;
        r1b_spr381454[0].y = -40.0f;
        r1b_spr381454[0].color = (uint32_t)r1b_alpha38142C[2] << 24 | 0x808080;
        sub_000150B0(&r1b_spr381454[0], 1);
        p = r1d_TrackApplyC(p, &r1b_spr381454[0]);
        break;
    }
    p = rtc_ItemTextDraw(p, r1b_buf3816C4 + 0x968);
    c = ((uint32_t)r1b_alpha38142C[7] << 24) + r1b_color381434;
    return sub_000720D0(p, -264.0f, -232.0f, 528.0f, 464.0f, 0, c, c, c, c);
}
