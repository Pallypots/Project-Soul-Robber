/* Area r1b, file 14: state-queue setter 0x00032140. Names inferred. */
#include "r1b.h"

extern int32_t  r1b_queue381850[4];     /* 0x00381850 second state queue */
extern uint16_t r1b_qbusy381860;
extern float    r1b_qval381864, r1b_qtimer381868;
extern uint8_t  r1b_fadeC381876, r1b_fadeD381877;
void sub_001A8A70(int a);
void a60_MovieStop(void);

/* 0x00032140: queue a scripted state. Queue 0 (0x381834): ops 0/2/4/6 queue the pair 2/3, 4/5, 6/7, 8/9 with a
   timer of n (0 = forever, negative hangs), ops 1/3/5/7 queue the single state 3, 5, 7, 9, op 8 clears the queue,
   resets the fade to 768, calls 0x1A8A70(2) and stops the movie. Queue 1 (0x381850): op 0 moves state 1/3 to 2
   (state 1 also flips the value to 20 - value), op 1 starts 1/3/2 with timer n or updates it by state, op 2 clears. */
void r1b_QueueSet32140(int which, int op, int n)
{
    if (which == 0) {
        switch (op) {
        case 0:
            if (n < 0) for (;;) ;
            if (n == 0) n = -1;
            r1b_queue381834[0] = 2;
            r1b_queue381834[2] = 3;
            goto pair;
        case 1:
            r1b_queue381834[0] = 3;
            r1b_queue381834[1] = 0;
            r1b_qbusy381844 = 0;
            return;
        case 2:
            if (n < 0) for (;;) ;
            if (n == 0) n = -1;
            r1b_queue381834[0] = 4;
            r1b_queue381834[1] = 1;
            r1b_queue381834[2] = 5;
            r1b_queue381834[3] = 1;
            r1b_qtimer38184C = (float)n;
            r1b_qbusy381844 = 0;
            return;
        case 3:
            r1b_queue381834[0] = 5;
            r1b_queue381834[1] = 1;
            r1b_qbusy381844 = 0;
            return;
        case 4:
            if (n < 0) for (;;) ;
            if (n == 0) n = -1;
            r1b_queue381834[0] = 6;
            r1b_queue381834[2] = 7;
pair:
            r1b_queue381834[1] = 1;
            r1b_queue381834[3] = 0;
            r1b_qtimer38184C = (float)n;
            r1b_qbusy381844 = 0;
            return;
        case 5:
            r1b_queue381834[0] = 7;
            r1b_queue381834[1] = 0;
            r1b_qbusy381844 = 0;
            return;
        case 6:
            if (n < 0) for (;;) ;
            if (n == 0) n = -1;
            r1b_queue381834[0] = 8;
            r1b_queue381834[1] = 1;
            r1b_queue381834[2] = 9;
            r1b_queue381834[3] = 1;
            r1b_qtimer38184C = (float)n;
            r1b_qbusy381844 = 0;
            return;
        case 7:
            r1b_queue381834[0] = 9;
            r1b_queue381834[1] = 1;
            r1b_qbusy381844 = 0;
            return;
        case 8:
            r1b_queue381834[0] = 0;
            r1b_fadeA381874 = 0;
            r1b_fadeB381875 = 0;
            r1b_fade381878 = 768.0f;
            r1b_qbusy381844 = 0;
            sub_001A8A70(2);
            a60_MovieStop();
            return;
        }
        return;
    }
    switch (op) {
    case 0:
        switch (r1b_queue381850[0]) {
        case 1:
            r1b_queue381850[0] = 2;
            r1b_queue381850[1] = 0;
            goto flip;
        case 3:
            r1b_queue381850[0] = 2;
            r1b_queue381850[1] = 0;
            r1b_qbusy381860 = 0;
            return;
        }
        return;
    case 1:
        if (n < 0) for (;;) ;
        if (n == 0) n = -1;
        switch (r1b_queue381850[0]) {
        case 0:
            r1b_queue381850[0] = 1;
            r1b_queue381850[1] = 3;
            r1b_queue381850[2] = 2;
            r1b_queue381850[3] = 0;
            r1b_qtimer381868 = (float)n;
            r1b_qbusy381860 = 0;
            return;
        case 1:
            r1b_qtimer381868 = (float)n;
            return;
        case 2:
            r1b_queue381850[0] = 1;
            r1b_queue381850[1] = 3;
            r1b_queue381850[2] = 2;
            r1b_queue381850[3] = 0;
            r1b_qtimer381868 = (float)n;
flip:
            r1b_qval381864 = 20.0f - r1b_qval381864;
            return;
        case 3:
            r1b_qval381864 = (float)n;
            return;
        }
        return;
    case 2:
        r1b_queue381850[0] = 0;
        r1b_fadeC381876 = 0;
        r1b_fadeD381877 = 0;
        return;
    }
}
