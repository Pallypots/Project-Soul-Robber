/* Area m1, file 713: save/load slot screen draw (0x00055CB0). Names inferred. */
#include <stdint.h>
#include "m1_sprite.h"
#include "m1_save.h"

typedef struct M1Quad713 { float uv[4]; float xywh[4]; uint32_t col[4]; int32_t tex30; int32_t z34; } M1Quad713;

extern M1Sprite m1_spr3E39C8[9];        /* 0x003E39C8 menu sprites */
extern int32_t  m1_menuNo3E395C;        /* 0x003E395C */
extern int32_t  m1_menuMode3E3990;      /* 0x003E3990 0 pick, 1 slot shown */
extern int32_t  m1_mode3E3950;          /* 0x003E3950 */
extern int32_t  m1_menuHint3E3998;      /* 0x003E3998 -1 = no hint */
extern int32_t  m1_menuState3E3958;     /* 0x003E3958 */
extern uint8_t  m1_lang413145;          /* 0x00413145 */
extern const float m1_slotX2DCE48[7][5]; /* 0x002DCE48 row label x per language */

void  sub_000150B0(M1Sprite *s, int32_t k);
void *sub_00017AE0(void *dl, M1Sprite *s);
void  sub_000150B0b(M1Sprite *s, int32_t k);     /* 0x150B0 alias: keeps the calls unmerged */
void *sub_00017AE0b(void *dl, M1Sprite *s);     /* 0x17AE0 alias */
void *sub_00017C00(void *dl, M1Sprite *s);
void  sub_00014E80(M1Sprite *s);
int   sub_000529F0(void);               /* language */
void *sub_00072420(void *dl, M1Quad713 *q);
void *sub_00054A10(int mode /*ECX*/, uint32_t n /*EDX*/, void *dl, float x, float y, int z,
                   uint32_t col, float sx, float sy, int digits);   /* number print */
void  r1e_MsgShow(int i /*EAX*/, int id);
void  sub_00075FE0(M1MsgObj *o, int a);
void *sub_0003FBF0(void *dl, void *layer, uint32_t alpha);
void *sub_0003FBD0(void *dl, void *layer);
void *sub_00027A70(void *dl, float x, float y, float s, uint32_t col, int32_t label);
int   sub_000ED360(void);
void *sub_000720D0(void *p, float x, float y, float w, float h, int col, int a, int b, int c, int d);
void  sub_00076080(M1MsgObj *o, int16_t w, int16_t h);

#define SPR m1_spr3E39C8
#define TAB_X(dst, i)                                   \
    if (sub_000529F0() == 0)                            \
        dst = (float)(i) * 206.0f - 103.0f;             \
    else if (sub_000529F0() == 1)                       \
        dst = (float)(i) * 176.0f - 90.0f;              \
    else                                                \
        dst = (float)(i) * 238.0f - 119.0f
/* masked selects through a volatile mask keep the neg/sbb (or setcc/dec) and/add form */
#define SEL(dst, c, k, base)  { volatile uint32_t mk_; mk_ = -(int32_t)((c) != 0) & (k); dst = mk_ + (base); }
#define SELC(dst, g, k, base) dst = (-(uint32_t)(*(volatile int32_t *)&(g) != 0) & (k)) + (base)
#define SELB(dst, b, k, base) { volatile uint32_t mk_; mk_ = ((uint32_t)(b) - 1) & (k); dst = mk_ + (base); }
unsigned __int64 _udiv64(unsigned __int64 a, unsigned int b, unsigned int *rem);
#pragma intrinsic(_udiv64)

/* 0x55CB0: draw the save/load screen: the title, the two tabs, the five slot rows,
   and, once a slot is open, its card (rooms, chapter picture, place name, play
   time h:m:s, cleared mark and the format prompt); then the hint row, the
   OK/back buttons and, in state 8, the dimmed full-screen overlay. */
