/* Area r1i, group 23: soul gauge command (0x000243B0). Names inferred. */
#include "r1i.h"

extern int32_t  r1i_soulQ37D434[8];          /* 0x0037D434 state queue, [0] current */
extern float    r1i_soulT37D458;             /* 0x0037D458 slide frames */
extern int32_t  r1i_soulN37D464;             /* 0x0037D464 next gauge kind */
extern int32_t  r1i_soulP37D468;             /* 0x0037D468 previous gauge kind */
extern float    r1i_soulF37D470;             /* 0x0037D470 */
extern uint8_t  r1i_soulBuf37D78C[];         /* 0x0037D78C */
extern uint32_t r1i_soulFl37D7B0;            /* 0x0037D7B0 bit 7 = flashing */
extern float    r1f_scaleX37D8E0, r1f_scaleY37D8E4;
void sub_00032140(int a, int b, int c);
void sub_000150B0(void *p, int n);

#define Q r1i_soulQ37D434
#define T r1i_soulT37D458
#define M r1i_soulM37D460
#define N r1i_soulN37D464
#define P r1i_soulP37D468
#define K474 ((uint16_t)r1i_soulK37D474)

/* 0x000243B0: tell the soul gauge what happened. cmd 0: hide it (a gauge
   still sliding in turns round); 1: show gauge kind n (0..3; switching
   kinds slides the old one out first; kind 5 only remembers n); 2: souls
   changed (re-read the count when kind 1 or 5 is shown and more than one
   is held; from hidden or sliding out, slide in and flash); 3: show kind 3
   (the queue swaps kinds via 5); 4: kind 2 shown -> state 6; 5: show kind
   4 or 5 (n != 0); 6: state 8. The next states are queued in Q[1..7]. */
