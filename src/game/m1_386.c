/* Area m1, file 386: enemy state entry by mode. Names inferred. */
#include "m1_enemy.h"

void sub_0013D030(M1Actor *o, M1EnemyAi *e);                 /* regargs: o=ESI e=EDI */
void sub_001130F0(M1Actor *o, M1EnemyAi *e, int k);

/* 0x13D1D0: enter a state chosen by mode (0..14): picks the wake flag and the state, some
   modes also set controller flag 0x400; modes 12-14 map to states 0x27-0x29. Returns 0 for
   mode 6 or out-of-range modes, else 1. */
int m1_AiEnterMode13D1D0(M1Actor *o, M1EnemyAi *e, int mode) {
    int f, k;
    if (mode >= 15)
        return 0;
    sub_0013D030(o, e);
    switch (mode) {
    case 8:
        e->ctlFlags |= 0x400;
    case 0:
        k = 1; f = 0;
        break;
    case 11:
        e->ctlFlags |= 0x400;
    case 1:
        k = 1; f = 1;
        break;
    case 2:
        k = 6; f = 0;
        break;
    case 3:
        k = 6; f = 1;
        break;
    case 4:
        k = 2; f = 1;
        break;
    case 5:
        k = 3; f = 1;
        break;
    case 7:
        k = 4; f = 0;
        break;
    case 10:
        e->ctlFlags |= 0x400;
    case 9:
        k = 7; f = 0;
        break;
    case 12: case 13: case 14:
        k = mode + 0x1B; f = 0;
        break;
    default:
        return 0;
    }
    sub_001130F0(o, e, f);
    sub_00113190(o, e, f);
    m1_AiGoto113040(o, e, k);
    return 1;
}
