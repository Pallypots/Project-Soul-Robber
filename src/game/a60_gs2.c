/* Area a60, /GS file 2: title menu set-up 0x00065350. Names inferred. */
#include <intrin.h>
#include "a60.h"
#include "a60_title.h"

extern int32_t   a60_res2DDC80[0x13];     /* 0x002DDC80 resource ids of the menu files */
extern const char a60_layout2DDF30[];     /* 0x002DDF30 layout text resource */
extern const char a60_strCrLf26E1A8[];    /* "\r\n" */
extern const char a60_fmtPos26E18C[];     /* "(x0=%f,y0=%f)(sx=%f,sy=%f)" */
extern const char a60_fmtPts26E154[];     /* "(x1=%f,y1=%f)(x2=%f,y2=%f)(x3=%f,y3=%f)(..." */
extern uint16_t  a60_slots2DDF5C[];       /* 0x002DDF5C extra slot ids, 0-terminated */
extern uint8_t   a60_grid2DDF9C[2][0x13]; /* 0x002DDF9C entry ids per row */
extern uint32_t  a60_unlock4133F0[];      /* 0x004133F0 unlock bits */
extern uint8_t   a60_save41FEC0[];        /* 0x0041FEC0 */
extern uint8_t   a60_tbl42970C[12];       /* 0x0042970C stage-select slot kinds */
extern uint8_t   a60_grid429718[2][0x14]; /* 0x00429718 unlocked entries */
extern float     a60_f428FAC;             /* 0x00428FAC */
extern A60TitleState a60_title428F80;     /* 0x00428F80 */
extern A60Sprite a60_spr429050[2];        /* 0x00429050 */
extern A60Sprite a60_spr429188;           /* 0x00429188 */
extern A60Sprite a60_spr429224[5];        /* 0x00429224 (entry 3 is its own sprite) */
extern A60Sprite a60_spr429740;           /* 0x00429740 */
extern A60Sprite a60_spr42C00C;           /* 0x0042C00C */
extern A60Sprite a60_spr42C0A8[3];        /* 0x0042C0A8 */
extern A60Pair   a60_posA42C588[5];       /* 0x0042C588 */
extern A60Pair   a60_posB42C5B0[5];       /* 0x0042C5B0 */
extern A60Layout a60_layouts42C600[3];    /* 0x0042C600 */
extern A60LayoutEnt a60_pts42C700[];      /* 0x0042C700 corner points */

void  sub_0004F700(int a);
void  sub_0004F720(void);
void *sub_00053D70(int id);
void *sub_00053DC0(int id, int a);
void  sub_00014DA0(void *bank);
char *sub_001C80F6(char *s, const char *delim);   /* CRT strtok */
int   sub_001C7C70(const char *s, const char *fmt, ...);   /* CRT sscanf */
int   sub_000CF790(void *save, int i);

static __forceinline void a60_ApplyLayout(const A60Layout *l)
{
    a60_posA42C588[0] = l->e[0].p;
    a60_posB42C5B0[0] = l->e[0].q;
    a60_posA42C588[1] = l->e[1].p;
    a60_posB42C5B0[1] = l->e[1].q;
    a60_posA42C588[2] = l->e[2].p;
    a60_posB42C5B0[2] = l->e[2].q;
    a60_posA42C588[3] = l->e[3].p;
    a60_posB42C5B0[3] = l->e[3].q;
    a60_posA42C588[4] = l->e[4].p;
    a60_posB42C5B0[4] = l->e[4].q;
}

static __forceinline void a60_Fill(uint8_t *d, int v, int n)
{
    __stosd((unsigned long *)d, (unsigned long)v * 0x01010101u, (unsigned)n >> 2);
    __stosb(d + (n & ~3), (unsigned char)v, n & 3);
}

/* 0x00065350: set up the title menus: load their textures and sprites, read the layout
   text (one line per position/scale pair, then corner-point lines), apply the first
   layout, then build the stage-select slot kinds (2 per cleared stage, 1 per opened one,
   then the extra slots the save holds) and the grid of unlocked entries. */
