/* Area m1, file 745: second enemy type, launched landing (0x163650). Names inferred.
   Types come from m1_enemy.h. */
#include <xmmintrin.h>
#include "m1_enemy.h"

float sub_001B2730(const float *a, const float *b);         /* distance */

/* 0x163650: launched into the air. A grabbed enemy only runs the grab update. Phases:
   wait for the animation; set the flying state (0x35 after 0x34, 0x39 after 0x37... see
   below); wait until it touches something or is 40 units from the launch point, then zero
   the speeds; set the landing state; wait; then leave into 0 (dead), 0x18 (stand-up
   trigger), 0x1A (angry dash ready), state 9 or 2 (flag 0x10000, picked by flag 1), else 6.
   During the first three phases the side speeds bleed off by 5% per frame unit. */
void m1_AiLaunchLand163650(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    uint32_t f, g;
    volatile int k;
    if (s->flags & M1ES_GRABBED) {
        sub_00185540(o);
        sub_000ED780(o);
        return;
    }
    switch (e->phase) {
    case 0:
    case 3:
    case 5:
        if (!sub_000833E0(o->anim))
            break;
        e->phase++;
        break;
    case 1:
        if (e->animId == 0x34)
            k = 0x35;
        else if (e->animId == 0x37)
            k = 0x38;
        else
            for (;;);
        goto set;
    case 4:
        if (e->animId == 0x35)
            k = 0x36;
        else if (e->animId == 0x38)
            k = 0x39;
        else
            for (;;);
    set:
        m1_AiSetState1456E0(o, e, k, 0);
        e->phase++;
        break;
    case 2:
        if (!(o->contact & 0x1E) && !(sub_001B2730(o->pos, s->launchPos) >= 40.0f))
            break;
        M1_ZERO_SPEEDS(s);
        e->phase++;
        break;
    case 6:
        if (s->flags & M1ES_DEAD) {
            M1_STANDUP2_EXIT(0);
            return;
        }
        if (sub_00156040()) {
            M1_STANDUP2_EXIT(0x18);
            return;
        }
        g = e->aiFlags;
        if (g & 0x10000) {
            if (s->flags & M1ES_ANGRY_READY) {
                s->dashSpeed = 0.0f;
                M1_STANDUP2_EXIT(0x1A);
                return;
            }
            if (g & 1) {
                sub_0015A270(o, 9);
                return;
            }
            M1_STANDUP2_EXIT(2);
            return;
        }
        M1_STANDUP2_EXIT(6);
        return;
    }
    if (e->phase <= 2) {
        s->vel[0] = (1.0f - m1_frameTime42C858 * 0.05f) * s->vel[0];
        s->vel[2] = (1.0f - m1_frameTime42C858 * 0.05f) * s->vel[2];
    }
}


int   rfl_FacingInRange(M1Actor *o, float x, float z, float lo, float hi);
int   m1_AiGoto113040b(M1Actor *o, M1EnemyAi *e, int st);
void  m1_SndStop048250b(int h);
void  m1_SndStop048250c(int h);

/* 0x15FAA0: turn-to-face check. Phase 0: when the timer has run out, or the enemy is
   flagged 0x100, go to phase 1; once the target is within 15 degrees either leave into
   0x22 (flag 0x10000) or go to phase 10. Phase 1: leave into 5 or 2 (flag 0x10000, picked
   by flag 1), else 1. Phase 10: set state 5. Phase 11: follow the player's reach; when the
   animation ends leave into 0x18 (stand-up trigger) or 0x22. */
void m1_AiFaceCheck15FAA0(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s;
    uint32_t f, g;
    switch (e->phase) {
    case 0:
        if (e->timer <= 0.0f || (e->st->flags & 0x100)) {
            e->phase = 1;
            return;
        }
        if (!rfl_FacingInRange(o, e->target->pos[0], e->target->pos[2], -0.2617994f, 0.2617994f))
            return;
        if (!(e->aiFlagByte[2] & 1)) {
            e->phase = 10;
            return;
        }
        M1_STANDUP2_EXIT_SND(0x22);
        return;
    case 1:
        g = e->aiFlags;
        if (g & 0x10000) {
            if (g & 1) {
                M1_STANDUP2_EXIT(5);
                return;
            }
            M1_STANDUP2_EXIT(2);
            return;
        }
        M1_STANDUP2_EXIT(1);
        return;
    case 10:
        m1_AiSetState1456E0(o, e, 5, 0);
        e->phase++;
        return;
    case 11:
        if (sub_00145780(o, 14.0f))
            sub_00113190(o, e, 1);
        if (!sub_000833E0(o->anim))
            return;
        if (sub_00156040()) {
            M1_STANDUP2_EXIT(0x18);
            return;
        }
#define m1_AiGoto113040 m1_AiGoto113040b
        M1_STANDUP2_EXIT_SND(0x22);
#undef m1_AiGoto113040
        return;
    }
}

int   r3_CheckConds1558F0(int table, void *a, void *b);      /* regargs: table=EAX a=EBX b=EDI */

/* x * 2.0f kept as a multiply by the loaded constant (cl would turn it into an add). */
#define M1_MUL2(x) _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(x), _mm_set_ss(2.0f)))