void r1i_SoulCmd243B0(int cmd, int n)
{
    int c;

    sub_00032140(1, 0, 0);
    switch (cmd) {
    case 0:
        switch (Q[0]) {
        case 1:
            T = 10.0f - T;
            Q[1] = 0;
            r1i_soulT37D454 = 1;
            Q[0] = 2;
            return;
        case 2:
            Q[1] = 0;
            Q[0] = 2;
            return;
        case 3:
            Q[0] = 2;
            Q[1] = 0;
            r1i_soulT37D454 = 0;
            return;
        case 4:
            Q[2] = 0;
            Q[0] = 4;
            Q[1] = 2;
            return;
        case 5:
            Q[2] = 0;
            Q[0] = 5;
            Q[1] = 2;
            return;
        case 6:
            Q[2] = 0;
            Q[0] = 6;
            Q[1] = 2;
            return;
        }
        return;
    case 1:
        while (*(volatile int *)&n < 0 || *(volatile int *)&n >= 4)
            ;
        switch (Q[0]) {
        case 0:
            M = n;
            N = n;
            Q[3] = 0;
            r1i_soulT37D454 = 0;
            Q[0] = 1;
            Q[1] = 3;
            Q[2] = 2;
            T = 10.0f;
            r1i_soulX37D46C = 0x80;
            return;
        case 1:
            if (n == M)
                return;
            T = 10.0f - T;
            N = n;
            Q[0] = 2;
            Q[1] = 1;
            Q[2] = 3;
            Q[3] = 0;
            r1i_soulT37D454 = 1;
            return;
        case 2:
            if (n == M) {
                T = 10.0f - T;
                Q[2] = 0;
                Q[0] = 1;
                r1i_soulT37D454 = 1;
                Q[1] = 3;
                return;
            }
            N = n;
            Q[3] = 0;
            Q[1] = 1;
            Q[0] = 2;
            Q[2] = 3;
            return;
        case 3:
            if (n == M)
                return;
            N = n;
            Q[3] = 0;
            r1i_soulT37D454 = 0;
            Q[1] = 1;
            Q[0] = 2;
            Q[2] = 3;
            return;
        case 4:
            if (n == M)
                return;
            r1i_soulF37D470 = 0.0f;
            r1i_soulK37D476 = (int16_t)Stats_Get(&g_stats, 3);
            N = n;
            Q[2] = 3;
            Q[3] = 0;
            r1i_soulT37D454 = 0;
            Q[1] = 1;
            Q[0] = 2;
            return;
        case 5:
            P = n;
            r1i_soulT37D454 = 0;
            return;
        case 6:
            if (n == M)
                return;
            N = n;
            Q[3] = 0;
            r1i_soulT37D454 = 0;
            Q[1] = 1;
            Q[0] = 2;
            Q[2] = 3;
            r1f_scaleX37D8E0 = 1.0f;
            r1f_scaleY37D8E4 = 1.0f;
            return;
        }
        return;
    case 2:
        switch (Q[0]) {
        case 0:
            if (M != 1 || K474 <= 1)
                return;
            r1i_soulFl37D7B0 &= ~0x80u;
            Q[0] = 1;
            Q[1] = 3;
            Q[2] = 2;
            Q[3] = 0;
            r1i_soulK37D476 = (int16_t)Stats_Get(&g_stats, 3);
            r1i_soulT37D454 = 0;
            r1i_soulF37D470 = 0.0f;
            return;
        case 1:
            if (M != 1 || K474 <= 1)
                return;
            goto count;
        case 2:
            if (M != 1 || K474 <= 1)
                return;
            r1i_soulFl37D7B0 &= ~0x80u;
            T = 10.0f - T;
            Q[0] = 1;
            Q[1] = 3;
            Q[2] = 2;
            Q[3] = 0;
        count:
            r1i_soulK37D476 = (int16_t)Stats_Get(&g_stats, 3);
            r1i_soulF37D470 = 0.0f;
            return;
        case 3:
            if (M != 1 || K474 <= 1)
                return;
            sub_000150B0(r1i_soulBuf37D78C, 9);
            r1i_soulFl37D7B0 &= ~0x80u;
            Q[3] = 0;
            r1i_soulT37D454 = 0;
            Q[0] = 4;
            Q[1] = 3;
            Q[2] = 2;
            return;
        case 5:
            if (P != 1 || K474 <= 1)
                return;
            r1i_soulF37D470 = 0.0f;
            r1i_soulK37D476 = (int16_t)Stats_Get(&g_stats, 3);
            return;
        }
        return;
    case 3:
        switch (Q[0]) {
        case 0:
            Q[3] = 0;
            P = 0;
            N = 0;
            r1i_soulT37D454 = 0;
            Q[0] = 1;
            Q[1] = 5;
            Q[2] = 2;
            M = 3;
            r1i_soulX37D46C = 0x80;
            return;
        case 1:
            if (Q[1] == 5)
                return;
            T = 10.0f - T;
            Q[5] = 3;
            N = 3;
            Q[0] = 2;
            Q[3] = 2;
            Q[6] = 0;
            Q[1] = 1;
            Q[4] = 1;
            Q[2] = 5;
            P = M;
            return;
        case 2:
            if (M == 3) {
                c = N;
                Q[5] = 3;
                N = 3;
                Q[6] = 0;
                Q[1] = 1;
                Q[4] = 1;
                Q[0] = 2;
                Q[2] = 5;
                Q[3] = 2;
                P = c;
                return;
            }
            T = 10.0f - T;
            Q[4] = 3;
            Q[5] = 0;
            Q[0] = 1;
            Q[3] = 1;
            Q[1] = 5;
            Q[2] = 2;
            return;
        case 3:
            c = M;
            Q[5] = 3;
            N = 3;
            Q[6] = 0;
            r1i_soulT37D454 = 0;
            Q[1] = 1;
            Q[4] = 1;
            Q[0] = 2;
            Q[2] = 5;
            Q[3] = 2;
            P = c;
            return;
        case 4:
            Q[6] = 3;
            N = 3;
            Q[1] = 2;
            Q[4] = 2;
            c = M;
            Q[7] = 0;
            Q[2] = 1;
            Q[5] = 1;
            Q[0] = 4;
            Q[3] = 5;
            P = c;
            return;
        case 5:
            r1i_soulT37D454 = 0;
            return;
        case 6:
            c = M;
            Q[6] = 3;
            N = 3;
            Q[7] = 0;
            Q[2] = 1;
            Q[5] = 1;
            Q[0] = 6;
            Q[1] = 2;
            Q[3] = 5;
            Q[4] = 2;
            P = c;
            return;
        }
        return;
    case 4:
        if (Q[0] == 3 && M == 2) {
            Q[1] = 3;
            Q[3] = 0;
            r1i_soulT37D454 = 0;
            Q[0] = 6;
            Q[2] = 2;
        }
        return;
    case 5:
        switch (Q[0]) {
        case 0:
            Q[1] = 3;
            Q[3] = 0;
            r1i_soulT37D454 = 0;
            Q[0] = 7;
            Q[2] = 2;
            M = (n != 0) + 4;
            r1i_soulX37D46C = 0x80;
            return;
        case 1:
            T = 10.0f - T;
            Q[2] = 3;
            Q[3] = 0;
            r1i_soulT37D454 = 1;
            N = (n != 0) + 4;
            Q[0] = 2;
            Q[1] = 7;
            return;
        case 2:
            Q[2] = 3;
            Q[3] = 0;
            Q[0] = 2;
            Q[1] = 7;
            N = (n != 0) + 4;
            return;
        case 3:
            Q[2] = 3;
            Q[3] = 0;
            r1i_soulT37D454 = 0;
            Q[0] = 2;
            N = (n != 0) + 4;
            Q[1] = 7;
            return;
        }
        return;
    case 6:
        Q[1] = 0;
        r1i_soulT37D454 = 0;
        Q[0] = 8;
        return;
    }
}
