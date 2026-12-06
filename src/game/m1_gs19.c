/* Area m1, /GS file 19: stage select menu step (0x00045480). Names inferred. */
#include <stdint.h>

extern int32_t  m1_mnState3DF1F0;     /* 0x003DF1F0 */
extern int32_t  m1_mnNext3DF1E8;      /* 0x003DF1E8 */
extern int32_t  m1_mnMode3DF1EC;      /* 0x003DF1EC */
extern int32_t  m1_mnSub3DF1F4;       /* 0x003DF1F4 */
extern int32_t  m1_mnFlag3DF1D4;      /* 0x003DF1D4 */
extern int32_t  m1_mnExit3DF1D8;      /* 0x003DF1D8 0/1/other: where cancel leads */
extern int32_t  m1_mnPick3DF1FC;      /* 0x003DF1FC current stage 0..count-1 */
extern int32_t  m1_mnCount3DF2B0;     /* 0x003DF2B0 number of stages */
extern float    m1_mnTime3DF200;      /* 0x003DF200 */
extern uint8_t  m1_mnFade3DF204;      /* 0x003DF204 */
extern float    m1_mnShift3DF20C;     /* 0x003DF20C slide offset while scrolling */
extern int32_t  m1_mnDone3DFA60;      /* 0x003DFA60 */
extern int32_t  m1_mnSel3DFA5C;       /* 0x003DFA5C byte offset into the stage table */
extern int32_t  m1_mnTex3DF9C0;       /* 0x003DF9C0 preview texture, -1 none */
extern uint32_t *m1_mnKeys2C4AE8;     /* 0x002C4AE8 confirm / cancel masks */
extern const char *m1_mnFmt2C5834;    /* 0x002C5834 stage name format */
extern uint8_t  m1_stageTbl208E80[];  /* 0x00208E80 */
extern uint8_t  m1_mnFadeObj428F40[]; /* 0x00428F40 */
int  m1_PadHeld04ECD0(int p);
int  sub_0004ECE0(int p);
int  sub_0004ECF0(int p);
int  sub_0004ED00(int p);
int  sub_0004ED20(int p);
int  sub_0004ED40(int p);
void sub_00048AF0(int k);
void r1c_StageAmbient(int k);
void sub_000720A0(float *t, int a);
void sub_0007E0A0(char *d, const char *fmt, int n);          /* sprintf */
void sub_00053E20(const char *name, void *stage);
int  sub_00053C90(void);
void sub_001B9720(void);
void sub_001B9FC0(int tex);
int  sub_00084C00(void *stage, int a);
void m1_FadeSet072F30(void *f, int a, float t, int b, int c);
int16_t sub_00072FA0(void *f);
void sub_000774D0(int k);
void sub_000580D0(void);
void sub_0019C270(int k);

/* 0x00045480: stage select step. 0: 0x1000/0x4000 scroll left/right (states 1-2 /
   3-4 slide over 15 units and change the stage), confirm names the stage and goes to
   0x20, cancel goes to 0x30. 0x10/0x11 fade in; 0x20-0x22 fade out and load the
   preview; 0x30/0x31 fade the screen and leave by m1_mnExit3DF1D8. */