void *m1_SaveScreenDraw55CB0(void *dl)
{
    M1SaveSlot *r = &m1_save3E3934->slots[m1_roomSlot3E398C];
    M1Quad713 q;
    uint32_t a, alpha, alpha0, col, c;
    float off, x;
    volatile int32_t sel;
    volatile uint32_t lt;
    unsigned int m, sec;
    int i;
    M1Sprite *p;
    M1MsgObj *o;
    int16_t w, h;

    SPR[0].x = 0.0f;
    SPR[0].y = -184.0f;
    SPR[0].color = 0x80808080;
    sub_000150B0(&SPR[0], 0);
    dl = sub_00017AE0(dl, &SPR[0]);
    for (i = 0; i < 2; i++) {
        if (m1_menuNo3E395C == 0) {
            TAB_X(x, i);
            SPR[1].x = x;
            SPR[1].y = -134.0f;
            SELC(SPR[1].color, m1_menuMode3E3990, 0xFFBFBFC0, 0x80808080);
            if (i)
                sel = 4;
            else
                SEL(sel, m1_mode3E3950, 0x19, 3);
            sub_000150B0(&SPR[1], sel);
            dl = sub_00017AE0(dl, &SPR[1]);
            if (m1_menuMode3E3990 == 0)
                sub_00014E80(&SPR[1]);
        } else {
            TAB_X(x, i);
            SPR[0].x = x;
            SPR[0].y = -134.0f;
            SELC(SPR[0].color, m1_menuMode3E3990, 0xFFBFBFC0, 0x80808080);
            if (i)
                sel = 2;
            else
                SEL(sel, m1_mode3E3950, 0x1A, 1);
            sub_000150B0(&SPR[0], sel);
            dl = sub_00017AE0(dl, &SPR[0]);
        }
    }
    for (i = 0; i < 5; i++) {
        if (m1_roomSlot3E398C == 0 && m1_menuMode3E3990 == 1) {
            SPR[2].x = m1_slotX2DCE48[sub_000529F0()][i];
            SPR[2].y = (float)i * 38.0f - 75.0f;
            sub_000150B0(&SPR[2], i + 10);
            dl = sub_00017AE0(dl, &SPR[2]);
            sub_00014E80(&SPR[2]);
        } else {
            SPR[0].x = m1_slotX2DCE48[sub_000529F0()][i];
            SPR[0].y = (float)i * 38.0f - 75.0f;
            SPR[0].color = ((-(uint32_t)(*(volatile int32_t *)&m1_menuMode3E3990 - 1 != 0)) & 0xFFBFBFC0) + 0x80808080;
            sub_000150B0(&SPR[0], i + 5);
            dl = sub_00017AE0(dl, &SPR[0]);
        }
    }
    SPR[3].x = 52.0f;
    SPR[3].y = 0.0f;
    sub_000150B0(&SPR[3], 3);
    dl = sub_00017AE0(dl, &SPR[3]);
    if (m1_menuMode3E3990 != 0 && m1_save3E3934->slotState[m1_roomSlot3E398C] != 1) {
        alpha = alpha0 = m1_roomReady3E39A4;
        SELB(col, m1_menuHint3E3998 != -1, 0x404040, 0x404040);
        col += alpha << 24;
        c = (alpha << 24) | (m1_menuHint3E3998 == -1 ? 0x697373 : 0x343939);
        alpha *= 2;
        if (alpha > 0xFF)
            alpha = 0xFF;
        if (m1_menuHint3E3998 >= 0)
            alpha >>= 1;
        q.uv[0] = 0.0f;
        q.uv[1] = 0.0f;
        q.uv[2] = 230.0f;
        q.uv[3] = 206.0f;
        q.xywh[0] = 115.0f;
        q.xywh[1] = -4.0f;
        q.xywh[2] = 230.0f;
        q.xywh[3] = 206.0f;
        SELB(a, m1_menuHint3E3998 != -1, 0x383838, 0x383838);
        a += alpha0 << 24;
        q.col[0] = a;
        q.col[1] = a;
        q.col[2] = a;
        q.col[3] = a;
        q.tex30 = m1_roomHandle3E392C;
        q.z34 = 0;
        dl = sub_00072420(dl, &q);
        SPR[0].color = col;
        if (r && r->rooms >= 1 && r->rooms <= 24) {
            SPR[0].x = -58.0f;
            SPR[0].y = -66.0f;
            sub_000150B0(&SPR[0], 0x15);
            dl = sub_00017AE0(dl, &SPR[0]);
            off = 0.0f;
            switch (sub_000529F0()) {
            case 0: case 1: case 2: case 5: case 6:
                off = r->rooms >= 10 ? 55.0f : 71.0f;
                break;
            case 3:
                off = r->rooms >= 10 ? 49.0f : 65.0f;
                break;
            case 4:
                off = r->rooms >= 10 ? 57.0f : 73.0f;
                break;
            }
            dl = sub_00054A10(2, r->rooms, dl, 52.0f - off, -66.0f, 0, c, 1.0f, 1.0f, 8);
            r1e_MsgShow(1, r->rooms);
            sub_00075FE0(m1_save3E3934->msg[1].obj, 0x80);
            dl = sub_0003FBF0(dl, m1_save3E3934->msg[1].layer, alpha);
            a = m1_roomReady3E39A4;
            if (m1_menuHint3E3998 != -1)
                a >>= 1;
            dl = sub_00027A70(dl, 128.0f, -74.0f, 0.8f, (a << 24) + 0x153F4A, r->label24);
            SPR[0].x = -73.0f;
            SPR[0].y = 25.0f;
            sub_000150B0(&SPR[0], 0xF);
            dl = sub_00017AE0(dl, &SPR[0]);
            SPR[0].x = 1.0f;
            SPR[0].y = 45.0f;
            switch (sub_000529F0()) {
            case 4:
                SPR[0].x -= 25.0f;
                break;
            case 5:
                SPR[0].x -= 15.0f;
                break;
            }
            sub_000150B0(&SPR[0], r->chapter14 + 0x12);
            dl = sub_00017AE0(dl, &SPR[0]);
            SPR[0].x = 98.0f;
            SPR[0].y = 25.0f;
            sub_000150B0(&SPR[0], 0x10);
            dl = sub_00017AE0(dl, &SPR[0]);
            SPR[0].x = 148.0f;
            SPR[0].y = 45.0f;
            sub_000150B0(&SPR[0], 0x16);
            dl = sub_00017AE0(dl, &SPR[0]);
            dl = sub_00054A10(2, (unsigned int)_udiv64(r->playTime18, 3600, &m), dl, 106.0f, 45.0f, 0, c, 1.0f, 1.0f, 9);
            dl = sub_00054A10(2, (unsigned int)_udiv64(m, 60, &sec), dl, 144.0f, 45.0f, 0, c, 1.0f, 1.0f, 9);
            dl = sub_00054A10(2, sec, dl, 182.0f, 45.0f, 0, c, 1.0f, 1.0f, 9);
            SPR[0].x = -69.0f;
            SPR[0].y = 65.0f;
            sub_000150B0(&SPR[0], 0x11);
            dl = sub_00017AE0(dl, &SPR[0]);
            if (r->clear28 == 0) {
                r1e_MsgShow(2, r->msg20);
                if (m1_lang413145) {
                    m1_save3E3934->msg[2].obj->sx = 1.0f;
                    m1_save3E3934->msg[2].obj->sy = 1.0f;
                }
                sub_00075FE0(m1_save3E3934->msg[2].obj, 0x80);
                dl = sub_0003FBF0(dl, m1_save3E3934->msg[2].layer, alpha);
            }
            if (sub_000ED360() == 0x10000014 && m1_lang413145 == 0) {
                r1e_MsgShow(3, r->rooms);
                dl = sub_0003FBD0(dl, m1_save3E3934->msg[3].layer);
            }
        }
    }
    SPR[3].x = 52.0f;
    SPR[3].y = 0.0f;
    if (m1_menuMode3E3990 == 1 && r->kind10 == 1 && m1_save3E3934->slotState[m1_roomSlot3E398C] != 1) {
        lt = m1_menuHint3E3998 >= 0;
        SELC(SPR[3].color, lt, 0xFFBFBFC0, 0x80808080);
        sub_000150B0b(&SPR[3], 1);
        dl = sub_00017AE0b(dl, &SPR[3]);
        sub_000150B0b(&SPR[3], 2);
        dl = sub_00017AE0b(dl, &SPR[3]);
    } else {
        SPR[3].color = 0x80808080;
        if (m1_menuMode3E3990 == 0 || m1_menuHint3E3998 >= 0)
            SPR[3].color = 0x80404040;
        sub_000150B0(&SPR[3], 0);
        dl = sub_00017AE0(dl, &SPR[3]);
    }
    if (m1_menuHint3E3998 >= 0) {
        for (p = &SPR[4]; p < &SPR[9]; p++) {
            dl = sub_00017C00(dl, p);
            sub_00014E80(p);
        }
        SPR[0].x = 0.0f;
        SPR[0].y = 0.0f;
        SPR[0].color = 0x80808080;
        sub_000150B0(&SPR[0], m1_menuHint3E3998 + 0x17);
        dl = sub_00017AE0(dl, &SPR[0]);
    }
    if (m1_mode3E3950 == 0 && m1_menuState3E3958 == 8) {
        o = m1_save3E3934->msg[0].obj;
        w = o->w;
        h = o->h;
        dl = sub_000720D0(dl, -256.0f, -224.0f, 512.0f, 448.0f, 0, 0x50000000, 0x50000000, 0x50000000, 0x50000000);
        sub_00076080(m1_save3E3934->msg[0].obj, 0x40, 0x74);
        dl = sub_0003FBD0(dl, m1_save3E3934->msg[0].layer);
        sub_00076080(m1_save3E3934->msg[0].obj, w, h);
        return dl;
    }
    return sub_0003FBD0(dl, m1_save3E3934->msg[0].layer);
}
