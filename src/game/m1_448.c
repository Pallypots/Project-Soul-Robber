/* Area m1, file 448: mini-boss intro steps (0x0010CD50). Names inferred. */
#include <stdint.h>
#include "m1_minboss.h"

typedef struct M1MinBossCam { float v[5]; } M1MinBossCam;    /* 20 bytes */

extern uint8_t g_stats[];                                   /* 0x0041FEC0 */
extern float m1_frameRate42C85C;                            /* 0x0042C85C */
extern M1MinBossCam m1_minBossCam319D28[];                  /* 0x00319D28 per kind */
extern uint8_t m1_snd3E1270[];                              /* 0x003E1270 */
M1MinBossComp *sub_0001D960(M1MinBoss *o, int kind);
void sub_000F3B30(M1MinBoss *o, int v);
void sub_000F3B70(M1MinBoss *o, int v);
void sub_000F3BB0(M1MinBoss *o, int v, float t);
void sub_00036C00(int a, int b, float c);
void m1_StatsTick0D1930(void *p);
void r2d_PlayerPlace(void *p, const float *pos);
void sub_000CF330(void *p, const void *at, float dist);
void r2d_StageClearModel(int model, int part);
void m1_EvRun0E4050(int model, int part, int a, int b, int c);
void m1_ListAdd0192B0(void *snd, int v);
void sub_000BCA50(int v);
void sub_00019000(void *snd, int v);
void sub_0001AB00(void *snd, int a, int b, int c, int d);

/* 0x0010CD50: when the step timer runs out, run intro step c->step80: 1 fades and poses;
   2 places the boss at (0, 0, -190) facing back, puts the player at (0, 0, -145) looking
   at the kind's camera point, swaps the stage model, starts the music and poses; 3 and 4
   pose with a 2.5 s blend (3 also fades); 5 and 6 end the intro. Hangs on a null object.
   regargs: o=ESI. */
void m1_MinBossIntro10CD50(M1MinBoss *o)
{
    float v[4];
    M1MinBossComp *c;
    float t;
    if (!o)
        for (;;)
            ;
    c = sub_0001D960(o, 5);
    t = c->timer88 - m1_frameRate42C85C;
    c->timer88 = t;
    if (!(0.0f >= t))
        return;
    c->timer88 = 0.0f;
    switch (c->step80) {
    case 6:
        sub_000F3B30(o, 4);
        sub_000F3BB0(o, 0, 0.0f);
        return;
    case 1:
        sub_00036C00(1, 0, 0.5f);
        sub_000F3BB0(o, 2, 0.5f);
        return;
    case 2:
        o->pos60[2] = -190.0f;
        o->pos60[0] = 0.0f;
        o->pos60[1] = 0.0f;
        o->rot50[0] = 0.0f;
        o->rot50[1] = 3.14159274f;
        o->rot50[2] = 0.0f;
        m1_StatsTick0D1930(g_stats);
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = -145.0f;
        v[3] = 1.0f;
        r2d_PlayerPlace(g_stats, v);
        sub_000CF330(g_stats, &m1_minBossCam319D28[c->kindD4], 8.0f);
        r2d_StageClearModel(o->model04, o->part08);
        m1_EvRun0E4050(o->model04, o->part08, 0x11, 0, 0);
        m1_ListAdd0192B0(m1_snd3E1270, 0);
        sub_000BCA50(3);
        sub_00019000(m1_snd3E1270, 2);
        sub_0001AB00(m1_snd3E1270, 2, 3, 0x3f, 0);
        sub_000F3BB0(o, 3, 0.3f);
        return;
    case 3:
        sub_00036C00(0, 0, 2.5f);
        sub_000F3BB0(o, 4, 2.5f);
        return;
    case 4:
        sub_000F3BB0(o, 5, 2.5f);
        return;
    case 5:
        sub_000F3B30(o, 0xc);
        sub_000F3BB0(o, 0, 0.0f);
        sub_000F3B70(o, 4);
        return;
    }
}