void a60_MenuSetup(void)
{
    char line[0x100];
    char *tok;
    A60LayoutEnt *e;
    void *bank;
    int i, j, n, k, c;
    volatile int b;           /* keeps the original signed /32 and %32 */
    uint16_t *s;
    float *f;
    volatile int vi;          /* volatile counter: one index variable as in the original */

    sub_0004F700(0xA0);
    for (i = 0; i < 5; i++)
        a60_h3E64FC[i] = sub_00084C00(sub_00053D70(a60_res2DDC80[5 + i]), 0);
    for (i = 0; i < 4; i++)
        a60_h3E6510[i] = sub_00084C00(sub_00053D70(a60_res2DDC80[0xE + i]), 0);
    sub_0004F700(0xA0);
    for (i = 0; i < 2; i++)
        a60_h3E6520[i] = sub_00084C00(sub_00053DC0(a60_res2DDC80[i], 0), 0);
    bank = sub_00053D70(a60_res2DDC80[0xA]);
    sub_00014DA0(bank);
    sub_00014D00(&a60_spr429050[0], bank, a60_h3E64FC[0]);
    sub_00014E30(&a60_spr429050[0], 6, 0, 0, 0);
    a60_spr429050[1] = a60_spr429050[0];
    bank = sub_00053D70(a60_res2DDC80[0xB]);
    sub_00014DA0(bank);
    sub_00014D00(&a60_spr429188, bank, a60_h3E64FC[4]);
    sub_00014E30(&a60_spr429188, 0, 0, 0, 0);
    bank = sub_00053D70(a60_res2DDC80[0xC]);
    sub_00014DA0(bank);
    sub_00014D00(&a60_spr429224[0], bank, a60_h3E64FC[1]);
    a60_spr429224[0].tex[0] = a60_h3E64FC[2];
    sub_00014E30(&a60_spr429224[0], 1, 0, 0, 0);
    a60_spr429224[4] = a60_spr429224[0];
    a60_spr429224[2] = a60_spr429224[0];
    a60_spr429224[1] = a60_spr429224[0];
    bank = sub_00053D70(a60_res2DDC80[0xD]);
    sub_00014DA0(bank);
    sub_00014D00(&a60_spr429224[3], bank, a60_h3E64FC[3]);
    sub_00014E30(&a60_spr429224[3], 0, 0, 0, 0);
    bank = sub_00053D70(a60_res2DDC80[2]);
    sub_00014DA0(bank);
    sub_00014D00(&a60_spr42C00C, bank, a60_h3E6520[0]);
    a60_spr42C00C.tex[0] = a60_h3E6520[1];
    sub_00014E30(&a60_spr42C00C, 0, 0, 0, 0);
    bank = sub_00053D70(a60_res2DDC80[3]);
    sub_00014DA0(bank);
    sub_00014D00(&a60_spr42C0A8[0], bank, a60_h3E6520[1]);
    a60_spr42C0A8[1] = a60_spr42C0A8[0];
    a60_spr42C0A8[2] = a60_spr42C0A8[0];
    sub_00014E30(&a60_spr42C0A8[0], 0, 0, 0, 0);
    sub_00014E30(&a60_spr42C0A8[2], 0xB, 0, 0, 0);
    sub_00014E30(&a60_spr42C0A8[1], 0xA, 0, 0, 0);
    bank = sub_00053D70(a60_res2DDC80[0x12]);
    sub_00014DA0(bank);
    sub_00014D00(&a60_spr429740, bank, a60_h3E6510[0]);
    a60_spr429740.tex[0] = a60_h3E6510[1];
    a60_spr429740.tex[1] = a60_h3E6510[2];
    a60_spr429740.tex[2] = a60_h3E6510[3];
    sub_00014E30(&a60_spr429740, 0, 0, 0, 0);
    tok = sub_001C80F6((char *)sub_00053D70((int)a60_layout2DDF30), a60_strCrLf26E1A8);
    i = 0;
    do {
        e = &a60_layouts42C600[0].e[i];
        sub_0007E0A0(line, tok);
        sub_001C7C70(line, a60_fmtPos26E18C, &e->p.x, &e->p.y, &e->q.x, &e->q.y);
        if (++i >= 5)
            break;
        tok = sub_001C80F6(0, a60_strCrLf26E1A8);
    } while (tok);
    tok = sub_001C80F6(0, a60_strCrLf26E1A8);
    if (tok) {
        vi = 0;
        do {
            i = vi;
            f = &a60_layouts42C600[1].e[i].q.x;   /* the original addresses the entry from q.x */
            sub_0007E0A0(line, tok);
            sub_001C7C70(line, a60_fmtPts26E154,
                         &a60_pts42C700[i].p.x, &a60_pts42C700[i].p.y,
                         &a60_pts42C700[i].q.x, &a60_pts42C700[i].q.y,
                         f - 2, f - 1, f, f + 1);
            vi = i + 1;
            tok = sub_001C80F6(0, a60_strCrLf26E1A8);
        } while (tok);
    }
    a60_ApplyLayout(&a60_layouts42C600[0]);
    sub_0004F720();
    a60_f428FAC = 20.0f;
    n = sub_000CF790(a60_save41FEC0, 0xF);
    k = 0;
    c = 0;
    if (n > 0) {
        a60_Fill(a60_tbl42970C, 2, n);
        k = n;
        c = n;
    }
    n = sub_000CF790(a60_save41FEC0, 0xE);
    if (c < n) {
        n -= c;
        a60_Fill(a60_tbl42970C + k, 1, n);
        k += n;
    }
    if (a60_slots2DDF5C[0]) {
        for (s = a60_slots2DDF5C; *s; s++) {
            if (k >= 0xC)
                break;
            n = sub_000CF790(a60_save41FEC0, *s + 0xD);
            if (!n)
                continue;
            if (*s == 0x32) {
                if (n > 0) {
                    a60_Fill(a60_tbl42970C + k, 0x32, n);
                    k += n;
                }
            } else {
                a60_tbl42970C[k] = (uint8_t)*s;
                k++;
            }
        }
    }
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 0x13; i++) {
            b = a60_grid2DDF9C[j][i];
            if (a60_unlock4133F0[b / 32] & (1 << (b % 32)))
                a60_grid429718[j][i] = (uint8_t)b;
        }
    }
    ((volatile uint8_t *)a60_title428F80.alpha)[0] = 0x80;
    ((volatile uint8_t *)a60_title428F80.alpha)[1] = 0x80;
    a60_title428F80.swap30 = 0;
    a60_h3E653C = -1;
}
