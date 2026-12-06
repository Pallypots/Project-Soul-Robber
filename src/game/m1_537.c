/* Area m1, file 537: scripted scene step (0xAFA10). Names inferred. */
#include <stdint.h>

/* Script state block (3 words). */
typedef struct M1Scene537 {
    uint32_t flags;         /* +0x00 bit 0 = running */
    int32_t  state;         /* +0x04 10..14 steps, 20 = finish */
    int32_t  count;         /* +0x08 frame counter */
} M1Scene537;

extern uint8_t g_stats[];
extern uint8_t ae0_obj3E1270[];
extern float   a50_framesPerSecond;

void sub_00095010(void);
int  sub_000D9A70(int flag);                 /* game flag set? */
void sub_000D9AB0(int flag);
void sub_000D9B30(int flag);
void sub_000A4410(int ch, int k);
void sub_000A2D40(int ch, int bits);
void sub_000A2DA0(int ch, int k);
void sub_000A2DD0(int ch, int a, int b);
void sub_000A2CC0(int ch, uint32_t bits);
int  sub_000A2CE0(int ch, uint32_t bits);
void sub_000A42F0(int ch, int mode);
void sub_000A4290(int ch);
int  sub_000A4370(int ch);
void PlayerObj_SetFlags(void *stats, uint32_t bits, int k);
void sub_000D1D00(void *stats);
void sub_0019BE90(int k);
void sub_00019000(void *o, int k);
void sub_0001AB00(void *o, int a, int b, int c, int d);

/* 0x000AFA10: cmd 0 resets, 1 starts at step 10, 3 jumps to the finish (20); every call
   runs 0x95010 and counts frames. Step 10 sets up the channels (flag 0xF3 = short variant;
   flags 0xBB/0x2A pick the mode of channel 1), 11 waits for channel 1 bit 0x200 and gives
   the scene control, 12 waits on channel 1, 13 hands over to the scene object and sets flag
   0xBA, 14 waits three seconds; step 20 clears and returns 0. (regargs: none) */
int m1_SceneStepAFA10(int cmd, M1Scene537 *sc)
{
    int n;

    if (cmd == 0) {
        sc->flags = 0;
        sc->state = 0;
        sc->count = 0;
        return 1;
    }
    if (cmd == 1) {
        sc->count = 0;
        sc->flags |= 1;
        sc->state = 10;
        return 1;
    }
    if (cmd == 3) {
        sc->flags = 0;
        sc->state = 20;
    }
    sub_00095010();
    n = ++sc->count;
    switch (sc->state) {
    case 10:
        if (sub_000D9A70(0xF3)) {
            sub_000A4410(2, 0);
            sub_000A4410(4, 0);
            sub_000A4410(6, 0);
            sub_000A2DA0(1, 1);
            sub_000A2DA0(3, 1);
            sub_000A2DA0(5, 1);
            sc->state = 20;
            return 1;
        }
        sub_000A4410(3, 0);
        sub_000A4410(5, 0);
        sub_000A4410(7, 0);
        sub_000A4410(0x11, 0);
        sub_000A4410(0x13, 0);
        sub_000A4410(0x15, 0);
        sub_000A4410(0x17, 0);
        sub_000A4410(9, 0);
        sub_000A4410(0xB, 0);
        sub_000A4410(0xD, 0);
        sub_000A4410(0xF, 0);
        sub_000A4410(0x10, 0);
        sub_000A4410(0x12, 0);
        sub_000A4410(0x14, 0);
        sub_000A4410(0x16, 0);
        sub_000A2D40(0x10, 0x20);
        sub_000A2D40(0x12, 0x20);
        sub_000A2D40(0x14, 0x20);
        sub_000A2D40(0x16, 0x20);
        sub_000A2D40(3, 0x20);
        sub_000A2D40(5, 0x20);
        sub_000A2D40(7, 0x20);
        sub_000A2D40(0x11, 0x20);
        sub_000A2D40(0x13, 0x20);
        sub_000A2D40(0x15, 0x20);
        sub_000A2D40(0x17, 0x20);
        sub_000A2D40(9, 0x20);
        sub_000A2D40(0xB, 0x20);
        sub_000A2D40(0xD, 0x20);
        sub_000A2D40(0xF, 0x20);
        sub_000A2DA0(2, 1);
        sub_000A2DA0(4, 1);
        sub_000A2DA0(6, 1);
        if (!sub_000D9A70(0xBB)) {
            sub_000A42F0(1, 3);
            sub_000A2CC0(1, 0x80);
            sc->state = 20;
            sub_000A2CC0(1, 0x200);
            return 1;
        }
        if (sub_000D9A70(0x2A)) {
            sub_000A42F0(1, 2);
            sub_000A2DD0(1, 1, 1);
            sub_000A2CC0(1, 0x80);
            sc->state = 20;
            sub_000A2CC0(1, 0x200);
            return 1;
        }
        sub_000A42F0(1, 0);
        sc->state++;
        sub_000A2CC0(1, 0x200);
        return 1;
    case 11:
        sub_000A4290(1);
        if (!sub_000A2CE0(1, 0x200)) return 1;
        PlayerObj_SetFlags(g_stats, 2, 0);
        sub_000D1D00(g_stats);
        sub_0019BE90(3);
        sub_000A42F0(1, 1);
        sub_000A2DD0(1, 0, 0);
        sub_000A2DD0(1, 1, 1);
        sc->state++;
        return 1;
    case 12:
        if (!sub_000A4370(1)) return 1;
        sub_000A42F0(1, 2);
        sc->state++;
        return 1;
    case 13:
        sub_00019000(ae0_obj3E1270, 3);
        sub_0001AB00(ae0_obj3E1270, 3, 2, 0, 1);
        sub_000D9B30(0xBA);
        sub_000D9AB0(0x2A);
        sc->state++;
        sc->count = 0;
        return 1;
    case 14:
        if (a50_framesPerSecond * 3.0f > (float)n) return 1;
        sc->state = 20;
        return 1;
    case 20:
        sc->flags = 0;
        sc->state = 0;
        return 0;
    }
    return 1;
}