void m1_StageMenu45480(void)
{
    char buf[0x40];
    int held, press;

    held = m1_PadHeld04ECD0(0);
    press = sub_0004ECE0(0);
    sub_0004ECF0(0);
    held |= sub_0004ED00(0);
    press |= sub_0004ED20(0);
    sub_0004ED40(0);
    switch (m1_mnState3DF1F0) {
    case 0:
        if (held & 0x1000) {
            m1_mnState3DF1F0 = 1;
            sub_00048AF0(0);
            return;
        }
        if (held & 0x4000) {
            m1_mnState3DF1F0 = 3;
            sub_00048AF0(0);
            return;
        }
        if (m1_mnKeys2C4AE8[0] & press) {
            sub_0007E0A0(buf, m1_mnFmt2C5834, m1_mnPick3DF1FC + 1);
            sub_00053E20(buf, m1_stageTbl208E80 + m1_mnSel3DFA5C);
            m1_mnState3DF1F0 = 0x20;
            sub_00048AF0(1);
            return;
        }
        if (m1_mnKeys2C4AE8[1] & press) {
            m1_mnState3DF1F0 = 0x30;
            m1_mnFlag3DF1D4 = 0;
            m1_mnDone3DFA60 = 1;
            sub_00048AF0(2);
            return;
        }
        return;
    case 1:
        m1_mnTime3DF200 = 15.0f;
        m1_mnShift3DF20C = 0.0f;
        m1_mnState3DF1F0 = 2;
        /* fall through */
    case 2:
        sub_000720A0(&m1_mnTime3DF200, 0);
        m1_mnShift3DF20C = (15.0f - m1_mnTime3DF200) * 6.0f;
        if (!(0.0f >= m1_mnTime3DF200))
            return;
        if (--m1_mnPick3DF1FC < 0)
            m1_mnPick3DF1FC = m1_mnCount3DF2B0 - 1;
        m1_mnShift3DF20C = 0.0f;
        m1_mnState3DF1F0 = 0;
        r1c_StageAmbient(m1_mnPick3DF1FC + 1);
        return;
    case 3:
        m1_mnTime3DF200 = 15.0f;
        m1_mnShift3DF20C = 0.0f;
        m1_mnState3DF1F0 = 4;
        /* fall through */
    case 4:
        sub_000720A0(&m1_mnTime3DF200, 0);
        m1_mnShift3DF20C = 0.0f - (15.0f - m1_mnTime3DF200) * 6.0f;
        if (!(0.0f >= m1_mnTime3DF200))
            return;
        if (++m1_mnPick3DF1FC >= m1_mnCount3DF2B0)
            m1_mnPick3DF1FC = 0;
        m1_mnShift3DF20C = 0.0f;
        m1_mnState3DF1F0 = 0;
        r1c_StageAmbient(m1_mnPick3DF1FC + 1);
        return;
    case 0x10:
        m1_mnFade3DF204 = 0;
        m1_mnTime3DF200 = 30.0f;
        m1_mnState3DF1F0 = 0x11;
        return;
    case 0x11:
        sub_000720A0(&m1_mnTime3DF200, 0);
        m1_mnFade3DF204 = (uint8_t)(int32_t)((30.0f - m1_mnTime3DF200) * 4.26666689f);
        if (!(0.0f >= m1_mnTime3DF200))
            return;
        m1_mnFade3DF204 = 0x80;
        m1_mnState3DF1F0 = 0;
        r1c_StageAmbient(m1_mnPick3DF1FC + 1);
        return;
    case 0x20:
        r1c_StageAmbient(0);
        m1_mnState3DF1F0++;
        m1_mnTime3DF200 = 30.0f;
        m1_mnFade3DF204 = 0x80;
        return;
    case 0x21:
        sub_000720A0(&m1_mnTime3DF200, 0);
        m1_mnFade3DF204 = (uint8_t)(int32_t)(m1_mnTime3DF200 * 4.26666689f);
        if (!(0.0f >= m1_mnTime3DF200))
            return;
        m1_mnState3DF1F0++;
        m1_mnFade3DF204 = 0;
        return;
    case 0x22:
        if (sub_00053C90())
            return;
        sub_001B9720();
        if (m1_mnTex3DF9C0 != -1) {
            sub_001B9FC0(m1_mnTex3DF9C0);
            m1_mnTex3DF9C0 = -1;
        }
        m1_mnTex3DF9C0 = sub_00084C00(m1_stageTbl208E80 + m1_mnSel3DFA5C, 0);
        m1_mnSub3DF1F4 = 0;
        m1_mnNext3DF1E8 = 2;
        m1_mnMode3DF1EC = 1;
        m1_mnState3DF1F0 = 0x10;
        return;
    case 0x30:
        m1_FadeSet072F30(m1_mnFadeObj428F40, 1, 8.0f, 0, 2);
        m1_mnState3DF1F0++;
        return;
    case 0x31:
        if (sub_00072FA0(m1_mnFadeObj428F40))
            return;
        if (m1_mnExit3DF1D8 == 1) {
            m1_mnMode3DF1EC = 0;
            m1_mnState3DF1F0 = 0;
            m1_mnSub3DF1F4 = 0;
            m1_mnNext3DF1E8 = 4;
            return;
        }
        m1_mnDone3DFA60 = 0;
        sub_000774D0((m1_mnExit3DF1D8 == 0) + 1);
        sub_000580D0();
        sub_000580D0();
        sub_0019C270(-1);
        return;
    }
}
