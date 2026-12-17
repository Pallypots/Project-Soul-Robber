/* Area m1, file 747: first enemy type, guard check and drop attack. Names inferred.
   Types come from m1_enemy.h / m1_enemy1.h. */
#include <stdint.h>
#include "m1_enemy.h"
#include "m1_enemy1.h"

float sub_001B2770(const float *a, const float *b);         /* distance */
int   sub_0011EDE0(int idx, M1Actor *o);                    /* regargs: idx=EAX o=EBX */
void  sub_0011F2B0(M1Actor *o, int k, M1EnemyAi *e);        /* regargs: o=EDI k=EBX */

/* 0x00126090 (both callees take registers, written as parameters): flag 0x8000, or no
   flag 0x10000000 and condition list 0 passing, goes to move 0x11; otherwise the player
   within 60 units goes to move 1. */
void m1_GuardCheck126090(M1Actor *o, M1EnemyAi *e)
{
    uint32_t f = ((M1Enemy1State *)e->st)->aiFlags;
    volatile int r;

    r = (int16_t)f < 0 || (!(f & 0x10000000) && sub_0011EDE0(0, o));
    if (r) {
        sub_0011F2B0(o, 0x11, e);
        return;
    }
    if (60.0f >= sub_001B2770(o->pos, g_playerObj->pos))
        sub_0011F2B0(o, 1, e);
}


extern float m1_fps42C964;                                   /* 0x0042C964 frames per second */
void  sub_000F5D40(float *d, const float *s);
void  sub_001ADC60(float *d, const float *a, const float *b, float t);
float sub_001A3F30(float x);                                 /* fabs */
void  r2_BodySetMotionI(M1EnemyAi *e, int32_t a, int32_t b, int32_t c, float t);   /* 0x11F480 regargs: e=EAX */
void  m1_E1Aim11F4F0(M1EnemyAi *e, float angle, float dist); /* regargs: e=EAX angle=XMM0 */
void  sub_0011FA60(M1EnemyAi *e, int k, float t);            /* regargs: e=EAX k=EBX */
void  sub_00147710f(M1EnemyAi *e, int k, float a, float b, float c, int d);   /* 0x147710 regargs: e=ECX k=EAX */

/* 0x126EF0: drop attack of the first enemy type. Flag 0x8000, or (unless flag 0x10000000)
   condition lists 0-2, hand over to move 0x11; flag 0x1000 jumps a phase under 20 to 30.
   Phases: 0 drop onto the target (lerp, 1 at most), then 10 once the animation ends; 10
   arm a 1 s wait; 11 when it has run out and the player is within 20 units (also in
   height) go to 20; 20 start the attack (state 0x28, motion, speeds, aim, nodes 1 and 2
   towards the player); 21 hit at frame 5, move 1 when the animation ends; 30 recoil (state
   0x24); 31 when it ends, move 0x15 if the target is a held body (kind 0xD), else 1. */
void m1_E1Drop126EF0(M1Actor *o, M1EnemyAi *e) {
    M1Enemy1State *s = (M1Enemy1State *)e->st;
    M1Enemy1State *t;
    float v[4], d, h;
    uint32_t f;
    int k;
    {
        volatile int r;
        f = s->aiFlags;
        r = (int16_t)f < 0 ||
            (!(f & 0x10000000) &&
             (sub_0011EDE0(0, o) || sub_0011EDE0(1, o) || sub_0011EDE0(2, o)));
        if (r) {
            sub_0011F2B0(o, 0x11, e);
            return;
        }
    }
    if (s->aiFlags & 0x1000) {
        volatile int32_t ph = e->phase;   /* two signed tests, not one unsigned range check */
        if (ph >= 0 && ph < 0x14)
            e->phase = 0x1E;
    }
    switch (e->phase) {
    case 0:
        sub_000F5D40(v, e->target->pos);
        v[1] = v[1] - 10.0f;
        sub_001ADC60(o->pos, v, o->pos, s->dropT);
        s->dropT = s->dropRate + s->dropT;
        if (s->dropT > 1.0f)
            s->dropT = 1.0f;
        if (!sub_000833E0(o->anim))
            return;
        e->phase = 10;
        return;
    case 10:
        e->timer = 1.0f;
        e->phase = 11;
        return;
    case 11:
        if (!(0.0f >= e->timer))
            return;
        d = sub_001B2770(o->pos, g_playerObj->pos);
        h = sub_001A3F30(o->pos[1] - g_playerObj->pos[1]);
        if (!(20.0f >= d))
            return;
        if (!(20.0f >= h))
            return;
        e->phase = 0x14;
        return;
    case 20:
        m1_AiSetState1456E0(o, e, 0x28, 0);
        r2_BodySetMotionI(e, 0, 0, 0, m1_frameTime42C858 * 0.0333333351f);
        t = (M1Enemy1State *)e->st;
        t->moveSpeed = -10.0f;
        t->turnSpeed = m1_frameRate42C85C * 10.0f;
        t->aiFlags |= 1;
        m1_E1Aim11F4F0(e, 6.28318548f / (m1_fps42C964 * 4.0f), 2.5f);
        sub_0011FA60(e, 1, m1_frameTime42C858 * 0.00800000038f);
        s->aiFlags &= ~0x40000000u;
        e->target = g_playerObj;
        e->targetKind = 1;
        sub_00036750(o, 5);
        s->aiFlags |= 0x800;
        e->target = g_playerObj;
        e->targetKind = 1;
        sub_00147710f(e, 1, 0.087266468f, -0.087266468f, m1_frameTime42C858 * 0.104719758f, 0);
        sub_00147710f(e, 2, 5.0f, 0.0f, 1.0f, 0);
        e->phase++;
        return;
    case 21:
        if (sub_00145780(o, 5.0f))
            sub_00113480(e, 1);
        if (!sub_000833E0(o->anim))
            return;
        sub_0011F2B0(o, 1, e);
        return;
    case 30:
        m1_AiSetState1456E0(o, e, 0x24, 0);
        sub_00113480(e, 1);
        sub_00113480(e, 2);
        e->phase++;
        return;
    case 31:
        if (!sub_000833E0(o->anim))
            return;
        k = 1;
        if (e->targetKind == 1 && (e->target->drawFlags & 1) && e->target->kind == 0xD)
            k = 0x15;
        sub_0011F2B0(o, k, e);
        return;
    }
}
