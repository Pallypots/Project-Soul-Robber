/* Area m1, file 534: scripted scene step (0xB13E0). Names inferred. */
#include <stdint.h>

/* Script state block (3 words). */
typedef struct M1Scene534 {
    uint32_t flags;         /* +0x00 bit 0 = running */
    int32_t  state;         /* +0x04 10..13 steps, 20 = finish */
    int32_t  count;         /* +0x08 frame counter / item count */
} M1Scene534;

extern uint8_t g_stats[];
extern uint8_t ae0_obj3E1270[];
extern float   a50_framesPerSecond;

int  sub_000D9A70(int flag);                 /* game flag set? */
void sub_000D9AB0(int flag);
void sub_000A2D40(int ch, int bits);
void sub_000A2D10(int ch, int bits);
void sub_000A2CC0(int ch, uint32_t bits);
void sub_000A2CA0(int ch, uint32_t bits);
void sub_000A42F0(int ch, int mode);
void PlayerObj_SetFlags(void *stats, uint32_t bits, int k);
void PlayerObj_ClearFlags(void *stats, uint32_t bits, int k);
void PlayerObj_ClearFlags22(void *stats);
void sub_000D1D00(void *stats);
void sub_0019BE90(int k);
void sub_0019BEB0(int k);
void sub_00019000(void *o, int k);
void sub_0001AB00(void *o, int a, int b, int c, int d);

/* 0x000B13E0: cmd 0 resets, cmd 1 starts at step 10, cmd 3 jumps to the finish (20).
   Step 10 sets up channels 4/5 (flag 0x2CD picks the variant), step 11 counts flags
   0x2BA-0x2BF and, with all six, hands control to the scene; steps 12/13 wait one and
   four seconds; step 20 clears and returns 0. (regargs: none) */
int m1_SceneStepB13E0(int cmd, M1Scene534 *sc)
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
    n = ++sc->count;
    switch (sc->state) {
    case 10:
        if (sub_000D9A70(0x2CD)) {
            sub_000A2D40(4, 0x20);
            sub_000A2D40(5, 0x20);
            sub_000A2CC0(4, 0x10000000);
            sub_000A2CC0(5, 0x10000000);
            sub_000A42F0(4, 0);
            sub_000A42F0(5, 0);
            sc->state = 20;
            return 1;
        }
        sub_000A2D10(4, 0x20);
        sub_000A2D40(5, 0x20);
        sub_000A2CA0(4, 0x10000000);
        sub_000A2CC0(5, 0x10000000);
        sub_000A42F0(4, 2);
        sub_000A42F0(5, 2);
        sc->state++;
        return 1;
    case 11:
        sc->count = 0;
        if (sub_000D9A70(0x2BA)) sc->count++;
        if (sub_000D9A70(0x2BB)) sc->count++;
        if (sub_000D9A70(0x2BC)) sc->count++;
        if (sub_000D9A70(0x2BD)) sc->count++;
        if (sub_000D9A70(0x2BE)) sc->count++;
        if (sub_000D9A70(0x2BF)) sc->count++;
        if ((float)sc->count != 6.0f) {
            sc->state = 20;
            return 1;
        }
        PlayerObj_SetFlags(g_stats, 2, 0);
        sub_000D1D00(g_stats);
        sub_0019BE90(3);
        sub_00019000(ae0_obj3E1270, 3);
        sub_0001AB00(ae0_obj3E1270, 3, 2, 2, 1);
        sc->state++;
        sc->count = 0;
        return 1;
    case 12:
        if (a50_framesPerSecond > (float)n) return 1;
        sub_000A42F0(4, 3);
        sub_000A42F0(5, 5);
        sc->state++;
        sc->count = 0;
        return 1;
    case 13:
        if (a50_framesPerSecond * 4.0f > (float)n) return 1;
        sub_000A2D40(4, 0x20);
        sub_000A2D40(5, 0x20);
        sub_000A2CC0(4, 0x10000000);
        sub_000A2CC0(5, 0x10000000);
        sub_000A42F0(4, 0);
        sub_000A42F0(5, 0);
        sub_00019000(ae0_obj3E1270, 1);
        sub_000D9AB0(0x2CD);
        PlayerObj_ClearFlags22(g_stats);
        PlayerObj_ClearFlags(g_stats, 2, 0);
        sub_0019BEB0(3);
        sc->state = 20;
        return 1;
    case 20:
        sc->flags = 0;
        sc->state = 0;
        return 0;
    }
    return 1;
}