/* 0x15D930: wake from a sleep pose. Any of condition lists 0-2 passing sends the enemy to
   reaction 0x18. Phase 0: when the animation ends pick phase 20 (3 in 4) or 10. Phases 10
   and 20 set state 0x21, zero the speeds with a small backward push and start a slow
   wobble (phase 20 also a second spin channel). Phase 11 leaves into 0x11 once the player
   is within 15 units. Phase 21: follow the player's reach; when the animation ends leave
   into 0x18 (stand-up trigger), 0xF (control flag 0x100: wake timer 3, landing distance
   +10 kept within 0..200), reaction 9 (sleeping kind 3) or 0xD (random wake timer). */
void m1_AiWake15D930(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    uint32_t f;
    float v;
    {
        volatile int r;
        r = r3_CheckConds1558F0(0, o, e) || r3_CheckConds1558F0(1, o, e) ||
            r3_CheckConds1558F0(2, o, e);
        if (r) {
            sub_0015A270(o, 0x18);
            return;
        }
    }
    switch (e->phase) {
    case 0:
        if (!sub_000833E0(o->anim))
            return;
        e->phase = ((sub_001C7EE1() & 3) ? 10 : 0) + 10;
        return;
    case 10:
        m1_AiSetState1456E0(o, e, 0x21, 0);
        s->fall = m1_frameTime42C858 * 0.005f;
        s->vel[2] = 0.0f - M1_MUL2(m1_frameRate42C85C * 20.0f);
        s->vel[1] = 0.0f;
        s->vel[0] = 0.0f;
        s->velScale = 1.0f;
        s->f10 = 0.0f;
        sub_00147710(e, 1, 0.087266468f, -0.087266468f, M1_MUL2(m1_frameTime42C858 * 0.017453292f), 0);
        e->phase++;
        return;
    case 11:
        if (!sub_00145780(o, 15.0f))
            return;
        M1_STANDUP2_EXIT(0x11);
        return;
    case 20:
        m1_AiSetState1456E0(o, e, 0x21, 0);
        s->fall = m1_frameTime42C858 * 0.005f;
        s->vel[2] = 0.0f - M1_MUL2(m1_frameRate42C85C * 20.0f);
        s->vel[1] = 0.0f;
        s->vel[0] = 0.0f;
        s->velScale = 1.0f;
        s->f10 = 0.0f;
        sub_00147710(e, 1, 0.087266468f, -0.087266468f, M1_MUL2(m1_frameTime42C858 * 0.017453292f), 0);
        sub_00147710(e, 3, 1.0f, 0.0f, 0.0f, 0);
        e->phase++;
        return;
    case 21:
        if (sub_00145780(o, 15.0f))
            sub_00113480(e, 1);
        if (sub_00145780(o, 17.5f))
            sub_00036750(o, 2);
        if (!sub_000833E0(o->anim))
            return;
        if (sub_00156040()) {
            M1_STANDUP2_EXIT(0x18);
            return;
        }
        if (e->ctlFlags & 0x100) {
            m1_gF3F7504 = 3.0f;
            v = e->st->landDist + 10.0f;
            e->st->landDist = v;
            if (v < 0.0f)
                e->st->landDist = 0.0f;
            else if (v > 200.0f)
                e->st->landDist = 200.0f;
            M1_STANDUP2_EXIT(0xF);
            return;
        }
        m1_gF3F7504 = (float)sub_001C7EE1() * 3.0518509e-05f + 1.0f;
        if (sub_00185420(o) == 3) {
            sub_0015A270(o, 9);
            return;
        }
        M1_STANDUP2_EXIT_SND(0xD);
        return;
    }
}

extern M1Actor *aab_player;
float r4_DistanceXZ(const float *a, const float *b);

/* 0x15E5D0: guard pose. Any of condition lists 0-2 passing sends the enemy to reaction
   0x18. Phase 0: count the dash wait down (not below 0) and leave into 0x1B when it has
   run out. Phase 10: when the timer has run out leave into 0x11; otherwise, unless the
   player is between 35 and 75 units away (XZ), leave into 0x13 / 0x12 (by flag 1) or
   0x11 with equal chance. */
void m1_AiGuard15E5D0(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    uint32_t f;
    float d;
    {
        volatile int r;
        r = r3_CheckConds1558F0(0, o, e) || r3_CheckConds1558F0(1, o, e) ||
            r3_CheckConds1558F0(2, o, e);
        if (r) {
            sub_0015A270(o, 0x18);
            return;
        }
    }
    if (e->phase != 0) {
    if (e->phase != 10)
        return;
    if (e->timer <= 0.0f) {
        M1_STANDUP2_EXIT(0x11);
        return;
    }
    d = r4_DistanceXZ(o->pos, aab_player->pos);
    if (d > 35.0f && d < 75.0f)
        return;
    if (sub_001C7EE1() & 1) {
        if (e->aiFlags & 1) {
            M1_STANDUP2_EXIT(0x13);
            return;
        }
        M1_STANDUP2_EXIT(0x12);
        return;
    }
#define m1_AiGoto113040 m1_AiGoto113040b
    M1_STANDUP2_EXIT(0x11);
#undef m1_AiGoto113040
    return;
    }
    s->dashSpeed -= m1_frameTime42C858;
    if (s->dashSpeed < 0.0f)
        s->dashSpeed = 0.0f;
    if (s->dashSpeed > 0.0f)
        return;
    M1_STANDUP2_EXIT(0x1B);
    return;
}

/* 0x15EF10: down on the ground. Condition lists pick a reaction first (0-2: 0x18, 0x1D:
   0x24, 6 or 0x13: 0x15, 0x12: 0x14, 8: 0x12, 9: 0x13). Otherwise the down timer counts
   down (kept within 0..900); when it has run out leave into 0x13 / 0x12 (by flag 1) if
   the player is within 30 units (XZ), else 5 (flag 1) or 4. */
