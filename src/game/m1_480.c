/* Area m1, file 480: five-way choice menu step (0x450F0). Names inferred. */
#include <stdint.h>

extern int32_t  m1_mnState3DF1F0;     /* 0x003DF1F0 */
extern int32_t  m1_mnNext3DF1E8;      /* 0x003DF1E8 */
extern int32_t  m1_mnMode3DF1EC;      /* 0x003DF1EC */
extern int32_t  m1_mnSub3DF1F4;       /* 0x003DF1F4 */
extern int32_t  m1_mnPick3DF1FC;      /* 0x003DF1FC choice 0..4 */
extern float    m1_mnTime3DF200;      /* 0x003DF200 */
extern uint8_t  m1_mnFade3DF204;      /* 0x003DF204 */
extern uint8_t  m1_mnFade3DF205;      /* 0x003DF205 second fade level */
extern uint32_t *m1_mnKeys2C4AE8;     /* 0x002C4AE8 confirm / cancel masks */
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
void m1_FadeSet072F30(void *f, int a, float t, int b, int c);
int16_t sub_00072FA0(void *f);
void sub_0019D8A0(int pick);
void a4c_StreamStop(int ms);

/* 0x450F0: choice menu step. 0/1 and 0x10/0x11 fade the screen in over 30 units (the second
   pair fades both levels); 0xF0 moves the choice with 0x1000 (back) / 0x4000 (forward),
   playing that choice's ambient, and on confirm applies it, fades out and stops the stream;
   0xF1 waits for the fade and goes to screen 4; 0xF2 waits and replays the ambient. */
void m1_PickMenu0450F0(void) {
    int pad, dir;
    m1_PadHeld04ECD0(0);
    pad = sub_0004ECE0(0);
    dir = sub_0004ECF0(0);
    sub_0004ED00(0);
    pad |= sub_0004ED20(0);
    dir |= sub_0004ED40(0);
    switch (m1_mnState3DF1F0) {
    case 0:
        r1c_StageAmbient(0x50);
        m1_mnFade3DF204 = 0;
        m1_mnTime3DF200 = 30.0f;
        m1_mnFade3DF205 = 0x80;
        m1_mnState3DF1F0++;
        return;
    case 1:
        sub_000720A0(&m1_mnTime3DF200, 0);
        m1_mnFade3DF204 = (uint8_t)(int32_t)((30.0f - m1_mnTime3DF200) * 4.26666689f);
        if (0.0f >= m1_mnTime3DF200) {
            r1c_StageAmbient(0x51);
            m1_mnFade3DF204 = 0x80;
            m1_mnState3DF1F0 = 0xF0;
        }
        return;
    case 0x10:
        r1c_StageAmbient(0x50);
        m1_mnFade3DF204 = 0;
        m1_mnFade3DF205 = 0;
        m1_mnTime3DF200 = 30.0f;
        m1_mnState3DF1F0++;
        return;
    case 0x11:
        sub_000720A0(&m1_mnTime3DF200, 0);
        m1_mnFade3DF205 = m1_mnFade3DF204 = (uint8_t)(int32_t)((30.0f - m1_mnTime3DF200) * 4.26666689f);
        if (0.0f >= m1_mnTime3DF200) {
            r1c_StageAmbient(0x51);
            m1_mnFade3DF205 = m1_mnFade3DF204 = 0x80;
            m1_mnState3DF1F0 = 0xF0;
        }
        return;
    case 0xF0:
        if (dir & 0x1000)
            m1_mnPick3DF1FC = (m1_mnPick3DF1FC + 4) % 5;
        else if (dir & 0x4000)
            m1_mnPick3DF1FC = (m1_mnPick3DF1FC + 1) % 5;
        else {
            if (!(pad & (m1_mnKeys2C4AE8[0] + 0x800)))
                return;
            sub_0019D8A0(m1_mnPick3DF1FC);
            m1_FadeSet072F30(m1_mnFadeObj428F40, 1, 8.0f, 0, 2);
            m1_mnState3DF1F0++;
            sub_00048AF0(1);
            a4c_StreamStop(1000);
            return;
        }
        r1c_StageAmbient(m1_mnPick3DF1FC + 0x51);
        sub_00048AF0(0);
        return;
    case 0xF1:
        if (sub_00072FA0(m1_mnFadeObj428F40))
            return;
        m1_mnMode3DF1EC = 0;
        m1_mnState3DF1F0 = 0;
        m1_mnSub3DF1F4 = 0;
        m1_mnNext3DF1E8 = 4;
        return;
    case 0xF2:
        if (sub_00072FA0(m1_mnFadeObj428F40))
            return;
        r1c_StageAmbient(m1_mnPick3DF1FC + 0x51);
        m1_mnState3DF1F0 = 0xF0;
        return;
    }
}
