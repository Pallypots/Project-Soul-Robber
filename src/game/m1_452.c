/* Area m1, file 452: guarded boss hit handler (0x000F0750). Names inferred. */
#include <stdint.h>
#include "m1_bosshit.h"

extern float m1_blockShake318A18[6];               /* 0x00318A18 shake per blocked hit */
M1BossHitComp *sub_0001D960(M1BossHitObj *o, int kind);
float sub_000F3C70(M1BossHitObj *o);
int   sub_000F3CB0(M1BossHitObj *o);
int   sub_0019BE60(int bit);
void  sub_000253D0(int kind, int amount);
void  sub_000F3B00(M1BossHitObj *o, int v);
void  sub_000F3B70(M1BossHitObj *o, int v);
void  sub_000F3BB0(M1BossHitObj *o, int v, float t);
void  rbg_GroupAnim0F3DA0(M1BossHitObj *o, int a, int b, int c);
void  sub_000F3D10(M1BossHitObj *o, void *c, int v);
int   aab_Rand(void);
float *sub_0001D0F0(M1BossHitObj *o, int joint);
float *m1_JointB1D0F0(M1BossHitObj *o, int joint);         /* alias of 0x0001D0F0 */
int   aab_Effect494D0(int id, const float *pos, int z);
void  sub_000E63A0(int v);
void  r2b_PlayHint(int v);
void  sub_000E0EA0(int v);
void  sub_000E8690(int a, int b);
void  m1_MenuSlide0E8920(int a, int b);
void  r2_Comp5FreeD4(M1BossHitObj *o);
void  r2_Comp5ReleaseD8(M1BossHitObj *o);
void  r2d_StageStreamStop(void *cam);

/* 0x000F0750: apply this frame's hit to the guarded boss. A guarded hit while guarding only
   counts a block. Otherwise the damage comes off its life: alive, a heavy hit (or a
   guarded one it can counter) staggers it with one of two cries and a shake that grows
   with the blocks (flag 8) or a fixed one; at zero life it plays the defeat (pose by hit
   kind, menus off, components freed, cry, stream stopped). Returns 0 while paused, else 1.
   regargs: o=EAX. */
int m1_GuardBossHit0F0750(M1BossHitObj *o)
{
    M1BossHitComp *c = sub_0001D960(o, 5);
    int dmg = (int)(unsigned int)sub_000F3C70(o);
    int hit = sub_000F3CB0(o);
    int guard;
    int n;
    float t;
    volatile int odd;
    if (sub_0019BE60(0x10000))
        return 0;
    if (!hit)
        return 1;
    guard = hit & 4;
    if (guard && c->guard100) {
        c->blocks104++;
        return 1;
    }
    c->life54 -= (float)dmg;
    sub_000253D0(2, dmg);
    if (c->life54 > 0.0f) {
        if (!(hit & 1)) {
            if (!guard)
                return 1;
            if (!c->counter8C)
                return 1;
        }
        sub_000F3B00(o, 4);
        odd = aab_Rand() % 2;
        if (odd)
            aab_Effect494D0(0x1f1, sub_0001D0F0(o, 0x11) + 0x1c, 0);
        else
            aab_Effect494D0(0x1f2, m1_JointB1D0F0(o, 0x11) + 0x1c, 0);
        sub_000F3BB0(o, 2, 0.5f);
        if (hit & 8) {
            n = c->blocks104 - 1;
            if (n < 0)
                n = 0;
            else if (n > 5)
                n = 5;
            c->shakeC8 = m1_blockShake318A18[n] * 1.8f;
            c->shakeCC = m1_blockShake318A18[n];
            return 1;
        }
        c->shakeC8 = 1.8f;
        c->shakeCC = 1.0f;
        return 1;
    }
    sub_000E63A0(6);
    if ((hit & 1) || guard)
        t = 8.0f;
    else if (hit & 2)
        t = 6.5f;
    else
        t = 0.0f;
    sub_000F3B70(o, 3);
    sub_000F3BB0(o, 1, t);
    sub_000F3B00(o, 0xd);
    rbg_GroupAnim0F3DA0(o, 0x1a, 0, 0);
    if (!o)
        for (;;)
            ;
    sub_000F3D10(o, sub_0001D960(o, 5), 0x17);
    r2b_PlayHint(0);
    sub_000E0EA0(0);
    sub_000E8690(0, 0);
    m1_MenuSlide0E8920(0, 0);
    c->shakeC8 = 3.0f;
    c->shakeCC = 3.0f;
    r2_Comp5FreeD4(o);
    r2_Comp5ReleaseD8(o);
    aab_Effect494D0(0x1ec, o->pos60, 1);
    r2d_StageStreamStop(c->cam64);
    c->timeE0 = 0.0f;
    return 1;
}