void m1_AiDown15EF10(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    uint32_t f;
    float v;
    {
        volatile int r18;
        r18 = r3_CheckConds1558F0(0, o, e) || r3_CheckConds1558F0(1, o, e) ||
              r3_CheckConds1558F0(2, o, e);
        if (!r18) {
        if (r3_CheckConds1558F0(0x1D, o, e)) {
            sub_0015A270(o, 0x24);
            return;
        }
        {
            volatile int r;
            r = r3_CheckConds1558F0(6, o, e) || r3_CheckConds1558F0(0x13, o, e);
            if (r) {
                sub_0015A270(o, 0x15);
                return;
            }
        }
        if (r3_CheckConds1558F0(0x12, o, e)) {
            sub_0015A270(o, 0x14);
            return;
        }
        if (r3_CheckConds1558F0(8, o, e)) {
            sub_0015A270(o, 0x12);
            return;
        }
        if (r3_CheckConds1558F0(9, o, e)) {
            sub_0015A270(o, 0x13);
            return;
        }
        }
        if (r18) {
            sub_0015A270(o, 0x18);
            return;
        }
    }
    v = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(m1_frameTime42C858), _mm_set_ss(-1.0f))) + e->st->downTimer;
    e->st->downTimer = v;
    if (v < 0.0f)
        e->st->downTimer = 0.0f;
    else if (v > 900.0f)
        e->st->downTimer = 900.0f;
    if (!(s->downTimer <= 0.0f))
        return;
    if (!(r4_DistanceXZ(o->pos, aab_player->pos) > 30.0f)) {
        if (e->aiFlags & 1) {
            M1_STANDUP2_EXIT(0x13);
            return;
        }
        M1_STANDUP2_EXIT(0x12);
        return;
    }
    if (e->aiFlags & 1) {
        M1_STANDUP2_EXIT(5);
        return;
    }
    if (!s->helper) {
#define m1_SndStop048250 m1_SndStop048250b
        M1_STANDUP2_EXIT(4);
#undef m1_SndStop048250
        return;
    }
    M1_STANDUP2_EXIT(4);
}

/* 0x160C00: down on the ground (second kind). Condition lists pick a reaction first
   (0-2: 0x18, 8: 0x12, 9: 0x13). Otherwise the down timer counts
   down (kept within 0..900); when it has run out leave into 0x13 / 0x12 (by flag 1) if
   the player is within 30 units (XZ), else 5 (flag 1) or 4. */
void m1_AiDown160C00(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    uint32_t f;
    float v;
    {
        volatile int r18;
        r18 = r3_CheckConds1558F0(0, o, e) || r3_CheckConds1558F0(1, o, e) ||
              r3_CheckConds1558F0(2, o, e);
        if (!r18) {
        if (r3_CheckConds1558F0(8, o, e)) {
            sub_0015A270(o, 0x12);
            return;
        }
        if (r3_CheckConds1558F0(9, o, e)) {
            sub_0015A270(o, 0x13);
            return;
        }
        }
        if (r18) {
            sub_0015A270(o, 0x18);
            return;
        }
    }
    v = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(m1_frameTime42C858), _mm_set_ss(-1.0f))) + e->st->downTimer;
    e->st->downTimer = v;
    if (v < 0.0f)
        e->st->downTimer = 0.0f;
    else if (v > 900.0f)
        e->st->downTimer = 900.0f;
    if (!(s->downTimer <= 0.0f))
        return;
    if (!(r4_DistanceXZ(o->pos, aab_player->pos) > 30.0f)) {
        if (e->aiFlags & 1) {
            M1_STANDUP2_EXIT(0x13);
            return;
        }
        M1_STANDUP2_EXIT(0x12);
        return;
    }
    if (e->aiFlags & 1) {
        M1_STANDUP2_EXIT(5);
        return;
    }
    if (!s->helper) {
#define m1_SndStop048250 m1_SndStop048250b
        M1_STANDUP2_EXIT(4);
#undef m1_SndStop048250
        return;
    }
    M1_STANDUP2_EXIT(4);
}

/* 0x15B090: lying dazed. Condition lists pick a reaction first (0-2: 0x18, 0x1D: 0x24,
   0x1C: 0x21, 0xF: 0xF). Otherwise the landing distance grows by 0.75 per frame unit (kept
   within 0..200). When the down timer has run out the enemy either reacts with 9 (sleeping
   kind 3) or leaves into 0xE; otherwise the timer counts down 1.5 per frame unit while the
   player is over 40 units away (XZ), 5 when nearer (kept within 0..900). */
