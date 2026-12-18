/* Area m1, file 761: enemy idle decision (0x00117BD0). Names inferred.
   Types come from m1_enemy.h / m1_enemy1.h. */
#include <stdint.h>
#include "m1_enemy.h"
#include "m1_enemy1.h"

int  sub_00114D10(int list, M1EnemyAi *e);               /* regargs: list=EAX e=EDI */
void sub_00117580(M1Actor *o, int move, M1EnemyAi *e);   /* regargs: e=EDI */
void sub_00117580b(M1Actor *o, int move, M1EnemyAi *e);  /* same; own names keep calls apart */
void sub_00117580c(M1Actor *o, int move, M1EnemyAi *e);
void sub_00117580d(M1Actor *o, int move, M1EnemyAi *e);
void sub_00117580f(M1Actor *o, int move, M1EnemyAi *e);
int  aab_Rand(void);                                     /* 0x1C7EE1 */

/* 0x00117BD0: condition lists 0, 2 and 4 go to moves 0xA, 0xC and 0x11. Phase 0 rolls
   0..99: with flag 0x40000 a low roll (under 30 when hp is at least half, else 40)
   picks move 0xF or (1 in 8 / 1 in 4) 0x10; then move 2, move 8, or the next phase
   (cut-offs 60/80 at high hp, 70/90 at low hp). Phase 1 waits for the timer, then
   picks move 8 or 1 at random. */
void m1_IdlePick117BD0(M1Actor *o, M1EnemyAi *e)
{
    M1Enemy1State *s = (M1Enemy1State *)e->st;
    int r;

    if (sub_00114D10(0, e)) {
        sub_00117580(o, 0xA, e);
        return;
    }
    if (sub_00114D10(2, e)) {
        sub_00117580(o, 0xC, e);
        return;
    }
    if (sub_00114D10(4, e)) {
        sub_00117580(o, 0x11, e);
        return;
    }
    switch (e->phase) {
    case 0:
        r = aab_Rand() % 100;
        if (e->hp >= e->hpMax * 0.5f) {
            if ((s->aiFlags & 0x40000) && r < 30) {
                sub_00117580(o, (aab_Rand() & 7) ? 0xF : 0x10, e);
                return;
            }
            if (r < 60) {
                sub_00117580(o, 2, e);
                return;
            }
            if (r < 80) {
                sub_00117580c(o, 8, e);
                return;
            }
        } else {
            if ((s->aiFlags & 0x40000) && r < 40) {
                sub_00117580f(o, (aab_Rand() & 3) ? 0xF : 0x10, e);
                return;
            }
            if (r < 70) {
                sub_00117580(o, 2, e);
                return;
            }
            if (r < 90) {
                sub_00117580c(o, 8, e);
                return;
            }
        }
        e->phase++;
        break;
    case 1:
        if (0.0f >= e->timer) {
            if (aab_Rand() & 1) {
                sub_00117580d(o, 8, e);
                return;
            }
            sub_00117580b(o, 1, e);
            return;
        }
        break;
    }
}
