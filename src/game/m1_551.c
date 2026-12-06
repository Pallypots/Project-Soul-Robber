/* Area m1, file 551: enemy knock-back away from the player. Names inferred. */
#include "m1_enemy.h"
#include "m1_enemy1.h"

extern float m1_fps42C964;
void  r4e_VecSub4(float *d, const float *a, const float *b);
void  r4e_VecNormalize3(float *d, const float *s);
void  r4e_VecScale4(float *d, const float *s, float k);
void  r4e_VecCross3(float *d, const float *a, const float *b);
float aac_Dot3(const float *a, const float *b);
float m1_Sqrtf1A3F50(float x);
float sub_001A3ED0(float a);                                /* cos */
void  sub_000F5D40(void *d, const void *s);                 /* 16-byte copy */
int   b4c_Enter1456E0(M1Actor *o, M1EnemyAi *e, int s, int unused);
void  b4c_MotionSet156180(M1Enemy1State *m, float a, float b, float c, float t);
void *a3b_Fwd130(M1Actor *o, int a);

/* 0x1518B0: knocked away from the player. The away direction is tipped up to at least
   -cos 15 and its horizontal length and height, times 200 per frame, set the motion; facing
   away (or exactly side-on) enters state 0x37 and turns the body away, else state 0x34 with
   the motion reversed and the body facing the player. The body is stood upright, the start
   position kept, and queued reactions start their spins (0x400000: spin 10; 8: spin 7;
   0x10: effect 4, sound 0x130, spin 8 at the frame rate and, for a guard, spin 4). */
void m1_AiKnockAway1518B0(M1Actor *o, M1EnemyAi *e)
{
    M1Enemy1State *st = (M1Enemy1State *)e->st;
    float dot;
    float d[4];
    float f[4];
    float dy, len, k, fps;
    float *b;
    M1Spin *sp;
    r4e_VecSub4(d, o->pos, ((M1Actor *)g_playerObj)->pos);
    r4e_VecNormalize3(d, d);
    if (-sub_001A3ED0(15.0f) > d[1]) {
        d[1] = -sub_001A3ED0(15.0f);
        r4e_VecNormalize3(d, d);
    }
    dy = d[1];
    len = m1_Sqrtf1A3F50(d[2] * d[2] + d[0] * d[0]);
    k = m1_frameRate42C85C * 200.0f;
    dy = k * dy;
    len = k * len;
    r4e_VecSub4(d, o->pos, ((M1Actor *)g_playerObj)->pos);
    d[1] = 0.0f;
    r4e_VecNormalize3(d, d);
    r4e_VecScale4(f, o->basis->fwd, -1.0f);
    f[1] = 0.0f;
    r4e_VecNormalize3(f, f);
    dot = aac_Dot3(f, d);
    if (dot == 0.0f)
        r4e_VecScale4(d, f, -1.0f);
    if (dot > 0.0f) {
        b4c_Enter1456E0(o, e, 0x37, 0);
        b4c_MotionSet156180(st, len, dy, 0.0f, m1_frameTime42C858 * 0.003f);
        r4e_VecScale4(o->basis->fwd, d, -1.0f);
    } else {
        b4c_Enter1456E0(o, e, 0x34, 0);
        b4c_MotionSet156180(st, 0.0f - len, dy, 0.0f, m1_frameTime42C858 * 0.003f);
        sub_000F5D40(o->basis->fwd, d);
    }
    o->basis->up[3] = 0.0f;
    o->basis->up[2] = 0.0f;
    o->basis->up[0] = 0.0f;
    o->basis->up[1] = 1.0f;
    b = o->basis->side;
    r4e_VecCross3(b, b + 4, b + 8);
    o->bodyFlags |= 4;
    e->ctlFlags &= ~0x70u;
    st->moveFlags |= 3;
    sub_000F5D40(st->knockPos, o->pos);
    if (st->evFlags & 0x400000) {
        st->evFlags &= ~0x400000u;
        o->bodyFlags |= 4;
        sp = m1_Quest113400(e, 10);
        sp->a = 0.0833333358f;
        sp->b = 0.0f;
        sp->c = 0.0f;
        sp->d = 0.0f;
    }
    if (st->evFlags & 8) {
        st->evFlags &= ~8u;
        sp = m1_Quest113400(e, 7);
        sp->a = 0.3f;
        sp->b = 0.0f;
        sp->c = 0.0f;
        if (sp->mode)
            sp->mode = 2;
    }
    if (!(st->evFlags & 0x10))
        return;
    a3b_Fwd130(o, 4);
    sub_000494D0(0x130, o->pos, 0);
    o->bodyFlags |= 5;
    e->ctlFlags &= 0xFEFFFF8Fu;
    fps = m1_fps42C964;
    sp = m1_Quest113400(e, 8);
    if (fps != -1.0f)
        sp->a = fps;
    sp->b = 0.0f;
    sp->c = 0.0f;
    sp->d = 0.0f;
    if (sp->mode)
        sp->mode = 2;
    if (!(e->aiFlagByte[0] & 1))
        return;
    sp = m1_Quest113400(e, 4);
    sp->a = 20.0f;
    sp->b = 2.0f;
    sp->c = 0.0f;
    sp->d = 0.0f;
    if (sp->mode)
        sp->mode = 2;
}

