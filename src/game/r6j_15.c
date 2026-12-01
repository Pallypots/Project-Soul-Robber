/* Area r6j, group 15: shop help panel layout (0x0005FFB0). Names inferred. */
#include "r6j.h"

/* Textured quad handed to 0x00072420 (0x38 bytes). */
typedef struct R6jQuad {
    float    uv0[2];          /* +0x00 */
    float    size0[2];        /* +0x08 */
    float    at[2];           /* +0x10 */
    float    size1[2];        /* +0x18 */
    uint32_t color[4];        /* +0x20 */
    int32_t  tex30;           /* +0x30 */
    int32_t  flags34;         /* +0x34 */
} R6jQuad;

extern int32_t r6j_panelTex3E64BC;            /* 0x003E64BC */
void *sub_00072420(void *cmd, R6jQuad *q);

/* 0x0005FFB0: lay out the shop help panel: the row sprite at (-68, 16), a 168x184 backing
   quad behind it, then the help text twice, its x by video mode (188/178/155/151/159 for
   the first line, 267/253/230/226/234 for the second) at y 196 with frames 0 and 6. All
   pieces take the fade alpha. */
void r6j_HelpPanel5FFB0(void *cmd)
{
    R6jQuad q;
    void *c;
    r6j_shopSpr3E6114[0].x = -68.0f;
    r6j_shopSpr3E6114[0].y = 16.0f;
    r6j_shopSpr3E6114[0].color = ((uint32_t)r6i_alpha3E60FC << 24) + 0x808080;
    sub_000150B0(&r6j_shopSpr3E6114[0], 0);
    c = sub_00017C00(cmd, &r6j_shopSpr3E6114[0]);
    q.color[0] = q.color[1] = q.color[2] = q.color[3] = ((uint32_t)r6i_alpha3E60FC << 24) + 0x808080;
    q.at[0] = r6j_shopSpr3E6114[0].x - 4.0f;
    q.uv0[0] = 0.0f;
    q.uv0[1] = 0.0f;
    q.size0[0] = 168.0f;
    q.size0[1] = 184.0f;
    q.at[1] = r6j_shopSpr3E6114[0].y - 63.0f;
    q.size1[0] = 168.0f;
    q.size1[1] = 184.0f;
    q.tex30 = r6j_panelTex3E64BC;
    q.flags34 = 0;
    c = sub_00072420(c, &q);
    switch (sub_000529F0()) {
    case 0:
        r6j_shopSpr3E6114[5].x = 188.0f;
        break;
    case 1:
    case 2:
        r6j_shopSpr3E6114[5].x = 178.0f;
        break;
    case 3:
        r6j_shopSpr3E6114[5].x = 155.0f;
        break;
    case 5:
        r6j_shopSpr3E6114[5].x = 151.0f;
        break;
    case 4:
    case 6:
        r6j_shopSpr3E6114[5].x = 159.0f;
        break;
    }
    r6j_shopSpr3E6114[5].y = 196.0f;
    r6j_shopSpr3E6114[5].color = ((uint32_t)r6i_alpha3E60FC << 24) + 0x808080;
    sub_000150B0(&r6j_shopSpr3E6114[5], 0);
    c = r1d_TrackApplyD(c, &r6j_shopSpr3E6114[5]);
    switch (sub_000529F0()) {
    case 0:
        r6j_shopSpr3E6114[5].x = 267.0f;
        break;
    case 1:
    case 2:
        r6j_shopSpr3E6114[5].x = 253.0f;
        break;
    case 3:
        r6j_shopSpr3E6114[5].x = 230.0f;
        break;
    case 5:
        r6j_shopSpr3E6114[5].x = 226.0f;
        break;
    case 4:
    case 6:
        r6j_shopSpr3E6114[5].x = 234.0f;
        break;
    }
    sub_000150B0(&r6j_shopSpr3E6114[5], 6);
    r1d_TrackApplyD(c, &r6j_shopSpr3E6114[5]);
}

typedef struct R6jSlotPos { float x, y; } R6jSlotPos;

