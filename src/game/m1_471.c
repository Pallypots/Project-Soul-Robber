/* Area m1, file 471: mini-boss mode change (0x111C60). Names inferred. */
#include <stdint.h>
#include "m1_minboss.h"

typedef struct M1MinBossCam { float v[5]; } M1MinBossCam;    /* 20 bytes (as in m1_448.c) */

extern uint8_t g_stats[];                                   /* 0x0041FEC0 */
extern M1MinBossCam m1_minBossCam319D28[];                  /* 0x00319D28 per kind */
extern uint8_t m1_snd3E1270[];                              /* 0x003E1270 */
M1MinBossComp *sub_0001D960(M1MinBoss *o, int kind);
void sub_000F3D10(M1MinBoss *o, M1MinBossComp *c, int k);
void sub_000F3DA0(M1MinBoss *o, int a, int b, int c);
void sub_000F3B00(M1MinBoss *o, int v);
void sub_000F3B30(M1MinBoss *o, int v);
void sub_0010FD50(M1MinBoss *o);               /* regargs: o=EAX */
void m1_ReleaseAll10D3E0(M1MinBoss *o);        /* regargs: o=ESI */
void sub_00019000(void *snd, int v);
void sub_0001AB00(void *snd, int a, int b, int c, int d);
void r2d_PlayerPlace(void *p, const float *pos);
void sub_000CF330(void *p, const void *at, float dist);
void sub_0001D610(M1MinBoss *o);
void sub_0001EEC0(M1MinBoss *o, float k);

/* 0x111C60: apply event ev (0 = start music if kind 0 then refresh, 3 = refresh, 5 = state 4)
   and then mode m: 0 resets to state 0, 1 sets flag 1, 2 places the boss at (0, 0, -190) and
   Jack at (0, 0, -145) looking at the kind's camera point and starts the fight, 3 does the
   same at -200 / -125 without starting. Hangs on a null object. */
void m1_MinBossMode111C60(M1MinBoss *o, int m, int ev) {
    M1MinBossComp *c;
    float v[4];
    if (!o)
        for (;;)
            ;
    c = sub_0001D960(o, 5);
    switch (ev) {
    case 0:
        if (c->kindD4 == 0) {
            sub_00019000(m1_snd3E1270, 2);
            sub_0001AB00(m1_snd3E1270, 2, 3, 0, 0);
        }
        /* fall through */
    case 3:
        sub_0010FD50(o);
        break;
    case 5:
        sub_000F3D10(o, sub_0001D960(o, 5), 4);
        break;
    }
    switch (m) {
    case 0:
        sub_000F3B00(o, 1);
        sub_000F3D10(o, sub_0001D960(o, 5), 0);
        sub_000F3DA0(o, 0, 0, 0);
        return;
    case 1:
        sub_000F3B30(o, 1);
        return;
    case 2:
        m1_ReleaseAll10D3E0(o);
        o->pos60[0] = 0.0f;
        o->pos60[1] = 0.0f;
        o->rot50[0] = 0.0f;
        o->rot50[2] = 0.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        o->pos60[2] = -190.0f;
        v[2] = -145.0f;
        o->rot50[1] = 3.14159274f;
        v[3] = 1.0f;
        r2d_PlayerPlace(g_stats, v);
        sub_000CF330(g_stats, &m1_minBossCam319D28[c->kindD4], 8.0f);
        sub_0001D610(o);
        c->rate184 = 3.5f;
        sub_0001EEC0(o, 3.5f);
        o->flags0C &= ~0x20u;
        c->ready17C = 1;
        c->ready180 = 1;
        return;
    case 3:
        m1_ReleaseAll10D3E0(o);
        o->pos60[0] = 0.0f;
        o->pos60[1] = 0.0f;
        o->rot50[0] = 0.0f;
        o->rot50[2] = 0.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        o->pos60[2] = -200.0f;
        v[2] = -125.0f;
        o->rot50[1] = 3.14159274f;
        v[3] = 1.0f;
        r2d_PlayerPlace(g_stats, v);
        sub_000CF330(g_stats, &m1_minBossCam319D28[c->kindD4], 8.0f);
        return;
    }
}
