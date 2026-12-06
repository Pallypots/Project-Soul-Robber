/* Area m1, file 525: item screen page draw. Names inferred. */
#include <stdint.h>

typedef struct M1Spr525 { float x, y; uint8_t unk08[0x14]; float sx1C, sy20; uint8_t unk24[0x68]; uint32_t col8C;
    uint8_t unk90[0xC]; } M1Spr525;                                     /* 0x9C */

extern M1Spr525 r6j_itemFrame42A968, r6j_itemTitle429188, r6g_chapSpr42A830, m1_itemTabs42A02C[3],
    m1_itemPage42AA04, m1_itemNext42C1E0, m1_itemPrev42C144, r6j_itemHelp42C00C;
extern uint8_t r6i_alpha42A82C, m1_alpha42A82E;
extern int32_t r6d_g42A818, r6d_g42A824;
extern uint32_t m1_page42A81C;
extern int8_t r6d_counts2DF390[][12];
int   sub_000529F0(void);
void  sub_000150B0(M1Spr525 *s, int32_t k);
void *sub_00017C00(void *dl, M1Spr525 *s);
void *sub_00017AE0(void *dl, M1Spr525 *s);
void *sub_00017C90(void *dl, M1Spr525 *s);
void  sub_00014E80(M1Spr525 *s);

/* 0x00073660: draw the item screen: frame, title, chapter sprite, three tabs, the row label (frame cell row + 15
   at 1.15 scale), the page number in two layers, next/previous arrows when more pages follow / precede, then
   the two help sprites placed by video mode. Returns the list end. */
void *m1_ItemPage73660(void *dl)
{
    uint32_t colA = (r6i_alpha42A82C << 24) + 0x808080;
    uint32_t colB = (m1_alpha42A82E << 24) + 0x808080;
    M1Spr525 *s;
    int i;
    r6j_itemFrame42A968.x = -165.0f;
    r6j_itemFrame42A968.y = -180.0f;
    r6j_itemFrame42A968.col8C = 0x80808080;
    sub_000150B0(&r6j_itemFrame42A968, 0);
    dl = sub_00017C00(dl, &r6j_itemFrame42A968);
    r6j_itemTitle429188.x = 64.0f;
    r6j_itemTitle429188.y = -181.0f;
    r6j_itemTitle429188.col8C = 0x80808080;
    sub_000150B0(&r6j_itemTitle429188, 1);
    dl = sub_00017AE0(dl, &r6j_itemTitle429188);
    r6g_chapSpr42A830.x = 0.0f;
    r6g_chapSpr42A830.y = 0.0f;
    r6g_chapSpr42A830.col8C = colA;
    dl = sub_00017C00(dl, &r6g_chapSpr42A830);
    for (i = 0, s = m1_itemTabs42A02C; (int)s < (int)(m1_itemTabs42A02C + 3); s++, i++) {
        s->x = 100.0f;
        s->y = 23.0f;
        s->sx1C = 0.975f;
        s->sy20 = 0.94f;
        s->col8C = 0x80000000;
        sub_000150B0(s, i);
        dl = sub_00017AE0(dl, s);
        sub_00014E80(s);
    }
    r6j_itemFrame42A968.x = 104.0f;
    r6j_itemFrame42A968.y = -120.0f;
    r6j_itemFrame42A968.sx1C = 1.15f;
    r6j_itemFrame42A968.sy20 = 1.15f;
    r6j_itemFrame42A968.col8C = colA;
    sub_000150B0(&r6j_itemFrame42A968, r6d_g42A818 + r6d_g42A824 + 15);
    dl = sub_00017C00(dl, &r6j_itemFrame42A968);
    r6j_itemFrame42A968.sy20 = 1.0f;
    r6j_itemFrame42A968.sx1C = 1.0f;
    m1_itemPage42AA04.x = 102.0f;
    m1_itemPage42AA04.y = 30.0f;
    m1_itemPage42AA04.col8C = colB;
    sub_000150B0(&m1_itemPage42AA04, 0);
    dl = sub_00017C00(dl, &m1_itemPage42AA04);
    m1_itemPage42AA04.col8C = colA;
    sub_000150B0(&m1_itemPage42AA04, 1);
    dl = sub_00017C00(dl, &m1_itemPage42AA04);
    if (m1_page42A81C < (uint32_t)(r6d_counts2DF390[sub_000529F0()][r6d_g42A818 + r6d_g42A824] - 1)) {
        m1_itemNext42C1E0.x = 149.0f;
        m1_itemNext42C1E0.y = 164.0f;
        m1_itemNext42C1E0.col8C = colA;
        dl = sub_00017C00(dl, &m1_itemNext42C1E0);
    }
    if (m1_page42A81C > 0) {
        m1_itemPrev42C144.x = 59.0f;
        m1_itemPrev42C144.y = 164.0f;
        m1_itemPrev42C144.col8C = colA;
        dl = sub_00017C00(dl, &m1_itemPrev42C144);
    }
    sub_00014E80(&m1_itemNext42C1E0);
    sub_00014E80(&m1_itemPrev42C144);
    switch (sub_000529F0()) {
    case 0: case 1: case 2: r6j_itemHelp42C00C.x = 178.0f; break;
    case 3: r6j_itemHelp42C00C.x = 155.0f; break;
    case 5: r6j_itemHelp42C00C.x = 145.0f; break;
    case 4: case 6: r6j_itemHelp42C00C.x = 159.0f; break;
    }
    r6j_itemHelp42C00C.y = 196.0f;
    r6j_itemHelp42C00C.col8C = colA;
    sub_000150B0(&r6j_itemHelp42C00C, 0);
    dl = sub_00017C90(dl, &r6j_itemHelp42C00C);
    switch (sub_000529F0()) {
    case 0: case 1: case 2: r6j_itemHelp42C00C.x = 253.0f; break;
    case 3: r6j_itemHelp42C00C.x = 230.0f; break;
    case 5: r6j_itemHelp42C00C.x = 220.0f; break;
    case 4: case 6: r6j_itemHelp42C00C.x = 234.0f; break;
    }
    sub_000150B0(&r6j_itemHelp42C00C, 6);
    return sub_00017C90(dl, &r6j_itemHelp42C00C);
}