void m1_AiDazed15B090(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    M1Enemy2State *t;
    uint32_t f;
    float v, d;
    {
        volatile int r18;
        r18 = r3_CheckConds1558F0(0, o, e) || r3_CheckConds1558F0(1, o, e) ||
              r3_CheckConds1558F0(2, o, e);
        if (!r18) {
            if (r3_CheckConds1558F0(0x1D, o, e)) {
                sub_0015A270(o, 0x24);
                return;
            }
            if (r3_CheckConds1558F0(0x1C, o, e)) {
                sub_0015A270(o, 0x21);
                return;
            }
            if (r3_CheckConds1558F0(0xF, o, e)) {
                sub_0015A270(o, 0xF);
                return;
            }
        }
        if (r18) {
            sub_0015A270(o, 0x18);
            return;
        }
    }
    v = m1_frameTime42C858 * 0.75f + e->st->landDist;
    e->st->landDist = v;
    if (v < 0.0f)
        e->st->landDist = 0.0f;
    else if (v > 200.0f)
        e->st->landDist = 200.0f;
    d = r4_DistanceXZ(o->pos, aab_player->pos);
    if (s->downTimer <= 0.0f) {
        if (sub_00185420(o) == 3) {
            sub_0015A270(o, 9);
            return;
        }
        M1_STANDUP2_EXIT_SND(0xE);
        return;
    }
    t = e->st;
    v = (d > 40.0f ? m1_frameTime42C858 * -1.5f : m1_frameTime42C858 * -5.0f) + t->downTimer;
    t->downTimer = v;
    if (v < 0.0f)
        t->downTimer = 0.0f;
    else if (v > 900.0f)
        t->downTimer = 900.0f;
}

/* 0x15C530: thrown and lying. Condition lists pick a reaction first (0-2: 0x18, 0x1D:
   0x24, 9: 0x13, 0x1A: 9, 0x1B: 0x1F, 0x1C: 0x21, 0x11: 0xD, 0x12: 0x14). Otherwise the
   landing distance shrinks per frame unit (kept within 0..200); at 0 leave into 5. */
void m1_AiThrownLie15C530(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    uint32_t f;
    float v;
    {
        volatile int r18;
        r18 = r3_CheckConds1558F0(0, o, e) || r3_CheckConds1558F0(1, o, e) ||
              r3_CheckConds1558F0(2, o, e);
        if (!r18) {
            if (r3_CheckConds1558F0(0x1D, o, e)) {
                sub_0015A270(o, 0x24);
                return;
            }
            if (r3_CheckConds1558F0(9, o, e)) {
                sub_0015A270(o, 0x13);
                return;
            }
            if (r3_CheckConds1558F0(0x1A, o, e)) {
                sub_0015A270(o, 9);
                return;
            }
            if (r3_CheckConds1558F0(0x1B, o, e)) {
                sub_0015A270(o, 0x1F);
                return;
            }
            if (r3_CheckConds1558F0(0x1C, o, e)) {
                sub_0015A270(o, 0x21);
                return;
            }
            if (r3_CheckConds1558F0(0x11, o, e)) {
                sub_0015A270(o, 0xD);
                return;
            }
            if (r3_CheckConds1558F0(0x12, o, e)) {
                sub_0015A270(o, 0x14);
                return;
            }
        }
        if (r18) {
            sub_0015A270(o, 0x18);
            return;
        }
    }
    v = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(m1_frameTime42C858), _mm_set_ss(-0.25f))) + e->st->landDist;
    e->st->landDist = v;
    if (v < 0.0f)
        e->st->landDist = 0.0f;
    else if (v > 200.0f)
        e->st->landDist = 200.0f;
    if (!(s->landDist <= 0.0f))
        return;
    M1_STANDUP2_EXIT(5);
}

/* x * k kept as a multiply by the loaded constant k (cl folds signs and halves). */
#define M1_MULK(x, k) _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(x), _mm_set_ss(k)))

/* 0x15AD80: lying with a helper. Condition lists pick a reaction first (0-2: 0x18, 0x1D:
   0x24, 6 or 0x13: 0x15, 0x1C: 0x21, 0xC: 0xF). The landing distance grows (0.5 with a
   helper, else 0.75 per frame unit; kept within 0..200). When the down timer has run out
   leave into 2; otherwise count it down faster the closer the helper (within 40: 4) or the
   player (within 40: 5 without a helper, 2 with one; within 60: 3) is, else by 1 (kept
   within 0..900). */
void m1_AiLieHelper15AD80(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    M1Enemy2State *t;
    M1Actor *h;
    uint32_t f;
    float v, d, k;
    {
        volatile int r18, r15;
        r18 = r3_CheckConds1558F0(0, o, e) || r3_CheckConds1558F0(1, o, e) ||
              r3_CheckConds1558F0(2, o, e);
        if (!r18) {
            if (r3_CheckConds1558F0(0x1D, o, e)) {
                sub_0015A270(o, 0x24);
                return;
            }
            r15 = r3_CheckConds1558F0(6, o, e);
            if (!r15) {
                if (r3_CheckConds1558F0(0x1C, o, e)) {
                    sub_0015A270(o, 0x21);
                    return;
                }
                r15 = r3_CheckConds1558F0(0x13, o, e);
            }
            if (r15) {
                sub_0015A270(o, 0x15);
                return;
            }
            if (r3_CheckConds1558F0(0xC, o, e)) {
                sub_0015A270(o, 0xF);
                return;
            }
        }
        if (r18) {
            sub_0015A270(o, 0x18);
            return;
        }
    }
    if (s->helper)
        k = m1_frameTime42C858 * 0.5f;
    else
        k = m1_frameTime42C858 * 0.75f;
    v = k + e->st->landDist;
    e->st->landDist = v;
    if (v < 0.0f)
        e->st->landDist = 0.0f;
    else if (v > 200.0f)
        e->st->landDist = 200.0f;
    d = r4_DistanceXZ(o->pos, aab_player->pos);
    if (s->downTimer <= 0.0f) {
        M1_STANDUP2_EXIT(2);
        return;
    }
    h = (M1Actor *)s->helper;
    if (h) {
        if (!(r4_DistanceXZ(o->pos, h->pos) > 40.0f))
            k = M1_MULK(m1_frameTime42C858, -4.0f);
        else if (!(d > 40.0f))
            k = M1_MULK(m1_frameTime42C858, -2.0f);
        else
            k = M1_MULK(m1_frameTime42C858, -1.0f);
    } else if (!(d > 40.0f))
        k = M1_MULK(m1_frameTime42C858, -5.0f);
    else if (!(d > 60.0f))
        k = M1_MULK(m1_frameTime42C858, -3.0f);
    else
        k = M1_MULK(m1_frameTime42C858, -1.0f);
    t = e->st;
    v = k + t->downTimer;
    t->downTimer = v;
    if (v < 0.0f)
        t->downTimer = 0.0f;
    else if (v > 900.0f)
        t->downTimer = 900.0f;
}