/* Rig-side state of the 0x158F30 variant: motion values written in place, reaction flags at
   +0x40 and the knock start position at +0x74. */
typedef struct M1Rig551 {
    uint32_t moveFlags;        /* +0x00 */
    uint8_t  unk04[0xC - 4];
    float    rate;             /* +0x0C */
    float    t10;              /* +0x10 */
    uint8_t  unk14[0x24 - 0x14];
    float    m24, dy, len, m30; /* +0x24 */
    uint8_t  unk34[0x40 - 0x34];
    uint32_t evFlags;          /* +0x40 */
    uint8_t  unk44[0x74 - 0x44];
    float    knockPos[4];      /* +0x74 */
} M1Rig551;

/* 0x158F30: rig variant of 0x1518B0. Same away direction and motion, written straight into
   the rig (rate 0.005 per frame); facing away enters 0x37 with the length reversed, else 0x34.
   Queued reactions: 8 spin 6, 0x80000 spin 9 at 1/12, 0x10 effect 4, sound 0x130, spin 7 at
   the frame rate and, for a guard, spin 5. */
void m1_AiKnockAwayRig158F30(M1Actor *o, M1EnemyAi *e)
{
    M1Rig551 *st = (M1Rig551 *)e->st;
    float dot;
    float d[4];
    float f[4];
    float dy, len, k, fps;
    float *b;
    M1Spin *sp;
    r4e_VecSub4(d, o->pos, ((M1Actor *)g_playerObj)->pos);
    r4e_VecNormalize3(d, d);
    if (-sub_001A3ED0(15.0f) > d[1]) {
        d[1] = -sub_001A3ED0(15.0f);
        r4e_VecNormalize3(d, d);
    }
    dy = d[1];
    len = m1_Sqrtf1A3F50(d[2] * d[2] + d[0] * d[0]);
    k = m1_frameRate42C85C * 200.0f;
    dy = k * dy;
    len = k * len;
    r4e_VecSub4(d, o->pos, ((M1Actor *)g_playerObj)->pos);
    d[1] = 0.0f;
    r4e_VecNormalize3(d, d);
    r4e_VecScale4(f, o->basis->fwd, -1.0f);
    f[1] = 0.0f;
    r4e_VecNormalize3(f, f);
    dot = aac_Dot3(f, d);
    if (dot == 0.0f)
        r4e_VecScale4(d, f, -1.0f);
    if (dot > 0.0f) {
        b4c_Enter1456E0(o, e, 0x37, 0);
        st->len = 0.0f - len;
        st->dy = dy;
        st->m24 = 0.0f;
        st->m30 = 1.0f;
        st->t10 = 0.0f;
        st->rate = m1_frameTime42C858 * 0.005f;
        r4e_VecScale4(o->basis->fwd, d, -1.0f);
    } else {
        b4c_Enter1456E0(o, e, 0x34, 0);
        st->len = len;
        st->dy = dy;
        st->m24 = 0.0f;
        st->m30 = 1.0f;
        st->t10 = 0.0f;
        st->rate = m1_frameTime42C858 * 0.005f;
        sub_000F5D40(o->basis->fwd, d);
    }
    o->basis->up[3] = 0.0f;
    o->basis->up[2] = 0.0f;
    o->basis->up[0] = 0.0f;
    o->basis->up[1] = 1.0f;
    b = o->basis->side;
    r4e_VecCross3(b, b + 4, b + 8);
    o->bodyFlags |= 4;
    e->ctlFlags &= ~0x70u;
    st->moveFlags |= 3;
    sub_000F5D40(st->knockPos, o->pos);
    if (st->evFlags & 8) {
        st->evFlags &= ~8u;
        sp = m1_Quest113400(e, 6);
        sp->a = 0.3f;
        sp->b = 0.0f;
        sp->c = 0.0f;
        if (sp->mode)
            sp->mode = 2;
    }
    if (st->evFlags & 0x80000) {
        st->evFlags &= ~0x80000u;
        o->bodyFlags |= 4;
        sp = m1_Quest113400(e, 9);
        sp->a = 0.0833333358f;
        sp->b = 0.0f;
        sp->c = 0.0f;
        sp->d = 0.0f;
    }
    if (!(st->evFlags & 0x10))
        return;
    a3b_Fwd130(o, 4);
    sub_000494D0(0x130, o->pos, 0);
    o->bodyFlags |= 0xD;
    e->ctlFlags &= 0xFEFFFF8Fu;
    fps = m1_fps42C964;
    sp = m1_Quest113400(e, 7);
    if (fps != -1.0f)
        sp->a = fps;
    sp->b = 0.0f;
    sp->c = 0.0f;
    sp->d = 0.0f;
    if (sp->mode)
        sp->mode = 2;
    if (!(e->aiFlagByte[0] & 1))
        return;
    sp = m1_Quest113400(e, 5);
    sp->a = 0.5f;
    sp->b = 2.0f;
    sp->c = 0.0f;
    sp->d = 0.0f;
    if (sp->mode)
        sp->mode = 2;
}
