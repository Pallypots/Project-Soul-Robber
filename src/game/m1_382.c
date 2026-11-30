/* Area m1, file 382: companion spawn. Names inferred. */
#include "m1_enemy.h"
#include "m1_enemy1.h"

void *m1_SpawnKindED630(int kind, int sub, void *pos, int a, int b);
void  sub_0018A300(void *buddy, M1Actor *o, int k);
void  sub_00189DE0(void *buddy, int flag);

/* 0x142270: enemy types 2, 3, 4 and 16 spawn their companion (kind 5, sub-kinds 1, 2, 3
   and 0x1B) once, attach it to the body and tell it which side it is on. Hangs if the
   spawn fails. */
void m1_SpawnBuddy142270(M1Actor *o, M1EnemyAi *e) {
    M1Enemy1State *s = (M1Enemy1State *)e->st;
    void *b;
    int sub;
    switch (o->subKind) {
    case 2:  sub = 1;    break;
    case 3:  sub = 2;    break;
    case 4:  sub = 3;    break;
    case 16: sub = 0x1B; break;
    default:
        return;
    }
    if (s->buddy)
        return;
    b = m1_SpawnKindED630(5, sub, 0, 0, 0);
    if (!b)
        for (;;);
    s->buddy = b;
    sub_0018A300(b, o, 0x1E);
    sub_00113190(o, e, 1);
    sub_00189DE0(b, e->aiFlags & 1);
}