extern uint8_t    r6i_alpha42A82C;               /* 0x0042A82C fade alpha */
extern R6jSprite  r6j_itemFrame42A968;           /* 0x0042A968 */
extern R6jSprite  r6j_itemTitle429188;           /* 0x00429188 */
extern R6jSprite  r6j_itemIcon42AAA0;            /* 0x0042AAA0 */
extern R6jSprite  r6j_itemHelp42C00C;            /* 0x0042C00C */
extern const int32_t   r6j_itemOrder2DF578[7];   /* 0x002DF578 */
extern const R6jSlotPos r6j_itemPos2DF3F0[];     /* 0x002DF3F0 7 per video mode */
extern uint32_t   r6j_itemsOwned413420;          /* 0x00413420 */
void *r1d_TrackApplyA(void *cmd, R6jSprite *s);  /* 0x00017AE0 */

/* 0x00073A50: lay out the item panel: frame at (-165, -180) and title at (64, -181), then
   the seven item icons in display order at their per-video-mode spots (frame k, or k + 7
   for an owned item), and the help text twice with its x by video mode at y 196 (frames
   0 and 6). Icons and help take the fade alpha; frame and title stay opaque. */
void r6j_ItemPanel73A50(void *cmd)
{
    uint32_t col = ((uint32_t)r6i_alpha42A82C << 24) + 0x808080;
    int j;
    void *c;
    void *d;
    int i;
    r6j_itemFrame42A968.x = -165.0f;
    r6j_itemFrame42A968.y = -180.0f;
    r6j_itemFrame42A968.color = 0x80808080;
    sub_000150B0(&r6j_itemFrame42A968, 0);
    c = sub_00017C00(cmd, &r6j_itemFrame42A968);
    r6j_itemTitle429188.x = 64.0f;
    r6j_itemTitle429188.y = -181.0f;
    r6j_itemTitle429188.color = 0x80808080;
    sub_000150B0(&r6j_itemTitle429188, 1);
    d = r1d_TrackApplyA(c, &r6j_itemTitle429188);
    for (j = 0; j < 7; j++) {
        i = r6j_itemOrder2DF578[j];
        r6j_itemIcon42AAA0.x = r6j_itemPos2DF3F0[sub_000529F0() * 7 + i].x;
        r6j_itemIcon42AAA0.y = r6j_itemPos2DF3F0[sub_000529F0() * 7 + i].y;
        r6j_itemIcon42AAA0.color = col;
        if ((1 << i) & r6j_itemsOwned413420)
            i += 7;
        sub_000150B0(&r6j_itemIcon42AAA0, i);
        d = sub_00017C00(d, &r6j_itemIcon42AAA0);
    }
    switch (sub_000529F0()) {
    case 0:
    case 1:
    case 2:
        r6j_itemHelp42C00C.x = 178.0f;
        break;
    case 3:
        r6j_itemHelp42C00C.x = 155.0f;
        break;
    case 5:
        r6j_itemHelp42C00C.x = 145.0f;
        break;
    case 4:
    case 6:
        r6j_itemHelp42C00C.x = 159.0f;
        break;
    }
    r6j_itemHelp42C00C.y = 196.0f;
    r6j_itemHelp42C00C.color = col;
    sub_000150B0(&r6j_itemHelp42C00C, 0);
    c = r1d_TrackApplyD(d, &r6j_itemHelp42C00C);
    switch (sub_000529F0()) {
    case 0:
    case 1:
    case 2:
        r6j_itemHelp42C00C.x = 253.0f;
        break;
    case 3:
        r6j_itemHelp42C00C.x = 230.0f;
        break;
    case 5:
        r6j_itemHelp42C00C.x = 220.0f;
        break;
    case 4:
    case 6:
        r6j_itemHelp42C00C.x = 234.0f;
        break;
    }
    sub_000150B0(&r6j_itemHelp42C00C, 6);
    r1d_TrackApplyD(c, &r6j_itemHelp42C00C);
}

typedef struct R6jMenuBuf {
    uint8_t  unk000000[0x1C41E8];
    uint8_t  text1C41E8[8];      /* +0x1C41E8 text block */
    int32_t  font1C41F0;         /* +0x1C41F0 */
    uint8_t  unk1C41F4[0x1C4208 - 0x1C41F4];
    int32_t  msgs1C4208;         /* +0x1C4208 */
} R6jMenuBuf;

