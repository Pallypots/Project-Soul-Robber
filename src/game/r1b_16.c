/* Area r1b: fade queue dispatch (0x00033130). Names inferred. */
#include <stdint.h>
#include <intrin.h>

extern int32_t r1b_queue381834;      /* 0x00381834 current queue step */
void r1b_Queue381834Tick(void);
void r1b_Queue381834PopA(void);
void r1b_FadeSeq326C0(void);
void r1b_Queue381834PopB(void);
void r1b_FadeSeq328A0(void);
void r1b_Queue381834PopC(void);
void r1b_FadeSeq32A50(void);
void r1b_Queue381834PopD(void);
void r1b_FadeSeq32C40(void);
void sub_001A8A70(int32_t mode);
void a60_MovieStop(void);

/* 0x00033130: run the handler for queue step 1-9; step 3 also sets the
   display mode (0 and stops the movie once the queue is empty, else 2) and
   step 5 sets mode 2 first. The __nop() in case 0 is ours: it gives case 0
   its own block so cl builds the orig's 0..9 jump table (one extra nop; the
   orig's entry 0 points at the return). */
void sub_00033130(void)
{
    switch (r1b_queue381834) {
    case 0:
        __nop();
        break;
    case 1:
        r1b_Queue381834Tick();
        break;
    case 2:
        r1b_Queue381834PopA();
        break;
    case 3:
        r1b_FadeSeq326C0();
        if (r1b_queue381834 == 0) {
            sub_001A8A70(0);
            a60_MovieStop();
        } else {
            sub_001A8A70(2);
        }
        break;
    case 4:
        r1b_Queue381834PopB();
        break;
    case 5:
        sub_001A8A70(2);
        r1b_FadeSeq328A0();
        break;
    case 6:
        r1b_Queue381834PopC();
        break;
    case 7:
        r1b_FadeSeq32A50();
        break;
    case 8:
        r1b_Queue381834PopD();
        break;
    case 9:
        r1b_FadeSeq32C40();
        break;
    }
}
