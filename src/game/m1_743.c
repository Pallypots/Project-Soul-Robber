/* Area m1, file 743: item ring / counter HUD (0x00027130). Names inferred. */
#include <stdint.h>

typedef struct M1RSpr743 {      /* 0x9C-byte HUD sprite */
    float    x, y;              /* +0x00 */
    uint8_t  unk08[8];
    float    f10;               /* +0x10 */
    uint8_t  unk14[8];
    float    f1C, f20;          /* +0x1C scale */
    uint8_t  b24;               /* +0x24 */
    uint8_t  unk25[0x80 - 0x25];
    int32_t  i80;               /* +0x80 blend mode */
    uint8_t  unk84[8];
    uint32_t col8C;             /* +0x8C */
    uint8_t  unk90[0xC];
} M1RSpr743;
typedef struct M1Ring743 {      /* 0x0037D424 */
    int16_t  x424, y426;        /* +0x00 base position */
    int16_t  x428, y42A;        /* +0x04 counter offset */
    int16_t  x42C, y42E;        /* +0x08 ring offset */
    uint8_t  flags430;          /* +0x0C bit0: shown */
    uint8_t  unk431[0x45C - 0x431];
    uint8_t  alpha45C;          /* +0x38 */
    uint8_t  unk45D[3];
    int32_t  state460;          /* +0x3C 1 ring, 2 counter, 3 lives, 4/5 both */
    uint8_t  unk464[0x46C - 0x464];
    int16_t  slide46C;          /* +0x48 */
    uint8_t  unk46E[2];
    float    ang470;            /* +0x4C ring spin */
    uint16_t n474;              /* +0x50 items in the ring */
    uint16_t sel476;            /* +0x52 selected item */
    uint16_t v478, v47A, v47C;  /* +0x54 counter values */
    uint8_t  unk47E[2];
    M1RSpr743 spr[10];          /* +0x5C (0x0037D480) */
} M1Ring743;

extern M1Ring743 m1_ring37D424;
extern uint8_t   m1_stats41FEC0[];
extern int32_t   m1_hud37FB70;

int   sub_000CF790(void *stats, int id);
int   r2b_TestBit(int i);
float m1_Fmodf1A3F00(float x, float y);
float m1_Sinf1A3ED0(float x);
float m1_Cosf1A3EE0(float x);
void  a1b_SetAnim(M1RSpr743 *s, int anim);
void *r1d_TrackApplyC(void *dl, M1RSpr743 *s);
void *r1d_TrackApplyD(void *dl, M1RSpr743 *s);
void  r1i_SeqPlayUpdate(M1RSpr743 *s);
/* 0x00026910 takes e in EDX, f in ECX and j in EBX; written as stack
   arguments as in 0x27B80. */
void *sub_00026910(void *dl, float x, float y, int32_t d, int32_t e, int32_t f, uint32_t col, float sx, float sy, int32_t j);

#define R m1_ring37D424

/* 0x00027130: draws the HUD element for the current state: 1 the item
   ring (owned items 0..3 placed round a tilted circle, sorted back to
   front, the selected one highlighted), 2 the two-digit counter panel,
   3 the three-icon panel with its count, 4/5 the counter and the icon
   panel side by side. Returns the display list end. */
