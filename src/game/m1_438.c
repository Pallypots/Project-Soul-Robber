/* Area m1, file 438: mini-boss hit handler (0x0010CF60). Names inferred. */
#include <stdint.h>
#include "m1_minboss.h"

extern float m1_frameRate42C85C;                  /* 0x0042C85C frame time */
extern int32_t m1_level413178;                    /* 0x00413178 difficulty */
extern int32_t m1_comboLimit319D68[][4];          /* 0x00319D68 hits before a knock-down */
M1MinBossComp *sub_0001D960(M1MinBoss *o, int kind);
float sub_000F3C70(M1MinBoss *o);
int   sub_000F3CB0(M1MinBoss *o);
int   sub_0019BE60(int bit);
void  sub_000253D0(int kind, int amount);
void  sub_000F3B30(M1MinBoss *o, int v);
void  sub_000F3B00(M1MinBoss *o, int v);
int   sub_000F3B20(M1MinBoss *o, int v);
void  sub_000F3BB0(M1MinBoss *o, int v, float t);
void  sub_000F3D10(M1MinBoss *o, void *c, int v);
void  sub_000F3C40(M1MinBoss *o);

/* 0x0010CF60: run down the combo timer (clearing the combo when it ends), then apply this
   frame's damage: a capped hit (flag 2) never takes more than the life left above 1. While
   it lives a heavy hit (flag 1) adds to the combo; reaching the difficulty's limit knocks
   both it and its partner down, otherwise it flinches. At 1 life or less it is marked down.
   Returns 0 while paused, else 1. regargs: o=EDI. */
int m1_MinBossHit10CF60(M1MinBoss *o)
{
    M1MinBossComp *c = sub_0001D960(o, 5);
    int dmg = (int)(unsigned int)sub_000F3C70(o);
    int hit = sub_000F3CB0(o);
    float v;
    int n;
    M1MinBoss *volatile chk;
    if (sub_0019BE60(0x10000))
        return 0;
    v = c->comboTime16C - m1_frameRate42C85C;
    c->comboTime16C = v;
    if (0.0f >= v) {
        c->comboTime16C = 0.0f;
        c->combo170 = 0;
    }
    if (hit) {
        if (hit & 2) {
            float cap = c->life54 - 1.0f;
            float d = (float)dmg;
            if (!(d > cap))
                cap = d;
            dmg = (int)cap;
            if (dmg < 0)
                dmg = 0;
        }
        c->life54 -= (float)dmg;
        sub_000253D0(2, dmg);
        if (c->life54 > 0.0f) {
            if (hit & 1) {
                n = c->combo170 + 1;
                c->comboTime16C = 1.5f;
                c->combo170 = n;
                if (n >= m1_comboLimit319D68[c->kindD4][m1_level413178]) {
                    c->comboTime16C = 0.0f;
                    c->combo170 = 0;
                    sub_000F3B30(o, 4);
                    sub_000F3B30(o->partnerC8, 4);
                    sub_000F3BB0(o, 0, 0.0f);
                    chk = o;
                    if (!chk)
                        for (;;)
                            ;
                    sub_000F3D10(o, sub_0001D960(o, 5), 3);
                } else if (!sub_000F3B20(o, 4)) {
                    sub_000F3B00(o, 4);
                    sub_000F3BB0(o, 6, 0.5f);
                }
            }
            if (1.0f >= c->life54)
                c->flags64->down414 = 1;
        }
    }
    sub_000F3C40(o);
    return 1;
}
