/* Area m1, file 767: map screen draw (0x0004A6A0). Names inferred.
   Draws the map picture scrolled to the view origin, one icon for every
   map point in view (with a bobbing cursor over the current one while
   picking), the four edge arrows that apply to the current point, the
   point's name, and four legend sprites placed per video mode. */
#include "m1_sprite.h"

typedef struct M1MapPic767 {
    float    x0, y0, x1, y1;     /* screen rectangle */
    float    u0, v0, u1, v1;     /* texture rectangle */
    uint32_t col[4];
    int32_t  tex;                /* +0x30 */
    int32_t  f34;
} M1MapPic767;
typedef struct M1MapPt767 { float x, y; } M1MapPt767;
typedef struct M1MapText767 { uint8_t _0[0x1C41F0]; int32_t font; uint8_t _1c41f4[0x14]; int32_t msgs; } M1MapText767;

extern float       m1_mapX3E00CC, m1_mapY3E00D0;    /* view origin */
extern int32_t     m1_mapTex3E0578;
extern int32_t     m1_figIdx3E0020;                 /* current point */
extern int32_t     m1_mapMode3E0008;                /* 2: picking */
extern M1Sprite    m1_mapIcon3E00EC, m1_mapCursor3E0188, m1_mapArrow3E0224[4], m1_mapLegend3E0030;
extern M1MapPt767  m1_mapPts2C7C20[53];
extern uint8_t     m1_figTbl2C7E08[];               /* point index of each figure */
extern uint8_t     m1_mapBob2C7DB8[];               /* cursor height per icon */
extern M1MapPt767  m1_mapArrowPos2C8590[4];
extern uint32_t    m1_mapSeen4133FC[];              /* bit per icon, from 0x10 */
extern uint32_t    m1_vsync42C918[2];
extern float       m1_frameUnits42C858;
extern uint8_t    *m1_mapText3E058C;
void *m1_Sprite072420(void *dl, M1MapPic767 *p);
void  sub_000150B0(M1Sprite *s, int track);
void *m1_TextDraw017C00(void *dl, M1Sprite *s);
void *sub_00017C90(void *dl, M1Sprite *s);
void  sub_00014E80(M1Sprite *s);
float m1_Sinf1A3ED0(float a);
void  sub_00076060(int font);
int   m1_MsgGet03FA70(int msgs, int id);
void  m1_TextSet03FCB0(void *t, int msg, int a, int b, float c);
void *sub_0003FBD0(void *dl, void *t);
int   a5b_GetVideoMode(void);

static __forceinline uint32_t m1_IconId767(uint32_t j)
{
    volatile uint32_t *vj = &j;
    while (*vj < 0x10 || *vj > 0x4F)
        ;                                  /* bad icon id: hang */
    if (!(m1_mapSeen4133FC[j >> 5] & (1 << (j & 0x1F))))
        j = 0x4F;
    return j;
}

