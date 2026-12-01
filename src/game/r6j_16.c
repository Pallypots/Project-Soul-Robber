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

typedef struct R6jPlayerPos { uint8_t unk00[0x60]; float pos60[4]; } R6jPlayerPos;
extern R6jPlayerPos *r6j_player420E98;   /* 0x00420E98 */
extern float r6j_frameUnits42C858;       /* 0x0042C858 */
extern float r6j_fps42C964;              /* 0x0042C964 */
void  r6j_LampPos0A4250(int idx, float *pos);
void  r6j_LampPose0A4340(int idx, int pose);
void  sub_000A4340b(int idx, int pose);        /* alias of 0x000A4340 */
float r6e_ActorFace(int idx, R6jPlayerPos *p);
void  sub_000A2D40(int idx, int bit);
void  sub_000A2D10(int idx, int bit);

/* 0x000B7270: room script for the swinging gate (lamp 0). Mode 0 clears the state, 1 arms
   it at phase 10, 3 ends it. Phase 10 swings the gate away from the player's side (pose 1
   or 4) and sets story bit 0x28C; phases 11/13 wait for the swing (marking it half way
   through) ; phases 12/14 wait until the player is 50 away, then swing it back (pose 3 or
   6, phase 15); phase 15 waits for that swing (phase 20); phase 20 clears the state and
   the story bit and returns 0. Otherwise returns 1. */
int r6j_RoomScriptGate(int mode, R6jStep *st)
{
    float v[4];
    int n;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    if (mode == 0) {
        st->flags = 0;
        st->phase = 0;
        st->count = 0;
        return 1;
    }
    if (mode == 1) {
        st->flags |= 1;
        st->phase = 10;
        return 1;
    }
    if (mode == 3) {
        st->flags = 0;
        st->phase = 0;
        return 0;
    }
    n = st->count + 1;
    st->count = n;
    switch (st->phase) {
    case 10:
        r6j_LampPos0A4250(0, v);
        if (r6j_player420E98->pos60[0] > v[0]) {
            r6j_LampPose0A4340(0, 1);
            st->phase = 0xb;
        } else {
            sub_000A4340b(0, 4);
            st->phase = 0xd;
        }
        st->count = 0;
        sub_000D9AB0(0x28c);
        return 1;
    case 11:
    case 13:
        if ((float)n > r6j_frameUnits42C858 * 0.5 * r6j_fps42C964)
            sub_000A2D40(0, 0x20);
        if (sub_000A4370(0))
            st->phase++;
        break;
    case 12:
        if (!(r6e_ActorFace(0, r6j_player420E98) > 50.0))
            break;
        n = 3;
        goto back;
    case 14:
        if (!(r6e_ActorFace(0, r6j_player420E98) > 50.0))
            break;
        n = 6;
    back:
        r6j_LampPose0A4340(0, n);
        st->count = 0;
        st->phase = 0xf;
        return 1;
    case 15:
        if ((float)n > r6j_frameUnits42C858 * r6j_fps42C964)
            sub_000A2D10(0, 0x20);
        if (!sub_000A4370(0))
            break;
        st->phase = 0x14;
        return 1;
    case 20:
        st->flags = 0;
        st->phase = 0;
        sub_000D9B30(0x28c);
        return 0;
    }
    return 1;
}
