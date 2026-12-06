/* Area r6j: lamp sequencer (0x000B7120). Names inferred. */
#include <stdint.h>

typedef struct R6jSeq { uint32_t flags0; int32_t step4; } R6jSeq;
extern uint8_t m1_snd3E1270[];         /* 0x003E1270 */
int  r2b_TestBit(int32_t bit);
void sub_00019000(void *snd, int32_t n);
void sub_0001AB00(void *snd, int32_t a, int32_t b, int32_t c, int32_t d);
void r6j_LampPose0A4340(int32_t pose, int32_t k);
int  sub_000A4370(int32_t pose);

/* 0x000B7120: command cmd on lamp sequence s. 0 resets it, 1 starts it at
   step 10, 3 jumps to the end (step 20, returns 0). Any other command runs
   one step: 11 sets up the sound, 14/16 pose the lamp (pose 6 once flag 0xF2
   is set, back to 5 with 0xF3), 15/17 wait for the pose to finish, 20
   resets it (returns 0); other steps just advance. Returns 1 while running. */
int r6j_LampSeqB7120(int cmd, R6jSeq *s)
{
    volatile int pose;        /* keeps the 5/6/5 picks as stores */
    int k;
    volatile int kv;          /* stops cl duplicating the pose call */

    if (cmd == 0) {
        s->flags0 = 0;
        s->step4 = 0;
        return 1;
    }
    if (cmd == 1) {
        s->flags0 |= 1;
        s->step4 = 10;
        return 1;
    }
    if (cmd == 3) {
        s->flags0 = 0;
        s->step4 = 20;
        return 0;
    }
    pose = 5;
    if (r2b_TestBit(0xF2))
        pose = 6;
    if (r2b_TestBit(0xF3))
        pose = 5;
    switch (s->step4) {
    case 11:
        sub_00019000(m1_snd3E1270, 3);
        sub_0001AB00(m1_snd3E1270, 3, 2, 5, 1);
        s->step4++;
        return 1;
    case 14:
        k = 1;
        goto lamp;
    case 16:
        k = 2;
    lamp:
        kv = k;
        r6j_LampPose0A4340(pose, kv);
    case 10:
    case 12:
    case 13:
        s->step4++;
        break;
    case 15:
    case 17:
        if (sub_000A4370(pose)) {
            s->step4 = 20;
            return 1;
        }
        break;
    case 18:
    case 19:
        break;
    case 20:
        s->flags0 = 0;
        s->step4 = 0;
        return 0;
    }
    return 1;
}
