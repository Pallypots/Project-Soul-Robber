/* Area m1, file 528: main menu frame and score panel. Names inferred. */
#include <stdint.h>

typedef struct M1Spr528 { float x, y; uint8_t unk08[0x84]; uint32_t col8C; uint8_t unk90[0xC]; } M1Spr528;  /* 0x9C */

extern M1Spr528 r1k_logoSpr3DF214, m1_mnItem3DF7D4, m1_mnPick3DF738, m1_mnBar3DF870;
extern uint8_t m1_mnFade3DF204, m1_mnFade3DF205, m1_mnFade3DF20B;
extern int32_t a30_g3DF9BC, a4c_mode3DF1EC, m1_mnPick3DF1FC, a4c_g3DFA5C;
extern int32_t m1_mnLabel3DF2E4;
extern uint32_t m1_mnScore3DF2E0;
extern uint8_t a4c_buf2B4D84[];
void  sub_000150B0(M1Spr528 *s, int32_t k);
void *sub_00017C00(void *dl, M1Spr528 *s);
void *sub_00017AE0(void *dl, M1Spr528 *s);
void  sub_00014E80(M1Spr528 *s);
void *sub_00027A70(void *dl, float x, float y, float s, uint32_t col, int32_t label);
void *sub_0003FBD0(void *dl, void *layer);
int   sub_000529F0(void);
void *sub_00040F00(void *dl, float x, float y, int32_t d, uint32_t col, int32_t f, float sx, float sy, int32_t j,
                   int32_t digits, uint32_t n);   /* regargs: digits=ECX n=EDX */

/* 0x000436E0: draw the menu frame (volatile mask keeps the sete/dec/and tint; logo tinted when a30 state is 0x19, two title cells, the caption, the cursor)
   then by mode: 2 the two choices (highlight sprite or plain item per row) and the buffer layer; 0 the score panel
   (two labels, the score with its digit count, a 1.3 scale number shifted on video mode 5, and the bar). */
void *m1_MenuFrame436E0(void *dl)
{
    uint32_t col = (m1_mnFade3DF204 << 24) + 0x808080;
    int i, digits;
    float x = 0.0f;
    uint32_t m;
    r1k_logoSpr3DF214.x = 1.0f;
    r1k_logoSpr3DF214.y = -150.0f;
    m = a30_g3DF9BC != 0x19;
    r1k_logoSpr3DF214.col8C = ((*(volatile uint32_t *)&m - 1) & 0xFFEDFB00) + 0x80808080;
    sub_000150B0(&r1k_logoSpr3DF214, 3);
    dl = sub_00017C00(dl, &r1k_logoSpr3DF214);
    r1k_logoSpr3DF214.x = 0.0f;
    r1k_logoSpr3DF214.y = -180.0f;
    r1k_logoSpr3DF214.col8C = 0x8019416E;
    sub_000150B0(&r1k_logoSpr3DF214, 0);
    dl = sub_00017C00(dl, &r1k_logoSpr3DF214);
    r1k_logoSpr3DF214.y = -132.0f;
    sub_000150B0(&r1k_logoSpr3DF214, 1);
    dl = sub_00017C00(dl, &r1k_logoSpr3DF214);
    dl = sub_00027A70(dl, 124.0f, -180.0f, 1.0f, 0x80153F4A, m1_mnLabel3DF2E4);
    m1_mnItem3DF7D4.x = -16.0f;
    m1_mnItem3DF7D4.y = 4.0f;
    m1_mnItem3DF7D4.col8C = col;
    sub_000150B0(&m1_mnItem3DF7D4, 0xC);
    dl = sub_00017AE0(dl, &m1_mnItem3DF7D4);
    switch (a4c_mode3DF1EC) {
    case 2:
        for (i = 0; i < 2; i++) {
            if (m1_mnPick3DF1FC == 0) {
                m1_mnPick3DF738.x = 0.0f;
                m1_mnPick3DF738.y = (float)i * 39.0f - 6.0f;
                m1_mnPick3DF738.col8C = col;
                sub_000150B0(&m1_mnPick3DF738, (i != 0) * 4 + 6);
                dl = sub_00017AE0(dl, &m1_mnPick3DF738);
                sub_00014E80(&m1_mnPick3DF738);
            } else {
                m1_mnItem3DF7D4.x = 0.0f;
                m1_mnItem3DF7D4.y = (float)i * 39.0f - 6.0f;
                m1_mnItem3DF7D4.col8C = col;
                sub_000150B0(&m1_mnItem3DF7D4, i ? 4 : 0);
                dl = sub_00017AE0(dl, &m1_mnItem3DF7D4);
            }
        }
        return sub_0003FBD0(dl, a4c_buf2B4D84 + a4c_g3DFA5C);
    case 0:
        m1_mnItem3DF7D4.x = -37.0f;
        m1_mnItem3DF7D4.y = -39.0f;
        m1_mnItem3DF7D4.col8C = col;
        sub_000150B0(&m1_mnItem3DF7D4, 0xD);
        dl = sub_00017AE0(dl, &m1_mnItem3DF7D4);
        m1_mnItem3DF7D4.x = 30.0f;
        m1_mnItem3DF7D4.y = 11.0f;
        m1_mnItem3DF7D4.col8C = col;
        sub_000150B0(&m1_mnItem3DF7D4, 0xE);
        dl = sub_00017AE0(dl, &m1_mnItem3DF7D4);
        if (m1_mnScore3DF2E0 >= 10000)
            digits = 5;
        else if (m1_mnScore3DF2E0 >= 1000)
            digits = 4;
        else if (m1_mnScore3DF2E0 >= 100)
            digits = 3;
        else
            digits = m1_mnScore3DF2E0 < 10 ? 1 : 2;
        dl = sub_00040F00(dl, 16.0f, (sub_000529F0() == 5 ? -10.0f : x) + 90.0f, 0,
                          (m1_mnFade3DF205 << 24) + 0x34687A, 0, 1.3f, 1.3f, 0, digits, m1_mnScore3DF2E0);
        m1_mnBar3DF870.x = 0.0f;
        m1_mnBar3DF870.y = 192.0f;
        m1_mnBar3DF870.col8C = (m1_mnFade3DF20B << 24) + 0x808080;
        sub_000150B0(&m1_mnBar3DF870, 0);
        dl = sub_00017C00(dl, &m1_mnBar3DF870);
        sub_00014E80(&m1_mnBar3DF870);
        return dl;
    }
    return dl;
}
