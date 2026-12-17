/* Area m1, file 745: second enemy type, launched landing (0x163650). Names inferred.
   Types come from m1_enemy.h. */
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