void *m1_MapDraw04A6A0(void *dl)
{
    M1MapPic767 pic;
    uint32_t hi, j;
    __int64 lo64, hi64;
    int i, cur;
    M1MapPt767 *pt = m1_mapPts2C7C20;
    volatile int d14 = 14;               /* keeps the real idiv for % 14 */

    pic.x0 = m1_mapX3E00CC;
    pic.x1 = m1_mapX3E00CC + 512.0f;
    pic.y0 = m1_mapY3E00D0;
    pic.tex = m1_mapTex3E0578;
    pic.y1 = m1_mapY3E00D0 + 448.0f;
    pic.f34 = 0;
    pic.u0 = 0.0f;
    pic.v0 = 0.0f;
    pic.u1 = 512.0f;
    pic.v1 = 448.0f;
    pic.col[3] = 0x80808080;
    pic.col[2] = 0x80808080;
    pic.col[1] = 0x80808080;
    pic.col[0] = 0x80808080;
    dl = m1_Sprite072420(dl, &pic);
    for (i = 0; i < 53; i++) {
        int k = *(volatile int *)&i;      /* indexed table reads, no walking pointer */
        if (!(pt[k].x > m1_mapX3E00CC - 64.0f && m1_mapX3E00CC + 576.0f > pt[k].x
              && pt[k].y > m1_mapY3E00D0 && m1_mapY3E00D0 + 576.0f > pt[k].y))
            continue;
        m1_mapIcon3E00EC.x = pt[k].x - m1_mapX3E00CC - 256.0f;
        m1_mapIcon3E00EC.y = pt[k].y - m1_mapY3E00D0 - 224.0f;
        j = m1_IconId767(i + 0x10);
        sub_000150B0(&m1_mapIcon3E00EC, j - 0x10);
        dl = m1_TextDraw017C00(dl, &m1_mapIcon3E00EC);
        if (m1_mapMode3E0008 == 2 && i == m1_figTbl2C7E08[m1_figIdx3E0020]) {
            m1_mapCursor3E0188.y = m1_mapIcon3E00EC.y - (float)(int)m1_mapBob2C7DB8[j];
            m1_mapCursor3E0188.x = m1_mapIcon3E00EC.x;
            hi = m1_vsync42C918[1];
            lo64 = ((__int64)(hi & 0x7FFFFFFF) << 32) | m1_vsync42C918[0];
            hi64 = (__int64)((unsigned __int64)(hi & 0x80000000) << 32);
            m1_mapCursor3E0188.y = (m1_Sinf1A3ED0((float)(((double)lo64 + -(double)hi64) * m1_frameUnits42C858
                                                         * 0.0111111114f * 3.14159203f)) + 1.0f) * 6.0f
                                   + m1_mapCursor3E0188.y;
            dl = m1_TextDraw017C00(dl, &m1_mapCursor3E0188);
            sub_00014E80(&m1_mapCursor3E0188);
        }
    }
    if (m1_mapMode3E0008 == 2) {
        for (i = 0; i < 4; i++) {
            cur = m1_figIdx3E0020;
            if (i == 0) {
                if (cur < 0x1C) goto next;
            } else if (i == 1) {
                if (cur > 0x1B) goto next;
            } else if (i == 2) {
                if (cur % d14 < 7) goto next;
            } else if (i != 3 || cur % d14 > 6) {
                goto next;
            }
            m1_mapArrow3E0224[i].x = m1_mapArrowPos2C8590[i].x;
            m1_mapArrow3E0224[i].y = m1_mapArrowPos2C8590[i].y;
            dl = m1_TextDraw017C00(dl, &m1_mapArrow3E0224[i]);
next:
            sub_00014E80(&m1_mapArrow3E0224[i]);
        }
        j = m1_IconId767(m1_figTbl2C7E08[m1_figIdx3E0020] + 0x10);
        sub_00076060(((M1MapText767 *)m1_mapText3E058C)->font);
        m1_TextSet03FCB0(m1_mapText3E058C + 0x1C41E8,
                         m1_MsgGet03FA70(((M1MapText767 *)m1_mapText3E058C)->msgs, j - 0x10), 0, 0, -1.0f);
        dl = sub_0003FBD0(dl, m1_mapText3E058C + 0x1C41E8);
    }
    switch (a5b_GetVideoMode()) {
    case 0: m1_mapLegend3E0030.x = 110.0f; break;
    case 1: case 2: case 5: m1_mapLegend3E0030.x = 57.0f; break;
    case 3: m1_mapLegend3E0030.x = 52.0f; break;
    case 4: m1_mapLegend3E0030.x = 38.0f; break;
    case 6: m1_mapLegend3E0030.x = 58.0f; break;
    }
    m1_mapLegend3E0030.y = 196.0f;
    sub_000150B0(&m1_mapLegend3E0030, 1);
    dl = sub_00017C90(dl, &m1_mapLegend3E0030);
    switch (a5b_GetVideoMode()) {
    case 0: m1_mapLegend3E0030.x = 189.0f; break;
    case 1: case 2: case 5: m1_mapLegend3E0030.x = 132.0f; break;
    case 3: m1_mapLegend3E0030.x = 127.0f; break;
    case 4: m1_mapLegend3E0030.x = 113.0f; break;
    case 6: m1_mapLegend3E0030.x = 133.0f; break;
    }
    sub_000150B0(&m1_mapLegend3E0030, 0xA);
    dl = sub_00017C90(dl, &m1_mapLegend3E0030);
    switch (a5b_GetVideoMode()) {
    case 0: case 5: m1_mapLegend3E0030.x = 188.0f; break;
    case 1: case 2: m1_mapLegend3E0030.x = 178.0f; break;
    case 3: m1_mapLegend3E0030.x = 163.0f; break;
    case 4: m1_mapLegend3E0030.x = 180.0f; break;
    case 6: m1_mapLegend3E0030.x = 176.0f; break;
    }
    m1_mapLegend3E0030.y = 196.0f;
    sub_000150B0(&m1_mapLegend3E0030, 0);
    dl = sub_00017C90(dl, &m1_mapLegend3E0030);
    switch (a5b_GetVideoMode()) {
    case 0: m1_mapLegend3E0030.x = 267.0f; break;
    case 1: case 2: m1_mapLegend3E0030.x = 253.0f; break;
    case 3: m1_mapLegend3E0030.x = 238.0f; break;
    case 4: m1_mapLegend3E0030.x = 255.0f; break;
    case 5: m1_mapLegend3E0030.x = 263.0f; break;
    case 6: m1_mapLegend3E0030.x = 251.0f; break;
    }
    sub_000150B0(&m1_mapLegend3E0030, 9);
    return sub_00017C90(dl, &m1_mapLegend3E0030);
}
