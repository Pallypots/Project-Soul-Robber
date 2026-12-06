/* Area m1, file 526: rideable object touch. Names inferred. */
#include <stdint.h>

typedef struct M1Body526 { uint8_t unk00[0x60]; float pos60[4]; } M1Body526;
typedef struct M1Toucher526 {
    uint8_t  unk000[4];
    int32_t  kind04;                  /* +0x004 1 = player, 2 = other */
    uint8_t  unk008[0x128 - 0x8];
    uint8_t  flags128;                /* +0x128 */
} M1Toucher526;
typedef struct M1Ride526 {
    uint32_t flags00;                 /* +0x000 */
    int32_t  kind04;                  /* +0x004 */
    uint8_t  unk008[0x48 - 0x8];
    int32_t  n48;                     /* +0x048 */
    uint8_t  unk04C[0x120 - 0x4C];
    M1Body526 *body120;               /* +0x120 */
    uint8_t  unk124[0x12C - 0x124];
    M1Toucher526 *riders12C[8];       /* +0x12C */
} M1Ride526;

extern uint8_t g_stats[];
extern float m1_statF41FFD4, m1_statF420008;
int   PlayerObj_TestFlags(void *p, uint32_t f, int b);
void  PlayerObj_ClearFlags(void *p, uint32_t f, int b);
void  PlayerObj_SetFlags(void *p, uint32_t f, int b);
int   PlayerObj_GetState(void *p);
void  sub_000A22C0(M1Ride526 *o, M1Toucher526 *h);
void  r6e_ActorUnlink(M1Ride526 *o, M1Toucher526 *h);
void  r6e_PlayerPin(void);
int   r2b_TestBit(int bit);
void  aab_SlotA4050(M1Ride526 *o, int a, int b, int c);
void  sub_000A41D0(M1Ride526 *o, int m);
void  aab_Attach36750(M1Body526 *b, int v);
void  aab_Effect494D0(int id, float *pos, int v);
void  m1_StatsTick0D1930(void *p);
void  abc_SetState(void *p, int s);

/* 0x000A2930: something touched the object: mark it, remember the toucher in a free rider slot, then for the
   player: kinds 0x29/0x2A break (mode 6, effect 0x2F2, player state 0x1F unless already 6); otherwise act on the
   player's flags (0x2000000 ride, 0x1000040 unlink while the gauge is negative, 0x300 by gauge + charge, 0x200240
   pin, else clear the hold flags), kinds 0x1B/0x1C with bit 0xDD unlink a holding player in mode 3, kind 0x26 marks
   4. Other touchers only break kinds 0x29/0x2A. */
void m1_RideTouchA2930(M1Ride526 *o, M1Toucher526 *h)
{
    short found = 0;
    short s;
    M1Toucher526 **p;
    volatile int n;
    o->flags00 = (o->flags00 & ~0x60000u) | 2;
    for (p = o->riders12C, n = 8; n; n--, p++)
        if (*p == h)
            found = 1;
    if (!found) {
        for (s = 0; s < 8; s++)
            if (!o->riders12C[s]) {
                o->riders12C[s] = h;
                break;
            }
    }
    if (h->kind04 == 1) {
        if (o->kind04 == 0x29 || o->kind04 == 0x2A) {
            aab_SlotA4050(o, 1, 0, 0);
            sub_000A41D0(o, 6);
            o->flags00 |= 0x40;
            for (s = 0; s < 8; s++)
                if (o->riders12C[s] == h) {
                    o->riders12C[s] = 0;
                    break;
                }
            aab_Attach36750(o->body120, 0);
            aab_Effect494D0(0x2F2, o->body120->pos60, 0);
            if (PlayerObj_GetState(g_stats) == 6)
                return;
            m1_StatsTick0D1930(g_stats);
            PlayerObj_ClearFlags(g_stats, 0x800000, 0);
            PlayerObj_SetFlags(g_stats, 0x200000, 0);
            abc_SetState(g_stats, 0x1F);
            return;
        }
        if (PlayerObj_TestFlags(g_stats, 0x2000000, 0)) {
            sub_000A22C0(o, h);
        } else if (PlayerObj_TestFlags(g_stats, 0x1000040, 0)) {
            if (!(0.0f > m1_statF41FFD4))
                goto release;
            r6e_ActorUnlink(o, h);
            PlayerObj_ClearFlags(g_stats, 0x800000, 0);
            PlayerObj_ClearFlags(g_stats, 0x80, 0);
        } else if (PlayerObj_TestFlags(g_stats, 0x300, 0)) {
            if (0.0f > m1_statF420008 + m1_statF41FFD4) {
                PlayerObj_ClearFlags(g_stats, 0x80, 0);
                PlayerObj_ClearFlags(g_stats, 0x800000, 0);
            } else {
                PlayerObj_SetFlags(g_stats, 0x80, 0);
            }
        } else if (PlayerObj_TestFlags(g_stats, 0x200240, 0)) {
            r6e_PlayerPin();
        } else {
release:
            PlayerObj_SetFlags(g_stats, 0x800000, 0);
            PlayerObj_SetFlags(g_stats, 0x80, 0);
            PlayerObj_ClearFlags(g_stats, 0x200000, 0);
        }
        if ((o->kind04 == 0x1B || o->kind04 == 0x1C) && r2b_TestBit(0xDD) && (h->flags128 & 0x18) && o->n48 == 3) {
            r6e_ActorUnlink(o, h);
            PlayerObj_ClearFlags(g_stats, 0x800000, 0);
            PlayerObj_ClearFlags(g_stats, 0x80, 0);
        }
        if (o->kind04 == 0x26)
            o->flags00 |= 4;
        return;
    }
    if (h->kind04 == 2 && (o->kind04 == 0x29 || o->kind04 == 0x2A)) {
        aab_SlotA4050(o, 1, 0, 0);
        sub_000A41D0(o, 6);
        o->flags00 |= 0x40;
        for (s = 0; s < 8; s++)
            if (o->riders12C[s] == h) {
                o->riders12C[s] = 0;
                break;
            }
        aab_Attach36750(o->body120, 0);
        aab_Effect494D0(0x2F2, o->body120->pos60, 0);
    }
}