extern int32_t     r1j_menuTexH3E05A0;           /* 0x003E05A0 */
extern R6jSprite   r6j_titleBar3E00D4;           /* 0x003E00D4 */
extern R6jSprite   r6j_titleTop3E0170;           /* 0x003E0170 */
extern R6jSprite   r6j_titleTop23E020C;          /* 0x003E020C */
extern R6jSprite   r6j_titleBottom3E02A8;        /* 0x003E02A8 */
extern uint8_t     r6j_titleAlphaA3E002C;        /* 0x003E002C */
extern uint8_t     r6j_titleAlphaB3E002D;        /* 0x003E002D */
extern uint32_t    r1f_sub3E0004;                /* 0x003E0004 */
extern R6jMenuBuf *r1j_menuBuf3E058C;            /* 0x003E058C */
extern int32_t     r1h_g3E00CC;                  /* 0x003E00CC */
void  a60_TextClear(int font);
int   r6d_MsgGet(int msgs, int id, int a, int b, float w);
void  sub_0003FCB0(void *text, int msg);
void *rtc_ItemTextDraw(void *cmd, void *text);

/* 0x0004AEB0: draw the menu backdrop as a 512x448 quad, the bar at y -11, the two top
   pieces at y -184 (the first faded by alpha A), the bottom piece at y 198 (alpha B), and
   from sub-screen 5 on the current message text. Returns the command pointer.
   regargs: cmd=EDX. */
void *r6j_MenuBackdrop4AEB0(void *cmd)
{
    R6jQuad q;
    void *c;
    R6jMenuBuf *b;
    q.tex30 = r1j_menuTexH3E05A0;
    q.flags34 = 0;
    q.uv0[0] = 0.0f;
    q.size0[0] = 512.0f;
    q.uv0[1] = 0.0f;
    q.size0[1] = 448.0f;
    q.at[0] = 0.0f;
    q.at[1] = 0.0f;
    q.size1[0] = 512.0f;
    q.size1[1] = 448.0f;
    q.color[3] = 0x80808080;
    q.color[2] = 0x80808080;
    q.color[1] = 0x80808080;
    q.color[0] = 0x80808080;
    c = sub_00072420(cmd, &q);
    r6j_titleBar3E00D4.x = 0.0f;
    r6j_titleBar3E00D4.y = -11.0f;
    c = r1d_TrackApplyA(c, &r6j_titleBar3E00D4);
    sub_00014E80(&r6j_titleBar3E00D4);
    r6j_titleTop3E0170.x = 0.0f;
    r6j_titleTop3E0170.y = -184.0f;
    r6j_titleTop3E0170.color = ((uint32_t)r6j_titleAlphaA3E002C << 24) + 0x808080;
    c = r1d_TrackApplyA(c, &r6j_titleTop3E0170);
    r6j_titleTop23E020C.x = 0.0f;
    r6j_titleTop23E020C.y = -184.0f;
    c = r1d_TrackApplyA(c, &r6j_titleTop23E020C);
    sub_00014E80(&r6j_titleTop23E020C);
    r6j_titleBottom3E02A8.x = 0.0f;
    r6j_titleBottom3E02A8.y = 198.0f;
    r6j_titleBottom3E02A8.color = ((uint32_t)r6j_titleAlphaB3E002D << 24) + 0x808080;
    c = r1d_TrackApplyA(c, &r6j_titleBottom3E02A8);
    sub_00014E80(&r6j_titleBottom3E02A8);
    if (r1f_sub3E0004 < 5)
        return c;
    a60_TextClear(r1j_menuBuf3E058C->font1C41F0);
    sub_0003FCB0(r1j_menuBuf3E058C->text1C41E8, r6d_MsgGet(r1j_menuBuf3E058C->msgs1C4208, r1h_g3E00CC + 1, 0, 0, -1.0f));
    b = r1j_menuBuf3E058C;
    return rtc_ItemTextDraw(c, b->text1C41E8);
}