/* 0x15C190: thrown and sliding. Condition lists pick a reaction first (0-2: 0x18, 0x1D:
   0x24, 9: 0x13, 0x1A: 9, 0x1B: 0x1F, 0x1C: 0x21, 0x12: 0x14). Flag 0x100 leaves into 0xD.
   Otherwise the landing distance shrinks per frame unit (kept within 0..200); at 0 leave
   into 5, else slide back at a speed that grows with the distance past 100. */
void m1_AiThrownSlide15C190(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    uint32_t f;
    float v;
    {
        volatile int r18;
        r18 = r3_CheckConds1558F0(0, o, e) || r3_CheckConds1558F0(1, o, e) ||
              r3_CheckConds1558F0(2, o, e);
        if (!r18) {
            if (r3_CheckConds1558F0(0x1D, o, e)) {
                sub_0015A270(o, 0x24);
                return;
            }
            if (r3_CheckConds1558F0(9, o, e)) {
                sub_0015A270(o, 0x13);
                return;
            }
            if (r3_CheckConds1558F0(0x1A, o, e)) {
                sub_0015A270(o, 9);
                return;
            }
            if (r3_CheckConds1558F0(0x1B, o, e)) {
                sub_0015A270(o, 0x1F);
                return;
            }
            if (r3_CheckConds1558F0(0x1C, o, e)) {
                sub_0015A270(o, 0x21);
                return;
            }
            if (r3_CheckConds1558F0(0x12, o, e)) {
                sub_0015A270(o, 0x14);
                return;
            }
        }
        if (r18) {
            sub_0015A270(o, 0x18);
            return;
        }
    }
    if (s->flags & 0x100) {
        M1_STANDUP2_EXIT_SND(0xD);
        return;
    }
    v = M1_MULK(m1_frameTime42C858, -0.25f) + e->st->landDist;
    e->st->landDist = v;
    if (v < 0.0f)
        e->st->landDist = 0.0f;
    else if (v > 200.0f)
        e->st->landDist = 200.0f;
    if (s->landDist <= 0.0f) {
        M1_STANDUP2_EXIT(5);
        return;
    }
    v = e->st->landDist - 100.0f;
    if (v < 0.0f)
        v = v * 0.005f;
    else
        v = v * 0.0025f;
    s->vel[2] = 0.0f - M1_MUL2(m1_frameRate42C85C * 25.0f) * (v + 1.0f);
    s->vel[1] = 0.0f;
    s->vel[0] = 0.0f;
    s->velScale = 1.0f;
}

void r3_AddClamped155E30(M1EnemyAi *e, float d);              /* regargs: e=EAX */

/* Inline copy of 0x155E30: add d to the down timer and keep it within 0..900. */
static __forceinline void m1_DownAdd745(M1EnemyAi *e, float d) {
    M1Enemy2State *t = e->st;
    float v = t->downTimer + d;
    t->downTimer = v;
    if (v < 0.0f)
        t->downTimer = 0.0f;
    else if (v > 900.0f)
        t->downTimer = 900.0f;
}

/* 0x15A680: knocked flat. Condition lists 0-2 send the enemy to reaction 0x18. When the
   down timer has run out leave into 6; otherwise count it down: without a helper by 5
   (player within 40 units, XZ) or 2; with one by 4 when the helper is within 30 units,
   else by 3 (player within 30) or 1. */
void m1_AiFlat15A680(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    M1Actor *h;
    uint32_t f;
    {
        volatile int r;
        r = r3_CheckConds1558F0(0, o, e) || r3_CheckConds1558F0(1, o, e) ||
            r3_CheckConds1558F0(2, o, e);
        if (r) {
            sub_0015A270(o, 0x18);
            return;
        }
    }
    if (s->downTimer <= 0.0f) {
        M1_STANDUP2_EXIT(6);
        return;
    }
    h = (M1Actor *)s->helper;
    if (!h) {
        if (!(r4_DistanceXZ(o->pos, aab_player->pos) > 40.0f))
            m1_DownAdd745(e, M1_MULK(m1_frameTime42C858, -5.0f));
        else
            m1_DownAdd745(e, M1_MULK(m1_frameTime42C858, -2.0f));
        return;
    }
    if (!(r4_DistanceXZ(o->pos, h->pos) > 30.0f)) {
        m1_DownAdd745(e, M1_MULK(m1_frameTime42C858, -4.0f));
        return;
    }
    if (!(r4_DistanceXZ(o->pos, aab_player->pos) > 30.0f))
        r3_AddClamped155E30(e, M1_MULK(m1_frameTime42C858, -3.0f));
    else
        r3_AddClamped155E30(e, M1_MULK(m1_frameTime42C858, -1.0f));
}

