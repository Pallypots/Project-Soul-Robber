/* Area r6j, group 16: arena entry room script (0x000B9D20). Names inferred. */
#include "r6j.h"

int   r6b_Slot0Flag7(void);              /* 0x000952A0 */
int   r6b_Slot0Flag8(void);              /* 0x000952D0 */
void  sub_0019BE90(int v);
void  sub_000D1D00(void *p);
void  r2d_PlayerPlace(void *p, const float *pos);
void  sub_000CF330(void *p, const float *at, float dist);
void  m1_RetireReadyEE0C0(void);
void  sub_000C85C0(void);
void  m1_StopVoicesA8B80(void);
void  rtc_PlayerEventA(int v);

/* 0x000B9D20: room script for the arena entry. Mode 0 clears the state, 1 arms it at phase
   10, 3 jumps to the end. Phase 10 waits for slot flag 7; phase 11 picks the music by the
   slot value, resets the player at the entrance facing the arena and clears the room
   (phase 20); phase 20 waits for slot flag 8, then fades and plays sound 0x325; phase 22
   waits for the fade (phase 30); phase 30 fades back, clears the four lamps, starts music
   5 and the player event (phase 99); phase 99 clears the state and returns 0. Otherwise
   returns 1. */
int r6j_RoomScriptArena(int mode, R6jStep *st)
{
    float at[4];
    float look[4];
    int k;
    at[0] = 95.2659988f;
    at[1] = -3.44700003f;
    at[2] = 266.251007f;
    at[3] = 1.0f;
    look[0] = 83.1350021f;
    look[1] = -0.837999999f;
    look[2] = 101.580002f;
    look[3] = 1.0f;
    if (mode == 0) {
        st->flags = 0;
        st->phase = 0;
        st->count = 0;
        return 1;
    }
    if (mode == 1) {
        st->flags |= 1;
        st->phase = 10;
        st->count = -1;
        return 1;
    }
    if (mode == 3) {
        st->flags = 0;
        st->phase = 99;
    }
    switch (st->phase) {
    case 10:
        if (!r6b_Slot0Flag7())
            break;
        st->phase++;
    case 11:
        switch (r6b_Slot0Value110()) {
        case 0:
            k = 2;
            break;
        case 1:
            k = 1;
            break;
        case 2:
            k = 4;
            break;
        case 3:
            k = 3;
            break;
        default:
            k = mode;
            break;
        }
        sub_00019000(ae0_obj3E1270, 3);
        sub_0001AB00(ae0_obj3E1270, 3, 2, k, 0);
        sub_0019BE90(3);
        sub_000D1D00(&g_stats);
        r2d_PlayerPlace(&g_stats, at);
        sub_000CF330(&g_stats, look, 1.0f);
        m1_RetireReadyEE0C0();
        sub_000C85C0();
        m1_StopVoicesA8B80();
        st->phase = 0x14;
        break;
    case 20:
        if (!r6b_Slot0Flag8())
            break;
        st->phase++;
    case 21:
        sub_00036C00(1, 1, 1.0f);
        sub_00048AF0(0x325);
        st->phase++;
        break;
    case 22:
        if (sub_00036D40())
            break;
        st->phase = 0x1e;
        break;
    case 30:
        sub_00036C00(0, 1, 0.5f);
        sub_000A5450(0);
        sub_000A5450(1);
        sub_000A5450(2);
        sub_000A5450(3);
        sub_00019000(ae0_obj3E1270, 3);
        sub_0001AB00(ae0_obj3E1270, 3, 2, 5, 0);
        rtc_PlayerEventA(1);
        st->phase = 99;
        break;
    case 99:
        st->flags = 0;
        st->phase = 0;
        return 0;
    }
    return 1;
}
