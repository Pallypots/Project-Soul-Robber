/* Area m1, file 679: player state handler with a queued-command switch (0xC0910). Names inferred. */
#include <stdint.h>

/* Per-file view of the player object. */
typedef struct M1Pl679 {
    uint8_t  unk000[0xE0];
    int32_t  stepE0;        /* +0xE0 step */
    uint8_t  unk0E4[4];
    float    timerE8;       /* +0xE8 step timer */
    uint32_t flagsEC;       /* +0xEC */
    uint8_t  unk0F0[0x12C - 0xF0];
    int32_t  anim12C;       /* +0x12C animation */
    uint8_t  unk130[0x150 - 0x130];
    uint32_t flags150;      /* +0x150 */
    uint8_t  unk154[0x1C0 - 0x154];
    int32_t  i1C0;          /* +0x1C0 */
    uint8_t  unk1C4[0x1D8 - 0x1C4];
    int32_t  i1D8;          /* +0x1D8 */
    uint8_t  unk1DC[0x204 - 0x1DC];
    int32_t  i204;          /* +0x204 */
} M1Pl679;

extern uint8_t abc_ring420EC0[];          /* 0x00420EC0 command queue */
int  sub_000BC650(void *q);               /* last queued value */
/* pop the oldest value (0x000BC670); one name per call site keeps the
   original's duplicated tails apart */
int  sub_000BC670(void *q);
int  sub_000BC670b(void *q);
int  sub_000BC670c(void *q);
int  sub_000BC670d(void *q);
int  sub_000BC670e(void *q);
void abc_SetState(M1Pl679 *o, int st);    /* 0x000BD4D0 */
void m1_PlayerReset0C03E0(void);          /* regargs: o=ESI */
int  PlayerObj_TimerDone(M1Pl679 *o);     /* 0x000CF070 */
int  Stats_Get(M1Pl679 *o, int index);    /* 0x000CF790 */
/* 0x000CD830, one name per call site */
void m1_AddSlotTotalCD830(M1Pl679 *o, int i);
void sub_000CD830a(M1Pl679 *o, int i);
void sub_000CD830b(M1Pl679 *o, int i);
void sub_000CD830c(M1Pl679 *o, int i);
void sub_000CD830d(M1Pl679 *o, int i);
void sub_000CD830e(M1Pl679 *o, int i);
void sub_000CD830f(M1Pl679 *o, int i);
void sub_000CD430(M1Pl679 *o, int n);     /* pick the next action state */
void sub_000CA400(M1Pl679 *o);
void sub_000C9B40(M1Pl679 *o, int n);
void sub_000CB990(M1Pl679 *o, float b);
void m1_StickClearCCC50(M1Pl679 *o, int i);
void m1_ClearWordsC44E0(M1Pl679 *o);

/* 0x000C0910: step 0 sets flags 0x300 and animation 0x35 and resets the
   sub-systems; step 1 waits for the timer (then animation 0x36) or after
   7.0 hands control to the action picker; step 2, after 13.0, takes the last
   queued command (3, 14, 36, 46-49, 50) and switches state for it. */
void m1_PlayerCmd0C0910(M1Pl679 *o)
{
    switch (o->stepE0) {
    case 2:
        if (!(o->timerE8 >= 13.0f))
            goto pick;
        switch (sub_000BC650(abc_ring420EC0)) {
        case 3:
            if (o->i204 == 0) {
                if (Stats_Get(o, 4) >= 2) {
                    abc_SetState(o, 0x27);
                    return;
                }
                if (PlayerObj_TimerDone(o))
                    m1_PlayerReset0C03E0();
                return;
            }
            abc_SetState(o, 0x2C);
            return;
        case 14:
            abc_SetState(o, 0x28);
            o->flags150 &= ~0x20000000u;
            o->anim12C = 0x13;
            o->stepE0 = 8;
            sub_000CA400(o);
            sub_000C9B40(o, 1);
            sub_000CB990(o, 4.0f);
            m1_ClearWordsC44E0(o);
            sub_000BC670(abc_ring420EC0);
            sub_000CD830a(o, 0);
            return;
        case 50:
            m1_PlayerReset0C03E0();
            o->i1C0 = 0;
            o->flags150 |= 0x80000000u;
            sub_000BC670b(abc_ring420EC0);
            sub_000CD830b(o, 0);
            return;
        case 46: case 47: case 48: case 49:
            m1_PlayerReset0C03E0();
            abc_SetState(o, o->i1D8 + 0x13);
            sub_000BC670c(abc_ring420EC0);
            sub_000CD830c(o, 0);
            return;
        case 36:
            m1_PlayerReset0C03E0();
            abc_SetState(o, 0xB);
            sub_000BC670d(abc_ring420EC0);
            sub_000CD830d(o, 0);
            return;
        default:
            if (PlayerObj_TimerDone(o)) {
                m1_PlayerReset0C03E0();
                sub_000BC670e(abc_ring420EC0);
                sub_000CD830e(o, 0);
                return;
            }
            sub_000CD430(o, 2);
            return;
        }
    case 1:
        if (PlayerObj_TimerDone(o)) {
            o->anim12C = 0x36;
            break;
        }
        if (!(o->timerE8 >= 7.0f))
            goto done;
pick:
        sub_000CD430(o, 2);
        sub_000CD830f(o, 0);
        return;
    case 0:
        o->flagsEC |= 0x300;
        o->anim12C = 0x35;
        sub_000C9B40(o, 0);
        sub_000CB990(o, 4.0f);
        m1_StickClearCCC50(o, 0);
        m1_ClearWordsC44E0(o);
        break;
    default:
        goto done;
    }
    o->stepE0++;
    o->timerE8 = 0.0f;
done:
    m1_AddSlotTotalCD830(o, 0);
}
