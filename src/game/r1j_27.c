/* Area r1j, group 27: HUD setup 0x0002BAB0. Names inferred. */
#include "r1j.h"
#include <stddef.h>

/* The HUD state block at 0x0037C4F8 (0xD9E dwords) as this setup sees it:
   sprite sets built from templates and the gauge pop tracks. */
typedef struct R1jHudTrk { uint8_t b[0x44]; } R1jHudTrk;  /* track record run by 0x000184D0 */
typedef struct R1jHudBlk {
    uint8_t   u0000[0x90];
    R1iSprite pip[15];          /* +0x0090 gauge pips (copies of pip[0]) */
    R1iSprite cap;              /* +0x09B4 gauge cap (pip[0], frame 3) */
    R1iSprite bar;              /* +0x0A50 gauge bar */
    R1jHudTrk pipTrk[15];       /* +0x0AEC pip pop tracks */
    R1jHudTrk capTrk;           /* +0x0EE8 cap pop track */
    uint8_t   u0F2C[0x5C];
    R1iSprite iconA[4];         /* +0x0F88 [0] template, frames 1..3 */
    R1iSprite iconB[2];         /* +0x11F8 */
    R1iSprite iconC[4];         /* +0x1330 [0] template, frames 1..3 */
    uint8_t   u15A0[0x4C];
    R1iSprite panelH[2];        /* +0x15EC */
    uint8_t   u1724[0x3C];
    R1iSprite panelG;           /* +0x1760 */
    uint8_t   u17FC[0x3C];
    R1iSprite iconD[5];         /* +0x1838 [0] template, frames 1..4 */
    uint8_t   u1B44[0x88];
    R1iSprite digit[20];        /* +0x1BCC frame 2 copies */
    uint8_t   u27FC[0x4C];
    R1iSprite digitHead;        /* +0x2848 frame 1 */
    uint8_t   u28E4[0x118];
    R1iSprite markF[3];         /* +0x29FC */
    uint8_t   u2BD0[0x1E4];
    R1iSprite digitTpl;         /* +0x2DB4 template of digit[] */
    R1iSprite panelK[2];        /* +0x2E50 */
    uint8_t   u2F88[0x34];
    R1iSprite iconA5;           /* +0x2FBC iconA frame 5 */
    uint8_t   u3058[0x34];
    R1iSprite rowA[4];          /* +0x308C iconA copies, frames 1..4 */
    uint8_t   u32FC[0x34];
    R1iSprite rowC[4];          /* +0x3330 iconC copies, frames 1..4 (rowC[3] then 7) */
    uint8_t   u35A0[0x08];
    R1iSprite iconD5;           /* +0x35A8 iconD frame 5 */
    uint8_t   u3644[0x34];
} R1jHudBlk;
typedef char R1jHudBlkSize[sizeof(R1jHudBlk) == 0x3678 && offsetof(R1jHudBlk, rowC) == 0x3330 && offsetof(R1jHudBlk, digitTpl) == 0x2DB4 ? 1 : -1];

extern uint32_t r1c_state37C4F8[0xD9E];        /* 0x0037C4F8 HUD state block */
#define HUD (*(R1jHudBlk *)r1c_state37C4F8)
extern int32_t r1c_g3813B4;                    /* 0x003813B4 10000 once the HUD is set up */
extern int32_t r1c_tex380C24[9];               /* 0x00380C24 HUD texture handles */
extern void   *r1j_hudTexFile381390[9];        /* 0x00381390 loaded texture files */
extern const char *const r1j_hudFiles2808B8[21]; /* 0x002808B8 HUD file names */
extern int32_t r1j_hudTrk280928[];             /* 0x00280928 pip pop track commands */
extern int32_t r1j_hudTrk280C00[];             /* 0x00280C00 cap pop track commands */