void *m1_ItemRing027130(void *dl)
{
    float x, y, step, t, a, c, s, sn, cs, d, k;
    float cosv[4], ang[4];
    int ord[4], ids[4];
    int i, j, m, n, cnt, sel, dist, b;
    uint32_t al;
    volatile int nv;
    void *q;

    x = (float)(R.x424 + R.slide46C);
    y = (float)(R.y426 - R.slide46C / 3);
    if (!(R.flags430 & 1))
        return dl;
    switch (R.state460) {
    case 1:
        cnt = 0;
        for (i = 0; i < 4; i++) {
            if (sub_000CF790(m1_stats41FEC0, i + 8) >= 0) {
                ids[cnt] = i;
                if (R.sel476 == i)
                    sel = cnt;
                cnt++;
            }
        }
        R.n474 = (uint16_t)cnt;
        nv = (uint16_t)cnt;   /* volatile: keeps the signed count test (jle) */
        n = nv;
        step = 360.0f / (float)n;
        for (j = 0, b = sel; j < n; j++, b--) {
            t = m1_Fmodf1A3F00(((float)b * step + R.ang470 * step + 180.0f) * 0.017453292f + 3.1415927f,
                               6.2831855f) - 3.1415927f;
            ang[j] = t;
            cosv[j] = m1_Cosf1A3EE0(t);
            ord[j] = j;
        }
        n = R.n474;
        for (i = 0; i < n; i++)
            for (m = i + 1; m < n; m++)
                if (cosv[m] > cosv[i]) {
                    t = cosv[i]; cosv[i] = cosv[m]; cosv[m] = t;
                    t = (float)ord[i]; ord[i] = ord[m]; ord[m] = (int)t;
                    t = ang[i]; ang[i] = ang[m]; ang[m] = t;
                    t = (float)ids[i]; ids[i] = ids[m]; ids[m] = (int)t;
                }
        t = m1_Fmodf1A3F00(2.3561945f, 6.2831855f) - 3.1415927f;
        sn = m1_Sinf1A3ED0(t);
        cs = m1_Cosf1A3EE0(t);
        n = R.n474;
        for (j = 0; j < n; j++) {
            a = ang[j];
            c = m1_Cosf1A3EE0(a) * 18.0f;
            s = m1_Sinf1A3ED0(a) * 16.0f;
            dist = (int)m1_Fmodf1A3F00((float)(sel - ord[j]) * step + R.ang470 * step + 180.0f, 360.0f);
            if (dist < 0)
                dist = -dist;
            if (j == n - 1) {
                R.spr[4].f20 = 1.0f;
                R.spr[4].f1C = 1.0f;
                R.spr[4].x = x;
                R.spr[4].y = y;
                R.spr[4].col8C = 0x80808080;
                a1b_SetAnim(&R.spr[4], 0);
                dl = r1d_TrackApplyD(dl, &R.spr[4]);
            }
            R.spr[4].x = c * cs - s * sn + ((float)R.x42C + x);
            R.spr[4].y = (float)R.y42E + y + s * cs + c * sn;
            d = (float)dist;
            if (d > 90.0f && 270.0f > d) {
                if (180.0f > d)
                    k = (d - 90.0f) * 0.0044444446f + 0.6f;
                else
                    k = 1.0f - (d - 180.0f) * 0.0044444446f;
                R.spr[4].f20 = k;
                R.spr[4].f1C = k;
                if (180.0f > d)
                    R.spr[4].col8C = (0x40 - (int)(double)((d - 90.0f) * -0.7111111f)) * 0x10101 - 0x80000000;
                else
                    R.spr[4].col8C = (0x80 - (int)(double)((d - 180.0f) * 0.7111111f)) * 0x10101 - 0x80000000;
            } else {
                R.spr[4].f20 = 0.6f;
                R.spr[4].f1C = 0.6f;
                R.spr[4].col8C = 0x80404040;
            }
            a1b_SetAnim(&R.spr[4], ids[j] + 2);
            dl = r1d_TrackApplyC(dl, &R.spr[4]);
        }
        if ((float)dist == 180.0f && (int8_t)R.spr[5].b24 >= 0) {
            R.spr[4].i80 = 2;
            R.spr[4].col8C = 0x404040 - ((uint32_t)(int)(double)(R.spr[5].f10 * -16.0f) << 24);
            dl = r1d_TrackApplyC(dl, &R.spr[4]);
            R.spr[4].i80 = 4;
        }
        if (R.n474 > 1) {
            R.spr[5].x = x;
            R.spr[5].y = y;
            dl = r1d_TrackApplyC(dl, &R.spr[5]);
            r1i_SeqPlayUpdate(&R.spr[5]);
        }
        R.spr[4].f20 = 1.0f;
        R.spr[4].f1C = 1.0f;
        R.spr[4].x = x;
        R.spr[4].col8C = 0x805A6464;
        R.spr[4].y = y;
        i = sub_000CF790(m1_stats41FEC0, R.sel476 + 8);
        if (i < 0)
            return dl;
        a1b_SetAnim(&R.spr[4], i + 6);
        return r1d_TrackApplyD(dl, &R.spr[4]);
    case 4:
    case 5:
        x -= 66.0f;
        y += 48.0f;
    case 2:
        al = (uint32_t)R.alpha45C << 24;
        if (m1_hud37FB70 == 0) {
            R.v478 = (uint16_t)sub_000CF790(m1_stats41FEC0, 0x24);
            R.v47A = (uint16_t)sub_000CF790(m1_stats41FEC0, 6);
        } else {
            R.v478 = 0x32;
            R.v47A = 0;
        }
        if (r2b_TestBit(0xF4)) {
            b = r2b_TestBit(0xF8) != 0;
            R.spr[6].col8C = al + 0x808080;
            R.spr[6].x = x;
            R.spr[6].y = y;
            a1b_SetAnim(&R.spr[6], b ? 0xB : 0);
            dl = r1d_TrackApplyD(dl, &R.spr[6]);
            for (i = 7; i < 10; i++) {
                R.spr[i].f1C = 1.0f;
                R.spr[i].f20 = 1.0f;
                R.spr[i].x = x;
                R.spr[i].y = y;
                R.spr[i].col8C = al + 0x808080;
                dl = r1d_TrackApplyC(dl, &R.spr[i]);
                r1i_SeqPlayUpdate(&R.spr[i]);
            }
            R.spr[6].col8C = al + 0x5A6464;
            a1b_SetAnim(&R.spr[6], R.v47A + 4);
            dl = r1d_TrackApplyD(dl, &R.spr[6]);
            if (!b) {
                q = sub_00026910(dl, (float)R.x428 + x - 16.0f, (float)R.y42A + y, b, R.v478 / 100, 1,
                                 al + 0xA3276, 0.8f, 0.8f, 1);
                dl = sub_00026910(q, (float)R.x428 + x, (float)R.y42A + y, b, R.v478 % 100, 2,
                                  al + 0xA3276, 0.8f, 0.8f, 1);
            }
        }
        if (R.state460 == 2)
            return dl;
        x += 88.0f;
    case 3:
        R.spr[0].x = x;
        R.spr[0].y = y;
        a1b_SetAnim(&R.spr[0], 0);
        q = r1d_TrackApplyD(dl, &R.spr[0]);
        for (i = 1; i < 4; i++) {
            R.spr[i].x = x;
            R.spr[i].y = y;
            q = r1d_TrackApplyC(q, &R.spr[i]);
            r1i_SeqPlayUpdate(&R.spr[i]);
        }
        R.v47C = (uint16_t)sub_000CF790(m1_stats41FEC0, 0x10);
        return sub_00026910(q, (float)R.x428 + x, (float)R.y42A + y, 0, R.v47C, 1, 0x80805A2C, 0.8f, 0.8f, 1);
    }
    return dl;
}
