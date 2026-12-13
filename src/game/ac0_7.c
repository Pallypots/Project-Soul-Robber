/* Area ac0: character/actor helpers (ac0_7). Names inferred. */
#include "ac0.h"

int  sub_000CF790(Ac0Actor *a, int stat);
int  sub_000EE010(Ac0XNode *target, void *msg);
void ac0_PlayLevelSound(Ac0Actor *a, int kind, float *posA, float *posB);
int  ac0_PlaySound(Ac0Actor *a, int kind, float *pos);
void ac0_PlayEffect(Ac0Actor *a, int kind);

/* 0x000C5D20: send a hit to the target directly (0xEE010) when it is enabled,
   not shielded and accepts hits. The message carries the hit kind, the stat
   (fixed at +0xDC when the hit says so; none for kind 0xB; kind-0x16 for
   kinds 0x1E..0x21; else the actor's mode+4), flag 0x40 of the actor, the
   power and both positions with w = 1. If accepted and the target reacts to
   hits (not kind 6, not kind 4 sub 5), play the level sound, hit sound and
   effect. Returns 1 when accepted, -1 otherwise. */
int ac0_HitDirect0C5D20(Ac0Actor *a, Ac0XNode *target, Ac0Hit *hit, float *posA, float *posB)
{
    struct { volatile int32_t kind; Ac0HitMsg m; } s;   /* volatile kind keeps the signed range test (as ac0_6) */
    int k;
    uint32_t f;
    int volatile r;             /* keeps the two stat calls apart */

    f = target->flags0C;
    if (!(f & 1))
        return -1;
    if (f & 0x10000)
        return -1;
    if (target->flags10 & 8)
        return -1;
    k = hit->kind04;
    s.m.flag = a->flagsEC & 0x40;
    s.kind = k;
    s.m.power = (float)hit->power08;
    if (hit->flags00 & 0x4000000)
        s.m.stat = hit->statDC;
    else if (s.kind == 0xB)
        s.m.stat = 0;
    else if (s.kind >= 0x1E && s.kind <= 0x21)
        s.m.stat = r = sub_000CF790(a, k - 0x16);
    else
        s.m.stat = sub_000CF790(a, a->mode1B8 + 4);
    posB[3] = 1.0f;
    posA[3] = 1.0f;
    ac0_VecCopy(s.m.posA, posA);
    ac0_VecCopy(s.m.posB, posB);
    if (sub_000EE010(target, &s) != 1)
        return -1;
    if (target->kind04 == 6 || (target->kind04 == 4 && target->sub08 == 5))
        return 1;
    ac0_PlayLevelSound(a, hit->kind04, posA, posB);
    ac0_PlaySound(a, hit->kind04, posA);
    ac0_PlayEffect(a, hit->kind04);
    return 1;
}
