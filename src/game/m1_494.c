/* Area m1, file 494: enemy voice pick (0x00170470). Names inferred. */
#include <stdint.h>
#include "m1_aisetup.h"

int  b10_CmdTest(int cmd);
int  sub_000494D0(int id, const void *pos, int c);

/* 0x00170470: play the enemy's voice for its sub-type (mod 10, 0..4) at its
   position, from the second set while command 5 or 15 is active.
   regargs: o=EAX */
void m1_EnemyVoice170470(M1AiBody *o)
{
    int k = o->sub08;
    int id;
    if (k >= 10)
        k -= 10;
    if (b10_CmdTest(5) || b10_CmdTest(15)) {
        switch (k) {
        case 1: case 4: id = 0xF9; break;
        case 2: id = 0xFB; break;
        case 0: case 3: id = 0xFC; break;
        default: return;
        }
    } else {
        switch (k) {
        case 1: case 4: id = 0xA8; break;
        case 2: id = 0xAA; break;
        case 0: case 3: id = 0xAB; break;
        default: return;
        }
    }
    sub_000494D0(id, o->pos60, 0);
}