/* 0x15B850: dazed after a throw. Condition lists pick a reaction first (0-2: 0x18, 0x1D:
   0x24, 9: 0x13, 0x1C: 0x21). Otherwise the down timer counts down (kept within 0..900);
   when it has run out leave into 0x13 if the player is within 30 units (XZ), else 5. */
void m1_AiThrowDazed15B850(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    uint32_t f;
    float v;
    {
        volatile int r18;
        r18 = r3_CheckConds1558F0(0, o, e) || r3_CheckConds1558F0(1, o, e) ||
              r3_CheckConds1558F0(2, o, e);
        if (!r18) {
            if (r3_CheckConds1558F0(0x1D, o, e)) {
                sub_0015A270(o, 0x24);
                return;
            }
            if (r3_CheckConds1558F0(9, o, e)) {
                sub_0015A270(o, 0x13);
                return;
            }
            if (r3_CheckConds1558F0(0x1C, o, e)) {
                sub_0015A270(o, 0x21);
                return;
            }
        }
        if (r18) {
            sub_0015A270(o, 0x18);
            return;
        }
    }
    v = M1_MULK(m1_frameTime42C858, -1.0f) + e->st->downTimer;
    e->st->downTimer = v;
    if (v < 0.0f)
        e->st->downTimer = 0.0f;
    else if (v > 900.0f)
        e->st->downTimer = 900.0f;
    if (!(s->downTimer <= 0.0f))
        return;
    if (!(r4_DistanceXZ(o->pos, aab_player->pos) > 30.0f)) {
        M1_STANDUP2_EXIT(0x13);
        return;
    }
    M1_STANDUP2_EXIT(5);
}

/* 0x1600B0: dizzy. Condition lists pick a reaction first (0-2: 0x18, 0x1D: 0x24, 0x1B:
   0x1F). When the state flag 0x100 is set leave into 5, 2 or 1 by the reaction bits. Then,
   on animation 0x41 near the target or animation 0x40 away from it (40 units with bit 1,
   else 30), leave into 0x23. */
void m1_AiDizzy1600B0(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    uint32_t f;
    float d;
    {
        volatile int r18;
        r18 = r3_CheckConds1558F0(0, o, e) || r3_CheckConds1558F0(1, o, e) ||
              r3_CheckConds1558F0(2, o, e);
        if (!r18) {
            if (r3_CheckConds1558F0(0x1D, o, e)) {
                sub_0015A270(o, 0x24);
                return;
            }
            if (r3_CheckConds1558F0(0x1B, o, e)) {
                sub_0015A270(o, 0x1F);
                return;
            }
        }
        if (r18) {
            sub_0015A270(o, 0x18);
            return;
        }
    }
    if (s->flags & 0x100) {
        if (e->aiFlags & 0x10000) {
            if (e->aiFlags & 1) {
                M1_STANDUP2_EXIT(5);
            } else {
                M1_STANDUP2_EXIT(2);
            }
        } else {
            M1_STANDUP2_EXIT(1);
        }
    }
    d = r4_DistanceXZ(o->pos, e->target->pos);
    if (e->aiFlags & 1) {
        if (e->animId == 0x41 && d <= 40.0f)
            goto leave;
        if (e->animId == 0x40 && d >= 40.0f) {
#define m1_SndStop048250 m1_SndStop048250b
            M1_STANDUP2_EXIT(0x23);
#undef m1_SndStop048250
            return;
        }
    } else {
        if (e->animId == 0x41 && d <= 30.0f) {
#define m1_SndStop048250 m1_SndStop048250c
            M1_STANDUP2_EXIT(0x23);
#undef m1_SndStop048250
            return;
        }
        if (e->animId == 0x40 && d >= 30.0f) {
        leave:
            M1_STANDUP2_EXIT(0x23);
            return;
        }
    }
}

extern float   m1_swoopDir3E12F0[4];     /* 0x003E12F0 */
extern float   m1_swoopBase3E1300[4];    /* 0x003E1300 */
extern int32_t rbh_g3E14EC;              /* 0x003E14EC */
void  sub_001AD7E0(float *d, const float *s);
void  sub_001ADBA0(float *d, const float *s, float k);
void  sub_001ADAF0(float *d, const float *a, const float *b);
void  sub_001ADA60(float *d, const float *a, const float *b);
void  sub_001ADC60(float *d, const float *a, const float *b, float t);
float aac_Dot3(const float *a, const float *b);
void  sub_000F5D40(float *d, const float *s);
void  sub_000F5D40b(float *d, const float *s);    /* same 0x0F5D40; own name stops cl merging the branch tails */
void  rfl_MtxRotateAxis(float *d, const float *s, const float *axis, float ang);
float m1_CurveEval62080(const void *curve, float t);
void  rbi_Curves155E70(M1EnemyAi *e, const float *a, const float *b, float *c);  /* regargs: e=EAX b=EBX c=EDI, a on the stack */

/* Bit 0x8000 tested as the sign of the second byte (the original's test ah,ah / js). */
#define M1_BIT15(x) ((int8_t)((x) >> 8) < 0)

/* Follow the swoop curves: spin about the forward axis (by k per unit of progress) while the
   test allows it, advance the progress (at most 1) and place the body on the curves.
   Returns non-zero when the swoop is complete. */