void *m1_PathOp53D70(const char *name);        /* load a file by name */
void  sub_00014DA0(void *bank);                /* fix up an animation bank */
void  sub_00014D00(void *spr, void *bank, int tex);
void  sub_00014E30(void *spr, int a, float b, float c, int d);
void  r1c_ClearWork42CE80(void);
void  r1b_TrackInit(void *t, int32_t *start, int a, int b, int c, int d,
                    int e, int f, int g, int h);
int   sub_00084C00(const void *p, int a);

/* Load an animation bank by its HUD file index and fix it up. */
#define LOADBANK(n) (bank = m1_PathOp53D70(r1j_hudFiles2808B8[n]), sub_00014DA0(bank))

/* 0x0002BAB0: one-time HUD set-up (skipped once 0x003813B4 is 10000):
   clear the HUD block, load the nine HUD textures, then build every HUD
   sprite set from its animation bank: each template is set up and its
   copies get their own frame; finally start the gauge pop tracks, size
   the four-step rows (0.85, the last one 1.0) and rebuild the HUD
   (0x00026B50 and 0x00026CF0 with 0). */
void r1j_HudSetup2BAB0(void)
{
    void *bank;
    int i;
    float s;

    if (r1c_g3813B4 == 10000)
        return;
    __stosd((unsigned long *)r1c_state37C4F8, 0, 0xD9E);
    r1c_ClearWork42CE80();
    for (i = 0; i < 9; i++) {
        r1j_hudTexFile381390[i] = m1_PathOp53D70(r1j_hudFiles2808B8[i]);
        r1c_tex380C24[i] = sub_00084C00(r1j_hudTexFile381390[i], 0);
    }

    LOADBANK(9);
    sub_00014D00(&HUD.pip[0], bank, r1c_tex380C24[5]);
    sub_00014E30(&HUD.pip[0], 0, 0.0f, 0.0f, 0);
    for (i = 1; i < 15; i++)
        HUD.pip[i] = HUD.pip[0];
    HUD.cap = HUD.pip[0];
    sub_000150B0(&HUD.cap, 3);

    LOADBANK(10);
    sub_00014D00(&HUD.bar, bank, r1c_tex380C24[2]);
    sub_00014E30(&HUD.bar, 0, 0.0f, 0.0f, 0);

    LOADBANK(11);
    sub_00014D00(&HUD.iconA[0], bank, r1c_tex380C24[3]);
    HUD.iconA[0].tex[1] = r1c_tex380C24[7];
    sub_00014E30(&HUD.iconA[0], 0, 0.0f, 0.0f, 0);
    HUD.iconA[1] = HUD.iconA[0];
    HUD.iconA[2] = HUD.iconA[0];
    HUD.iconA[3] = HUD.iconA[0];
    sub_000150B0(&HUD.iconA[1], 1);
    sub_000150B0(&HUD.iconA[2], 2);
    sub_000150B0(&HUD.iconA[3], 3);

    LOADBANK(12);
    sub_00014D00(&HUD.iconB[0], bank, r1c_tex380C24[1]);
    HUD.iconB[0].tex[1] = r1c_tex380C24[3];
    HUD.iconB[0].tex[2] = r1c_tex380C24[6];
    sub_00014E30(&HUD.iconB[0], 0, 0.0f, 0.0f, 0);
    HUD.iconB[1] = HUD.iconB[0];
    sub_000150B0(&HUD.iconB[1], 1);

    LOADBANK(13);
    sub_00014D00(&HUD.iconC[0], bank, r1c_tex380C24[3]);
    HUD.iconC[0].tex[1] = r1c_tex380C24[7];
    sub_00014E30(&HUD.iconC[0], 0, 0.0f, 0.0f, 0);
    HUD.iconC[1] = HUD.iconC[0];
    HUD.iconC[2] = HUD.iconC[0];
    HUD.iconC[3] = HUD.iconC[0];
    sub_000150B0(&HUD.iconC[1], 1);
    sub_000150B0(&HUD.iconC[2], 2);
    sub_000150B0(&HUD.iconC[3], 3);

    LOADBANK(14);
    sub_00014D00(&HUD.iconD[0], bank, r1c_tex380C24[0]);
    HUD.iconD[0].tex[1] = r1c_tex380C24[1];
    HUD.iconD[0].tex[2] = r1c_tex380C24[6];
    HUD.iconD[0].tex[3] = r1c_tex380C24[8];
    sub_00014E30(&HUD.iconD[0], 0, 0.0f, 0.0f, 0);
    for (i = 1; i < 5; i++) {
        HUD.iconD[i] = HUD.iconD[0];
        sub_000150B0(&HUD.iconD[i], i);
    }
    HUD.iconD5 = HUD.iconD[0];
    sub_000150B0(&HUD.iconD5, 5);

    LOADBANK(15);
    sub_00014D00(&HUD.digitTpl, bank, r1c_tex380C24[0]);
    HUD.digitTpl.tex[1] = r1c_tex380C24[6];
    sub_00014E30(&HUD.digitTpl, 0, 0.0f, 0.0f, 0);
    HUD.digitHead = HUD.digitTpl;
    sub_000150B0(&HUD.digitHead, 1);
    HUD.digit[0] = HUD.digitTpl;
    sub_000150B0(&HUD.digit[0], 2);
    for (i = 1; i < 20; i++)
        HUD.digit[i] = HUD.digit[0];

    LOADBANK(16);
    sub_00014D00(&HUD.markF[0], bank, r1c_tex380C24[4]);
    HUD.markF[0].tex[1] = r1c_tex380C24[3];
    sub_00014E30(&HUD.markF[0], 0, 0.0f, 0.0f, 0);
    HUD.markF[1] = HUD.markF[0];
    HUD.markF[2] = HUD.markF[0];
    *(volatile uint32_t *)&HUD.markF[2].flags |= 1;  /* read back after the copy */

    LOADBANK(17);
    sub_00014D00(&HUD.panelG, bank, r1c_tex380C24[4]);
    sub_00014E30(&HUD.panelG, 0, 0.0f, 0.0f, 0);

    LOADBANK(18);
    sub_00014D00(&HUD.panelK[0], bank, r1c_tex380C24[1]);
    sub_00014E30(&HUD.panelK[0], 0, 0.0f, 0.0f, 0);
    HUD.panelK[1] = HUD.panelK[0];

    LOADBANK(19);
    sub_00014D00(&HUD.panelH[0], bank, r1c_tex380C24[1]);
    sub_00014E30(&HUD.panelH[0], 0, 0.0f, 0.0f, 0);
    HUD.panelH[1] = HUD.panelH[0];
    sub_000150B0(&HUD.panelH[1], 1);

    LOADBANK(20);
    for (i = 0; i < 15; i++)
        r1b_TrackInit(&HUD.pipTrk[i], r1j_hudTrk280928, (int)bank, 0, 0, 0,
                      r1c_tex380C24[1], 0, 0, 0);
    r1b_TrackInit(&HUD.capTrk, r1j_hudTrk280C00, (int)bank, 0, 0, 0,
                  r1c_tex380C24[1], 0, 0, 0);

    for (i = 0; i < 4; i++) {
        s = 0.85f;
        HUD.rowA[i] = HUD.iconA[0];
        HUD.rowC[i] = HUD.iconC[0];
        if (i == 3)
            s = 1.0f;
        HUD.rowC[i].sy = s;
        HUD.rowC[i].sx = s;
        HUD.rowA[i].sy = s;
        HUD.rowA[i].sx = s;
        sub_000150B0(&HUD.rowA[i], i + 1);
        sub_000150B0(&HUD.rowC[i], i + 1);
    }
    sub_000150B0(&HUD.rowC[3], 7);
    HUD.iconA5 = HUD.iconA[0];
    sub_000150B0(&HUD.iconA5, 5);
    sub_00026B50(0);
    sub_00026CF0(0);
    r1c_g3813B4 = 10000;
}
