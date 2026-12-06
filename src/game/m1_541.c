/* Area m1, file 541: scripted scene step with a player warp (0xB8380). Names inferred. */
#include <stdint.h>

/* Script state block (3 words). */
typedef struct M1Scene541 {
    uint32_t flags;         /* +0x00 bit 0 = running */
    int32_t  state;         /* +0x04 10..31 steps, 99 = finish */
    int32_t  count;         /* +0x08 frame counter */
} M1Scene541;

extern uint8_t g_stats[];

void sub_000DDF20(int *a, int *b);
int  sub_000D9A70(int flag);                 /* game flag set? */
void sub_0019BE90(int k);
void sub_0019BEB0(int k);
void sub_000A2CA0(int ch, uint32_t bits);
void sub_000A2CC0(int ch, uint32_t bits);
void sub_000A2D40(int ch, int bits);
void sub_000A2D10(int ch, int bits);
void sub_000A42F0(int ch, int mode);
void sub_000A42F0b(int ch, int mode);        /* same function, second name */
int  sub_000A4370(int ch);
void PlayerObj_SetFlags(void *stats, uint32_t bits, int k);
void sub_000D1CA0(void *s, const float *v);
void sub_000D1930(void *s);
void sub_00036C00(int a, int b, float c);
int  sub_00036D40(void);

/* 0x000B8380: cmd 0 resets, 1 starts at step 10, 3 jumps to the finish (99). Step 10 asks
   0xDDF20 for the result (2 = go on: lock the player and start channel 0 mode 3; else
   channel 0 mode 5 or 4 by flag 0x61 and finish), 11-14 wait on channel 0 and a fade,
   20 moves the player to (-17.55, -0.03, -3.53) and fades back, 21/30/31 wait and release
   the player; 99 clears and returns 0. (regargs: none) */
int m1_WarpSceneB8380(int cmd, M1Scene541 *sc)
{
    float pos[4];
    int a, r;

    pos[0] = -17.55f;
    pos[1] = -0.03f;
    pos[2] = -3.53f;
    pos[3] = 1.0f;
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
        sc->state = 99;
    }
    sc->count++;
    switch (sc->state) {
    case 10:
        sub_000DDF20(&a, &r);
        if (r == 2) {
            sub_0019BE90(3);
            sub_000A2CA0(0, 0x300000);
            PlayerObj_SetFlags(g_stats, 0x3800008, 0);
            sub_000A2CA0(0, 0x40);
            sub_000A2D40(0, 0x20);
            sub_000A42F0(0, 3);
            sc->state++;
            return 1;
        }
        if (!sub_000D9A70(0x61)) {
            sub_000A42F0(0, 5);
            sub_000A2CA0(0, 0x40);
            sub_000A2D40(0, 0x20);
            sc->state = 99;
            return 1;
        }
        sub_000A42F0(0, 4);
        sc->state = 99;
        return 1;
    case 11:
        if (sub_000A4370(0)) sc->state++;
        return 1;
    case 12:
        sub_000A42F0(0, 0);
        sc->state++;
        return 1;
    case 13:
        if (!sub_000A4370(0)) return 1;
        sub_00036C00(1, 0, 0.5f);
        sc->state++;
        return 1;
    case 14:
        if (sub_00036D40()) return 1;
        sc->state = 20;
        return 1;
    case 20:
        sub_000D1CA0(g_stats, pos);
        sub_000A2CC0(0, 0x300000);
        sub_000A2CC0(0, 0x40);
        sub_000A2D10(0, 0x20);
        sub_00036C00(0, 0, 0.5f);
        sc->state++;
        return 1;
    case 21:
        if (sub_00036D40()) return 1;
        sc->state = 30;
        return 1;
    case 30:
        sub_000A42F0b(0, 1);
        sc->state++;
        return 1;
    case 31:
        if (!sub_000A4370(0)) return 1;
        sub_000A42F0(0, 4);
        sub_000D1930(g_stats);
        sub_0019BEB0(3);
        sc->state = 99;
        return 1;
    case 99:
        sc->flags = 0;
        sc->state = 0;
        return 0;
    }
    return 1;
}
