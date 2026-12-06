/* Area m1, file 533: turret-style enemy volley step (0x111280). Names inferred. */
#include <stdint.h>
#include <xmmintrin.h>
#include "m1_enemy.h"

/* Animation record the actor's anim pointer refers to here. */
typedef struct M1Anim533 {
    uint8_t  unk00[0x08];
    int32_t  move;          /* +0x08 current move */
    uint8_t  unk0C[0x14 - 0x0C];
    void    *clip;          /* +0x14 */
} M1Anim533;

/* 16-byte vector; 0x34CF0 takes it by value as four dwords. */
typedef union M1Vec533 { float v[4]; int32_t raw[4]; } M1Vec533;

extern const float m1_volleyEnd2792E0[];

__m128 sub_0010A140(M1Actor *o, const float *p);   /* regargs: o=ESI p=EAX; signed yaw to p in XMM0 */
void  sub_0010FD50(M1Actor *o);                    /* regargs: o=EAX */
void  m1_CamAbsAxis10F130(float *out, M1Actor *o); /* regargs: out=ESI o=EDI */
void  rbg_GroupAnim0F3DA0(M1Actor *o, int move, int a, int b);
uint32_t sub_001AEE90(void *clip, int k);
uint8_t *sub_0001D0F0(M1Actor *o, int part);
void *sub_000ED630(int a, int b, const float *pos, const float *rot, int i);
void *sub_00036750b(M1Actor *o, int k);
void  sub_00034CF0(void *h, int32_t x, int32_t y, int32_t z, int32_t w);   /* vector by value */

/* 0x00111280: per-move step. Move 0 hands over to 0x10FD50 after 0.6 s; move 0x27 plays
   move 0x23 once the clip flags bit 2; moves 0x23/0x28 fire a shot every 10 hold units and,
   when the volley time is up, either stop (3 shots) or pick a random turn towards the
   player (move 3 right / 4 left); moves 3/4 turn by at most 3 degrees a step and wrap the
   yaw into [-pi, pi], switching to move 0x23 once the turn is done. (regargs: none) */
void m1_TurretStep111280(M1Actor *o, M1EnemyAi *ai)
{
    M1Anim533 *an = (M1Anim533 *)o->anim;
    M1Vec533 v;
    float d, y;

    switch (an->move) {
    case 0x27:
        if (sub_001AEE90(an->clip, 0) & 2) {
            rbg_GroupAnim0F3DA0(o, 0x23, 0, 0);
            ai->holdTime = 0.0f;
        }
        return;
    case 0x23:
    case 0x28:
        if (ai->holdTime >= ai->shotWait) {
            sub_000ED630(5, 0x15, (float *)(sub_0001D0F0(o, 0x15) + 0x70), &o->pitch, 0);
            ai->shotWait = 10.0f;
            ai->shots++;
            m1_CamAbsAxis10F130(v.v, o);
            sub_00034CF0(sub_00036750b(o, 5), v.raw[0], v.raw[1], v.raw[2], v.raw[3]);
        }
        if (ai->holdTime >= ai->volleyEnd) {
            ai->holdTime = 0.0f;
            if (ai->shots >= 3) {
                rbg_GroupAnim0F3DA0(o, 0, 0, 0);
                return;
            }
            if (_mm_cvtss_f32(sub_0010A140(o, g_playerObj->pos)) >= 0.0f) {
                ai->turnLeft = ((float)sub_001C7EE1() * 6.1037019e-05f - 1.0f) * 0.2617994f + 0.78539819f;
                rbg_GroupAnim0F3DA0(o, 3, 0, 0);
            } else {
                ai->turnLeft = (((float)sub_001C7EE1() * 6.1037019e-05f - 1.0f) * 0.2617994f + 0.78539819f) * -1.0f;
                rbg_GroupAnim0F3DA0(o, 4, 0, 0);
            }
        }
        return;
    case 3:
    case 4:
        d = ai->turnLeft;
        if (d >= -0.05235988f && 0.05235988f >= d) {
            rbg_GroupAnim0F3DA0(o, 0x23, 0, 0);
            ai->holdTime = 0.0f;
            ai->shotWait = 0.2f;
            ai->volleyEnd = m1_volleyEnd2792E0[ai->shots];
            return;
        }
        rbg_GroupAnim0F3DA0(o, d >= 0.0f ? 3 : 4, 0, 0);
        if (d >= 0.05235988f) d = 0.05235988f;
        else if (!(-0.05235988f < d)) d = -0.05235988f;
        ai->turnLeft -= d;
        o->yaw += d;
        if (o->yaw > 3.1415927f) {
            y = o->yaw;
            do y -= 6.2831855f; while (y > 3.1415927f);
            o->yaw = y;
        }
        if (-3.1415927f > o->yaw) {
            y = o->yaw;
            do y += 6.2831855f; while (-3.1415927f > y);
            o->yaw = y;
        }
        return;
    case 0:
        if (ai->holdTime >= 0.6f) sub_0010FD50(o);
        return;
    }
}
