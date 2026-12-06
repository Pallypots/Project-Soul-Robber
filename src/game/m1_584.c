/* Area m1, file 584: three-switch puzzle sequence (0x000AEFA0). Names inferred. */
#include <stdint.h>

typedef struct M1Seq584 { uint32_t flags00; int32_t step04; int32_t t08; } M1Seq584;

extern float a50_framesPerSecond;
extern uint8_t m1_snd3E1270[];
int  r2b_TestBit(int bit);
void r2b_SetBit(int bit);
void sub_000A4410(int lamp, int on);
int  sub_000A2CE0(int sw, int mask);
void sub_000A2CC0(int sw, int mask);
void sub_000A2CA0(int sw, int mask);
void sub_0019BE90(int id);
void sub_0019BEB0(int id);
void sub_00019000(void *o, int n);
void sub_0001AB00(void *o, int a, int b, int c, int d);
void a4c_SoundStartDefault(int id);

/* 0x000AEFA0: message 0 resets, 1 starts at step 10, 3 jumps to step 20; every
   call then advances the timer. Step 10 skips to the end when bit 0x2C4 is set,
   else lights the three "off" lamps; steps 11/12 flip each pressed switch's
   lamp pair (all three pressed: step 13; 12 resets after a second); 13-15 play
   the reward (sound bank, voice 0x321, set bit 0x2C4) at 0.5/1.5/2.5 s; step 20
   clears and returns 0. Returns 1 otherwise. */
int m1_SwitchSeqAEFA0(int msg, M1Seq584 *q)
{
    int n;

    if (msg == 0) {
        q->flags00 = 0;
        q->step04 = 0;
        q->t08 = 0;
        return 1;
    }
    if (msg == 1) {
        q->flags00 |= 1;
        q->t08 = 0;
        q->step04 = 10;
        return 1;
    }
    if (msg == 3) {
        q->flags00 = 0;
        q->step04 = 20;
    }
    q->t08++;
    switch (q->step04) {
    case 10:
        if (r2b_TestBit(0x2C4)) {
            sub_000A4410(9, 0);
            sub_000A4410(0xB, 0);
            sub_000A4410(0xD, 0);
            sub_000A4410(0xA, 1);
            sub_000A4410(0xC, 1);
            sub_000A4410(0xE, 1);
            q->step04 = 20;
            return 1;
        }
        sub_000A4410(9, 1);
        sub_000A4410(0xB, 1);
        sub_000A4410(0xD, 1);
        sub_000A4410(0xA, 0);
        sub_000A4410(0xC, 0);
        sub_000A4410(0xE, 0);
        q->step04++;
        /* fall through */
    case 11:
        n = 0;
        if (sub_000A2CE0(9, 0x200)) {
            sub_000A4410(9, 0);
            sub_000A4410(0xA, 1);
            n = 1;
        }
        if (sub_000A2CE0(0xB, 0x200)) {
            sub_000A4410(0xB, 0);
            sub_000A4410(0xC, 1);
            n++;
        }
        if (sub_000A2CE0(0xD, 0x200)) {
            sub_000A4410(0xD, 0);
            sub_000A4410(0xE, 1);
            n++;
        }
        if (n == 3)
            goto solved;
        if (n == 0)
            return 1;
        q->step04++;
        q->t08 = 0;
        return 1;
    case 12:
        n = 0;
        if (sub_000A2CE0(9, 0x200)) {
            sub_000A4410(9, 0);
            sub_000A4410(0xA, 1);
            n = 1;
        }
        if (sub_000A2CE0(0xB, 0x200)) {
            sub_000A4410(0xB, 0);
            sub_000A4410(0xC, 1);
            n++;
        }
        if (sub_000A2CE0(0xD, 0x200)) {
            sub_000A4410(0xD, 0);
            sub_000A4410(0xE, 1);
            n++;
        }
        if (n == 3) {
solved:
            q->t08 = 0;
            q->step04 = 0xD;
            return 1;
        }
        if (!(q->t08 >= a50_framesPerSecond))
            return 1;
        sub_000A4410(9, 1);
        sub_000A4410(0xB, 1);
        sub_000A4410(0xD, 1);
        sub_000A4410(0xA, 0);
        sub_000A4410(0xC, 0);
        sub_000A4410(0xE, 0);
        sub_000A2CC0(9, 0x200);
        sub_000A2CC0(0xB, 0x200);
        sub_000A2CC0(0xD, 0x200);
        sub_000A2CA0(9, 0x80);
        sub_000A2CA0(0xB, 0x80);
        sub_000A2CA0(0xD, 0x80);
        q->step04 = 0xB;
        return 1;
    case 13:
        sub_0019BE90(0x4003);
        if (a50_framesPerSecond * 0.5 > q->t08)
            return 1;
        sub_00019000(m1_snd3E1270, 3);
        sub_0001AB00(m1_snd3E1270, 3, 2, 5, 1);
        q->step04 = 0xE;
        /* fall through */
    case 14:
        if (a50_framesPerSecond * 1.5 > q->t08)
            return 1;
        a4c_SoundStartDefault(0x321);
        q->step04 = 0xF;
        /* fall through */
    case 15:
        if (a50_framesPerSecond * 2.5 > q->t08)
            return 1;
        r2b_SetBit(0x2C4);
        q->step04 = 20;
        sub_0019BEB0(0x4003);
        sub_00019000(m1_snd3E1270, 1);
        return 1;
    case 20:
        q->flags00 = 0;
        q->step04 = 0;
        return 0;
    }
    return 1;
}
