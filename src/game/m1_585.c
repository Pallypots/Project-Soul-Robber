/* Area m1, file 585: three-lever gate sequence (0x000B05D0). Names inferred. */
#include <stdint.h>

typedef struct M1Seq585 { uint32_t flags00; int32_t step04; int32_t t08; } M1Seq585;

extern float a50_framesPerSecond;
int  r2b_TestBit(int bit);
void r2b_SetBit(int bit);
void sub_000D9B30(int bit);                       /* clear bit */
void sub_000A2D70(int sw, int on);
void sub_000A2DD0(int sw, int a, int b);
void sub_000A2E10(int sw, int on);
int  sub_000A2CE0(int sw, int mask);
void sub_000A2CC0(int sw, int mask);
void sub_000A2CA0(int sw, int mask);
int  sub_000A42F0(int obj, int mode);
int  sub_000A4370(int obj);
void sub_000A43C0(int obj, int n);
void sub_000A3650(int obj, int n);
void sub_000A3740(int obj, int n);
void sub_000A41F0(int obj, const float *v);
void m1_StartSlotEffectA36E0(int obj, int id, int a, int b, float t, int c);

/* 0x000B05D0: message 0 resets, 1 starts at step 10, 3 clears and returns 0;
   every other call advances the timer. Step 10 locks levers 6/7 and either
   (gate bit 0xC4 set) opens the gate and marks all three levers done, or
   closes it; 11/12 count pulled levers (all three: step 13; 12 resets the
   levers after a second); 13 opens the gate and sets bit 0xC4; 14 waits for
   it; 20 clears and returns 0. Returns 1 otherwise. */
int m1_LeverGateB05D0(int msg, M1Seq585 *q)
{
    float v[4] = { 308.626007f, -35.8230019f, 256.062012f, 1.0f };
    int n;

    if (msg == 0) {
        q->flags00 = 0;
        q->step04 = 0;
        return 1;
    }
    if (msg == 1) {
        q->flags00 |= 1;
        q->step04 = 10;
        return 1;
    }
    if (msg == 3) {
        q->flags00 = 0;
        q->step04 = 0;
        return 0;
    }
    q->t08++;
    switch (q->step04) {
    case 10:
        sub_000A2D70(6, 1);
        sub_000A2D70(7, 1);
        if (r2b_TestBit(0xC4)) {
            sub_000A42F0(2, 2);
            sub_000A3650(2, 0);
            sub_000A2CC0(2, 0x10000000);
            sub_000A41F0(1, v);
            sub_000A2DD0(1, 1, 1);
            sub_000A2DD0(6, 0, 1);
            sub_000A2DD0(7, 0, 1);
            sub_000A2CC0(1, 0x80);
            sub_000A2CC0(6, 0x80);
            sub_000A2CC0(7, 0x80);
            r2b_SetBit(0xB2);
            r2b_SetBit(0xB3);
            r2b_SetBit(0xB4);
            q->step04 = 20;
            return 1;
        }
        sub_000A2DD0(2, 0, 0);
        sub_000A2CA0(2, 0x10000000);
        sub_000A43C0(1, 0x13);
        q->step04++;
        return 1;
    case 11:
        m1_StartSlotEffectA36E0(2, 0x2B0, 0, 1, 40.0f, 1);
        n = 0;
        if (sub_000A2CE0(1, 0x200)) {
            r2b_SetBit(0xB2);
            sub_000A2DD0(1, 1, 1);
            n = 1;
        }
        if (sub_000A2CE0(6, 0x200)) {
            r2b_SetBit(0xB3);
            sub_000A2DD0(6, 0, 1);
            n++;
        }
        if (sub_000A2CE0(7, 0x200)) {
            r2b_SetBit(0xB4);
            sub_000A2DD0(7, 0, 1);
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
        if (sub_000A2CE0(1, 0x200)) {
            sub_000A2DD0(1, 1, 1);
            n = 1;
        }
        if (sub_000A2CE0(6, 0x200)) {
            r2b_SetBit(0xB3);
            sub_000A2DD0(6, 0, 1);
            n++;
        }
        if (sub_000A2CE0(7, 0x200)) {
            r2b_SetBit(0xB4);
            sub_000A2DD0(7, 0, 1);
            n++;
        }
        if (n == 3) {
solved:
            q->step04 = 0xD;
            return 1;
        }
        if (!(q->t08 >= a50_framesPerSecond))
            return 1;
        if (r2b_TestBit(0xB3) || r2b_TestBit(0xB4))
            r2b_SetBit(0x8B);
        sub_000D9B30(0xB2);
        sub_000D9B30(0xB3);
        sub_000D9B30(0xB4);
        sub_000A2E10(1, 1);
        sub_000A2E10(6, 1);
        sub_000A2E10(7, 1);
        sub_000A2CC0(1, 0x200);
        sub_000A2CC0(6, 0x200);
        sub_000A2CC0(7, 0x200);
        sub_000A2CA0(1, 0x80);
        sub_000A2CA0(6, 0x80);
        sub_000A2CA0(7, 0x80);
        q->step04 = 0xB;
        return 1;
    case 13:
        sub_000A2E10(2, 0);
        sub_000A42F0(2, 1);
        sub_000A3740(2, 0);
        r2b_SetBit(0xC4);
        sub_000A3650(2, 0);
        sub_000A2CC0(2, 0x10000000);
        q->step04++;
        return 1;
    case 14:
        if (!sub_000A4370(2))
            return 1;
        q->step04 = 20;
        return 1;
    case 20:
        q->flags00 = 0;
        q->step04 = 0;
        return 0;
    }
    return 1;
}
