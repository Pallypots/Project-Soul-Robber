/* Area m1, file 531: four-part script step. Names inferred. */
#include <stdint.h>

typedef struct M1Script531 { uint32_t flags00; int32_t step04; int32_t n08; } M1Script531;

void sub_000A34B0(int part, int mode, int c);
void sub_000A2CC0(int part, int f);
void sub_000A2CA0(int part, int f);
void sub_000A42F0(int part, int v);
void sub_000A43C0(int part, int v);
int  sub_000A3510(int a, int b);
int  r2b_TestBit(int bit);
int  sub_000A43F0(int v);
void sub_000A5450(int part);

/* 0x000AE8B0: script command for the four parts: 0 clears, 1 starts at step 10, 3 restarts at step 20; step 10
   resets the parts (mode 0, flag 0x400), step 11 arms them (1, 0xB) and advances, step 12 tunes part 0's mode
   (2 -> 4 and 4 -> 2 by flag 0x2C3 while part 0's level is under 3), and once ready cycles the mode
   (0 -> 6 -> 4 or 2, 2/4 -> 7 clearing 0x400, 7 -> 0) for all parts and goes back to step 11; step 20 frees the
   parts and returns 0. */
int m1_PartScriptAE8B0(int cmd, M1Script531 *st)
{
    int s;
    if (cmd == 0) {
        st->flags00 = 0;
        st->step04 = 0;
        st->n08 = 0;
        return 1;
    }
    if (cmd == 1) {
        st->flags00 |= 1;
        st->step04 = 10;
        st->n08 = -1;
        return 1;
    }
    if (cmd == 3) {
        st->flags00 = 0;
        st->step04 = 0x14;
    }
    switch (st->step04) {
    case 10:
        sub_000A34B0(0, 0, 0);
        sub_000A34B0(1, 0, 0);
        sub_000A34B0(2, 0, 0);
        sub_000A34B0(3, 0, 0);
        sub_000A2CC0(0, 0x400);
        sub_000A2CC0(1, 0x400);
        sub_000A2CC0(2, 0x400);
        sub_000A2CC0(3, 0x400);
    case 11:
        sub_000A42F0(0, 1);
        sub_000A42F0(1, 1);
        sub_000A42F0(2, 1);
        sub_000A42F0(3, 1);
        sub_000A43C0(0, 0xB);
        sub_000A43C0(1, 0xB);
        sub_000A43C0(2, 0xB);
        sub_000A43C0(3, 0xB);
        st->step04++;
        return 1;
    case 12:
        s = sub_000A3510(0, 0);
        if (s == 2) {
            if (sub_000A3510(0, 1) < 3 && !r2b_TestBit(0x2C3)) {
                sub_000A34B0(0, 4, 0);
                sub_000A34B0(1, 4, 0);
                sub_000A34B0(2, 4, 0);
                sub_000A34B0(3, 4, 0);
            }
        } else if (s == 4) {
            if (sub_000A3510(0, 1) < 3 && r2b_TestBit(0x2C3)) {
                sub_000A34B0(0, 2, 0);
                sub_000A34B0(1, 2, 0);
                sub_000A34B0(2, 2, 0);
                sub_000A34B0(3, 2, 0);
            }
        }
        if (!sub_000A43F0(0))
            return 1;
        sub_000A2CC0(0, 0x400);
        sub_000A2CC0(1, 0x400);
        sub_000A2CC0(2, 0x400);
        sub_000A2CC0(3, 0x400);
        switch (s) {
        case 0:
            s = 6;
            break;
        case 6:
            s = 4;
            if (r2b_TestBit(0x2C3))
                s = 2;
            break;
        case 2: case 4:
            s = 7;
            sub_000A2CA0(0, 0x400);
            sub_000A2CA0(1, 0x400);
            sub_000A2CA0(2, 0x400);
            sub_000A2CA0(3, 0x400);
            break;
        case 7:
            s = 0;
            break;
        }
        sub_000A34B0(0, s, 0);
        sub_000A34B0(1, s, 0);
        sub_000A34B0(2, s, 0);
        sub_000A34B0(3, s, 0);
        st->step04 = 0xB;
        return 1;
    case 0x14:
        sub_000A5450(0);
        sub_000A5450(1);
        sub_000A5450(2);
        sub_000A5450(3);
        st->flags00 = 0;
        st->step04 = 0;
        return 0;
    }
    return 1;
}
