/* Area m1, file 768: enemy get-up state (0x0015DFA0). Names inferred. */
#include "m1_enemy.h"

int  r3_CheckConds1558F0(int table, void *a, void *b);      /* regargs: table=EAX a=EBX b=EDI */
int  m1_AiGoto113040b(M1Actor *o, M1EnemyAi *e, int st);   /* same 0x113040; keeps the two exits apart */

/* 0x15DFA0: get up. Any of condition lists 0-2 passing sends the enemy to reaction 0x18.
   Phase 0: when the animation ends go to phase 10. Phase 10: set state 0x22, stop, give a
   small backward push and start a slow sway (channel 1) and a spin (channel 5). Phase 11:
   follow the player's reach; when the animation ends leave into 0x18 (stand-up trigger)
   or, with a 3 s wake timer, into 6. */
void m1_AiGetUp15DFA0(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    M1Spin *sp;
    uint32_t f;
    float k;
    {
        volatile int r;
        r = r3_CheckConds1558F0(0, o, e) || r3_CheckConds1558F0(1, o, e) ||
            r3_CheckConds1558F0(2, o, e);
        if (r) {
            sub_0015A270(o, 0x18);
            return;
        }
    }
    switch (e->phase) {
    case 11:
        if (sub_00145780(o, 14.0f))
            sub_00113480(e, 1);
        if (!sub_000833E0(o->anim))
            return;
        if (sub_00156040()) {
            M1_STANDUP2_EXIT(0x18);
            return;
        }
        m1_gF3F7504 = 3.0f;
#define m1_AiGoto113040 m1_AiGoto113040b
        M1_STANDUP2_EXIT(6);
#undef m1_AiGoto113040
        return;
    case 10:
        m1_AiSetState1456E0(o, e, 0x22, 0);
        s->vel[1] = 0.0f;
        s->vel[0] = 0.0f;
        s->f10 = 0.0f;
        s->vel[2] = 0.0f - m1_frameRate42C85C * 5.0f;
        s->velScale = 1.0f;
        s->fall = m1_frameTime42C858 * 0.005f;
        k = m1_frameTime42C858 * 0.157079637f;
        sp = m1_Quest113400(e, 1);
        sp->a = 0.0872664675f;
        sp->b = -0.0872664675f;
        if (k != -1.0f)
            sp->c = k;
        sp->d = 0.0f;
        sp = m1_Quest113400(e, 5);
        sp->a = 9.0f;
        sp->b = 0.0f;
        sp->c = 0.0f;
        sp->d = 0.0f;
        e->phase++;
        return;
    case 0:
        if (sub_000833E0(o->anim))
            e->phase = 10;
        return;
    }
}

float sub_001B2770(const float *a, const float *b);         /* distance */
void  sub_000F5D40(float *d, const float *s);                /* copy vector */
float m1_LineHit145DA0(const float *from, const float *to, int a, int *mask, int b);   /* -1: clear */
int   m1_AiGoto113040c(M1Actor *o, M1EnemyAi *e, int st);   /* same 0x113040 */
extern M1Actor *aab_player;

/* 0x15F490: alert check. Any of condition lists 0-2 passing sends the enemy to reaction
   0x18. Otherwise, when the player is within 60 units and the line from the enemy to
   15 units below the player is clear, leave the state: kind 0x3B goes to 0xD (3 in 4,
   with a cry) or 0x13 when flag 1 is set, else 0x11 or 0xF with equal chance; other kinds
   go to 0xF (flag 1) or 2. */
void m1_AiAlert15F490(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s;
    uint32_t f;
    float to[4], from[4];
    int mask[2];
    {
        volatile int r;
        r = r3_CheckConds1558F0(0, o, e) || r3_CheckConds1558F0(1, o, e) ||
            r3_CheckConds1558F0(2, o, e);
        if (r) {
            sub_0015A270(o, 0x18);
            return;
        }
    }
    if (60.0f >= sub_001B2770(o->pos, aab_player->pos)) {
        sub_000F5D40(to, aab_player->pos);
        sub_000F5D40(from, o->pos);
        to[1] -= 15.0f;
        mask[0] = 2;
        mask[1] = 2;
        if (m1_LineHit145DA0(to, from, 0, mask, 0) == -1.0f) {
            if (e->prevState == 0x3B) {
                if (e->aiFlags & 1) {
                    if (sub_001C7EE1() & 3) {
                        M1_STANDUP2_EXIT_SND(0xD);
                        return;
                    }
                    M1_STANDUP2_EXIT(0x13);
                    return;
                }
                if (sub_001C7EE1() & 1) {
                    M1_STANDUP2_EXIT(0x11);
                    return;
                }
#define m1_AiGoto113040 m1_AiGoto113040b
                M1_STANDUP2_EXIT(0xF);
#undef m1_AiGoto113040
                return;
            }
            if (e->aiFlags & 1) {
#define m1_AiGoto113040 m1_AiGoto113040c
                M1_STANDUP2_EXIT(0xF);
#undef m1_AiGoto113040
                return;
            }
            M1_STANDUP2_EXIT(2);
        }
    }
}