#define M1_SWOOP_STEP(spinTest, k)                                                   \
    if (spinTest)                                                                    \
        rfl_MtxRotateAxis((float *)o->basis, (float *)o->basis, o->basis->fwd,       \
                          s->stepRate * (k));                                        \
    s->stepTimer = s->stepRate + s->stepTimer;                                       \
    if (s->stepTimer > 1.0f)                                                         \
        s->stepTimer = 1.0f;                                                         \
    o->pos[0] = m1_CurveEval62080(s->curve[0], s->stepTimer);                        \
    o->pos[1] = m1_CurveEval62080(s->curve[1], s->stepTimer);                        \
    o->pos[2] = m1_CurveEval62080(s->curve[2], s->stepTimer)

/* 0x165660: swoop states of the second swooping enemy. Condition lists 0-2 send it to
   reaction 0x18. A changed swoop key marks the swoop as interrupted (flag 0x8000). Phases:
   0 wait for the animation, 1 pick the take-off state, 2 swoop in (spinning in the second
   half), 10 aim the next pass (from the body when interrupted, else from the swoop base),
   11 swoop again, 20 pick the landing state, 21 wait for the animation, 30 leave into 0x20. */
void m1_AiSwoop165660(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    uint32_t f;
    int k;
    float up[4], from[4], dir[4], side[4], off[4], mid[4], pos[4], dirN[4], dirS[4];

    up[0] = 0.0f;
    up[1] = 1.0f;
    up[2] = 0.0f;
    up[3] = 0.0f;
    {
        volatile int r;
        r = r3_CheckConds1558F0(0, o, e) || r3_CheckConds1558F0(1, o, e) ||
            r3_CheckConds1558F0(2, o, e);
        if (r) {
            sub_0015A270(o, 0x18);
            return;
        }
    }
    if (!(M1_BIT15(s->flags)) && s->swoopKey != rbh_g3E14EC)
        s->flags |= 0x8000;
    switch (e->phase) {
    case 0:
        if (sub_000833E0(o->anim))
            e->phase++;
        return;
    case 1:
        k = (e->aiFlagByte[0] & 1) ? 2 : 1;
        goto set;
    case 2:
        M1_SWOOP_STEP(s->stepTimer >= 0.5f, -6.28318548f);
        if (!(s->stepTimer >= 1.0f))
            return;
        e->phase = 10;
        return;
    case 10:
        m1_AiSetState1456E0(o, e, 0x11, 0);
        if (M1_BIT15(s->flags)) {
            sub_001ADBA0(off, o->basis->fwd, -100.0f);
            sub_001ADAF0(e->aim, o->pos, off);
        } else
            sub_000F5D40(e->aim, m1_swoopBase3E1300);
        e->targetKind = 2;
        s->flags |= 0x80;
        if (M1_BIT15(s->flags)) {
            sub_000F5D40(from, o->pos);
            from[1] = from[1] + 17.0f;
            sub_000F5D40(dir, o->basis->fwd);
        } else {
            sub_001AD7E0(dirN, m1_swoopDir3E12F0);
            sub_001ADBA0(dirS, dirN, 12.5f);
            sub_001ADAF0(off, m1_swoopBase3E1300, dirS);
            sub_000F5D40(from, off);
            from[1] = from[1] + 2.0f;
            sub_000F5D40b(dir, m1_swoopDir3E12F0);
        }
        dir[1] = 0.0f;
        sub_001AD7E0(dir, dir);
        if (0.0f >= aac_Dot3(dir, dir))
            dir[0] = 1.0f;
        sub_001ADA60(side, dir, up);
        sub_001ADBA0(side, side, 3.0f);
        sub_001ADAF0(from, from, side);
        sub_000F5D40(pos, o->pos);
        sub_001AD7E0(side, side);
        sub_001ADBA0(side, side, 2.0f);
        sub_001ADC60(mid, from, pos, 0.5f);
        sub_001ADAF0(mid, mid, side);
        rbi_Curves155E70(e, pos, mid, from);
        s->stepTimer = 0.0f;
        s->stepRate = m1_frameTime42C858 * 0.0125f;
        e->phase++;
        return;
    case 11:
        M1_SWOOP_STEP(1.0f > s->stepTimer, -3.14159274f);
        if (!(s->stepTimer >= 1.0f))
            return;
        e->phase = 0x14;
        return;
    case 20:
        k = (e->aiFlagByte[0] & 1) ? 0x21 : 0x10;
    set:
        m1_AiSetState1456E0(o, e, k, 0);
        e->phase++;
        return;
    case 21:
        if (sub_000833E0(o->anim))
            e->phase = 0x1E;
        return;
    case 30:
        M1_STANDUP2_EXIT_SND(0x20);
        return;
    }
}

void  abc_Vec3Copy(float *dst, const float *src);
void  r4c_VecSub(float *dst, const float *a, const float *b);
void  r4e_VecNormalize3(float *dst, const float *src);
void  r4c_Vec4Scale(float *dst, const float *a, float k);
void  r4c_VecAdd(float *dst, const float *a, const float *b);
void  r4e_VecCross3(float *dst, const float *a, const float *b);
void  rfl_TurnFacingXZ(M1Actor *o, float x, float z, float rate);

/* 0x164320: side step. Counts the step timer down by the frame rate. Phase 0: when the
   animation ends and the timer has run out leave into state 9 or 2 (flag 0x10000, picked
   by flag 1) or 6, otherwise go on. Phase 1: face sideways to the player (state 0x40 or
   0x41 by which side the player is on). Phase 2: step 10 units to that side, turning
   towards the point; when the timer runs out leave into 0x18 (stand-up trigger) or 0x1B. */
