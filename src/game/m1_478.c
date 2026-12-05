/* Area m1, file 478: first-type enemy recover phase (0x1416A0). Names inferred. */
#include "m1_enemy.h"
#include "m1_enemy1.h"
#include "m1_player.h"

typedef int (*M1ChkFn)(M1Actor *o, M1EnemyAi *e, void *t);
extern M1ChkFn m1_chkFn31D0B8[];
extern uint8_t m1_chkTbl2797C8[];
void sub_00113090(M1Actor *o, M1EnemyAi *e, int k);
int  aab_Rand(void);

/* 0x1416A0: if the first check passes, flag the state (0x800000) and go to state 10.
   Phase 0: once the timer runs out, or unless the player is in action 0x2A/0x2B, start
   channel 0x1E and advance. Phase 1: when the animation ends go to state 29, or 10 one
   time in 32. */
void m1_Recover1416A0(M1Actor *o, M1EnemyAi *e) {
    M1Enemy1State *s = (M1Enemy1State *)e->st;
    volatile int ge;   /* keeps the original setge/dec/and select (cl would use cmov) */
    int a;
    if (m1_chkFn31D0B8[0](o, e, m1_chkTbl2797C8)) {
        s->aiFlags |= 0x800000;
        m1_AiGoto113040(o, e, 10);
        return;
    }
    switch (e->phase) {
    case 0:
        if (!(0.0f >= e->timer)) {
            a = ((M1Player *)m1_stats41FEC0)->action;
            if (a == 0x2A || a == 0x2B)
                return;
        }
        sub_00113090(o, e, 0x1E);
        e->phase++;
        return;
    case 1:
        if (!sub_000833E0(o->anim))
            return;
        ge = aab_Rand() % 32 >= 1;
        m1_AiGoto113040(o, e, (ge - 1 & -0x13) + 0x1D);
        return;
    }
}
