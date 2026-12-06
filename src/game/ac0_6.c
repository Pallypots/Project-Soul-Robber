/* Area ac0: character/actor helpers (ac0_6). Names inferred. */
#include "ac0.h"

int  sub_000CF790(Ac0Actor *a, int stat);
int  sub_0009F6D0(Ac0XNode *target, Ac0HitMsg *msg, int v);
void ac0_PlayLevelSound(Ac0Actor *a, int kind, float *posA, float *posB);
int  ac0_PlaySound(Ac0Actor *a, int kind, float *pos);

/* 0x000C5E70: if the target node is enabled (flag 1) and not shielded (flag 0x10000), build a hit
   message (stat for kinds 0x1E..0x21 is kind-0x16, else the actor's mode+4; power; flag 0x40 of the
   actor; both positions with w = 1) and send it. If accepted, play the level sound, the hit sound and
   the kind's effect. Returns 1 when accepted, -1 otherwise. */
int ac0_HitTarget0C5E70(Ac0Actor *a, Ac0XNode *target, Ac0Hit *hit, float *posA, float *posB, Ac0XNode *to)
{
    struct { volatile int32_t kind; Ac0HitMsg m; } s;
    int k, fx;
    uint32_t f;

    f = target->flags0C;
    if (!(f & 1))
        return -1;
    if (f & 0x10000)
        return -1;
    s.m.flag = a->flagsEC & 0x40;
    k = hit->kind04;
    s.kind = k;
    s.m.power = (float)hit->power08;
    if (s.kind >= 0x1E && s.kind <= 0x21)
        s.m.stat = sub_000CF790(a, k - 0x16);
    else
        s.m.stat = sub_000CF790(a, a->mode1B8 + 4);
    posB[3] = posA[3] = 1.0f;
    ac0_VecCopy(s.m.posA, posA);
    ac0_VecCopy(s.m.posB, posB);
    if (sub_0009F6D0(to, &s.m, hit->i54) == 1) {
        ac0_PlayLevelSound(a, hit->kind04, posA, posB);
        ac0_PlaySound(a, hit->kind04, posA);
        fx = g_ac0_effectTable[hit->kind04];
        if (fx >= 0)
            sub_000AA2E0(fx);
        return 1;
    }
    return -1;
}
