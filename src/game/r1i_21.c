/* Area r1i, group 21: life gain popup queue (0x00028CB0). Names inferred. */
#include "r1i.h"

typedef struct R1iPopPos { int16_t x, y; } R1iPopPos;

extern int32_t  r1i_lifeQ37C544[8];          /* 0x0037C544 popup queue, [0] current */
extern float    r1i_popT37C568;              /* 0x0037C568 frames */
extern uint8_t  r1i_popA37C56C;              /* 0x0037C56C */
extern int32_t  r1i_popLeft37C57C;           /* 0x0037C57C */
extern int16_t  r1i_popOn37C582;             /* 0x0037C582 */
extern uint8_t  r1i_popTrack37D3E0[];        /* 0x0037D3E0 */
extern int16_t  r1i_popX37D40C;              /* 0x0037D40C */
extern int16_t  r1i_popY37D40E;              /* 0x0037D40E */
extern R1iPopPos r1i_popPos37C504[];         /* 0x0037C504 per life step */
extern int16_t  r1i_hudX37C4FC;              /* 0x0037C4FC */
extern int16_t  r1i_hudY37C4FE;              /* 0x0037C4FE */
void sub_000720A0(float *t, int mode);
void r1b_TrackReset(void *t);
int  sub_00048AF0(int id);
void r1_QueuePop8(int32_t *q);               /* regargs: q=EAX */

/* 0x00028CB0: life gain popup. State 0: when the gauge is full, shift the queue and drop
   the pending gains; otherwise start a 60-frame pulse at the next gauge slot with sound
   0x5D. State 1: pulse the popup alpha, and when the time runs out add two to the life;
   with gains left (and room) start the next pulse at once, else pop the queue. */
void r1i_LifePopup28CB0(void)
{
    int i;
    switch (r1i_lifeT37C564) {
    case 0:
        if (r1i_life37C570 >= 0x1e) {
            r1i_lifeQ37C544[0] = r1i_lifeQ37C544[1];
            r1i_lifeQ37C544[1] = r1i_lifeQ37C544[2];
            r1i_lifeQ37C544[2] = r1i_lifeQ37C544[3];
            r1i_lifeQ37C544[3] = r1i_lifeQ37C544[4];
            r1i_lifeQ37C544[4] = r1i_lifeQ37C544[5];
            r1i_lifeQ37C544[5] = r1i_lifeQ37C544[6];
            r1i_lifeQ37C544[6] = r1i_lifeQ37C544[7];
            r1i_popLeft37C57C = 0;
            r1i_lifeQ37C544[7] = 0;
            return;
        }
        r1i_popT37C568 = 60.0f;
        r1i_lifeX37C56E = 0;
        r1i_popA37C56C = 0;
        r1i_popOn37C582 = 1;
        r1b_TrackReset(r1i_popTrack37D3E0);
        i = r1i_life37C570 / 2;
        r1i_popX37D40C = r1i_popPos37C504[i].x + r1i_hudX37C4FC;
        r1i_popY37D40E = r1i_popPos37C504[i].y + r1i_hudY37C4FE - 4;
        r1i_lifeT37C564++;
        sub_00048AF0(0x5d);
        return;
    case 1:
        sub_000720A0(&r1i_popT37C568, 0);
        r1i_popA37C56C = (uint8_t)(int)(unsigned int)(sub_001A3ED0((60.0f - r1i_popT37C568) * 3.0f * 0.0174532924f) * 128.0f);
        if (!(0.0f >= r1i_popT37C568))
            return;
        r1i_life37C570 += 2;
        if (--r1i_popLeft37C57C > 0) {
            if (r1i_life37C570 < 0x1e) {
                r1i_popA37C56C = 0;
                r1i_popOn37C582 = 1;
                r1b_TrackReset(r1i_popTrack37D3E0);
                i = r1i_life37C570 / 2;
                r1i_popX37D40C = r1i_popPos37C504[i].x + r1i_hudX37C4FC;
                r1i_popY37D40E = r1i_popPos37C504[i].y + r1i_hudY37C4FE - 4;
                sub_00048AF0(0x5d);
                r1i_lifeT37C564 = 0;
                return;
            }
            r1i_popLeft37C57C = 0;
        }
        r1_QueuePop8(r1i_lifeQ37C544);
        r1i_popA37C56C = 0;
        r1i_lifeT37C564 = 0;
        return;
    }
}
