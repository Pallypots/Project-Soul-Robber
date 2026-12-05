/* Area m1, file 499: finishing-move target pick at 0xC0BF0. Names inferred. */
#include "m1_player.h"
#include "m1_enemy.h"

M1Actor *m1_FindFirstEDB10(int kind);
M1Actor *r2c_FindNext(void);
void sub_000C9B40(M1Player *p, int k);
void sub_000C9B20(float *pos);

/* 0xC0BF0: find the first active, unlocked actor (draw flag 1, no 0x10000) whose body is stunned (0x10, not
   0x48); aim at it and select it in the lock-on list (return 1). Without one, cancel (0xC9B40 with 1) and
   return -1; also -1 when it is not in the list.  regargs: p=EDI */
int m1_FinishPick0C0BF0(M1Player *p)
{
    M1Actor *a;
    int i;
    for (a = m1_FindFirstEDB10(0); a != 0; a = r2c_FindNext()) {
        uint32_t f = a->drawFlags;
        if (!((uint8_t)f & 1))
            continue;
        if (f & 0x10000)
            continue;
        f = a->bodyFlags;
        if ((uint8_t)f & 0x48)
            continue;
        if (f & 0x10)
            break;
    }
    if (a == 0) {
        sub_000C9B40(p, 1);
        return -1;
    }
    sub_000C9B20(a->pos);
    if (p->lockCount == 0)
        return -1;
    for (i = 0; i < p->lockCount; i++) {
        if (p->lockTarget[p->lockOrder[i]] == a) {
            p->lockSel = i;
            return 1;
        }
    }
    return -1;
}
