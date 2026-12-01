/* Area m1, file 408: turn toward the target, then pick the next state. Names inferred. */
#include "m1_enemy.h"
#include "m1_game.h"
#include "m1_motion.h"

/* 0x183C40 takes the actor in ESI and returns the signed angle to its target in XMM0;
   written as an ordinary call. */
float   sub_00183C40(M1Actor *o);
uint8_t sub_001AEE90(M1MotionRig *rig, int k);
extern float m1_turnMax32BC9C;
extern float m1_turnMax32BCA0;

/* 0x183E80: turn toward the target by at most m1_turnMax32BC9C; then state 4 when the
   game asks for it, else state 1 when +0x32C is clear. */
void m1_TurnPick183E80(M1Actor *o, M1EnemyAi *e)
{
    int k = 0;
    float a = sub_00183C40(o);
    float lim = m1_turnMax32BC9C;
    if (a > lim)
        a = lim;
    if (-lim > a)
        a = -lim;
    o->yaw += a;
    if (!sub_000E0770()->f32C)
        k = 1;
    if (acb_Get3F0A7C() == 4) {
        m1_AiGoto113040(o, e, 4);
        return;
    }
    if (k)
        m1_AiGoto113040(o, e, k);
}

/* 0x183F10: the same with m1_turnMax32BCA0, picking state 1 when a rig-driven motion reports
   bit 2 and state 2 when +0x32C is set. */
void m1_TurnPickB183F10(M1Actor *o, M1EnemyAi *e)
{
    int k = 0;
    float a = sub_00183C40(o);
    float lim = m1_turnMax32BCA0;
    M1MotionCtl *m;
    if (a > lim)
        a = lim;
    if (-lim > a)
        a = -lim;
    m = (M1MotionCtl *)o->anim;
    o->yaw += a;
    if (m->kind == 2 && (sub_001AEE90(m->rig, 0) & 2))
        k = 1;
    if (sub_000E0770()->f32C)
        k = 2;
    if (acb_Get3F0A7C() == 4) {
        m1_AiGoto113040(o, e, 4);
        return;
    }
    if (k)
        m1_AiGoto113040(o, e, k);
}