void m1_AiSideStep164320(M1Actor *o, M1EnemyAi *e) {
    M1Enemy2State *s = e->st;
    uint32_t f, g;
    float v[4], d[4];
    M1Basis *b;
    s->stepTimer -= m1_frameRate42C85C;
    switch (e->phase) {
    case 0:
        if (!sub_000833E0(o->anim))
            return;
        if (!(s->stepTimer <= 0.0f))
            break;
        g = e->aiFlags;
        if (g & 0x10000) {
            if (g & 1) {
                sub_0015A270(o, 9);
                return;
            }
            M1_STANDUP2_EXIT(2);
            return;
        }
        M1_STANDUP2_EXIT(6);
        return;
    case 1:
        abc_Vec3Copy(v, aab_player->pos);
        r4c_VecSub(d, v, o->pos);
        d[1] = 0.0f;
        r4e_VecNormalize3(d, d);
        b = o->basis;
        if (rfl_FacingInRange(o, v[0], v[2], -1.5707964f, 1.5707964f)) {
            m1_AiSetState1456E0(o, e, 0x40, 0);
            r4c_Vec4Scale(o->basis->fwd, d, -1.0f);
        } else {
            m1_AiSetState1456E0(o, e, 0x41, 0);
            abc_Vec3Copy(o->basis->fwd, d);
        }
        o->basis->up[3] = 0.0f;
        o->basis->up[2] = 0.0f;
        o->basis->up[0] = 0.0f;
        o->basis->up[1] = 1.0f;
        b = o->basis;
        r4e_VecCross3(b->side, b->up, b->fwd);
        break;
    case 2:
        abc_Vec3Copy(v, aab_player->pos);
        r4c_VecSub(d, v, o->pos);
        d[1] = 0.0f;
        r4e_VecNormalize3(d, d);
        if (e->animId == 0x40)
            r4c_Vec4Scale(v, d, 10.0f);
        else
            r4c_Vec4Scale(v, d, _mm_cvtss_f32(_mm_set_ss(-10.0f)));
        r4c_VecAdd(v, v, o->pos);
        rfl_TurnFacingXZ(o, v[0], v[2], m1_frameTime42C858 * 0.06981317f);
        if (!(s->stepTimer <= 0.0f))
            return;
        if (sub_00156040()) {
            M1_STANDUP2_EXIT(0x18);
            return;
        }
        M1_STANDUP2_EXIT(0x1B);
        return;
    default:
        return;
    }
    e->phase++;
}

float m1_Height145B60(void *p);
void  sub_000C7540(M1Actor *o, float k, float size, const float *pos, const float *v);

/* First half of M1_STANDUP2_EXIT (m1_enemy.h), up to the loop-sound stop. */
#define M1_EXIT_HEAD()                                       \
    s = e->st;                                               \
    m1_AiReset1134B0(e);                                     \
    o->drawFlags |= 0xE0;                                    \
    o->bodyFlags &= 0xFFFFFECAu;                             \
    e->ctlFlags &= ~0x100u;                                  \
    f = s->flags & 0xFFFBF579u;                              \
    s->moveFlags &= ~0x17u;                                  \
    s->flags = f;                                            \
    s->moveSpeed = -10.0f;                                   \
    s->turnSpeed = m1_frameRate42C85C * 10.0f;               \
    if (f & M1ES_PENDING_DROP) {                             \
        sub_00113AA0(o, e);                                  \
        e->ctlFlags |= 0x200;                                \
        s->flags &= ~M1ES_PENDING_DROP;                      \
    }                                                        \
    if (e->voice != -1) {                                    \
        m1_SndStop048250(e->voice);                          \
        e->voice = -1;                                       \
    }

/* 0x00163C50: phase 0 spawns the escape effect 5 above o (sized by the
   rig height) and, once the timer has run out, advances; while it runs
   and 0x156040 agrees, recover to state 0x18. Phase 1 drops a pending
   release and recovers to 0x18 or 0x1B. Phase 10 frees a grabbed o. */
void m1_GrabRecover163C50(M1Actor *o, M1EnemyAi *e)
{
    M1Enemy2State *s = e->st;
    uint32_t f;
    float v[4], pos[4];

    switch (e->phase) {
    case 0:
        sub_000F5D40(pos, o->pos);
        pos[1] += 5.0f;
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
        v[1] = m1_Height145B60((uint8_t *)o->basis + 0x20);
        sub_000C7540(o, 1.0f, 0.78f, pos, v);
        if (0.0f >= e->timer) {
            e->phase++;
            return;
        }
        if (!sub_00156040())
            return;
        M1_EXIT_HEAD();
    exit18:                     /* phase 1 joins here (cross-jumped tail) */
        m1_ObjSnd05BE30(o->loopSnd);
        if (e->fx) {
            sub_00033A70(e->fx);
            e->fx = 0;
        }
        m1_AiGoto113040(o, e, 0x18);
        return;
    case 1:
        sub_00113AA0(o, e);
        e->ctlFlags |= 0x200;
        s->flags &= ~M1ES_PENDING_DROP;
        if (sub_00156040()) {
#define m1_SndStop048250 m1_SndStop048250b
            M1_EXIT_HEAD();
#undef m1_SndStop048250
            goto exit18;
        } else {
            M1_EXIT_HEAD();
            m1_ObjSnd05BE30(o->loopSnd);
            if (e->fx) {
                sub_00033A70(e->fx);
                e->fx = 0;
            }
            m1_AiGoto113040(o, e, 0x1B);
        }
        return;
    case 10:
        if (s->flags & M1ES_GRABBED) {
            sub_00185540(o);
            sub_000ED780(o);
        }
        return;
    }
}
